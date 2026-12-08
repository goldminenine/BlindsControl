/*
  Page_Settings.h - Settings HTML Page.
*/
#ifndef PAGESETTINGS_H
#define PAGESETTINGS_H
  
extern T_NETWORKSETTINGS NWSettings;

extern PubSubClient MQTT_Client;

void Show_PageSettings(EthernetClient& client)
{
  String index_html1;
  client.print(F("HTTP/1.1 200 OK\r\nAccess-Control-Allow-Origin: *\r\nContent-Type: text/html\r\nConnection: close\r\n\r\n"));
  
  index_html1 = F("<!DOCTYPE html>\
<html>\
<head>\
<style type=\"text/css\">\
button {-webkit-appearance: none; background: transparent; border: 0; outline:0;}\
.page-bt:hover {border: solid 1px #aaaaaa; transition: all 250ms ease-in-out;}\
svg {padding: 5px; width: 100px; height: 60px; viewBox: 0 0 100 60; xml:space: preserve}\
input[type=\"text\"] {font-size:24px;font-family: \"Segoe UI\",Arial,sans-serif;}\
tr {height: 70px;}\
.tg-shading{background-color: #dddddd; width: 70px;}\
.tg-arrow{width: 110px; border-bottom: solid 4px #dddddd;border-left: solid 4px #dddddd;}\
.tg-text{font-family: \"Segoe UI\",Arial,sans-serif;font-size: 28px; text-align: left;}\
.tg-sectionhead{font-size: 40px; text-align: center; border-bottom: solid 4px #dddddd;}\
.tg-sectionheadtext{font-family: \"Segoe UI\",Arial,sans-serif;font-size:32px; text-align: left; border-bottom: solid 4px #dddddd;}\
.tg-sectionend{font-size: 32px; text-align: center; width: 60px; border-bottom: solid 4px #aaaaaa;}\
</style>\
</head>");
  client.print(index_html1);
  index_html1 = F("<body>\
<table width=\"100%\" cellspacing=\"0\" cellpadding=\"0\">\
<tbody>\
<tr style=\"height: 32px;\">\
<td height=\"40\" style=\"width: 50px; border-bottom: solid 4px #aaaaaa;\"></td>\
<td class=\"tg-shading\" style=\"border-bottom: solid 4px #aaaaaa;\"></td>\
<td style=\"width: 30px; border-bottom: solid 4px #aaaaaa;\"></td>\
<td style=\"border-bottom: solid 4px #aaaaaa;\">\
<button class=\"page-bt\"><a href=\"blinds.htm\">\
<svg viewBox=\"0 0 48 48\">\
<g fill=\"#1565C0\" transform=\"rotate(90 24 24)\">\
<polygon points=\"43.4,13 35,20 35,6\"/>\
<rect x=\"8\" y=\"11\" width=\"30\" height=\"4\"/>\
</g>\
<g fill=\"#1565C0\" transform=\"rotate(-90 34 12)\">\
<polygon points=\"43.4,13 35,20 35,6\"/>\
</g>\
<g fill=\"#2196F3\" transform=\"rotate(90 24 24)\">\
<rect x=\"40\" y=\"23\" width=\"4\" height=\"19\"/>\
<rect x=\"34\" y=\"23\" width=\"4\" height=\"19\"/>\
<rect x=\"28\" y=\"23\" width=\"4\" height=\"19\"/>\
<rect x=\"22\" y=\"23\" width=\"4\" height=\"19\"/>\
<rect x=\"16\" y=\"23\" width=\"4\" height=\"19\"/>\
<rect x=\"10\" y=\"23\" width=\"4\" height=\"19\"/>\
<rect x=\"4\" y=\"23\" width=\"4\" height=\"19\"/>\
</g>\
</svg>\
</a></button>\
<button class=\"page-bt\"><a href=\"config.htm\">");
  client.print(index_html1);
  index_html1 = F("<svg viewBox=\"0 0 48 48\">\
<path fill=\"#E65100\" d=\"M25.6,34.4c0.1-0.4,0.1-0.9,0.1-1.4s0-0.9-0.1-1.4l2.8-2c0.3-0.2,0.4-0.6,0.2-0.9l-2.7-4.6 c-0.2-0.3-0.5-0.4-0.8-0.3L22,25.3c-0.7-0.6-1.5-1-2.4-1.4l-0.3-3.4c0-0.3-0.3-0.6-0.6-0.6h-5.3c-0.3,0-0.6,0.3-0.6,0.6L12.4,24 c-0.9,0.3-1.6,0.8-2.4,1.4l-3.1-1.4c-0.3-0.1-0.7,0-0.8,0.3l-2.7,4.6c-0.2,0.3-0.1,0.7,0.2,0.9l2.8,2c-0.1,0.4-0.1,0.9-0.1,1.4 s0,0.9,0.1,1.4l-2.8,2c-0.3,0.2-0.4,0.6-0.2,0.9l2.7,4.6c0.2,0.3,0.5,0.4,0.8,0.3l3.1-1.4c0.7,0.6,1.5,1,2.4,1.4l0.3,3.4 c0,0.3,0.3,0.6,0.6,0.6h5.3c0.3,0,0.6-0.3,0.6-0.6l0.3-3.4c0.9-0.3,1.6-0.8,2.4-1.4l3.1,1.4c0.3,0.1,0.7,0,0.8-0.3l2.7-4.6 c0.2-0.3,0.1-0.7-0.2-0.9L25.6,34.4z M16,38c-2.8,0-5-2.2-5-5c0-2.8,2.2-5,5-5c2.8,0,5,2.2,5,5C21,35.8,18.8,38,16,38z\"/>\
<path fill=\"#FFA000\" d=\"M41.9,15.3C42,14.8,42,14.4,42,14s0-0.8-0.1-1.3l2.5-1.8c0.3-0.2,0.3-0.5,0.2-0.8l-2.5-4.3 c-0.2-0.3-0.5-0.4-0.8-0.2l-2.9,1.3c-0.7-0.5-1.4-0.9-2.2-1.3l-0.3-3.1C36,2.2,35.8,2,35.5,2h-4.9c-0.3,0-0.6,0.2-0.6,0.5l-0.3,3.1 c-0.8,0.3-1.5,0.7-2.2,1.3l-2.9-1.3c-0.3-0.1-0.6,0-0.8,0.2l-2.5,4.3c-0.2,0.3-0.1,0.6,0.2,0.8l2.5,1.8C24,13.2,24,13.6,24,14 s0,0.8,0.1,1.3l-2.5,1.8c-0.3,0.2-0.3,0.5-0.2,0.8l2.5,4.3c0.2,0.3,0.5,0.4,0.8,0.2l2.9-1.3c0.7,0.5,1.4,0.9,2.2,1.3l0.3,3.1 c0,0.3,0.3,0.5,0.6,0.5h4.9c0.3,0,0.6-0.2,0.6-0.5l0.3-3.1c0.8-0.3,1.5-0.7,2.2-1.3l2.9,1.3c0.3,0.1,0.6,0,0.8-0.2l2.5-4.3 c0.2-0.3,0.1-0.6-0.2-0.8L41.9,15.3z M33,19c-2.8,0-5-2.2-5-5c0-2.8,2.2-5,5-5c2.8,0,5,2.2,5,5C38,16.8,35.8,19,33,19z\"/>\
</svg>\
</a></button>\
<button style=\"border: solid 4px #111111; background-color: #eeeeee;\"><a href=\"\">\
<svg viewBox=\"0 0 48 48\">\
<path fill=\"#607D8B\" d=\"M44.7,11L36,19.6c0,0-2.6,0-5.2-2.6s-2.6-5.2-2.6-5.2l8.7-8.7c-4.9-1.2-10.8,0.4-14.4,4 c-5.4,5.4-0.6,12.3-2,13.7C12.9,28.7,5.1,34.7,4.9,35c-2.3,2.3-2.4,6-0.2,8.2c2.2,2.2,5.9,2.1,8.2-0.2c0.3-0.3,6.7-8.4,14.2-15.9 c1.4-1.4,8,3.7,13.6-1.8C44.2,21.7,45.9,15.9,44.7,11z M9.4,41.1c-1.4,0-2.5-1.1-2.5-2.5C6.9,37.1,8,36,9.4,36 c1.4,0,2.5,1.1,2.5,2.5C11.9,39.9,10.8,41.1,9.4,41.1z\"/>\
</svg>\
</a></button>\
</td>");
  client.print(index_html1);
  index_html1 = F("<td style=\"border-bottom: solid 4px #aaaaaa;\"></td>\
<td class=\"tg-sectionend\"></td>\
<td class=\"tg-sectionend\"></td>\
</tr>\
<form method=get>\
<tr>\
<td/>\
<td class=\"tg-shading\"></td>\
<td style=\"width: 30px; border-bottom: solid 4px #dddddd;\"></td>\
<td class=\"tg-sectionheadtext\"><strong>IP Configuration</strong></td>\
<td style=\"border-bottom: solid 4px #dddddd;\"></td>\
<td style=\"border-bottom: solid 4px #dddddd;\"></td>\
</tr>\
<tr>\
<td style=\"width: 50px;\"></td>\
<td class=\"tg-shading\"></td>\
<td/>\
<td class=\"tg-text\">&nbsp;&nbsp;&nbsp;DHCP:</td>\
<td><input type=\"checkbox\" id=\"dhcp\" name=\"dhcp\" style=\"width: 20px; height: 20px;\" onclick=\"DHCPSet(this.checked)\" /></td>\
</tr>\
<tr>\
<td/>\
<td class=\"tg-shading\"></td>\
<td/>\
<td class=\"tg-text\">&nbsp;&nbsp;&nbsp;IP:</td>\
<td><input type=\"text\" id=\"ip_0\" class=\"ip\" name=\"ip_0\" size=\"3\" maxlength=\"3\" />.<input type=\"text\" id=\"ip_1\" class=\"ip\" name=\"ip_1\" size=\"3\" maxlength=\"3\" />.<input type=\"text\" id=\"ip_2\" class=\"ip\" name=\"ip_2\" size=\"3\" maxlength=\"3\" />.<input type=\"text\" id=\"ip_3\" name=\"ip_3\" class=\"ip\" size=\"3\" maxlength=\"3\" /></td>\
</tr>\
<tr height=\"70\">\
<td/>\
<td class=\"tg-shading\"></td>\
<td/>\
<td class=\"tg-text\">&nbsp;&nbsp;&nbsp;Netmask:</td>\
<td><input type=\"text\" id=\"nm_0\" class=\"ip\" name=\"nm_0\" size=\"3\" maxlength=\"3\" />.<input type=\"text\" id=\"nm_1\" class=\"ip\" name=\"nm_1\" size=\"3\" maxlength=\"3\" />.<input type=\"text\" id=\"nm_2\" name=\"nm_2\" class=\"ip\" size=\"3\" maxlength=\"3\" />.<input type=\"text\" id=\"nm_3\" name=\"nm_3\" class=\"ip\" size=\"3\" maxlength=\"3\" /></td>\
</tr>");
  client.print(index_html1);
  index_html1 = F("<tr>\
<td/>\
<td class=\"tg-shading\"></td>\
<td/>\
<td class=\"tg-text\">&nbsp;&nbsp;&nbsp;Gateway:</td>\
<td><input type=\"text\" id=\"gw_0\" class=\"ip\" name=\"gw_0\" size=\"3\" maxlength=\"3\" />.<input type=\"text\" id=\"gw_1\" class=\"ip\" name=\"gw_1\" size=\"3\" maxlength=\"3\" />.<input type=\"text\" id=\"gw_2\" name=\"gw_2\" class=\"ip\" size=\"3\" maxlength=\"3\" />.<input type=\"text\" id=\"gw_3\" class=\"ip\" name=\"gw_3\" size=\"3\" maxlength=\"3\" /></td>\
</tr>\
<tr>\
<td/>\
<td class=\"tg-shading\"></td>\
<td/>\
<td class=\"tg-text\">&nbsp;&nbsp;&nbsp;MQTT Server:</td>\
<td><input type=\"text\" id=\"mq_0\" name=\"mq_0\" size=\"3\" maxlength=\"3\" />.<input type=\"text\" id=\"mq_1\" name=\"mq_1\" size=\"3\" maxlength=\"3\" />.<input type=\"text\" id=\"mq_2\" name=\"mq_2\" size=\"3\" maxlength=\"3\" />.<input type=\"text\" id=\"mq_3\" name=\"mq_3\" size=\"3\" maxlength=\"3\" />:<input type=\"text\" id=\"mq_p\" name=\"mq_p\" size=\"5\" maxlength=\"5\" /></td>\
</tr>\
<tr>\
<td/>\
<td class=\"tg-shading\"></td>\
<td/>\
<td/>\
<td><input type=\"submit\" style=\"width:150px\" value=\"Submit\" /></td>\
</tr>\
</form>");
  client.print(index_html1);

//  index_html1 = F("<script>\
//function getQueryVariable(variable){\
//var query = window.location.search.substring(1);\
//var vars = query.split(\"&\");\
//for (var i=0;i<vars.length;i++) {\
//var pair = vars[i].split(\"=\");\
//if(pair[0] == variable){return pair[1];}\
//}\
//return(false);\
//}\
//window.onload = function(){\
//var inputs = document.getElementsByTagName('input');\
//for(var i = 0; i < inputs.length; i++){\
//if (getQueryVariable(inputs[i].id)) inputs[i].value = getQueryVariable(inputs[i].id);\
//}}");
//  client.print(index_html1);

  index_html1 = F("<script>\
function DHCPSet(value)\
{\
var inputs=document.getElementsByClassName('ip');\
if(!value){ for(var i = 0; i < inputs.length; i++) {inputs[i].disabled = false;}}\
else{for(var i = 0; i < inputs.length; i++){inputs[i].disabled=true;}}\
}\
function GetArduinoInputs()\
{\
nocache = \"&nocache=\" + Math.random() * 1000000;\
var request = new XMLHttpRequest();\
request.onreadystatechange = function() {\
if (this.readyState == 4 && this.status == 200) {\
if (this.responseXML != null) {\
var nodes = this.responseXML.getElementsByTagName(\"root\")[0].childNodes;\
for (var i = 0; i < nodes.length; i++) {\
if (document.getElementById(nodes[i].nodeName).type == \"checkbox\") {\
if (nodes[i].childNodes[0].nodeValue == \"1\") { document.getElementById(nodes[i].nodeName).checked = true;\
DHCPSet(true); } else { DHCPSet(false); }\
} else {\
document.getElementById(nodes[i].nodeName).value = nodes[i].childNodes[0].nodeValue;}\
}}}};\
request.open(\"GET\", \"ajax_inputs_settings\" + nocache, true);\
request.send(null);\
}\
window.onload = function(){GetArduinoInputs();}\
</script>\
</tbody>\
</table>\
</body>\
</html>");
  client.print(index_html1);
}

//
// Check the Values is between 0-255
//
boolean checkRange(String Value)
{
   if (Value.toInt() < 0 || Value.toInt() > 255)
     return false;
   else
     return true;
}

void software_Reset() // Restarts program from beginning but does not reset the peripherals and registers
{
  asm volatile ("  jmp 0");  
} 

void DecodeSettingHTTPRequest(String HTTPArgs)
{
    String temp = HTTPArgs;
    NWSettings.IsDHCPEnabled = false;
    int StartIdx = 0;    
    do
    {
      String arg = "";
      if (temp.indexOf('&') != -1)
      {
        arg = temp.substring(0, temp.indexOf('&'));
        temp = temp.substring(temp.indexOf('&')+1);
      }
      else
      {
        arg = temp.substring(0, temp.indexOf(" HTTP/1.1"));
        temp = "";
      }
      String argName = arg.substring(0,arg.indexOf('='));
      String argValue = arg.substring(arg.indexOf('=')+1);
            
      if (argName == "ip_0") 
      {
        if (checkRange(argValue)) NWSettings.Ip[0] =  argValue.toInt();
      }
      else if (argName == "ip_1") 
      {
        if (checkRange(argValue)) NWSettings.Ip[1] =  argValue.toInt();
      }
      else if (argName == "ip_2") 
      {
        if (checkRange(argValue))   NWSettings.Ip[2] =  argValue.toInt();
      }
      else if (argName == "ip_3") 
      {
        if (checkRange(argValue))   NWSettings.Ip[3] =  argValue.toInt();
      }
      else if (argName == "nm_0")
      {
        if (checkRange(argValue))   NWSettings.SubnetMask[0] =  argValue.toInt();
      }
      else if (argName == "nm_1")
      {
        if (checkRange(argValue))   NWSettings.SubnetMask[1] =  argValue.toInt();
      }
      else if (argName == "nm_2")
      {
        if (checkRange(argValue))   NWSettings.SubnetMask[2] =  argValue.toInt();
      }
      else if (argName == "nm_3")
      {
        if (checkRange(argValue))   NWSettings.SubnetMask[3] =  argValue.toInt();
      }
      else if (argName == "gw_0")
      {
        if (checkRange(argValue))   NWSettings.GatewayIp[0] =  argValue.toInt();
      }
      else if (argName == "gw_1")
      {
        if (checkRange(argValue))   NWSettings.GatewayIp[1] =  argValue.toInt();
      }
      else if (argName == "gw_2")
      {
        if (checkRange(argValue))   NWSettings.GatewayIp[2] =  argValue.toInt();
      }
      else if (argName == "gw_3")
      {
        if (checkRange(argValue))   NWSettings.GatewayIp[3] =  argValue.toInt();
      }
      else if (argName == "mq_0")
      {
        if (checkRange(argValue))   NWSettings.MQTTServerIp[0] =  argValue.toInt();
      }
      else if (argName == "mq_1")
      {
        if (checkRange(argValue))   NWSettings.MQTTServerIp[1] =  argValue.toInt();
      }
      else if (argName == "mq_2")
      {
        if (checkRange(argValue))   NWSettings.MQTTServerIp[2] =  argValue.toInt();
      }
      else if (argName == "mq_3")
      {
        if (checkRange(argValue))   NWSettings.MQTTServerIp[3] =  argValue.toInt();
      }
      else if (argName == "mq_p") 
      {
        NWSettings.MQTTServerPort =  argValue.toInt();
      }      
      else if (argName == "dhcp")
      {
        if (argValue == "on")
          NWSettings.IsDHCPEnabled = true;
      }
      
    }while(temp.indexOf("=") != -1);
    EEPROM.put(0, NWSettings);
    software_Reset();
}


//
//   FILL THE PAGE WITH VALUES
//
//String SettingsHtmlQueryString()
//{
//  String values = "";
//  values += "ip_0=" +  (String) NWSettings.Ip[0] + "&";
//  values += "ip_1=" +  (String) NWSettings.Ip[1] + "&";
//  values += "ip_2=" +  (String) NWSettings.Ip[2] + "&";
//  values += "ip_3=" +  (String) NWSettings.Ip[3] + "&";
//  values += "nm_0=" +  (String) NWSettings.SubnetMask[0] + "&";
//  values += "nm_1=" +  (String) NWSettings.SubnetMask[1] + "&";
//  values += "nm_2=" +  (String) NWSettings.SubnetMask[2] + "&";
//  values += "nm_3=" +  (String) NWSettings.SubnetMask[3] + "&";
//  values += "gw_0=" +  (String) NWSettings.GatewayIp[0] + "&";
//  values += "gw_1=" +  (String) NWSettings.GatewayIp[1] + "&";
//  values += "gw_2=" +  (String) NWSettings.GatewayIp[2] + "&";
//  values += "gw_3=" +  (String) NWSettings.GatewayIp[3] + "&";
//  values += "mq_0=" +  (String) NWSettings.MQTTServerIp[0] + "&";
//  values += "mq_1=" +  (String) NWSettings.MQTTServerIp[1] + "&";
//  values += "mq_2=" +  (String) NWSettings.MQTTServerIp[2] + "&";
//  values += "mq_3=" +  (String) NWSettings.MQTTServerIp[3] + "&";
//  values += "mq_p=" +  (String) NWSettings.MQTTServerPort;  
////  values += "dhcp=" +  (String) (NWSettings.IsDHCPEnabled ? "checked" : "") + "|chk\n"; 
//  return values;
//}

String SettingsXMLRequest()
{
  String values = "<root>";
  values += "<dhcp>" +  (String) (NWSettings.IsDHCPEnabled ? "1" : "0") + "</dhcp>"; 
  values += "<ip_0>" +  (String) NWSettings.Ip[0] + "</ip_0>";
  values += "<ip_1>" +  (String) NWSettings.Ip[1] + "</ip_1>";
  values += "<ip_2>" +  (String) NWSettings.Ip[2] + "</ip_2>";
  values += "<ip_3>" +  (String) NWSettings.Ip[3] + "</ip_3>";
  values += "<nm_0>" +  (String) NWSettings.SubnetMask[0] + "</nm_0>";
  values += "<nm_1>" +  (String) NWSettings.SubnetMask[1] + "</nm_1>";
  values += "<nm_2>" +  (String) NWSettings.SubnetMask[2] + "</nm_2>";
  values += "<nm_3>" +  (String) NWSettings.SubnetMask[3] + "</nm_3>";
  values += "<gw_0>" +  (String) NWSettings.GatewayIp[0] + "</gw_0>";
  values += "<gw_1>" +  (String) NWSettings.GatewayIp[1] + "</gw_1>";
  values += "<gw_2>" +  (String) NWSettings.GatewayIp[2] + "</gw_2>";
  values += "<gw_3>" +  (String) NWSettings.GatewayIp[3] + "</gw_3>";
  values += "<mq_0>" +  (String) NWSettings.MQTTServerIp[0] + "</mq_0>";
  values += "<mq_1>" +  (String) NWSettings.MQTTServerIp[1] + "</mq_1>";
  values += "<mq_2>" +  (String) NWSettings.MQTTServerIp[2] + "</mq_2>";
  values += "<mq_3>" +  (String) NWSettings.MQTTServerIp[3] + "</mq_3>";
  values += "<mq_p>" +  (String) NWSettings.MQTTServerPort + "</mq_p></root>";  
  return values;
}


#endif
