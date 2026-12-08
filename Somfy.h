/*
  Somfy.h - SOMFY control.
*/
#ifndef SOMFY_H
#define SOMFY_H

T_SOMFYROLLINGCODES RollingCodes = { {1, 1, 1, 1, 1}, 1};

void IncrementAndStoreRollingCode(unsigned char RollingCodeIndex, char* topic)
{
  RollingCodes.rolling_code[RollingCodeIndex]++;
  RollingCodes.code++;
  if (RollingCodes.code > 15)
    RollingCodes.code = 0;
  EEPROM.put(sizeof(NWSettings), RollingCodes);
  if (MQTT_Client.connected())
  {
    char chBuff[5] = {0,0,0,0,0};
    String pubString = String(RollingCodes.rolling_code[RollingCodeIndex]);
    pubString.toCharArray(chBuff, pubString.length()+1);
    MQTT_Client.publish(topic, chBuff, true);
    pubString = String(RollingCodes.code);
    pubString.toCharArray(chBuff, pubString.length()+1);
    MQTT_Client.publish("home/blinds/code", chBuff, true);      
  }
}

// **************** message format sequence Somfy *******************
//Encoding: Manchester code, rising edge = 1, falling edge = 0
//Payload Data length: 56 bit
//Symbol Width: 1208 us
// Before the first frame of a button press there is some kind of wakeup pulse of 10000 us long followed by 7160 us of silence.
// | 2520us | 2520us | 2520us | 2520us | 4800 us |650| 67648 us |  30415 us  |
//
// +--------+        +--------+        +---...---+
// +        +--------+        +--------+         +---+XXXX...XXX+-----...-----
//
// |              hw. sync.            |   soft.     |          | Inter-frame
// |                                   |   sync.     |   data   |     gap

#define SEND_DATA_SOMFY 2 //Data pin for RF Transmitter
// Microseconds
#define WAKEUP_PULSE 10200
#define WAKEUP_SILENCE 7200
#define SYNCHRO_HW 2492
#define SYNCHRO_SW 4800
#define HALF_SYMBOL 635
#define INTER_FRAME_GAP 27450

bool SomfyRTS_SendRFCode(unsigned long address, byte cmd, unsigned short rolling_code, unsigned char code, unsigned char repeat) 
{
  byte data[7];
  data[0] = (0xA << 4) + (code & 0x0F);
  data[1] = cmd << 4;
  data[2] = (rolling_code & 0xFF00) >> 8;
  data[3] = rolling_code & 0x00FF;
  data[4] = (address & 0x00FF0000) >> 16;
  data[5] = (address & 0x0000FF00) >> 8;
  data[6] = address & 0x000000FF; 
  
  // calculate checksum
  byte cksum = 0;
  for(int i = 0; i < 7; ++i) 
    cksum = cksum ^ data[i] ^ (data[i] >> 4);
  data[1] = data[1] + (cksum & 0x0F);

  for(int i = 0; i < 7; i++) 
    Serial.print(data[i],HEX);
  Serial.println("");
  
  // Obsufscation
  for(int i = 1; i < 7; ++i) 
    data[i] = data[i] ^ data[i-1];
 
  digitalWrite(SEND_DATA_SOMFY, 1);
  delayMicroseconds(WAKEUP_PULSE);
  digitalWrite(SEND_DATA_SOMFY, 0);
  delayMicroseconds(WAKEUP_SILENCE);

  int SyncHwNum = 2;
  for(int i = 0; i < repeat; i++)
  {
    for(int j = 0; j < SyncHwNum; j++) 
    {
      digitalWrite(SEND_DATA_SOMFY, 1);
      delayMicroseconds(SYNCHRO_HW);
      digitalWrite(SEND_DATA_SOMFY, 0);
      delayMicroseconds(SYNCHRO_HW);
    }
    SyncHwNum = 7;
    
    digitalWrite(SEND_DATA_SOMFY, 1);
    delayMicroseconds(SYNCHRO_SW);
    digitalWrite(SEND_DATA_SOMFY, 0);
    delayMicroseconds(HALF_SYMBOL);
    
    // Emission des donnees
    for(int k = 0; k < 56; k++) 
    {
      byte bit_to_transmit = (data[k/8] >> (7 - k%8)) & 0x01;
      if (bit_to_transmit == 0) 
      {
        digitalWrite(SEND_DATA_SOMFY, 1);
        delayMicroseconds(HALF_SYMBOL);
        digitalWrite(SEND_DATA_SOMFY, 0);
        delayMicroseconds(HALF_SYMBOL);
      }
      else
      {
        digitalWrite(SEND_DATA_SOMFY, 0);
        delayMicroseconds(HALF_SYMBOL);
        digitalWrite(SEND_DATA_SOMFY, 1);
        delayMicroseconds(HALF_SYMBOL);
      }
    }
    
    digitalWrite(SEND_DATA_SOMFY, 0);
    delayMicroseconds(INTER_FRAME_GAP/3);
    delayMicroseconds(INTER_FRAME_GAP/3);
    delayMicroseconds(INTER_FRAME_GAP/3);
  }
}

#endif
