#ifndef PAGE_WIFI_H
#define PAGE_WIFI_H

#include <Arduino.h>

static const char pageWiFiTitle[] PROGMEM = "ATS-Mini Wi-Fi";

// Shown after a mode change until the receiver reports the new connection state.
// The access point restarts, so retry until the receiver answers again.
static const char pageWiFiSaved[] PROGMEM = R"HTML(<H1>{{title}}</H1>
<P ALIGN="CENTER">{{message}}</P>
<SCRIPT>
function wifiSavedWait() {
  fetch('/wifiscan', {cache: 'no-store'})
    .then(() => location.replace('/wifi'))
    .catch(() => setTimeout(wifiSavedWait, 2000));
}
setTimeout(wifiSavedWait, 2000);
</SCRIPT>)HTML";

// Refresh while a connection attempt is in progress, then settle on a result.
static const char pageWiFiRefresh[] PROGMEM = R"HTML(<SCRIPT>setTimeout(()=>location.reload(),3000);</SCRIPT>)HTML";

static const char pageWiFi[] PROGMEM = R"HTML(<H1>{{title}}</H1>
{{{navigation}}}
{{{refresh}}}
<FORM ACTION="/wifi" METHOD="POST">
  <TABLE COLUMNS="2">
    <TR><TH COLSPAN="2" CLASS="HEADING">连接状态</TH></TR>
    <TR><TD CLASS="LABEL">状态</TD><TD>{{status}}</TD></TR>
    <TR><TD CLASS="LABEL">附近的网络</TD><TD><DIV ID="nets">尚未扫描。</DIV><INPUT TYPE="BUTTON" ID="scanbutton" VALUE="扫描" ONCLICK="scanStart()"><SMALL> 点击网络名称可填入 SSID</SMALL></TD></TR>
    <TR><TH COLSPAN="2" CLASS="HEADING">连接</TH></TR>
    <TR><TD CLASS="LABEL">Wi-Fi 模式</TD><TD><SELECT NAME="wifimode">{{{wifi_options}}}</SELECT><BR><SMALL>切换模式可能断开当前页面。关闭或仅同步模式将禁用 Web 界面。</SMALL></TD></TR>
    <TR><TD CLASS="LABEL">扫描隐藏 SSID</TD><TD><INPUT TYPE="CHECKBOX" NAME="wifiscanhidden" VALUE="on" {{scan_hidden}}></TD></TR>
    <TR><TH COLSPAN="2" CLASS="HEADING">Wi-Fi 网络 1</TH></TR>
    <TR><TD CLASS="LABEL">SSID</TD><TD><INPUT TYPE="TEXT" NAME="wifissid1" VALUE="{{ssid1}}"></TD></TR>
    <TR><TD CLASS="LABEL">密码</TD><TD><INPUT TYPE="PASSWORD" NAME="wifipass1" VALUE="{{pass1}}"></TD></TR>
    <TR><TH COLSPAN="2" CLASS="HEADING">Wi-Fi 网络 2</TH></TR>
    <TR><TD CLASS="LABEL">SSID</TD><TD><INPUT TYPE="TEXT" NAME="wifissid2" VALUE="{{ssid2}}"></TD></TR>
    <TR><TD CLASS="LABEL">密码</TD><TD><INPUT TYPE="PASSWORD" NAME="wifipass2" VALUE="{{pass2}}"></TD></TR>
    <TR><TH COLSPAN="2" CLASS="HEADING">Wi-Fi 网络 3</TH></TR>
    <TR><TD CLASS="LABEL">SSID</TD><TD><INPUT TYPE="TEXT" NAME="wifissid3" VALUE="{{ssid3}}"></TD></TR>
    <TR><TD CLASS="LABEL">密码</TD><TD><INPUT TYPE="PASSWORD" NAME="wifipass3" VALUE="{{pass3}}"></TD></TR>
    <TR><TH COLSPAN="2" CLASS="HEADING">Web 管理页登录凭据</TH></TR>
    <TR><TD CLASS="LABEL">用户名</TD><TD><INPUT TYPE="TEXT" NAME="username" VALUE="{{username}}"></TD></TR>
    <TR><TD CLASS="LABEL">密码</TD><TD><INPUT TYPE="PASSWORD" NAME="password" VALUE="{{password}}"><BR><SMALL>同时用于 FM-DX TCP 认证。</SMALL></TD></TR>
    <TR><TH COLSPAN="2" CLASS="HEADING"><INPUT TYPE="SUBMIT" VALUE="保存"></TH></TR>
  </TABLE>
</FORM>
<SCRIPT>
const nets = document.getElementById('nets');
const scanButton = document.getElementById('scanbutton');
let scanTimer = 0;

function scanFill(ssid) {
  const names = ['wifissid1', 'wifissid2', 'wifissid3'];
  let target = document.getElementsByName(names[2])[0];
  for(const name of names) {
    const field = document.getElementsByName(name)[0];
    if(!field.value) { target = field; break; }
  }
  target.value = ssid;
  const password = document.getElementsByName(target.name.replace('ssid', 'pass'))[0];
  password.value = '';
  password.focus();
}

function scanRender(found) {
  nets.textContent = '';
  if(!found.length) nets.textContent = '未找到网络。';
  for(const network of found) {
    const link = document.createElement('A');
    link.href = '#';
    link.textContent = network.ssid + ' (' + network.rssi + ' dBm' + (network.open ? ', 开放' : '') + ')';
    link.onclick = event => { event.preventDefault(); scanFill(network.ssid); };
    nets.appendChild(link);
    nets.appendChild(document.createElement('BR'));
  }
}

function scanPoll() {
  fetch('/wifiscan', {cache: 'no-store'}).then(response => response.json()).then(data => {
    if(data.state === 'running') {
      nets.textContent = '扫描中…';
      scanTimer = setTimeout(scanPoll, 1000);
      return;
    }
    scanButton.disabled = false;
    if(data.state === 'done') scanRender(data.nets);
    else if(data.state === 'idle') nets.textContent = '尚未扫描。';
    else nets.textContent = '暂时无法扫描，请稍后再试。';
  }).catch(() => {
    scanButton.disabled = false;
    nets.textContent = '扫描失败，请刷新页面重试。';
  });
}

function scanStart() {
  clearTimeout(scanTimer);
  scanButton.disabled = true;
  nets.textContent = '扫描中…';
  fetch('/wifiscan?start=1', {cache: 'no-store'}).then(scanPoll).catch(() => {
    scanButton.disabled = false;
    nets.textContent = '扫描失败，请刷新页面重试。';
  });
}
</SCRIPT>
)HTML";

#endif // PAGE_WIFI_H
