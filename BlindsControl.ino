#include <PubSubClient.h>
#include <EEPROM.h>

#include "WebServer.h"
#include "Somfy.h"

EthernetClient ethClient;
PubSubClient MQTT_Client(ethClient);
long lastReconnectAttempt = 0;
bool isJustConnected = false;

extern T_SOMFYROLLINGCODES RollingCodes;

/********************************************************
 * MQTT callback when a new value published for a subscribed topics
 * Function: callback(char* topic, byte* payload, unsigned int length)
 * 
 * Parameter    Description
 * ---------    ---------------------------------------
 * topic        MQTT topic
 * payload      data
 * length       length of data
 * return       no return value
 ********************************************************/
void callback(char* topic, byte* payload, unsigned int length) 
{
  int eeAddress = sizeof(NWSettings);
  Serial.print("Message arrived [");
  Serial.print(topic);
  Serial.print("] ");
  
  char ccommand[length+1];
  for (int i=0;i<length;i++) 
  {
    Serial.print((char)payload[i]);
    ccommand[i] = (char)payload[i];
  }
  ccommand[length] = (char)0;
  Serial.println();
  String sCommand(ccommand);
  String sTopic(topic);
  if (sTopic.startsWith("home/blinds/code1" ,0))
  {
    RollingCodes.rolling_code[0] = sCommand.toInt();
    EEPROM.put(eeAddress, RollingCodes);
  }
  else if (sTopic.startsWith("home/blinds/code2" ,0))
  {
    RollingCodes.rolling_code[1] = sCommand.toInt();
    EEPROM.put(eeAddress, RollingCodes);
  }
  else if (sTopic.startsWith("home/blinds/code3" ,0))
  {
    RollingCodes.rolling_code[2] = sCommand.toInt();
    EEPROM.put(eeAddress, RollingCodes);
  }
  else if (sTopic.startsWith("home/blinds/code4" ,0))
  {
    RollingCodes.rolling_code[3] = sCommand.toInt();
    EEPROM.put(eeAddress, RollingCodes);
  }
  else if (sTopic.startsWith("home/blinds/code5" ,0))
  {
    RollingCodes.rolling_code[4] = sCommand.toInt();
    EEPROM.put(eeAddress, RollingCodes);
  }  
  else if (sTopic.startsWith("home/blinds/code" ,0))
  {
    RollingCodes.code = (unsigned char)sCommand.toInt();
    EEPROM.put(eeAddress, RollingCodes);
  }
  else if (sTopic.startsWith("home/blinds/set" ,0))
  {
    // Do not execute any command when the callback is called just after the connection
    if (isJustConnected == false)
    {  
      ExecuteCommand(sCommand); 
      Serial.print(">");
      Serial.print(sCommand);
      Serial.println("command executed");
    }
    else
      isJustConnected = false;
  }
}

/********************************************************
 * Executes a command received (Serial, MQTT, Web)
 * Function: ExecuteCommand(String command)
 * 
 * Parameter    Description
 * ---------    ---------------------------------------
 * command      command to be executed
 * return       no return value
 ********************************************************/
void ExecuteCommand(String command)
{
  command.trim();
  if (command == "1Up")
    KyMotors_SendRFCode(0,1,5);
  else if (command == "2Up")
    KyMotors_SendRFCode(1,1,12);
  else if (command == "3Up")
    KyMotors_SendRFCode(2,1,12);
  else if (command == "4Up")
    KyMotors_SendRFCode(3,1,5);
  else if (command == "5Up")
    KyMotors_SendRFCode(4,1,5);
  else if (command == "6Up")
  {
    //SomfyRTS_SendRFCode(0x004FBB3A, 0x2, RollingCodes.rolling_code[0], RollingCodes.code, 2);
    SomfyRTS_SendRFCode(0x0061BB3A, 0x2, RollingCodes.rolling_code[0], RollingCodes.code, 2);
    IncrementAndStoreRollingCode(0, "home/blinds/code1");
  }
  else if (command == "7Up")
  {
    //SomfyRTS_SendRFCode(0x0050BB3A, 0x2, RollingCodes.rolling_code[1], RollingCodes.code, 2);
    SomfyRTS_SendRFCode(0x0062BB3A, 0x2, RollingCodes.rolling_code[1], RollingCodes.code, 2);
    IncrementAndStoreRollingCode(1, "home/blinds/code2");
  }
  else if (command == "8Up")
  {
    //SomfyRTS_SendRFCode(0x0051BB3A, 0x02, RollingCodes.rolling_code[2], RollingCodes.code, 2);
    SomfyRTS_SendRFCode(0x0063BB3A, 0x2, RollingCodes.rolling_code[2], RollingCodes.code, 2);
    IncrementAndStoreRollingCode(2, "home/blinds/code3");
  }
  else if (command == "9Up")
  {
    //SomfyRTS_SendRFCode(0x0052BB3A, 0x2, RollingCodes.rolling_code[3], RollingCodes.code, 2);
    SomfyRTS_SendRFCode(0x0064BB3A, 0x2, RollingCodes.rolling_code[3], RollingCodes.code, 2);
    IncrementAndStoreRollingCode(3, "home/blinds/code4");
  }
  else if (command == "AllInUp")
  {
    if (MQTT_Client.connected())
    {
      MQTT_Client.publish("home/blinds/set", "1Up", true);
      delay(100);
      MQTT_Client.publish("home/blinds/set", "2Up", true);
      delay(100);
      MQTT_Client.publish("home/blinds/set", "3Up", true);
      delay(100);
      MQTT_Client.publish("home/blinds/set", "4Up", true);
      delay(100);
      MQTT_Client.publish("home/blinds/set", "5Up", true);
    }
    else
    {
      KyMotors_SendRFCode(0,1,5);
      KyMotors_SendRFCode(1,1,12);
      KyMotors_SendRFCode(2,1,12);
      KyMotors_SendRFCode(3,1,5);
      KyMotors_SendRFCode(4,1,5);
    }
  }
  else if (command == "AllExtUp")
  {
    //SomfyRTS_SendRFCode(0x0053BB3A, 0x2, RollingCodes.rolling_code[4], RollingCodes.code, 2);
    SomfyRTS_SendRFCode(0x0065BB3A, 0x2, RollingCodes.rolling_code[4], RollingCodes.code, 2);
    IncrementAndStoreRollingCode(4, "home/blinds/code5");
  }
  else if (command == "6Prog")
  {
    SomfyRTS_SendRFCode(0x0061BB3A, 0x8, 1, 1, 2);
  }
  else if (command == "7Prog")
  {
    SomfyRTS_SendRFCode(0x0062BB3A, 0x8, 1, 1, 2);
  }
  else if (command == "8Prog")
  {
    SomfyRTS_SendRFCode(0x0063BB3A, 0x8, 1, 1, 2);
  }
  else if (command == "9Prog")
  {
    SomfyRTS_SendRFCode(0x0064BB3A, 0x8, 1, 1, 2);
  }
  else if (command == "AllExtProg")
  {
    SomfyRTS_SendRFCode(0x0065BB3A, 0x8, 1, 1, 2);
  }
  else if (command == "1Down")
    KyMotors_SendRFCode(0,0,1);
  else if (command == "2Down")
    KyMotors_SendRFCode(1,0,10);
  else if (command == "3Down")
    KyMotors_SendRFCode(2,0,10);
  else if (command == "4Down")
    KyMotors_SendRFCode(3,0,1);
  else if (command == "5Down")
    KyMotors_SendRFCode(4,0,1);
  else if (command == "6Down")
  {
    //SomfyRTS_SendRFCode(0x004FBB3A, 0x4, RollingCodes.rolling_code[0], RollingCodes.code, 2);
    SomfyRTS_SendRFCode(0x0061BB3A, 0x4, RollingCodes.rolling_code[0], RollingCodes.code, 2);
    IncrementAndStoreRollingCode(0, "home/blinds/code1");
  }
  else if (command == "7Down")
  {
    //SomfyRTS_SendRFCode(0x0050BB3A, 0x4, RollingCodes.rolling_code[1], RollingCodes.code, 2);
    SomfyRTS_SendRFCode(0x0062BB3A, 0x4, RollingCodes.rolling_code[1], RollingCodes.code, 2);
    IncrementAndStoreRollingCode(1, "home/blinds/code2");
  }
  else if (command == "8Down")
  {
    //SomfyRTS_SendRFCode(0x0051BB3A, 0x4, RollingCodes.rolling_code[2], RollingCodes.code, 2);
    SomfyRTS_SendRFCode(0x0063BB3A, 0x4, RollingCodes.rolling_code[2], RollingCodes.code, 2);
    IncrementAndStoreRollingCode(2, "home/blinds/code3");    
  }
  else if (command == "9Down")
  {
    //SomfyRTS_SendRFCode(0x0052BB3A, 0x4, RollingCodes.rolling_code[3], RollingCodes.code, 2);
    SomfyRTS_SendRFCode(0x0064BB3A, 0x4, RollingCodes.rolling_code[3], RollingCodes.code, 2);
    IncrementAndStoreRollingCode(3, "home/blinds/code4");
  }
  else if (command == "AllInDown")
  {
    if (MQTT_Client.connected())
    {
      MQTT_Client.publish("home/blinds/set", "1Down", true);
      delay(100);
      MQTT_Client.publish("home/blinds/set", "2Down", true);
      delay(100);
      MQTT_Client.publish("home/blinds/set", "3Down", true);
      delay(100);
      MQTT_Client.publish("home/blinds/set", "4Down", true);
      delay(100);
      MQTT_Client.publish("home/blinds/set", "5Down", true);
    }
    else
    {
      KyMotors_SendRFCode(0,0,1);
      KyMotors_SendRFCode(1,0,10);
      KyMotors_SendRFCode(2,0,10);
      KyMotors_SendRFCode(3,0,1);
      KyMotors_SendRFCode(4,0,1);
    }
  }      
  else if (command == "AllExtDown")
  {
    //SomfyRTS_SendRFCode(0x0053BB3A, 0x4, RollingCodes.rolling_code[4], RollingCodes.code, 2);
    SomfyRTS_SendRFCode(0x0065BB3A, 0x4, RollingCodes.rolling_code[4], RollingCodes.code, 2);
    IncrementAndStoreRollingCode(4, "home/blinds/code5");
  }
    else if (command == "6Stop")
  {
    //SomfyRTS_SendRFCode(0x004FBB3A, 0x1, RollingCodes.rolling_code[0], RollingCodes.code, 2);
    SomfyRTS_SendRFCode(0x0061BB3A, 0x1, RollingCodes.rolling_code[0], RollingCodes.code, 2);
    IncrementAndStoreRollingCode(0, "home/blinds/code1");
  }
  else if (command == "7Stop")
  {
    //SomfyRTS_SendRFCode(0x0050BB3A, 0x1, RollingCodes.rolling_code[1], RollingCodes.code, 2);
    SomfyRTS_SendRFCode(0x0062BB3A, 0x1, RollingCodes.rolling_code[1], RollingCodes.code, 2);
    IncrementAndStoreRollingCode(1, "home/blinds/code2");
  }
  else if (command == "8Stop")
  {
    //SomfyRTS_SendRFCode(0x0051BB3A, 0x1, RollingCodes.rolling_code[2], RollingCodes.code, 2);
    SomfyRTS_SendRFCode(0x0063BB3A, 0x1, RollingCodes.rolling_code[2], RollingCodes.code, 2);
    IncrementAndStoreRollingCode(2, "home/blinds/code3");    
  }
  else if (command == "9Stop")
  {
    //SomfyRTS_SendRFCode(0x0052BB3A, 0x1, RollingCodes.rolling_code[3], RollingCodes.code, 2);
    SomfyRTS_SendRFCode(0x0064BB3A, 0x1, RollingCodes.rolling_code[3], RollingCodes.code, 2);
    IncrementAndStoreRollingCode(3, "home/blinds/code4");
  }
  else if (command == "AllExtStop")
  {
    //SomfyRTS_SendRFCode(0x0053BB3A, 0x1, RollingCodes.rolling_code[4], RollingCodes.code, 2);
    SomfyRTS_SendRFCode(0x0065BB3A, 0x1, RollingCodes.rolling_code[4], RollingCodes.code, 2);
    IncrementAndStoreRollingCode(4, "home/blinds/code5");
  }
  else
    Serial.println(">Error");
}

// **************** message format sequence KY Motors *******************
// SEPARATOR_HIGH, SEPARATOR_LOW, standardBitsx[0], standardBitsx[1], standardBitsx[2], standardBitsx[3], specBitsA
// SEPARATOR_HIGH, SEPARATOR_LOW, standardBitsx[0], standardBitsx[1], standardBitsx[2], standardBitsx[3], specBitsA
// SEPARATOR_HIGH, SEPARATOR_LOW, standardBitsx[0], standardBitsx[1], standardBitsx[2], standardBitsx[3], specBitsA
// SEP_WAIT
// SEPARATOR_HIGH, SEPARATOR_LOW, standardBitsx[0], standardBitsx[1], standardBitsx[2], standardBitsx[3], specBitsB
// SEPARATOR_HIGH, SEPARATOR_LOW, standardBitsx[0], standardBitsx[1], standardBitsx[2], standardBitsx[3], specBitsB
// SEPARATOR_HIGH, SEPARATOR_LOW, standardBitsx[0], standardBitsx[1], standardBitsx[2], standardBitsx[3], specBitsB

//Define Constants
#define SEND_DATA 3 //Data pin for RF Transmitter
#define SEPARATOR_HIGH 4800 //Delay for the high part of the PREAMBLE in microseconds
#define SEPARATOR_LOW 1600 //Delay for the low part of the PREAMBLE in microseconds
#define SEP_WAIT 11000
#define ZERO_HIGH 300 //Delay for the high part of a 0 in microseconds
#define ZERO_LOW 780 //Delay for the low part of a 0 in microseconds
#define ONE_HIGH 660 //Delay for the high part of a 1 in microseconds
#define ONE_LOW 420//Delay for the low part of a 1 in microseconds


void KyMotors_SendRFCode(unsigned char room, unsigned char dir, unsigned char repeat)
{
  unsigned char standardBits[][4] = { { 0b11000101, 0b01000000, 0b00011110, 0b11100001},//dolgozo
                                      { 0b00110111, 0b01000000, 0b00101110, 0b11100001},//vendeg
                                      { 0b01101111, 0b01000000, 0b00101110, 0b11100001},//halo
                                      { 0b01101110, 0b01000000, 0b00101110, 0b11100001},//gyerek1
                                      { 0b10000011, 0b01000000, 0b00101110, 0b11100001}};//gyerek2
  
  unsigned char specBitsADown = 0b00110011;
  unsigned char specBitsBDown = 0b00111100;
  
  unsigned char specBitsAUp = 0b00010001;
  unsigned char specBitsBUp = 0b00011110;

  for(unsigned char i = 0; i < repeat * 3; i++)
  {
    //preamble 
    digitalWrite(SEND_DATA, HIGH);
    delayMicroseconds(SEPARATOR_HIGH);
    digitalWrite(SEND_DATA, LOW);
    delayMicroseconds(SEPARATOR_LOW); 
    //standard bits 
    for(unsigned char j = 0; j < 4; j++)
      Send8Bits(standardBits[room][j]);
    //command bits
    if (dir == 0)
      Send8Bits(specBitsADown);
    else
      Send8Bits(specBitsAUp);
  }
  digitalWrite(SEND_DATA, LOW);
  delayMicroseconds(SEP_WAIT);
  digitalWrite(SEND_DATA, HIGH);
  delayMicroseconds(SEPARATOR_HIGH);
  digitalWrite(SEND_DATA, LOW);
  delayMicroseconds(SEPARATOR_LOW); 
  for(unsigned char i = 0; i < 3; i++)
  {
    //preamble
    digitalWrite(SEND_DATA, HIGH);
    delayMicroseconds(SEPARATOR_HIGH);
    digitalWrite(SEND_DATA, LOW);
    delayMicroseconds(SEPARATOR_LOW); 
    //standardbits
    for(unsigned char j = 0; j < 4; j++)
      Send8Bits(standardBits[room][j]);
    //command bits
    if (dir == 0)
      Send8Bits(specBitsBDown);
    else
      Send8Bits(specBitsBUp);
  }
  digitalWrite(SEND_DATA, LOW);
  delayMicroseconds(51895); //Time of delay at the end of each sequence
}

void Send8Bits(unsigned char bits)
{
    int delayTime;
    for(unsigned char k = 0; k < 8; k++) 
    {
      int highTime;
      int lowTime;
      delayTime = ((bits>>(7-k)) & 1 ? 1 : 0); 
    
      if (delayTime == 1)
      {
        highTime = ONE_HIGH;
        lowTime = ONE_LOW;
      }
      else 
      {
        highTime = ZERO_HIGH;
        lowTime = ZERO_LOW;
      }
      digitalWrite(SEND_DATA, HIGH);
      delayMicroseconds(highTime);
      digitalWrite(SEND_DATA, LOW);    
      delayMicroseconds(lowTime);
    }
}

/********************************************************
 * Manages MQTT updates
 * Function: MQTT_Process()
 * 
 * Parameter    Description
 * ---------    ---------------------------------------
 * -
 * return       no return value
 ********************************************************/
void MQTT_Process()
{
  if (!MQTT_Client.connected()) 
  { // Client not connected
    long now = millis();
    if (now - lastReconnectAttempt > 10000) 
    {
      lastReconnectAttempt = now;
      // Attempt to reconnect
      if (MQTT_Client.connect("arduinoClient")) 
      {
        Serial.println("connected");
        isJustConnected = true;
        MQTT_Client.subscribe("home/blinds/set");
        MQTT_Client.subscribe("home/blinds/code1");
        MQTT_Client.subscribe("home/blinds/code2");
        MQTT_Client.subscribe("home/blinds/code3");
        MQTT_Client.subscribe("home/blinds/code4");
        MQTT_Client.subscribe("home/blinds/code5");
        MQTT_Client.subscribe("home/blinds/code");
        lastReconnectAttempt = 0;
        MQTT_Client.loop();
      }
      else
      {
        Serial.print("Ethernet connection failed, error=");
        Serial.println(MQTT_Client.state());
      }
    }
  } 
  else 
  { // Client connected
    MQTT_Client.loop();
  }
}


void setup()
{
  Serial.begin(115200);
  pinMode(SEND_DATA, OUTPUT);
  pinMode(SEND_DATA_SOMFY, OUTPUT);

  //Ethernet Initilaization
  EEPROM.get(0,NWSettings);
  if (NWSettings.IsDHCPEnabled == true)
  {
    bool isEthernetConnected = false;
    for(int i=0; (i < 3) && (isEthernetConnected == false); i++)
    { 
      if (Ethernet.begin(mac) == 0) 
        Serial.println("Failed to configure Ethernet using DHCP");
      else
      {
        Serial.println(Ethernet.localIP());
        isEthernetConnected = true;
      }
      // Allow the hardware to sort itself out
      delay(1000);
    }
  }
  else //static IP
    Ethernet.begin(mac, NWSettings.Ip);
  
  // HTTP Server Initialization
  ethServer.begin();

  // MQTT Initilaization
  MQTT_Client.setServer(NWSettings.MQTTServerIp, NWSettings.MQTTServerPort);
  MQTT_Client.setCallback(callback);
  lastReconnectAttempt = 0;

  // Rolling code
  T_SOMFYROLLINGCODES tmpRollingCodes = { {0, 0, 0, 0, 0}, 0 };
  EEPROM.get(sizeof(NWSettings), tmpRollingCodes);
  if ((tmpRollingCodes.rolling_code[0] > RollingCodes.rolling_code[0]) || (tmpRollingCodes.rolling_code[2] > RollingCodes.rolling_code[2]) || 
      (tmpRollingCodes.rolling_code[1] > RollingCodes.rolling_code[1]) || (tmpRollingCodes.rolling_code[3] > RollingCodes.rolling_code[3]) || 
      (tmpRollingCodes.rolling_code[4] > RollingCodes.rolling_code[4]))
  {
    RollingCodes.rolling_code[0] = tmpRollingCodes.rolling_code[0];
    RollingCodes.rolling_code[1] = tmpRollingCodes.rolling_code[1];
    RollingCodes.rolling_code[2] = tmpRollingCodes.rolling_code[2];
    RollingCodes.rolling_code[3] = tmpRollingCodes.rolling_code[3];
    RollingCodes.rolling_code[4] = tmpRollingCodes.rolling_code[4];
    RollingCodes.code = tmpRollingCodes.code;
  }
  Serial.print(RollingCodes.rolling_code[0]); Serial.print(", ");
  Serial.print(RollingCodes.rolling_code[1]); Serial.print(", ");
  Serial.print(RollingCodes.rolling_code[2]); Serial.print(", ");
  Serial.print(RollingCodes.rolling_code[3]); Serial.print(", ");
  Serial.print(RollingCodes.rolling_code[4]); Serial.print(", ");
  Serial.print(RollingCodes.code); Serial.println("");
}

void loop()
{
  MQTT_Process();

  WebServer_Process();
    
  if (Serial.available() > 0) 
  { //Read command from serial
    String command = Serial.readString();
    Serial.println(">" + command); 
    ExecuteCommand(command);
  }
}
