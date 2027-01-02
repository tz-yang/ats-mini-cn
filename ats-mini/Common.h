#ifndef COMMON_H
#define COMMON_H

#include <stdint.h>
#include <atomic>
#include "Display.h"
#include <SI4735-fixed.h>

// Chinese font support: include our minimal CJK bitmap font (111 glyphs)
#include "cn_font.h"

// ASCII fallback fonts (CJK handled by cn_font_draw_string)
static constexpr const lgfx::IFont* FONT_DEFAULT = &lgfx::fonts::Font0;
static constexpr const lgfx::IFont* FONT_SMALL   = &lgfx::fonts::Font2;
static constexpr const lgfx::IFont* FONT_LARGE   = &lgfx::fonts::Font4;
static constexpr const lgfx::IFont* FONT_DIGITS  = &lgfx::fonts::Font7;

static constexpr uint16_t DISPLAY_WIDTH  = 320;
static constexpr uint16_t DISPLAY_HEIGHT = 170;
static constexpr uint32_t BACKGROUND_REFRESH_TIME = 5000;
static constexpr uint32_t BMP_FILE_SIZE = 66 + (uint32_t)DISPLAY_WIDTH * DISPLAY_HEIGHT * 2;

#define RECEIVER_DESC  "ESP32-SI4732 Receiver"
#define RECEIVER_NAME  "ATS-Mini"
#define FIRMWARE_URL   "https://github.com/esp32-si4732/ats-mini"
#define MANUAL_URL     "https://esp32-si4732.github.io/ats-mini/manual.html"
#define AUTHORS_LINE1  "Authors: PU2CLR (Ricardo Caratti),"
#define AUTHORS_LINE2  "Volos Projects, Ralph Xavier, Sunnygold,"
#define AUTHORS_LINE3  "Goshante, G8PTN (Dave), R9UCL (Max Arnold),"
#define AUTHORS_LINE4  "Marat Fayzullin"

#define VER_APP        248  // Firmware version
#define VER_OTA          2  // OTA compatibility; bump when a full USB flash is required
#define VER_SETTINGS    71  // Settings version
#define VER_MEMORIES    71  // Memories version
#define VER_BANDS       73  // Bands and VFO slots version
#define VER_STORAGE      0  // LittleFS storage version

// Modes
#define FM            0
#define LSB           1
#define USB           2
#define AM            3

// RDS Modes
#define RDS_OFF       0b00000000  // Off
#define RDS_PS        0b00000001  // Station name
#define RDS_CT        0b00000010  // Time
#define RDS_PI        0b00000100  // PI code
#define RDS_RT        0b00001000  // Radio text
#define RDS_PT        0b00010000  // Program type
#define RDS_RBDS      0b00100000  // Use US PTYs

// DSP patch options
#define DSP_PATCHES_DEFAULT      0

// FM stereo modes
#define FM_STEREO_AUTO 0 // Let the receiver blend down to mono on weak signals
#define FM_STEREO_MONO 1 // Force mono audio

// Sleep modes
#define SLEEP_LOCKED   0 // Lock the encoder
#define SLEEP_UNLOCKED 1 // Do not lock the encoder
#define SLEEP_LIGHT    2 // ESP32 light sleep

#if defined(LILYGO_SI473X)

// SI4732/5 PINs for LilyGo T-Embed SI473x Shield
#define PIN_POWER_ON  46            // GPIO46   Board/shield power enable (1 = Enable)
#define RESET_PIN     16            // GPIO16   SI4732/5 Reset
#define ESP32_I2C_SCL  8            // GPIO8    SI4732/5 Clock
#define ESP32_I2C_SDA 18            // GPIO18   SI4732/5 Data
#define AUDIO_MUTE    -1            // No separate audio clamp
#define PIN_AMP_EN    17            // GPIO17   Amplifier control (0 = Enable)
#define AMP_ENABLE_LEVEL LOW

// Display PINs
#define PIN_LCD_BL    15            // GPIO15   LCD backlight (PWM brightness control)
// All other pins are defined in the LovyanGFX configuration

// Rotary Enconder PINs
#define ENCODER_PIN_A  2            // GPIO02
#define ENCODER_PIN_B  1            // GPIO01
#define ENCODER_PUSH_BUTTON 0       // GPIO0

#else

// SI4732/5 PINs
#define PIN_POWER_ON  15            // GPIO15   External LDO regulator enable (1 = Enable)
#define RESET_PIN     16            // GPIO16   SI4732/5 Reset
#define ESP32_I2C_SCL 17            // GPIO17   SI4732/5 Clock
#define ESP32_I2C_SDA 18            // GPIO18   SI4732/5 Data
#define AUDIO_MUTE     3            // GPIO3    Hardware L/R mute, controlled by firmware (1 = Mute)
#define PIN_AMP_EN    10            // GPIO10   Hardware Audio Amplifer enable (1 = Enable)
#define AMP_ENABLE_LEVEL HIGH

// Display PINs
#define PIN_LCD_BL    38            // GPIO38   LCD backlight (PWM brightness control)
// All other pins are defined in the LovyanGFX configuration

// Rotary Enconder PINs
#define ENCODER_PIN_A  2            // GPIO02
#define ENCODER_PIN_B  1            // GPIO01
#define ENCODER_PUSH_BUTTON 21      // GPIO21

#endif

// Compute number of items in an array
#define ITEM_COUNT(array) (sizeof(array) / sizeof((array)[0]))
#define LAST_ITEM(array)  (ITEM_COUNT(array) - 1)

// BFO and Calibration limits (MAX_BFO + MAX_CAL <= 16000)
#define MAX_BFO       14000  // Maximum SSB offset from the receiver frequency, in Hz
#define MAX_CAL       2000   // Maximum range for currentCAL = +/- MAX_CAL

// Network connection modes
#define NET_OFF        0 // Do not connect to the network
#define NET_AP_ONLY    1 // Create access point, do not connect to network
#define NET_AP_CONNECT 2 // Create access point, connect to a network normally, if possible
#define NET_CONNECT    3 // Connect to a network normally, if possible
#define NET_SYNC       4 // Connect to sync time, then disconnect

// Bluetooth modes
#define BLE_OFF        0 // Bluetooth is disabled
#define BLE_ADHOC      1 // Ad hoc BLE serial protocol
#define BLE_KENWOOD    2 // Kenwood CAT over BLE serial
#define BLE_FMDX       3 // FM-DX protocol over BLE serial
#define BLE_HID        4 // BLE HID central
#define BLE_UNPAIR_ALL 5 // Clear all BLE bonds, then disable Bluetooth

// USB modes
#define USB_OFF        0 // USB is disabled
#define USB_ADHOC      1 // Ad hoc serial protocol
#define USB_KENWOOD    2 // Kenwood CAT protocol
#define USB_FMDX       3 // FM-DX protocol

// TCP modes
#define TCP_OFF        0 // TCP control is disabled
#define TCP_ADHOC      1 // Ad hoc protocol over TCP
#define TCP_KENWOOD    2 // Kenwood CAT over TCP
#define TCP_FMDX       3 // FM-DX protocol over TCP

//
// Data Types
//

typedef struct
{
  const char *bandName;   // Band description
  uint8_t bandType;       // Band type (FM, MW, or SW)
  uint8_t bandMode;       // Current mode (FM, AM, LSB, or USB)
  uint8_t defaultMode;    // Factory mode; not overwritten by preferences
  uint32_t minimumFreq;   // Minimum frequency of the band in Hz
  uint32_t maximumFreq;   // Maximum frequency of the band in Hz
  uint32_t currentFreq;   // Default or current frequency in Hz
  int8_t currentStepIdx;  // Default frequency step
  int8_t bandwidthIdx;    // Index of the table bandwidthFM, bandwidthAM or bandwidthSSB;
  int16_t usbCal;         // USB calibration value
  int16_t lsbCal;         // LSB calibration value
} Band;

typedef struct __attribute__((packed))
{
  uint32_t freq;          // Frequency (Hz)
  uint8_t  band;          // Band
  uint8_t  mode;          // Modulation
  char     name[10];      // Name
} Memory;

typedef struct
{
  uint32_t freq;          // Frequency in Hz
  const char *name;       // Frequency name
} NamedFreq;

typedef struct
{
  int8_t offset;          // UTC offset in 15 minute intervals
  const char *desc;       // Short description
} UTCOffset;

typedef struct
{
  // From https://www.skyworksinc.com/-/media/Skyworks/SL/documents/public/application-notes/AN332.pdf
  // Property 0x1100. FM_DEEMPHASIS
  uint8_t value;
  const char* desc;
} FMRegion;

//
// Global Variables
//

extern SI4735_fixed rx;
extern LGFX_Sprite spr;
extern LGFX tft;

// ===== CJK-aware text drawing (uses cn_font for Chinese, LovyanGFX for ASCII) =====
// Check if UTF-8 string contains any CJK ideograph (U+4E00..U+9FFF)
static inline bool hasCJK(const char* s, size_t len) {
    for (size_t i = 0; i < len; ) {
        uint8_t b = (uint8_t)s[i];
        uint32_t cp = b; int cb = 1;
        if ((b & 0xE0) == 0xC0 && i+1 < len) { cp = ((b & 0x1F) << 6) | ((uint8_t)s[i+1] & 0x3F); cb = 2; }
        else if ((b & 0xF0) == 0xE0 && i+2 < len) { cp = ((b & 0x0F) << 12) | (((uint8_t)s[i+1] & 0x3F) << 6) | ((uint8_t)s[i+2] & 0x3F); cb = 3; }
        else if ((b & 0xF8) == 0xF0 && i+3 < len) { cp = ((b & 0x07) << 18) | (((uint8_t)s[i+1] & 0x3F) << 12) | (((uint8_t)s[i+2] & 0x3F) << 6) | ((uint8_t)s[i+3] & 0x3F); cb = 4; }
        if (cp >= 0x4E00 && cp <= 0x9FFF) return true;
        i += cb;
    }
    return false;
}

// Draw text with automatic CJK detection. CJK glyphs rendered via cn_font_draw_string,
// ASCII chars via spr.drawString.
// IMPORTANT: callers must call BOTH spr.setTextColor() AND spr.setColor() before this,
// because CJK path reads spr.getRawColor() while ASCII path uses spr._text_style.fore_rgb888.
// Helper: estimate advance width of mixed CJK/ASCII string
static inline uint32_t mixedTextWidth(const char* text, size_t len) {
    uint32_t w = 0;
    size_t pos = 0;
    while (pos < len) {
        uint8_t b = (uint8_t)text[pos];
        if (b < 0x80) { w += 6; pos += 1; continue; }
        uint32_t cp = 0; int cb = 0;
        if ((b & 0xE0) == 0xC0) { cp = ((b & 0x1F) << 6) | ((uint8_t)text[pos+1] & 0x3F); cb = 2; }
        else if ((b & 0xF0) == 0xE0) { cp = ((b & 0x0F) << 12) | (((uint8_t)text[pos+1] & 0x3F) << 6) | ((uint8_t)text[pos+2] & 0x3F); cb = 3; }
        else if ((b & 0xF8) == 0xF0) { cb = 4; }
        if (cb == 3) { w += 14; } else if (cb == 2 || cb == 4) { w += 14; } else { w += 6; cb = 1; }
        pos += cb;
        (void)cp;
    }
    return w;
}

// Draw text with automatic CJK detection. CJK glyphs rendered via cn_font_draw_string,
// ASCII chars via spr.drawString.
// IMPORTANT: callers must call BOTH spr.setTextColor() AND spr.setColor() before this,
// because CJK path reads spr.getRawColor() while ASCII path uses spr._text_style.fore_rgb888.
static inline void drawTextMixed(const char* text, int x, int y, const lgfx::IFont* ascii_font = nullptr) {
    size_t len = strlen(text);
    if (!hasCJK(text, len)) {
        spr.drawString(text, x, y, ascii_font);
        return;
    }
    // Adjust x/y based on original datum, then render with TL_DATUM
    textdatum_t saved_datum = spr.getTextDatum();
    int draw_x = x, draw_y = y;
    uint32_t tw = mixedTextWidth(text, len);
    int th = 14;  // CJK height
    switch (saved_datum) {
        case TL_DATUM: break;
        case TR_DATUM: draw_x -= tw; break;
        case TC_DATUM: draw_x -= tw / 2; break;
        case ML_DATUM: draw_y -= th / 2; break;
        case MC_DATUM: draw_x -= tw / 2; draw_y -= th / 2; break;
        case MR_DATUM: draw_x -= tw; draw_y -= th / 2; break;
        case BL_DATUM: draw_y -= th; break;
        case BC_DATUM: draw_x -= tw / 2; draw_y -= th; break;
        case BR_DATUM: draw_x -= tw; draw_y -= th; break;
    }
    spr.setTextDatum(TL_DATUM);
    uint16_t rgb565 = (uint16_t)spr.getRawColor();
    cn_font_draw_string(spr, text, len, draw_x, draw_y, rgb565, ascii_font);
    spr.setTextDatum(saved_datum);
}

extern bool pushAndRotate;
extern volatile bool seekStop;
extern uint8_t rssi;
extern uint8_t snr;

extern uint8_t volume;
extern uint8_t currentSquelch[];
extern uint32_t currentFrequency;  // Hz
extern uint8_t currentMode;
extern uint16_t currentCmd;
extern uint16_t currentBrt;
extern uint16_t currentSleep;
extern uint8_t sleepModeIdx;
extern bool zoomMenu;
extern int8_t scrollDirection;
extern bool encoderHalfStep;
extern bool encoderAcceleration;
extern uint8_t utcOffsetIdx;
extern uint8_t uiLayoutIdx;

extern int8_t FmAgcIdx;
extern int8_t AmAgcIdx;
extern int8_t SsbAgcIdx;
extern int8_t AmAvcIdx;
extern int8_t SsbAvcIdx;
extern bool ssbAvcHold;
extern int8_t AmSoftMuteIdx;
extern int8_t SsbSoftMuteIdx;
extern uint8_t rdsModeIdx;
extern uint8_t usbModeIdx;
extern uint8_t tcpModeIdx;
extern uint8_t bleModeIdx;
extern uint8_t wifiModeIdx;
extern uint8_t FmRegionIdx;
extern uint8_t fmStereoIdx;
extern bool audioClamp;
extern bool autoAntennaCapacitor;
extern uint8_t dspPatchesIdx;

extern int8_t agcIdx;
extern int8_t agcNdx;
extern int8_t softMuteMaxAttIdx;
extern uint8_t disableAgc;

extern const int CALMax;

static inline bool isSSB() { return(currentMode>FM && currentMode<AM); }

void useBand(Band *band);
void setEncoderHalfStep(bool enabled);
uint16_t getReceiverFrequency(uint32_t freq);
int getCurrentBFO();
bool updateFrequency(int64_t newFreq, bool wrap = true);
bool doSeek(int16_t enc, int16_t enca, bool ignoreButton = false);
// FM/AM hardware seek; return whether the display needs updating.
bool seekStation(bool up, bool ignoreButton = false);
bool clickFreq();
uint8_t doAbout(int16_t enc);
bool consumeAbortPending(bool ignoreButton = false);

// Battery.cpp
constexpr float DEFAULT_BATTERY_FACTOR = 1.702f; // Millivolts per ADC count
extern float batteryFactor;
float batteryMonitor(float factor = batteryFactor);
float batteryCalibrationFactor(float measuredVolts);
bool drawBattery(int x, int y);

// Scan.c (frequencies and steps in Hz)
using ScanSample = bool (*)(uint32_t freq, uint8_t rssi, uint8_t snr, void *context);
// Synchronous sweep within the current band/mode/bandwidth. Callback receives
// actual tuned Hz and native RSSI/SNR; it must not retune or change radio settings.
// Return false from the callback to stop the sweep.
// Caller owns muting, BFO setup, seekStop reset and tuning restoration.
// False means invalid range, cancellation or tune failure.
bool scanSweep(uint32_t from, uint32_t to, uint32_t step, ScanSample sample, void *context);
void scanRun(uint32_t centerFreq, uint32_t step);
float scanGetRSSI(uint32_t freq);
float scanGetSNR(uint32_t freq);
int autostoreBand(int bandIdx);

// Band station scan for the remote control page. It advances one hardware seek
// per tick so that the receiver stays responsive between stations.
#define SCAN_LIST_MAX 24

struct ScanStation
{
  uint32_t freq;  // Hz
  uint8_t rssi;   // Receiver RSSI
};

// Main task only. False when the current mode has no hardware seek (SSB).
bool scanListStart();
// Main task only. Cancel the scan and restore the original tuning.
void scanListStop();
// Main task only. Perform one step of a running scan; true means redraw.
bool scanListTick();
bool scanListRunning();
// 0 - idle, 1 - running, 2 - done.
uint8_t scanListPhase();
int scanListCount();
// Number of results stored in the memory slots when the scan completed.
int scanListSaved();
// Null when the index is out of range.
const ScanStation *scanListStation(int index);
// Frequency of the station found last, in Hz; zero before the first one.
uint32_t scanListProgress();

// Station.c
const char *getStationName();
const char *getRadioText();
const char *getProgramInfo();
const char *getRdsTime();
uint16_t getRdsPiCode();
void clearStationInfo();
bool checkRds();
bool identifyFrequency(uint32_t freq, bool periodic = false);

// Wi-Fi and Bluetooth LE TX power settings
constexpr int8_t WIFI_POWER_DEFAULT_DBM = 17; // 16.5 dBm, displayed as 17 dBm
constexpr int8_t BLE_POWER_DEFAULT_DBM = 0;   // Whole dBm
struct BlePowerOption
{
  int8_t dbm;
  int8_t level; // SDK enum
};

extern const int8_t wifiPowerOptions[]; // Integer dBm labels
extern const size_t wifiPowerCount;
extern const BlePowerOption blePowerOptions[];
extern const size_t blePowerCount;
extern std::atomic<int8_t> wifiPowerDbm;
extern int8_t blePowerDbm;

// Modem sleep makes the station interface stall on large web responses, so it
// stays off unless the user opts in to save power.
constexpr bool WIFI_POWER_SAVE_DEFAULT = false;
extern bool wifiPowerSave;

bool wifiPowerValid(int power);
bool wifiPowerSaveApply();
bool blePowerValid(int power);
bool wifiApplyPower();
void bleApplyPower();

// Network.cpp
int8_t getWiFiStatus();
char *getWiFiIPAddress();
static constexpr size_t RECEIVER_NAME_MAX = 16;
extern String receiverName;
String receiverHostname(String name);
bool receiverNameValid(const String &name);
void netInit(uint8_t netMode);
void netStop();
bool ntpIsAvailable();

void netSetScanHidden(bool enabled);
void netRequestConnect();
// Nearby network scan for the web setup page, and whether a connection attempt
// is currently in progress.
void netRequestScan();
String netScanJSON();
bool netIsConnecting();
bool netTickTime();

// Shared receiver control actions. Return whether the display needs updating.
bool handleRotation(int16_t enc, int16_t accelerated, bool pressed = false);
// One gesture per call: a single click, a double click, or a held button.
bool handleClick();
bool handleDoubleClick();
bool handleTripleClick();
bool handleLongPress();
// Restart the display sleep and popup timeouts after a remote action.
void resetActivityTimers();

#endif // COMMON_H
