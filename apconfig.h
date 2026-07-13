#ifndef APCONFIG_H
#define APCONFIG_H

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include "Storage.h"
#include "mqtt.h"

class APConfigHandler
{
private:
    ESP8266WebServer server{80};
    Storage* storage;
    MQTTHandler* mqtt;

    bool configsaved;

    void handleRoot();
    void handleSaveWifi();
    void handleDeleteWifi();
    void handleSaveMqtt();
    void handleDeleteMqtt();
    void handleAddQuery();
    void handleDeleteQuery();

    String buildPage();
    String buildQueryListHtml();

public:
    APConfigHandler();

    void attach(Storage* s, MQTTHandler* m);

    void begin();

    void task();
     
    void end();

    bool isConfigSaved();
};

#endif