#ifndef PAGE_CONFIG_H
#define PAGE_CONFIG_H

#include <Arduino.h>

static const char pageConfigTitle[] PROGMEM = "ATS-Mini 配置";

static const char pageConfig[] PROGMEM = R"HTML(<H1>{{title}}</H1>
{{{navigation}}}
<FORM ACTION="/setconfig" METHOD="POST" ENCTYPE="multipart/form-data" ONSUBMIT="browserDateTime(true)">
  <TABLE COLUMNS="2">
    <TR><TH COLSPAN="2" CLASS="HEADING">日期/时间</TH></TR>
    <TR><TD CLASS="LABEL">使用浏览器时间</TD><TD><INPUT TYPE="CHECKBOX" ID="browserdatetime" ONCHANGE="browserDateTime()"></TD></TR>
    <TR><TD CLASS="LABEL">UTC 日期/时间</TD><TD><INPUT TYPE="TEXT" ID="datetime" NAME="datetime" PLACEHOLDER="YYYY-mm-dd HH:MM:SS"></TD></TR>
    <TR><TD CLASS="LABEL">时区</TD><TD><SELECT ID="utcoffset" NAME="utcoffset">{{{utc_options}}}</SELECT></TD></TR>
    <TR><TH COLSPAN="2" CLASS="HEADING">界面</TH></TR>
    <TR><TD CLASS="LABEL">UI 布局</TD><TD><SELECT NAME="uilayout">{{{layout_options}}}</SELECT></TD></TR>
    <TR><TD CLASS="LABEL">主题</TD><TD><SELECT NAME="theme">{{{theme_options}}}</SELECT></TD></TR>
    <TR><TD CLASS="LABEL">反向滚动</TD><TD><INPUT TYPE="CHECKBOX" NAME="scroll" VALUE="on" {{scroll}}></TD></TR>
    <TR><TD CLASS="LABEL">编码器加速</TD><TD><INPUT TYPE="CHECKBOX" NAME="encoderacceleration" VALUE="on" {{encoder_acceleration}}></TD></TR>
    <TR><TD CLASS="LABEL">放大菜单</TD><TD><INPUT TYPE="CHECKBOX" NAME="zoom" VALUE="on" {{zoom}}></TD></TR>
    <TR><TH COLSPAN="2" CLASS="HEADING">收音机</TH></TR>
    <TR><TD CLASS="LABEL">RDS</TD><TD><SELECT NAME="rds">{{{rds_options}}}</SELECT></TD></TR>
    <TR><TD CLASS="LABEL">FM 地区</TD><TD><SELECT NAME="fmregion">{{{region_options}}}</SELECT></TD></TR>
    <TR><TD CLASS="LABEL">FM 立体声</TD><TD><SELECT NAME="fmstereo">{{{stereo_options}}}</SELECT></TD></TR>
    <TR><TH COLSPAN="2" CLASS="HEADING">电源</TH></TR>
    <TR><TD CLASS="LABEL">亮度</TD><TD><INPUT TYPE="NUMBER" NAME="brightness" MIN="10" MAX="255" STEP="5" VALUE="{{brightness}}" REQUIRED></TD></TR>
    <TR><TD CLASS="LABEL">睡眠定时器</TD><TD><INPUT TYPE="NUMBER" NAME="sleeptimer" MIN="0" MAX="255" STEP="5" VALUE="{{sleep_timer}}" REQUIRED><BR><SMALL>秒；0 禁用睡眠</SMALL></TD></TR>
    <TR><TD CLASS="LABEL">睡眠模式</TD><TD><SELECT NAME="sleepmode">{{{sleep_options}}}</SELECT></TD></TR>
    <TR><TD CLASS="LABEL">关机定时器</TD><TD><INPUT TYPE="NUMBER" NAME="offtimer" MIN="0" MAX="240" STEP="5" VALUE="{{off_timer}}" REQUIRED><BR><SMALL>分钟；0 禁用关机。修改后重启计时。</SMALL></TD></TR>
    <TR><TD CLASS="LABEL">Wi-Fi 发射功率</TD><TD><SELECT NAME="wifipower">{{{wifi_power_options}}}</SELECT></TD></TR>
    <TR><TD CLASS="LABEL">蓝牙 LE 发射功率</TD><TD><SELECT NAME="blepower">{{{ble_power_options}}}</SELECT></TD></TR>
    <TR><TD CLASS="LABEL">Wi-Fi 省电</TD><TD><INPUT TYPE="CHECKBOX" NAME="wifisleep" VALUE="on" {{wifi_sleep}}><BR><SMALL>启用后 Wi-Fi 会周期性休眠以省电，但连接外部网络时手机/电脑可能打不开较长的页面（如遥控页、配置页）；只在需要省电时打开。</SMALL></TD></TR>
    <TR><TD CLASS="LABEL">功放类别</TD><TD><SELECT NAME="ampclass" {{amp_disabled}}><OPTION VALUE="0">AB</OPTION><OPTION VALUE="1" {{amp_d}}>D</OPTION></SELECT></TD></TR>
    <TR><TD CLASS="LABEL"><LABEL FOR="batteryvoltage">电池电压校准值</LABEL></TD><TD>
      <INPUT TYPE="NUMBER" ID="batteryvoltage" NAME="batteryvoltage" MIN="0" MAX="4.20" STEP="0.001">
      <BR><SMALL>收音机读取: {{battery_voltage}} V。拔掉 USB 用万用表测 (3.00–4.20 V) 填入校准。填 0 恢复默认。</SMALL>
    </TD></TR>
    <TR><TH COLSPAN="2" CLASS="HEADING">连接</TH></TR>
    <TR><TD CLASS="LABEL"><LABEL FOR="receivername">设备名称</LABEL></TD><TD>
      <INPUT TYPE="text" ID="receivername" NAME="receivername" VALUE="{{receiver_name}}" PLACEHOLDER="{{default_name}}" MAXLENGTH="{{name_max}}" PATTERN="[A-Za-z0-9]([A-Za-z0-9 \-]*[A-Za-z0-9])?">
      <BR><SMALL>Wi-Fi AP、mDNS 和蓝牙名称。最多 {{name_max}} 字符（A–Z, a–z, 数字, 空格, 连字符）。首尾必须字母或数字。空格在 mDNS 中变为连字符。清空为 {{default_name}}。重启后生效。{{name_notice}}</SMALL>
    </TD></TR>
    <TR><TD CLASS="LABEL">USB 模式</TD><TD><SELECT NAME="usbmode">{{{usb_options}}}</SELECT></TD></TR>
    <TR><TD CLASS="LABEL">TCP 模式</TD><TD><SELECT NAME="tcpmode">{{{tcp_options}}}</SELECT><BR><SMALL>监听 60000 端口；需 Wi-Fi</SMALL></TD></TR>
    <TR><TD CLASS="LABEL">蓝牙模式</TD><TD><SELECT NAME="blemode">{{{ble_options}}}</SELECT></TD></TR>
    <TR><TH COLSPAN="2" CLASS="HEADING">硬件</TH></TR>
    <TR><TD CLASS="LABEL">音频限幅</TD><TD><INPUT TYPE="CHECKBOX" NAME="audioclamp" VALUE="on" {{audio_clamp}}><BR><SMALL>收音机有音频限幅电路时启用</SMALL></TD></TR>
    <TR><TD CLASS="LABEL">自动天线电容</TD><TD><INPUT TYPE="CHECKBOX" NAME="autoantcap" VALUE="on" {{auto_ant_cap}}><BR><SMALL>用于 MW1, MW2, MW3 和 160m 频段。仅在无高阻输入电路的收音机上工作。</SMALL></TD></TR>
    <TR><TD CLASS="LABEL">半步编码器</TD><TD><INPUT TYPE="CHECKBOX" NAME="encoderhalfstep" VALUE="on" {{half_step}}></TD></TR>
    <TR><TH COLSPAN="2" CLASS="HEADING">开机画面</TH></TR>
    <TR><TD CLASS="LABEL">当前图片</TD><TD>{{{splash}}}</TD></TR>
    <TR>
      <TD CLASS="LABEL">上传 PNG</TD>
      <TD><INPUT TYPE="FILE" NAME="splash" ACCEPT=".png"><BR><SMALL>所需分辨率: {{resolution}} 像素; 最大 512 KB</SMALL></TD>
    </TR>
    <TR><TD CLASS="LABEL">删除图片</TD><TD><INPUT TYPE="CHECKBOX" NAME="deletesplash" VALUE="on"></TD></TR>
    <TR><TH COLSPAN="2" CLASS="HEADING"><INPUT TYPE="SUBMIT" VALUE="保存"></TH></TR>
  </TABLE>
</FORM>
<SCRIPT>
function browserDateTime(submit) {
  const enabled = document.getElementById('browserdatetime').checked;
  const dateTime = document.getElementById('datetime');
  const utcOffset = document.getElementById('utcoffset');
  if(enabled) {
    const now = new Date();
    dateTime.value = now.toISOString().slice(0,19).replace('T', ' ');
    const minutes = -now.getTimezoneOffset();
    for(const option of utcOffset.options)
      if(Number(option.dataset.minutes) === minutes) utcOffset.value = option.value;
  }
  dateTime.disabled = utcOffset.disabled = enabled && !submit;
}
</SCRIPT>
)HTML";

static const char pageSplash[] PROGMEM = R"HTML(<IMG SRC="/splash.png?{{version}}" ALT="当前开机画面" STYLE="max-width:100%;height:auto;">)HTML";

static const char pageConfigThemeOption[] PROGMEM = R"HTML(<OPTION VALUE="{{value}}" {{selected}}>{{label}}</OPTION>)HTML";

static const char pageConfigUtcOption[] PROGMEM = R"HTML(<OPTION VALUE="{{value}}" DATA-MINUTES="{{minutes}}" {{selected}}>{{label}}</OPTION>)HTML";

#endif // PAGE_CONFIG_H
