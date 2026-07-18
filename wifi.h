#ifndef WIFI_H
#define WIFI_H

#include <ESP8266WiFi.h>


#include "mqtt.h"
#include "Storage.h"

class WiFiHandler
{
private:
    const char* ssid;
    const char* password;
  
    MQTTHandler* mqtt;
    Storage* storage;

   bool connectInProgress=false;

unsigned long connectStart=0;

public:
    WiFiHandler(const char* ssid,
                const char* password);

   void attach(MQTTHandler* m,Storage* s);

   void setCredentials(const char* ssid,const char* password);
   
    void begin();
                            
    void reconnect();

    bool isConnected();

    IPAddress getIP();

    IPAddress getGateway();

    long getRSSI();

    String getSSID();

    String getMAC();
    
        void disconnect();
   
};

#endif