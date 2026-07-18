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
  
  bool savegroup(String filename, String data);
  File opengroup(String filename);
  String readline(File &file);
  bool groupexists(String filename);
};

#endif 


// | Resource           | Capacity                         | Notes                             |
// | ------------------ | -------------------------------- | --------------------------------- |
// | Flash Memory       | 4 MB (4,194,304 bytes)           | Stores program, LittleFS, OTA     |
// | SRAM Total         | ~80 KB                           | Internal RAM                      |
// | User Available RAM | ~40–50 KB                        | After WiFi/System usage           |
// | Heap               | Dynamic, typically 35–50 KB free | Used by `malloc`, `new`, `String` |
// | Stack              | ~4 KB per task                   | Function calls, local variables   |
// | EEPROM Emulation   | Up to 4 KB commonly used         | Stored in Flash                   |
// | LittleFS/SPIFFS    | Depends on partition             | Can be 1–3 MB                     |
// | RTC Memory         | 512 bytes                        | Retained during deep sleep        |
// | Instruction Cache  | 32 KB                            | Used by CPU                       |
// | Data Cache         | 32 KB                            | Used by CPU                       |
// | CPU Frequency      | 80 MHz / 160 MHz                 | Selectable                        |
// | GPIO Pins          | Up to 17                         | Depends on board                  |
// | UART               | 2                                | UART0 full, UART1 TX only         |
// | SPI                | 2                                | HSPI available for user           |
// | I2C                | Software implemented             | Any GPIO                          |
// | PWM                | Up to 17 channels                | Software PWM                      |
// | ADC                | 1 channel                        | 10-bit, 0–1 V input               |
