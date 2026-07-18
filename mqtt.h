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
   uint32_t currentdelay = 3000;
  WiFiClient espclient;
  PubSubClient  client;

  const char* broker;
  const char* mqttuser;
    const char* mqttpassword;
  const char* topic;

  public:
  Storage storage;
    
  querydata queries[MAX_QUERIES];
  uint16_t querycount=0;
  
  bool newconfig=false;
  bool aprequested=false;
  uint32_t pubdelay=25000;
  unsigned long lastReconnectAttempt = 0;

  MQTTHandler(
              const char* broker,const char* mqttuser,
               const char* mqttpassword,const char* topic);
   
  void begin();
  void reconnect();

  void disconnect();
  void task();

  void parsequery(char* msg);
  void clearRetained(const char* topic);
  // void publishvalues(uint8_t slaveid,RegisterData* regs,uint8_t registercount);
  void publishValue(querydata *q); 
  void publishBatch(querydata** batch, uint8_t count);
  uint32_t getpublishdelay();
};
#endif