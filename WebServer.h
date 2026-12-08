/*
  WebServer.h - Library for Web Server Managememnt.
*/
#ifndef WEBSERVER_H
#define WEBSERVER_H 

#include <SPI.h>
#include <Ethernet.h>

typedef struct NetworkSettings {
  boolean IsDHCPEnabled;
  unsigned char Ip[4];
  unsigned char SubnetMask[4];
  unsigned char GatewayIp[4];  
  unsigned char MQTTServerIp[4];
  unsigned short MQTTServerPort;
  } T_NETWORKSETTINGS;

// Update these with values suitable for your network.
byte mac[] = {  0xDE, 0xED, 0xBA, 0xFE, 0xEE, 0xE1 };
T_NETWORKSETTINGS NWSettings = {false,  {192, 168, 144, 51}, {255, 255, 255, 0}, {192, 168, 144, 1}, {192, 168, 144, 99}, 1883};

#include "Page_Blinds.h"
#include "Page_Settings.h"
#include "Page_Config.h"

EthernetServer ethServer(80);
bool complete=false;

typedef enum ProtocolType {
    GET = 0,
    POST,
    GET_FAVICON
} ProtocolType;

extern void ExecuteCommand(String command);

/********************************************************
 * Terminates TCP client connection
 * Function: ArduinoWebServer_KillClient(EthernetClient client, bool *busy)
 * 
 * Parameter    Description
 * ---------    ---------------------------------------
 * client       EthernetClient object
 * busy         busy flag
 * return       no return value
 ********************************************************/
void ArduinoWebServer_KillClient(EthernetClient client, bool *busy) {
    delay(1);
    client.flush();
    client.stop();
    complete=false;
    *busy = false;  
}

/********************************************************
 * Converts AJAX request to request number
 * Function: WebServer_ExecuteHTTPRequest(String request)
 * 
 * Parameter    Description
 * ---------    ---------------------------------------
 * request      AJAX string request
 * return       request number
 ********************************************************/
int WebServer_ExecuteHTTPRequest(String request) 
{
  if (request.indexOf("settings.htm") != -1)
  {
    if (request.indexOf("settings.htm?") != -1)
    { //submit
      String str = request.substring(request.indexOf("settings.htm?") + 13);
      DecodeSettingHTTPRequest(str);
    }
    return 2;
  }
  else if (request.indexOf("ajax_inputs_settings") != -1)
  {
    return 3;
  }
  else if (request.indexOf("config.htm") != -1)
  {
    if (request.indexOf("config.htm?") != -1)
    { //submit
      String str = request.substring(request.indexOf("config.htm?") + 11);
      DecodeConfigHTTPRequest(str);
    }
    return 4;
  }
  else if (request.indexOf("ajax_inputs_config") != -1)
  {
    return 5;
  }
  else
  {
    if (request.indexOf("?request=") != -1)
    {
      String str = request.substring(request.indexOf("?request=") + 9);
      str.remove(str.indexOf(" HTTP/1.1"),9);
      //Serial.println(str);
      ExecuteCommand(str);
      return 1;
    }
  }
  return 0; 
}

/********************************************************
 * Manages HTTP requests
 * Function: WebServer_Process()
 * 
 * Parameter    Description
 * ---------    ---------------------------------------
 * -
 * return       no return value
 ********************************************************/
void WebServer_Process(void) 
{
    static bool busy=false;
    static int timeout_busy=0;
    int amux;

    // Check if a client has connected
    EthernetClient client = ethServer.available();
    if (!client) 
    { // No client connection
       busy = false;
       return;
    } 
    // Wait until the client sends some data
    while((!client.available()) && (timeout_busy++ < 5000))
    {
        delay(1);
        if(complete==true) 
        {
            ArduinoWebServer_KillClient(client, &busy);
            return;
        }
    }
    //kill client if timeout
    if(timeout_busy>=5000) 
    {
      ArduinoWebServer_KillClient(client, &busy);
      return;
    }
    Serial.println("Connection to http server made...");
    complete=false; 
    
    // Read the first line of the request
    String payld = client.readStringUntil('\r');
    client.flush();
    if (payld.indexOf("/favicon.ico") != -1) 
    {
        client.stop();
        complete=true;
        busy = false;
        return;
    }
    Serial.print("Recv http: ");  
    Serial.println(payld);
    //delay(100);
    int pageIdx = WebServer_ExecuteHTTPRequest(payld);
    client.flush();

    switch(pageIdx)
    {
      case 2: //Settings.htm
        Show_PageSettings(client);
        break;
      case 3: //Settings AJAX
        client.println(F("HTTP/1.1 200 OK\r\nContent-Type: text/xml\r\nConnection: close\r\n\r\n"));
        client.print(SettingsXMLRequest());
        break;
      case 4: //Config.h
        Show_PageConfig(client);
        break;
      case 5: //Config AJAX
        client.println(F("HTTP/1.1 200 OK\r\nContent-Type: text/xml\r\nConnection: close\r\n\r\n"));
        client.print(ConfigXMLRequest());
        break;
      default:
        Show_PageBlinds(client);
    }

    //delay(150);
    complete=true;
    busy = false;
    ArduinoWebServer_KillClient(client, &busy);
}


#endif
