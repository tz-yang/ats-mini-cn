#include "Common.h"
#include "Utils.h"
#include "Menu.h"
#include "Memories.h"
#include "Storage.h"
#include "Themes.h"

#define SCAN_POINTS      200 // Number of frequencies to scan
#define AUTOSTORE_MESSAGE_MS 5000 // How long an autostore status box stays on screen

struct ScanPoint
{
  uint8_t rssi;
  uint8_t snr;
};

static ScanPoint *scanData = nullptr;

static bool scanDataReady = false;

static uint32_t scanStartFreq; // Hz
static uint32_t scanStep;      // Hz
static uint16_t scanCount;
static uint8_t  scanMinRSSI;
static uint8_t  scanMaxRSSI;
static uint8_t  scanMinSNR;
static uint8_t  scanMaxSNR;

static inline uint8_t min(uint8_t a, uint8_t b) { return(a<b? a:b); }
static inline uint8_t max(uint8_t a, uint8_t b) { return(a>b? a:b); }

float scanGetRSSI(uint32_t freq)
{
  // Input frequency must be in range of existing data
  if(!scanDataReady || (freq<scanStartFreq) || ((freq-scanStartFreq)/scanStep>=scanCount))
    return(0.0);

  uint8_t result = scanData[(freq - scanStartFreq) / scanStep].rssi;
  return((result - scanMinRSSI) / (float)(scanMaxRSSI - scanMinRSSI + 1));
}

float scanGetSNR(uint32_t freq)
{
  // Input frequency must be in range of existing data
  if(!scanDataReady || (freq<scanStartFreq) || ((freq-scanStartFreq)/scanStep>=scanCount))
    return(0.0);

  uint8_t result = scanData[(freq - scanStartFreq) / scanStep].snr;
  return((result - scanMinSNR) / (float)(scanMaxSNR - scanMinSNR + 1));
}

// Tune and sample one point, yielding while waiting for completion.
static bool scanMeasure(uint32_t freq, uint8_t& rssi, uint8_t& snr)
{
  if(consumeAbortPending()) return(false);
  const uint32_t started = millis();
  uint32_t lastPoll = started;
  const uint16_t target = freqFromHz(freq, currentMode);
  rx.setFrequency(target);

  for(;;)
  {
    if(consumeAbortPending() || millis() - started >= TUNE_TIMEOUT_MS) return(false);
    if(millis() - lastPoll >= TUNE_POLL_INTERVAL_MS)
    {
      lastPoll = millis();
      if(rx.pollTuneStatus()) break;
    }
    delay(1);
  }

  // Do not attach measurements to a stale or unexpected frequency.
  if(rx.getCurrentFrequency() != target) return(false);
  rx.getCurrentReceivedSignalQuality();
  rssi = rx.getCurrentRSSI();
  snr = rx.getCurrentSNR();
  return(true);
}

bool scanSweep(uint32_t from, uint32_t to, uint32_t step, ScanSample sample, void *context)
{
  const Band *band = getCurrentBand();
  if(!step || !sample || from > to ||
     !isFreqInBand(band, from) || !isFreqInBand(band, to)) return(false);

  for(uint32_t freq = from;; freq += step)
  {
    uint8_t rssi, snr;
    if(!scanMeasure(freq, rssi, snr)) return(false);
    if(!sample(freqToHz(freqFromHz(freq, currentMode), currentMode), rssi, snr, context)) return(false);
    // Subtraction avoids overflow and allows an end not aligned to the step.
    if(to - freq < step) return(true);
    delay(1);
  }
}

static bool scanStore(uint32_t freq, uint8_t rssi, uint8_t snr, void *context)
{
  (void)freq;
  (void)context;
  scanData[scanCount++] = {rssi, snr};
  scanMinRSSI = min(rssi, scanMinRSSI);
  scanMaxRSSI = max(rssi, scanMaxRSSI);
  scanMinSNR = min(snr, scanMinSNR);
  scanMaxSNR = max(snr, scanMaxSNR);
  return(true);
}

// Run a local graph scan, retaining up to SCAN_POINTS samples for drawing.
void scanRun(uint32_t centerFreq, uint32_t step)
{
  if(!step) return;
  if(!scanData)
  {
    scanData = static_cast<ScanPoint *>(ps_malloc(SCAN_POINTS * sizeof(*scanData)));
    if(!scanData) return;
  }

  scanDataReady = false;
  scanStep = step;
  scanCount = 0;
  scanMinRSSI = scanMinSNR = 255;
  scanMaxRSSI = scanMaxSNR = 0;

  const Band *band = getCurrentBand();
  int64_t freq = ((int64_t)(centerFreq / step) - SCAN_POINTS / 2) * step;
  const int64_t span = (int64_t)step * (SCAN_POINTS - 1);
  if(freq + span > band->maximumFreq) freq = band->maximumFreq - span;
  if(freq < band->minimumFreq) freq = band->minimumFreq;
  scanStartFreq = freq;
  const uint32_t end = freq + span > band->maximumFreq ? band->maximumFreq : freq + span;

  const uint32_t savedFrequency = currentFrequency;
  muteOn(MUTE_TEMP, true);
  seekStop = false;
  // Scan without the SSB tuning or calibration offset.
  if(isSSB()) rx.setSSBBfo(0);
  scanSweep(scanStartFreq, end, step, scanStore, nullptr);
  if(isSSB()) rx.setFrequencyConfirmed(getReceiverFrequency(savedFrequency));
  // Restore the derived BFO and calibration before unmuting.
  updateFrequency(savedFrequency, false);
  muteOn(MUTE_TEMP, false);
  scanDataReady = scanCount != 0;
}

// Band station scan for the remote control page: one hardware seek per tick,
// keeping the receiver and the web interface responsive between stations.
static struct
{
  uint8_t state;   // 0 - idle, 1 - running, 2 - done
  uint8_t count;
  uint8_t saved;            // Results stored in the memory slots
  uint8_t bandIdx;          // Band and mode captured when the scan started
  uint8_t mode;
  uint32_t cursor;          // Hz of the station found last
  uint32_t maximumFreq;     // Band limit captured when the scan started
  uint32_t savedFrequency;  // Tuning to restore afterwards
  ScanStation stations[SCAN_LIST_MAX];
} scanList;

bool scanListRunning() { return(scanList.state == 1); }

uint8_t scanListPhase() { return(scanList.state); }

int scanListCount() { return(scanList.count); }

int scanListSaved() { return(scanList.saved); }

uint32_t scanListProgress() { return(scanList.cursor); }

const ScanStation *scanListStation(int index)
{
  if(index < 0 || index >= scanList.count) return(nullptr);
  return(&scanList.stations[index]);
}

bool scanListStart()
{
  // The receiver only seeks in FM and AM.
  const Band *band = getCurrentBand();
  if(!band || (currentMode != FM && currentMode != AM)) return(false);

  scanList.state = 1;
  scanList.count = 0;
  scanList.saved = 0;
  scanList.bandIdx = bandIdx;
  scanList.mode = currentMode;
  scanList.cursor = 0;
  scanList.maximumFreq = band->maximumFreq;
  scanList.savedFrequency = currentFrequency;
  seekStop = false;
  return(true);
}

// Store the results in empty memory slots, skipping frequencies already stored
// for the same band and mode. Returns the number of new slots.
static int scanListStore()
{
  if(!scanList.count || scanList.bandIdx >= getTotalBands()) return(0);

  int stored = 0;
  for(int i = 0; i < scanList.count; i++)
  {
    const uint32_t freq = scanList.stations[i].freq;

    bool exists = false;
    for(int slot = 0; slot < MEMORY_COUNT && !exists; slot++)
    {
      const Memory memory = getMemory(slot);
      exists = memory.freq == freq && memory.band == scanList.bandIdx && memory.mode == scanList.mode;
    }
    if(exists) continue;

    int slot = -1;
    for(int candidate = 0; candidate < MEMORY_COUNT; candidate++)
      if(!getMemory(candidate).freq)
      {
        slot = candidate;
        break;
      }
    if(slot < 0) break;

    Memory memory = {};
    memory.freq = freq;
    memory.band = scanList.bandIdx;
    memory.mode = scanList.mode;
    snprintf(memory.name, sizeof(memory.name), "%s", bands[scanList.bandIdx].bandName);
    setMemory((uint8_t)slot, memory);
    stored++;
  }

  if(stored) prefsRequestSave(SAVE_MEMORIES);
  return(stored);
}

static void scanListFinish(bool store)
{
  scanList.state = 2;
  scanList.saved = store? (uint8_t)scanListStore() : 0;
  updateFrequency(scanList.savedFrequency, false);
  clearStationInfo();
  identifyFrequency(currentFrequency);
}

void scanListStop()
{
  if(scanList.state == 1) scanListFinish(false);
}

bool scanListTick()
{
  if(scanList.state != 1) return(false);

  const Band *band = getCurrentBand();
  if(!band)
  {
    scanListFinish(false);
    return(true);
  }

  // Start just below the band so that a station at the very edge is found too.
  if(!scanList.cursor)
  {
    rx.setFrequency(freqFromHz(band->minimumFreq, currentMode));
    const uint32_t started = millis();
    while(millis() - started < TUNE_TIMEOUT_MS && !rx.pollTuneStatus()) delay(1);
    scanList.cursor = band->minimumFreq;
  }

  muteOn(MUTE_TEMP, true);
  rx.seekStationProgress(nullptr, nullptr, 1);
  const uint32_t found = freqToHz(rx.getCurrentFrequency(), currentMode);
  rx.getCurrentReceivedSignalQuality();
  const uint8_t foundRssi = rx.getCurrentRSSI();
  muteOn(MUTE_TEMP, false);

  // Stop at the band edge, when the seek cannot advance, or when the list is full.
  if(found <= scanList.cursor || found > scanList.maximumFreq || scanList.count >= SCAN_LIST_MAX)
  {
    scanListFinish(true);
    return(true);
  }

  scanList.stations[scanList.count++] = {found, foundRssi};
  scanList.cursor = found;
  currentFrequency = found;
  return(true);
}

// Show a two-line status box over the screen and wait for a key press or a timeout.
static void autostoreMessage(const char* title, const char* detail, uint16_t color, uint32_t timeoutMs)
{
  spr.fillRoundRect(0, 30, 240, 100, 4, TH.menu_bg);
  spr.drawRoundRect(0, 30, 240, 100, 4, TH.menu_border);
  spr.setTextDatum(MC_DATUM);
  spr.setTextColor(TH.menu_hdr);
  spr.setColor(TH.menu_hdr);
  spr.setFont(FONT_SMALL);
  drawTextMixed(title, 120, 50, FONT_SMALL);
  spr.setTextColor(color);
  spr.setColor(color);
  spr.setFont(FONT_DEFAULT);
  drawTextMixed(detail, 120, 75, FONT_DEFAULT);
  spr.setTextColor(TH.menu_item);
  spr.setColor(TH.menu_item);
  spr.setFont(FONT_SMALL);
  drawTextMixed("请按按钮继续", 120, 95, FONT_SMALL);
  spr.setTextDatum(TL_DATUM);
  spr.pushSprite(0, 0);

  const uint32_t started = millis();
  while(millis() - started < timeoutMs)
  {
    if(consumeAbortPending()) break;
    delay(20);
  }
}

//
// Autostore: scan a band, find peaks, save to memory slots.
// Returns number of stations stored, or -1 on abort.
//
int autostoreBand(int bandIdx)
{
  if(bandIdx < 0 || bandIdx >= getTotalBands()) return 0;
  const Band *band = &bands[bandIdx];

  // Choose scan step based on band type
  uint32_t step;
  uint8_t minPeakDist;  // in number of scan points
  uint8_t rssiThreshold;
  if(band->bandType == FM_BAND_TYPE)
  {
    step = 100000;        // 100 kHz
    minPeakDist = 3;      // 300 kHz minimum between peaks
    rssiThreshold = 35;
  }
  else if(band->bandType == MW_BAND_TYPE)
  {
    step = 9000;          // 9 kHz
    minPeakDist = 4;      // 36 kHz minimum
    rssiThreshold = 40;
  }
  else
  {
    step = 5000;          // 5 kHz for SW
    minPeakDist = 4;      // 20 kHz minimum
    rssiThreshold = 40;
  }

  uint32_t from = band->minimumFreq;
  uint32_t to = band->maximumFreq;
  int64_t totalPoints = (to - from) / step + 1;
  if(totalPoints > 4000) totalPoints = 4000;  // safety cap
  if(totalPoints < 10) return 0;

  // Allocate result array
  struct StorePoint { uint32_t freq; uint8_t rssi; uint8_t snr; };
  StorePoint *results = static_cast<StorePoint *>(ps_malloc(totalPoints * sizeof(StorePoint)));
  if(!results) return -1;

  // Scan
  uint32_t savedFreq = currentFrequency;
  muteOn(MUTE_MAIN, true);
  seekStop = false;

  // Show progress
  spr.fillRoundRect(0, 30, 240, 100, 4, TH.menu_bg);
  spr.drawRoundRect(0, 30, 240, 100, 4, TH.menu_border);
  spr.setTextDatum(MC_DATUM);
  spr.setTextColor(TH.menu_hdr);
  spr.setColor(TH.menu_hdr);
  spr.setFont(FONT_SMALL);
  drawTextMixed("自动搜台", 120, 42, FONT_SMALL);
  spr.drawString(band->bandName, 120, 56);
  spr.setFont(FONT_DEFAULT);
  spr.setTextColor(TH.menu_item);

  const uint8_t mode = band->defaultMode;
  bands[bandIdx].bandMode = mode;
  bands[bandIdx].currentFreq = from;
  bands[bandIdx].currentStepIdx = defaultStepIdx[mode];
  selectBand(bandIdx, false);

  int count = 0;
  uint32_t scanned = 0;
  // Progress follows the scan position, not the number of successful samples.
  const uint32_t scanPoints = (to - from) / step + 1;
  const uint32_t progressDivisor = (scanPoints > 50) ? (scanPoints / 50) : 1;
  for(uint32_t freq = from; freq <= to; freq += step)
  {
    if(consumeAbortPending())
    {
      free(results);
      updateFrequency(savedFreq, false);
      muteOn(MUTE_MAIN, false);
      return -1;
    }

    // Never write past the allocated result array
    if(count >= (int)totalPoints) break;

    uint8_t rssi, snr;
    if(scanMeasure(freq, rssi, snr))
    {
      results[count].freq = freq;
      results[count].rssi = rssi;
      results[count].snr = snr;
      count++;
    }

    // Progress bar update
    scanned++;
    if(scanned % progressDivisor == 0)
    {
      int pct = (int)((uint64_t)scanned * 100 / scanPoints);
      spr.fillRoundRect(20, 75, 200, 12, 2, 0x0000);
      spr.fillRoundRect(20, 75, pct * 2, 12, 2, TH.menu_hl_bg);
      spr.drawRoundRect(20, 75, 200, 12, 2, TH.menu_border);
      char buf[16];
      snprintf(buf, sizeof(buf), "%d%%", pct);
      spr.setTextDatum(MC_DATUM);
      spr.drawString(buf, 120, 92);
      spr.setTextDatum(TL_DATUM);
      spr.pushSprite(0, 0);
    }
  }

  // Restore band
  selectBand(bandIdx, false);
  updateFrequency(savedFreq, false);
  muteOn(MUTE_MAIN, false);

  if(count < minPeakDist * 2)
  {
    free(results);
    autostoreMessage("自动搜台", "无电台可存", TH.menu_hl_text, AUTOSTORE_MESSAGE_MS);
    return 0;
  }

  // Find peaks (local maxima above threshold)
  // A peak is a point where rssi >= rssiThreshold AND rssi is max in window
  int stored = 0;
  bool memoryFull = false;
  int lastPeakIdx = -minPeakDist - 1;
  uint8_t globalMax = 0;
  for(int i = 0; i < count; i++)
    if(results[i].rssi > globalMax) globalMax = results[i].rssi;

  // Adaptive threshold: use 60% of max RSSI if it's above base threshold
  uint8_t adaptiveThreshold = (globalMax > rssiThreshold + 20) ? rssiThreshold : globalMax * 60 / 100;
  if(adaptiveThreshold < 25) adaptiveThreshold = 25;

  spr.setTextDatum(MC_DATUM);
  spr.setTextColor(TH.menu_hdr);
  spr.setColor(TH.menu_hdr);
  spr.setFont(FONT_SMALL);
  drawTextMixed("存储中", 120, 105, FONT_SMALL);
  spr.pushSprite(0, 0);

  for(int i = minPeakDist; i < count - minPeakDist; i++)
  {
    if(results[i].rssi < adaptiveThreshold) continue;

    // Check if this is local max in window [i-minPeakDist, i+minPeakDist]
    bool isMax = true;
    for(int j = i - minPeakDist; j <= i + minPeakDist && isMax; j++)
    {
      if(j != i && results[j].rssi > results[i].rssi) isMax = false;
    }

    if(isMax && (i - lastPeakIdx) >= minPeakDist)
    {
      // Save to the first empty memory slot
      int slot = -1;
      for(int s = 0; s < MEMORY_COUNT; s++)
      {
        if(getMemory(s).freq == 0) { slot = s; break; }
      }
      if(slot < 0)
      {
        memoryFull = true;
        break;
      }

      Memory mem = {};
      mem.freq = results[i].freq;
      mem.band = bandIdx;
      mem.mode = mode;
      // Name with band label and frequency
      snprintf(mem.name, sizeof(mem.name), "%s", band->bandName);

      setMemory(slot, mem);
      lastPeakIdx = i;
      stored++;
    }
  }

  free(results);

  char msg[32];
  snprintf(msg, sizeof(msg), "已存 %d 台", stored);
  autostoreMessage(memoryFull ? "记忆已用完" : "自动搜台完成", msg, TH.menu_hl_text, AUTOSTORE_MESSAGE_MS);

  return stored;
}
