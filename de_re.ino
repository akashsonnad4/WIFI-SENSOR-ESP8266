#include "modbus.h"
#include "mqtt.h"
#include "wifi.h"
#include "Storage.h"
#include "apconfig.h"

#define RX_PIN     13
#define TX_PIN     15
#define DE_RE_PIN  16
#define AP_MODE    D4

int currentQuery = -1;
int currentIndex = 0;
bool cycleComplete = false;

ModbusHandler modbus(RX_PIN, TX_PIN);
WiFiHandler wifi("", "");
Storage storage;
APConfigHandler apconfig;

MQTTHandler mqtt{
     "DESKTOP-1U7G15",
     "20022002",
    "192.168.1.231",
    "Sarayu",
    "IOTteam@123",
    "vtms/2058"
}; 

void setup()
{
    Serial.begin(115200);
    delay(2000);
    pinMode(AP_MODE, INPUT_PULLUP);

    if(storage.begin())
    {
        Serial.println("little fs mounted");
    }
    else
    {
        Serial.println("little fs failed");
    }

    storage.savewifi("DESKTOP-1U7G15", "20022002");

    String ssid;
    String password;

    if(storage.readwifi(ssid, password))
    {
        Serial.println("wifi found");
        Serial.print("SSID = ");
        Serial.println(ssid);
        Serial.print("PASSWORD = ");
        Serial.println(password);
    }
    else
    {
        Serial.println("wifi missing - entering AP config mode");

        apconfig.attach(&storage, &mqtt);
        apconfig.begin();

        while(1)
        {
            apconfig.task();

            if(apconfig.isConfigSaved())
            {
                Serial.println("Config saved, rebooting...");
                delay(1000);
                ESP.restart();
            }
        }
    }

    storage.savefile("/text.txt","hello vtms");

    modbus.begin(DE_RE_PIN);
    delay(3000);

    mqtt.begin();

    if(WiFi.status()!=WL_CONNECTED)
    {
        Serial.println("wifi not connected - entering AP config mode");

        apconfig.attach(&storage, &mqtt);
        apconfig.begin();

        while(1)
        {
            apconfig.task();

            if(apconfig.isConfigSaved())
            {
                Serial.println("Config saved, rebooting...");
                delay(1000);
                ESP.restart();
            }
        }
    }

    String data=mqtt.storage.readfile("/query.txt");

    Serial.print("saved query= ");
    Serial.println(data);

    if(data.length()>0)
    {
       char savedquery[300];
       data.toCharArray(savedquery, sizeof(savedquery));
       mqtt.parsequery(savedquery);
       Serial.println("query restored"); 
    }

    Serial.println("modbus started= ");
}

static unsigned long queryStartTime = 0;

void loop()
{
    static unsigned long lastscan = 0;
    static unsigned long lastpublish = 0;
    static unsigned long buttonstart = 0;
    static bool holdhandled=false;
    static bool apstarted = false;
    static int currentquery = -1;

    //--------------------------------------------------
    // Runtime AP mode trigger: hold D4 for 3 seconds
    //--------------------------------------------------
    if(digitalRead(AP_MODE) == LOW)
    {
        if(buttonstart == 0)
        {
            buttonstart = millis();
        }

        if(millis() - buttonstart >= 3000 && !apstarted)
        {
            Serial.println("AP MODE REQUESTED (runtime button hold)");

            // Force out of station mode / drop MQTT first
            mqtt.disconnect();
            wifi.disconnect();

            apconfig.attach(&storage, &mqtt);
            apconfig.begin();

            apstarted = true;
        }
    }
    else
    {
        buttonstart = 0;
    }

    if(apstarted)
    {
        apconfig.task();

        if(apconfig.isConfigSaved())
        {
            Serial.println("Config saved, rebooting...");
            delay(1000);
            ESP.restart();
        }

        return; // don't run normal modbus/mqtt loop while in AP config mode
    }

    modbus.task();
    mqtt.task();

    //--------------------------------------------------
    // Handle completed Modbus response
    //--------------------------------------------------
    if(modbus.isDataReady() && currentquery >= 0)
    {
        querydata* q = &mqtt.queries[currentquery];

        if(modbus.isSuccess())
        {
            q->value = modbus.getValue();
            q->valid = true;

            Serial.print("Stored value = ");
            Serial.println(q->value);
        }
        else
        {
            q->valid = false;
            Serial.println("Read Failed");
        }

        modbus.clearDataReady();
        currentquery = -1;
    }

    //--------------------------------------------------
    // Safety: force-clear a query that never got a response
    //--------------------------------------------------
    if(currentquery >= 0 && millis() - queryStartTime > 3000)
    {
        Serial.println("Query stuck, forcing reset");
        modbus.clearDataReady();
        currentquery = -1;
    }

    //--------------------------------------------------
    // Scheduler Scan Every 100ms
    //--------------------------------------------------
    if(millis() - lastscan >= 100)
    {
        lastscan = millis();

        if(currentquery != -1)
        {
            return;
        }

        for(uint16_t i = 0; i < mqtt.querycount; i++)
        {
            querydata* q = &mqtt.queries[i];

            if(millis() - q->lastread >= q->delay * 1000)
            {
                Serial.println("----------------");
                Serial.print("Slave ID : ");
                Serial.println(q->slaveid);
                Serial.print("FCode    : ");
                Serial.println(q->fcode);
                Serial.print("Address  : ");
                Serial.println(q->address);

                if(currentquery == -1)
                { 
                    bool status = modbus.readRegister(q->slaveid, q->address);

                    if(status)
                    {
                        q->lastread = millis();
                        currentquery = i;
                        queryStartTime = millis();
                        break;
                    }
                }
            }
        }
    }

    //--------------------------------------------------
    // Publish Data Every MQTT Publish Delay
    //--------------------------------------------------
    if(millis() - lastpublish >= mqtt.getpublishdelay())
    {
        lastpublish = millis();

        for(uint16_t i = 0; i < mqtt.querycount; i++)
        {
            querydata* q = &mqtt.queries[i];

            if(q->valid)
            {
                mqtt.publishValue(q);
                q->valid = false;
            }
        }
    }
}
// mosquitto_pub -h 192.168.1.231 -u Sarayu -P IOTteam@123 -r -t "vtms/query" -m "1,4,1036,15;1,4,1040,15;1,4,2058,15;1,4,1038,15"
// mosquitto_sub -h 192.168.1.231 -u Sarayu -P IOTteam@123 -t "vtms/query" -v