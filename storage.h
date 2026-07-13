#ifndef STORAGE_H
#define STORAGE_H


#include<LittleFS.h>

class Storage{
  public:
  bool begin();
  bool savefile(String filename,String data);
  String readfile(String filename);

  bool savewifi(String ssid,String password);
  bool readwifi(String &ssid,String &password);

  bool savemqtt(String broker,String mqttuser,String mqttpassword);
  bool readmqtt(String &broker,String &mqttuser,String &mqttpassword);

  bool deletewifi();
  bool deletemqtt();

  bool appendquery(String query);
  bool deletequeryindex(int index);
  bool clearqueries();
};

#endif 