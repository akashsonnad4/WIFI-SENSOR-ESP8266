#ifndef APCONFIG_H
#define APCONFIG_H

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include "Storage.h"


class APConfigHandler
{
private:
    ESP8266WebServer server{80};
    Storage* storage;
  
    bool configsaved;

    void handleRoot();
    void handleSaveWifi();
    void handleDeleteWifi();
    

    String buildPage();
 

public:
    APConfigHandler();

    void attach(Storage* s);

    void begin();

    void task();
     
    void end();

    bool isConfigSaved();
};

#endif