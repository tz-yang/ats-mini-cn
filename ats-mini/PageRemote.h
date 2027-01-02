#ifndef PAGE_REMOTE_H
#define PAGE_REMOTE_H

#include <Arduino.h>

static const char pageRemoteTitle[] PROGMEM = "ATS-Mini 遥控";

static const char pageRemote[] PROGMEM = R"HTML(<STYLE>
  .RC { max-width: 480px; margin: 0 auto; padding: 0 0.75em 1em; }
  .RC .CARD { background: #F2F6FF; border: 1px solid #C9D7F5; border-radius: 12px; padding: 0.75em; margin-bottom: 0.75em; }
  .RC .STATION { text-align: center; min-height: 1.4em; font-size: 1.05em; }
  .RC .FREQ { text-align: center; font-size: 3em; font-weight: bold; line-height: 1.15; font-variant-numeric: tabular-nums; }
  .RC .FREQ SMALL { font-size: 0.35em; font-weight: normal; }
  .RC .META { text-align: center; color: #556; font-size: 0.8em; line-height: 1.6; }
  .RC .CAPTION { color: #556; font-size: 0.8em; margin-bottom: 0.4em; }
  .RC .ROW { display: flex; gap: 0.5em; }
  .RC .ROW + .ROW { margin-top: 0.5em; }
  .RC BUTTON { flex: 1; min-height: 48px; padding: 0.4em; font: inherit; border: 1px solid #C9D7F5; border-radius: 10px; background: #FFF; color: #223; }
  .RC BUTTON:active { background: #DCE7FF; }
  .RC BUTTON[aria-pressed=true] { background: #80A0FF; border-color: #80A0FF; color: #FFF; }
  .RC BUTTON:disabled { opacity: 0.35; }
  .RC INPUT[type=text], .RC SELECT { width: 100%; box-sizing: border-box; padding: 0.6em; font: inherit; border: 1px solid #C9D7F5; border-radius: 10px; background: #FFF; }
  .RC INPUT[type=range] { width: 100%; margin: 0.25em 0 0.5em; }
  .RC .INLINE { display: flex; gap: 0.5em; }
  .RC .INLINE SELECT { max-width: 6.5em; }
  .RC #hint { text-align: center; min-height: 1.3em; color: #886; font-size: 0.85em; }
  .RC #stations { margin-top: 0.5em; font-size: 0.9em; color: #556; }
  .RC #stations A { display: flex; justify-content: space-between; padding: 0.55em 0.25em; border-top: 1px solid #DCE7FF; color: #223; text-decoration: none; }
</STYLE>
<H1>{{title}}</H1>
{{{navigation}}}
<DIV CLASS="RC">
  <DIV CLASS="CARD">
    <DIV CLASS="STATION" ID="station">&nbsp;</DIV>
    <DIV CLASS="FREQ"><SPAN ID="freq">--</SPAN><SMALL ID="unit"></SMALL></DIV>
    <DIV CLASS="META" ID="meta">&nbsp;</DIV>
    <DIV CLASS="ROW">
      <BUTTON TYPE="BUTTON" ID="prev">&#9664; 上一台</BUTTON>
      <BUTTON TYPE="BUTTON" ID="next">下一台 &#9654;</BUTTON>
    </DIV>
  </DIV>

  <DIV CLASS="CARD">
    <DIV CLASS="CAPTION">调谐步进 <SPAN ID="step">--</SPAN></DIV>
    <DIV CLASS="ROW">
      <BUTTON TYPE="BUTTON" ID="tunedown">&#8722; 频率</BUTTON>
      <BUTTON TYPE="BUTTON" ID="tuneup">频率 +</BUTTON>
    </DIV>
    <DIV CLASS="ROW">
      <BUTTON TYPE="BUTTON" ID="banddown">&#9664; 波段</BUTTON>
      <BUTTON TYPE="BUTTON" ID="mode">模式</BUTTON>
      <BUTTON TYPE="BUTTON" ID="bandup">波段 &#9654;</BUTTON>
    </DIV>
  </DIV>

  <DIV CLASS="CARD">
    <DIV CLASS="CAPTION">按上一台/下一台时怎么走</DIV>
    <DIV CLASS="ROW" ID="searchrow">
      <BUTTON TYPE="BUTTON" DATA-SEARCH="0">手动</BUTTON>
      <BUTTON TYPE="BUTTON" DATA-SEARCH="1">自动</BUTTON>
      <BUTTON TYPE="BUTTON" DATA-SEARCH="2">电台列表</BUTTON>
    </DIV>
    <DIV CLASS="CAPTION" ID="searchhint"></DIV>
  </DIV>

  <DIV CLASS="CARD">
    <DIV CLASS="CAPTION">扫台 · 扫一遍本波段 <SPAN ID="scanstate"></SPAN></DIV>
    <DIV CLASS="ROW"><BUTTON TYPE="BUTTON" ID="scanbutton">开始扫描</BUTTON></DIV>
    <DIV CLASS="CAPTION">扫完自动存入记忆槽，点列表里的电台可直接调过去。</DIV>
    <DIV ID="stations">尚未扫描。</DIV>
  </DIV>

  <DIV CLASS="CARD">
    <DIV CLASS="CAPTION">直输频率</DIV>
    <DIV CLASS="INLINE">
      <INPUT TYPE="TEXT" ID="target" INPUTMODE="decimal" AUTOCOMPLETE="off" PLACEHOLDER="103.9">
      <SELECT ID="targetunit"><OPTION VALUE="mhz" SELECTED>MHz</OPTION><OPTION VALUE="khz">kHz</OPTION></SELECT>
    </DIV>
    <DIV CLASS="ROW"><BUTTON TYPE="BUTTON" ID="tune">调谐</BUTTON></DIV>
  </DIV>

  <DIV CLASS="CARD">
    <DIV CLASS="CAPTION">音量 <SPAN ID="volumetext">--</SPAN></DIV>
    <INPUT TYPE="RANGE" ID="volumerange" MIN="0" MAX="63" STEP="1">
    <DIV CLASS="ROW">
      <BUTTON TYPE="BUTTON" ID="volumedown">&#8722;</BUTTON>
      <BUTTON TYPE="BUTTON" ID="volumeup">+</BUTTON>
    </DIV>
  </DIV>

  <DIV CLASS="CARD">
    <DIV CLASS="CAPTION">睡眠定时</DIV>
    <SELECT ID="sleep">
      <OPTION VALUE="0">关闭</OPTION>
      <OPTION VALUE="30">30 秒</OPTION>
      <OPTION VALUE="60">1 分钟</OPTION>
      <OPTION VALUE="120">2 分钟</OPTION>
      <OPTION VALUE="180">3 分钟</OPTION>
      <OPTION VALUE="240">4 分钟</OPTION>
    </SELECT>
  </DIV>

  <P CLASS="CENTER"><A HREF="/screenshot.bmp">下载屏幕截图</A></P>
  <P ID="hint" ROLE="status"></P>
</DIV>
<SCRIPT>
const el = id => document.getElementById(id);
const searchRow = el('searchrow');
let errorUntil = 0;
let dragging = false;
let scanTimer = 0;
let ssb = false; // The receiver only seeks in FM and AM.

function hint(text) { el('hint').textContent = text; }

function fail(text) { errorUntil = Date.now() + 4000; hint(text); }

function render(data) {
  el('freq').textContent = data.freq;
  el('unit').textContent = ' ' + data.unit;
  el('station').textContent = data.station || '\u00a0';
  el('meta').textContent = data.band + ' · ' + data.mode + ' · ' + data.search +
    ' · ' + data.rssi + '/' + data.snr + ' dB · ' + data.battery + ' V';
  el('step').textContent = data.step;
  el('volumetext').textContent = data.volume;
  if(!dragging) el('volumerange').value = data.volume;
  el('mode').disabled = data.fm;
  el('searchhint').textContent = [
    '只按步进调谐，不自动找台。',
    '按一下自动跳到下一个有信号的台。',
    data.memories ? '在已存电台之间上下跳。' : '还没有已存电台，先扫一次台。'
  ][data.searchIndex] || '';
  ssb = data.mode === 'LSB' || data.mode === 'USB';
  if(ssb) el('scanbutton').disabled = true;
  el('sleep').value = String(data.sleep);
  for(const button of searchRow.children) {
    button.setAttribute('aria-pressed', String(button.dataset.search === String(data.searchIndex)));
  }
  searchRow.children[2].disabled = !data.memories;
  if(Date.now() > errorUntil) hint(data.busy ? '收音机面板正在使用，请先在设备上结束操作。' : '');
}

function refresh() {
  fetch('/status.json', {cache: 'no-store'})
    .then(response => response.json())
    .then(render)
    .catch(() => fail('与收音机的连接已断开。'));
}

function send(action, value) {
  const body = 'action=' + encodeURIComponent(action) + '&value=' + encodeURIComponent(value);
  fetch('/remote', {method: 'POST', cache: 'no-store', body: body,
                    headers: {'Content-Type': 'application/x-www-form-urlencoded'}})
    .then(response => {
      if(response.ok) setTimeout(refresh, 150);
      else fail(response.status === 400 ? '频率或参数无效。' : '操作失败，请稍后重试。');
    })
    .catch(() => fail('操作失败，请稍后重试。'));
}

// Accept "103.9" as megahertz and "6230" as kilohertz, as entered on a phone keypad.
function tuneToTarget() {
  const text = el('target').value.trim().replace(',', '.');
  const value = text ? Number(text) : NaN;
  if(!isFinite(value) || value <= 0) return fail('请输入有效的频率。');
  const hz = Math.round(el('targetunit').value === 'mhz' ? value * 1000000 : value * 1000);
  send('frequency', hz);
}

function formatHz(hz, fm) {
  return fm ? (hz / 1000000).toFixed(2) + ' MHz' : Math.round(hz / 1000) + ' kHz';
}

function scanRender(data) {
  const box = el('stations');
  if(data.state === 'running') {
    el('scanbutton').disabled = true;
    el('scanstate').textContent = data.hz ? '扫描中 · ' + formatHz(data.hz, data.fm) : '扫描中…';
    return;
  }
  el('scanbutton').disabled = ssb;
  if(data.state === 'idle') {
    el('scanstate').textContent = '';
    return;
  }
  el('scanstate').textContent = data.stations.length ? '共 ' + data.stations.length + ' 个' : '未找到电台';
  if(data.stations.length) {
    el('scanstate').textContent += data.saved
      ? ' · 已存入 ' + data.saved + ' 个记忆槽'
      : ' · 记忆槽已满或已存在';
  }
  box.textContent = '';
  if(!data.stations.length) box.textContent = '这个波段没有找到电台。';
  for(const station of data.stations) {
    const link = document.createElement('A');
    link.href = '#';
    const name = document.createElement('SPAN');
    name.textContent = formatHz(station.hz, data.fm);
    const level = document.createElement('SPAN');
    level.textContent = station.rssi + ' dBuV';
    link.appendChild(name);
    link.appendChild(level);
    // Clicking a result tunes to it, like selecting a station from the dial list.
    link.onclick = event => { event.preventDefault(); send('frequency', station.hz); };
    box.appendChild(link);
  }
}

function scanRefresh() {
  clearTimeout(scanTimer);
  fetch('/scan.json', {cache: 'no-store'}).then(response => response.json()).then(data => {
    scanRender(data);
    if(data.state === 'running') scanTimer = setTimeout(scanRefresh, 1000);
  }).catch(() => {});
}

el('prev').onclick = () => send('station', -1);
el('next').onclick = () => send('station', 1);
el('tunedown').onclick = () => send('tune', -1);
el('tuneup').onclick = () => send('tune', 1);
el('banddown').onclick = () => send('band', -1);
el('bandup').onclick = () => send('band', 1);
el('mode').onclick = () => send('mode', 1);
el('volumedown').onclick = () => send('volume', -1);
el('volumeup').onclick = () => send('volume', 1);
el('tune').onclick = tuneToTarget;
el('scanbutton').onclick = () => {
  el('scanstate').textContent = '扫描中…';
  el('scanbutton').disabled = true;
  send('scan', 1);
  scanTimer = setTimeout(scanRefresh, 600);
};
el('sleep').onchange = () => send('sleep', el('sleep').value);
el('volumerange').onchange = () => send('volumeset', el('volumerange').value);
el('volumerange').onpointerdown = () => dragging = true;
el('volumerange').onpointerup = () => dragging = false;
for(const button of searchRow.children) {
  button.onclick = () => send('search', button.dataset.search);
}

refresh();
scanRefresh();
setInterval(() => { if(!document.hidden) refresh(); }, 2000);
</SCRIPT>
)HTML";

#endif // PAGE_REMOTE_H
