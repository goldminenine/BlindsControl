/*
  Page_Blinds.h - Blinds HTML Page.
*/
#ifndef PAGEBLINDS_H
#define PAGEBLINDS_H

// Somfy rollin code data
typedef struct Blind_States {
  unsigned char blind_state[128];
} T_BLINDSTATES;

extern T_BLINDSTATES BlindStates;


void Show_PageBlinds(EthernetClient& client)
{
  String index_html1;
  client.print(F("HTTP/1.1 200 OK\r\nAccess-Control-Allow-Origin: *\r\nContent-Type: text/html\r\nConnection: close\r\n\r\n"));
  
  index_html1 = F("<!DOCTYPE html><html><head><style type=\"text/css\">\
button {-webkit-appearance: none; background: transparent; border: 0; outline:0;}\
.page-bt:hover {border: solid 1px #aaaaaa; transition: all 250ms ease-in-out;}\
svg {padding: 5px; width: 100px; height: 60px; viewBox: 0 0 100 60; xml:space: preserve}\
.arrow {cursor: pointer; position: absolute; margin-top: -33px; width: 110px; height: 66px;}\
.arrow1 {cursor: pointer; position: absolute; margin-top: -33px; width: 110px; height: 66px; background-color: #4CAF50;}\
.bt polyline {stroke-width: 3;}\
.bt:hover polyline,.btn:focus polyline {stroke-width: 9;}\
.bt:active polyline {stroke-width: 9; transition: all 100ms ease-in-out;}\
polyline {stroke: #444444; fill: none; stroke-linecap: round; stroke-linejoin: round; transition: all 250ms ease-in-out;}\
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
<button style=\"border: solid 4px #111111; background-color: #eeeeee;\"><a href=\"\">\
<svg viewBox=\"0 0 48 48\">\
<g fill=\"#1565C0\" transform=\"rotate(90 24 24)\">\
<polygon points=\"43.4,13 35,20 35,6\"/>\
<rect x=\"8\" y=\"11\" width=\"30\" height=\"4\"/>\
</g>\
<g fill=\"#1565C0\" transform=\"rotate(-90 34 12)\">\
<polygon points=\"43.4,13 35,20 35,6\"/>\
</g>\
<g fill=\"#2196F3\" transform = \"rotate(90 24 24)\">\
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
<button class=\"page-bt\"><a href=\"settings.htm\">\
<svg viewBox=\"0 0 48 48\">\
<path fill=\"#607D8B\" d=\"M44.7,11L36,19.6c0,0-2.6,0-5.2-2.6s-2.6-5.2-2.6-5.2l8.7-8.7c-4.9-1.2-10.8,0.4-14.4,4 c-5.4,5.4-0.6,12.3-2,13.7C12.9,28.7,5.1,34.7,4.9,35c-2.3,2.3-2.4,6-0.2,8.2c2.2,2.2,5.9,2.1,8.2-0.2c0.3-0.3,6.7-8.4,14.2-15.9 c1.4-1.4,8,3.7,13.6-1.8C44.2,21.7,45.9,15.9,44.7,11z M9.4,41.1c-1.4,0-2.5-1.1-2.5-2.5C6.9,37.1,8,36,9.4,36 c1.4,0,2.5,1.1,2.5,2.5C11.9,39.9,10.8,41.1,9.4,41.1z\"/>\
</svg>\
</a></button>\
</td>");
  client.print(index_html1);
  index_html1 = F("<td class=\"tg-sectionend\"></td>\
<td class=\"tg-sectionend\"></td>\
<td class=\"tg-sectionend\"></td>\
</tr>\
<tr>\
<td/>\
<td class=\"tg-shading\"></td>\
<td style=\"width: 30px; border-bottom: solid 4px #dddddd;\"></td>\
<td class=\"tg-sectionheadtext\"><strong>Blinds</strong></td>\
<td class=\"tg-arrow\"><button class=\"arrow bt\"><a href=\"?request=AllInUp\"><svg><polyline points=\"0,48 45,10 90,48\"/></svg></a></button></td>\
<td class=\"tg-arrow\"><button class=\"arrow bt\" onclick=\"ChangeStyle(this)\"><a href=\"?request=AllInStop\"><svg><polyline points=\"20,2 20,52 70,52 70,2 20,2\"/></svg></button></td>\
<td class=\"tg-arrow\"><button class=\"arrow bt\"><a href=\"?request=AllInDown\"><svg><polyline points=\"0,0 45,38 90,0\"/></svg></a></button></td>\
</tr>\
<tr>\
<td style=\"width: 50px;\"></td>\
<td class=\"tg-shading\"></td>\
<td/>\
<td class=\"tg-text\">&nbsp;&nbsp;&nbsp;Gardrobe</td>\
<td class=\"tg-arrow\"><button class=\"arrow bt\"><a href=\"?request=1Up\"><svg><polyline points=\"0,48 45,10 90,48\"/></svg></a></button></td>\
<td class=\"tg-arrow\"><button class=\"arrow bt\" onclick=\"ChangeStyle(this)\"><a href=\"?request=1Stop\"><svg><polyline points=\"20,2 20,52 70,52 70,2 20,2\"/></svg></button></td>\
<td class=\"tg-arrow\"><button class=\"arrow bt\"><a href=\"?request=1Down\"><svg><polyline points=\"0,0 45,38 90,0\"/></svg></a></button></td>\
</tr>\
<tr>\
<td/>\
<td class=\"tg-shading\"></td>\
<td/>\
<td class=\"tg-text\">&nbsp;&nbsp;&nbsp;Bedroom</td>\
<td class=\"tg-arrow\"><button class=\"arrow bt\"><a href=\"?request=3Up\"><svg><polyline points=\"0,48 45,10 90,48\"/></svg></a></button></td>\
<td class=\"tg-arrow\"><button class=\"arrow bt\" onclick=\"ChangeStyle(this)\"><a href=\"?request=3Stop\"><svg><polyline points=\"20,2 20,52 70,52 70,2 20,2\"/></svg></button></td>\
<td class=\"tg-arrow\"><button class=\"arrow bt\"><a href=\"?request=3Down\"><svg><polyline points=\"0,0 45,38 90,0\"/></svg></a></button></td>\
</tr>\
<tr height=\"70\">\
<td/>\
<td class=\"tg-shading\"></td>\
<td/>\
<td class=\"tg-text\">&nbsp;&nbsp;&nbsp;Children's Room - Window</td>\
<td class=\"tg-arrow\"><button class=\"arrow bt\"><a href=\"?request=4Up\"><svg><polyline points=\"0,48 45,10 90,48\"/></svg></a></button></td>\
<td class=\"tg-arrow\"><button class=\"arrow bt\" onclick=\"ChangeStyle(this)\"><a href=\"?request=4Stop\"><svg><polyline points=\"20,2 20,52 70,52 70,2 20,2\"/></svg></button></td>\
<td class=\"tg-arrow\"><button class=\"arrow bt\"><a href=\"?request=4Down\"><svg><polyline points=\"0,0 45,38 90,0\"/></svg></a></button></td>\
</tr>");
  client.print(index_html1);
  index_html1 = F("<tr>\
<td/>\
<td class=\"tg-shading\"></td>\
<td/>\
<td class=\"tg-text\">&nbsp;&nbsp;&nbsp;Children's Room - Door</td>\
<td class=\"tg-arrow\"><button class=\"arrow bt\"><a href=\"?request=5Up\"><svg><polyline points=\"0,48 45,10 90,48\"/></svg></a></button></td>\
<td class=\"tg-arrow\"><button class=\"arrow bt\" onclick=\"ChangeStyle(this)\"><a href=\"?request=5Stop\"><svg><polyline points=\"20,2 20,52 70,52 70,2 20,2\"/></svg></button></td>\
<td class=\"tg-arrow\"><button class=\"arrow bt\"><a href=\"?request=5Down\"><svg><polyline points=\"0,0 45,38 90,0\"/></svg></a></button></td>\
</tr>\
<tr>\
<td style=\"width: 50px;\"></td>\
<td class=\"tg-shading\"></td>\
<td style=\"width: 30px; border-bottom: solid 4px #aaaaaa;\"></td>\
<td class=\"tg-text\" style=\"border-bottom: solid 4px #aaaaaa;\">&nbsp;&nbsp;&nbsp;Guestroom</td>\
<td class=\"tg-arrow\" style=\"border-bottom: solid 4px #aaaaaa;\"><button class=\"arrow bt\"><a href=\"?request=2Up\"><svg><polyline  stroke-width=\"2\" points=\"0,48 45,10 90,48\"/></svg></a></button></td>\
<td class=\"tg-arrow\" style=\"border-bottom: solid 4px #aaaaaa;\"><button class=\"arrow bt\" onclick=\"ChangeStyle(this)\"><a href=\"?request=2Stop\"><svg><polyline points=\"20,2 20,52 70,52 70,2 20,2\"/></svg></button></td>\
<td class=\"tg-arrow\" style=\"border-bottom: solid 4px #aaaaaa;\"><button class=\"arrow bt\"><a href=\"?request=2Down\"><svg><polyline points=\"0,0 45,38 90,0\"/></svg></a></button></td>\
</tr>\
<tr>\
<td/>\
<td class=\"tg-shading\"></td>\
<td style=\"border-bottom: solid 4px #dddddd;\"></td>\
<td class=\"tg-sectionheadtext\"><strong>&nbsp;External Blinds</strong></td>\
<td class=\"tg-arrow\"><button class=\"arrow bt\"><a href=\"?request=AllExtUp\"><svg><polyline points=\"0,48 45,10 90,48\"/></svg></a></button></td>\
<td class=\"tg-arrow\"><button class=\"arrow bt\" onclick=\"ChangeStyle(this)\"><a href=\"?request=AllExtStop\"><svg><polyline points=\"20,2 20,52 70,52 70,2 20,2\"/></svg></button></td>\
<td class=\"tg-arrow\"><button class=\"arrow bt\"><a href=\"?request=AllExtDown\"><svg><polyline points=\"0,0 45,38 90,0\"/></svg></a></button></td>\
</tr>\
<tr>\
<td/>\
<td class=\"tg-shading\"></td>\
<td/>\
<td class=\"tg-text\">&nbsp;&nbsp;&nbsp;Living Room 1</td>\
<td class=\"tg-arrow\"><button class=\"arrow bt\"><a href=\"?request=6Up\"><svg><polyline points=\"0,48 45,10 90,48\"/></svg></a></button></td>\
<td class=\"tg-arrow\"><button class=\"arrow bt\" onclick=\"ChangeStyle(this)\"><a href=\"?request=6Stop\"><svg><polyline points=\"20,2 20,52 70,52 70,2 20,2\"/></svg></button></td>\
<td class=\"tg-arrow\"><button class=\"arrow bt\"><a href=\"?request=6Down\"><svg><polyline points=\"0,0 45,38 90,0\"/></svg></a></button></td>\
</tr>");
  client.print(index_html1);
  index_html1 = F("<tr>\
<td/>\
<td class=\"tg-shading\"></td>\
<td/>\
<td class=\"tg-text\">&nbsp;&nbsp;&nbsp;Living Room 2</td>\
<td class=\"tg-arrow\"><button class=\"arrow bt\"><a href=\"?request=7Up\"><svg><polyline points=\"0,48 45,10 90,48\"/></svg></a></button></td>\
<td class=\"tg-arrow\"><button class=\"arrow bt\" onclick=\"ChangeStyle(this)\"><a href=\"?request=7Stop\"><svg><polyline points=\"20,2 20,52 70,52 70,2 20,2\"/></svg></button></td>\
<td class=\"tg-arrow\"><button class=\"arrow bt\"><a href=\"?request=7Down\"><svg><polyline points=\"0,0 45,38 90,0\"/></svg></a></button></td>\
</tr>\
<tr>\
<td/>\
<td class=\"tg-shading\"></td>\
<td/>\
<td class=\"tg-text\">&nbsp;&nbsp;&nbsp;Living Room 3</td>\
<td class=\"tg-arrow\"><button class=\"arrow bt\"><a href=\"?request=8Up\"><svg><polyline points=\"0,48 45,10 90,48\"/></svg></a></button></td>\
<td class=\"tg-arrow\"><button class=\"arrow bt\" onclick=\"ChangeStyle(this)\"><a href=\"?request=8Stop\"><svg><polyline points=\"20,2 20,52 70,52 70,2 20,2\"/></svg></button></td>\
<td class=\"tg-arrow\"><button class=\"arrow bt\"><a href=\"?request=8Down\"><svg><polyline points=\"0,0 45,38 90,0\"/></svg></a></button></td>\
</tr>\
<tr>\
<td/>\
<td class=\"tg-shading\"></td>\
<td/>\
<td class=\"tg-text\">&nbsp;&nbsp;&nbsp;Living Room 4</td>\
<td class=\"tg-arrow\"><button class=\"arrow bt\"><a href=\"?request=9Up\"><svg><polyline points=\"0,48 45,10 90,48\"/></svg></a></button></td>\
<td class=\"tg-arrow\"><button class=\"arrow bt\" onclick=\"ChangeStyle(this)\"><a href=\"?request=9Stop\"><svg><polyline points=\"20,2 20,52 70,52 70,2 20,2\"/></svg></button></td>\
<td class=\"tg-arrow\"><button class=\"arrow bt\"><a href=\"?request=9Down\"><svg><polyline points=\"0,0 45,38 90,0\"/></svg></a></button></td>\
</tr>");
  client.print(index_html1);
  index_html1 = F("<script>\
function GetArduinoInputs(){\
nocache = \"&nocache=\" + Math.random() * 1000000;\
var request = new XMLHttpRequest();\
request.onreadystatechange = function() {\
if (this.readyState == 4 && this.status == 200) {\
if (this.responseXML != null) {\
var nodes = this.responseXML.getElementsByTagName(\"root\")[0].childNodes;\
for (var i = 0; i < nodes.length; i++) {\
document.getElementById(nodes[i].nodeName).value = nodes[i].childNodes[0].nodeValue;}\
}}};\
request.open(\"GET\", \"ajax_inputs_states\" + nocache, true);\
request.send(null);\
}\
function ChangeStyle(elm){\
elm.className = 'arrow1 bt';\
}\
window.onload = function(){GetArduinoInputs();}\
</script>\
</tbody>\
</table>\
</body>\
</html>");
  client.print(index_html1);
}

#endif
