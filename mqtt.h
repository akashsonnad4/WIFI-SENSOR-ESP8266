#ifndef MQTT_H
#define MQTT_H

#include "modbus.h"
#include "Storage.h"

#include "config.h"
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
  Storage storage;
    
  querydata queries[MAX_QUERIES];
  uint16_t querycount=0;
  
  bool newconfig=false;
  uint32_t pubdelay=3000;
  unsigned long lastReconnectAttempt = 0;

  MQTTHandler(const char* ssid,const char* password,
              const char* broker,const char* mqttuser,
               const char* mqttpassword,const char* topic);
   
  void begin();
  void reconnect();
  void wifireconnect();
  void disconnect();
  void task();

  void parsequery(char* msg);
  void clearRetained(const char* topic);
  // void publishvalues(uint8_t slaveid,RegisterData* regs,uint8_t registercount);
  void publishValue(querydata *q);
  uint32_t getpublishdelay();
};
#endif