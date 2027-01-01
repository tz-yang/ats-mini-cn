#ifndef PAGE_WIFI_H
#define PAGE_WIFI_H

#include <Arduino.h>

static const char pageWiFiTitle[] PROGMEM = "ATS-Mini Wi-Fi";

static const char pageWiFi[] PROGMEM = R"HTML(<H1>{{title}}</H1>
{{{navigation}}}
<FORM ACTION="/wifi" METHOD="POST">
  <TABLE COLUMNS="2">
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
)HTML";

#endif // PAGE_WIFI_H
