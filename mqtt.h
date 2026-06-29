#ifndef MQTT_H
#define MQTT_H
#include "modbus.h"
#include<ESP8266WiFi.h>
#include<PubSubClient.h>
 
class MQTTHandler
{
  private:
  WiFiClient espclient;
  PubSubClient  client;

  const char* ssid;
  const char* password;
  const char* broker;
  const char* mqttuser;
    const char* mqttpassword;
  const char* topic;

   

  public:
  uint32_t publishDelay = 3000;
  MQTTHandler(const char* ssid,const char* password,const char* broker,const char* mqttuser,
    const char* mqttpassword,const char* topic);

  void begin();
  void reconnect();
  void task();
  
  void publishvalues(uint8_t slaveid,RegisterData* regs,uint8_t registercount);
  uint32_t getPublishDelay();
};
#endif