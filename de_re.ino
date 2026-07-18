// #include "modbus.h"
// #include "mqtt.h"
// #include "wifi.h"
// #include "Storage.h"
// #include "apconfig.h"

// #define RX_PIN     13
// #define TX_PIN     15
// #define DE_RE_PIN  16
// #define AP_MODE    D4

// // int currentQuery = -1;
// // int currentIndex = 0;
// // bool cycleComplete = false;
// // ORIGINAL:
//     static int currentquery = -1;
 
//     static int currentquery = -1;
//     static uint16_t pollIndex = 0;
//     static bool sweepComplete = false;
// ModbusHandler modbus(RX_PIN, TX_PIN);
// WiFiHandler wifi("", "");
// Storage storage;
// APConfigHandler apconfig;

// MQTTHandler mqtt{
//      "DESKTOP-1U7G15",
//      "20022002",
//     "192.168.1.231",
//     "Sarayu",
//     "IOTteam@123",
//     "vtms/2058"
// }; 

// void setup()
// {
//     Serial.begin(115200);
//     delay(2000);
//     pinMode(AP_MODE, INPUT_PULLUP);

//     if(storage.begin())
//     {
//         Serial.println("little fs mounted");
//     }
//     else
//     {
//         Serial.println("little fs failed");
//     }

//     storage.savewifi("DESKTOP-1U7G15", "20022002");

//     String ssid;
//     String password;

//     if(storage.readwifi(ssid, password))
//     {
//         Serial.println("wifi found");
//         Serial.print("SSID = ");
//         Serial.println(ssid);
//         Serial.print("PASSWORD = ");
//         Serial.println(password);
//     }
//     else
//     {
//         Serial.println("wifi missing - entering AP config mode");

//         apconfig.attach(&storage, &mqtt);
//         apconfig.begin();

//         while(1)
//         {
//             apconfig.task();

//             if(apconfig.isConfigSaved())
//             {
//                 Serial.println("Config saved, rebooting...");
//                 delay(1000);
//                 ESP.restart();
//             }
//         }
//     }

//     storage.savefile("/text.txt","hello vtms");

//     modbus.begin(DE_RE_PIN);
//     delay(3000);

//     mqtt.begin();

//     if(WiFi.status()!=WL_CONNECTED)
//     {
//         Serial.println("wifi not connected - entering AP config mode");

//         apconfig.attach(&storage, &mqtt);
//         apconfig.begin();

//         while(1)
//         {
//             apconfig.task();

//             if(apconfig.isConfigSaved())
//             {
//                 Serial.println("Config saved, rebooting...");
//                 delay(1000);
//                 ESP.restart();
//             }
//         }
//     }

//     String data=mqtt.storage.readfile("/query.txt");

//     Serial.print("saved query= ");
//     Serial.println(data);

//     if(data.length()>0)
//     {
//        char savedquery[300];
//        data.toCharArray(savedquery, sizeof(savedquery));
//        mqtt.parsequery(savedquery);
//        Serial.println("query restored"); 
//     }

//     Serial.println("modbus started= ");
// }

// static unsigned long queryStartTime = 0;

// void loop()
// {
//     static unsigned long lastscan = 0;
//     static unsigned long lastpublish = 0;
//     static unsigned long buttonstart = 0;
//     static bool holdhandled=false;
//     static bool apstarted = false;
//     static int currentquery = -1;

//     //--------------------------------------------------
//     // Runtime AP mode trigger: hold D4 for 3 seconds
//     //--------------------------------------------------
//     if(digitalRead(AP_MODE) == LOW)
//     {
//         if(buttonstart == 0)
//         {
//             buttonstart = millis();
//         }

//         if(millis() - buttonstart >= 3000 && !apstarted)
//         {
//             Serial.println("AP MODE REQUESTED (runtime button hold)");

//             // Force out of station mode / drop MQTT first
//             mqtt.disconnect();
//             wifi.disconnect();

//             apconfig.attach(&storage, &mqtt);
//             apconfig.begin();

//             apstarted = true;
//         }
//     }
//     else
//     {
//         buttonstart = 0;
//     }

//     if(apstarted)
//     {
//         apconfig.task();

//         if(apconfig.isConfigSaved())
//         {
//             Serial.println("Config saved, rebooting...");
//             delay(1000);
//             ESP.restart();
//         }

//         return; // don't run normal modbus/mqtt loop while in AP config mode
//     }

//     modbus.task();
//     mqtt.task();

//     //--------------------------------------------------
//     // Handle completed Modbus response
//     //--------------------------------------------------
//     if(modbus.isDataReady() && currentquery >= 0)
//     {
//         querydata* q = &mqtt.queries[currentquery];

//         if(modbus.isSuccess())
//         {
//             q->value = modbus.getValue();
//             q->valid = true;

//             Serial.print("Stored value = ");
//             Serial.println(q->value);
//         }
//         else
//         {
//             q->valid = false;
//             Serial.println("Read Failed");
//         }

//         modbus.clearDataReady();
//         currentquery = -1;
//         pollIndex++;

//     }

//     //--------------------------------------------------
//     // Safety: force-clear a query that never got a response
//     //--------------------------------------------------
//     // REPLACE WITH:
//     if(currentquery >= 0 && millis() - queryStartTime > 3000)
//     {
//         Serial.println("Query stuck, forcing reset");
//         mqtt.queries[currentquery].valid = false;
//         modbus.clearDataReady();
//         currentquery = -1;
//         pollIndex++;
//     }

//     //--------------------------------------------------
//     // Scheduler Scan Every 100ms
//     //--------------------------------------------------
//     // REPLACE WITH:
//     if(currentquery == -1 && !sweepComplete)
//     {
//         if(pollIndex < mqtt.querycount)
//         {
//             querydata* q = &mqtt.queries[pollIndex];

//             Serial.println("----------------");
//             Serial.print("Index    : ");
//             Serial.println(pollIndex);
//             Serial.print("Slave ID : ");
//             Serial.println(q->slaveid);
//             Serial.print("FCode    : ");
//             Serial.println(q->fcode);
//             Serial.print("Address  : ");
//             Serial.println(q->address);

//             bool status = modbus.readRegister(q->slaveid, q->address);

//             if(status)
//             {
//                 q->lastread = millis();
//                 currentquery = pollIndex;
//                 queryStartTime = millis();
//             }
//             else
//             {
//                 q->valid = false;
//                 pollIndex++;
//             }
//         }
//         else
//         {
//             sweepComplete = true;
//         }
//     }

//     //--------------------------------------------------
//     // Publish Data Every MQTT Publish Delay
//     //--------------------------------------------------
//     // REPLACE WITH:
//     if(sweepComplete)
//     {
//         Serial.println("====================================================");
//         Serial.println("Sweep complete - publishing in order");

//         for(uint16_t i = 0; i < mqtt.querycount; i++)
//         {
//             querydata* q = &mqtt.queries[i];
//             mqtt.publishValue(q);   // publishes even if !valid, so you can see gaps too
//             q->valid = false;
//         }

//         Serial.println("Publish complete. Waiting before next sweep.");
//         Serial.println("====================================================");

//         lastpublish   = millis();
//         pollIndex     = 0;
//         sweepComplete = false;

//         while(millis() - lastpublish < mqtt.getpublishdelay())
//         {
//             modbus.task();
//             mqtt.task();
//             delay(10);
//         }
//     }
// }
// // mosquitto_pub -h 192.168.1.231 -u Sarayu -P IOTteam@123 -r -t "vtms/query" -m "1,4,1036,15;1,4,1040,15;1,4,2058,15;1,4,1038,15"
// // mosquitto_sub -h 192.168.1.231 -u Sarayu -P IOTteam@123 -t "vtms/query" -v
#include "modbus.h"
#include "mqtt.h"
#include "wifi.h"
#include "Storage.h"
#include "apconfig.h"

#define RX_PIN     13
#define TX_PIN     15
#define DE_RE_PIN  16
#define AP_MODE    D4

static uint16_t pollIndex     = 0;
static bool     sweepComplete = false;

ModbusHandler   modbus(RX_PIN, TX_PIN);
WiFiHandler     wifi("", "");
Storage         storage;
APConfigHandler apconfig;

MQTTHandler mqtt{
    "192.168.1.231",
    "Sarayu",
    "IOTteam@123",
    "vtms/2058"
};

void startAPMode()
{
    Serial.println("========== ENTERING AP MODE ==========");

    mqtt.disconnect();
    wifi.disconnect();

    apconfig.attach(&storage);
    apconfig.begin();

    while (1)
    {
        apconfig.task();//Program is now stuck here forever until user saves WiFi.

        if (apconfig.isConfigSaved())
        {
            Serial.println("Config saved. Rebooting...");
            delay(1000);
            ESP.restart();
        }

        delay(10);
    }
}

void setup()
{
    Serial.begin(115200);
    delay(2000);

    pinMode(AP_MODE, INPUT_PULLUP);

    if (storage.begin())
    {
        Serial.println("little fs mounted");
    }
    else
    {
        Serial.println("little fs failed");
    }

    String ssid;
    String password;

    if (storage.readwifi(ssid, password))
    {
        Serial.println("wifi found");

        wifi.setCredentials( ssid.c_str(), password.c_str());

        wifi.begin();

        Serial.print("Saved SSID     = ");
        Serial.println(ssid);

        Serial.print("Saved PASSWORD = ");
        Serial.println(password);

        Serial.println("Waiting for WiFi connection...");

       unsigned long start = millis();
        unsigned long buttonstart = 0;

                while (WiFi.status() != WL_CONNECTED)
{
    delay(500);

    Serial.print(".");
    Serial.print(" Status = ");
    Serial.println(WiFi.status());

    // Print every nearby WiFi every 5 seconds
    static unsigned long lastScan = 0;

    // if(millis() - lastScan > 5000)
    // {
    //     lastScan = millis();

    //     Serial.println();
    //     Serial.println("------SCAN RESULT------");

    //     int n = WiFi.scanNetworks();

    //     for(int i = 0; i < n; i++)
    //     {
    //         Serial.print(i);
    //         Serial.print(" : ");
    //         Serial.print(WiFi.SSID(i));
    //         Serial.print("  RSSI=");
    //         Serial.println(WiFi.RSSI(i));
    //     }

    //     Serial.println("-----------------------");
    // }

    if(digitalRead(AP_MODE) == LOW)
    {
        if(buttonstart == 0)
        {
            buttonstart = millis();
        }

        if(millis() - buttonstart >= 3000)
        {
            Serial.println();
            Serial.println("D4 HELD FOR 3 SEC");
            startAPMode();
        }
    }
    else
    {
        buttonstart = 0;
    }

    if(millis() - start > 60000)
    {
        Serial.println();
        Serial.println("WIFI FAILED");
        startAPMode();
    }
}
        Serial.println();

        Serial.println("========== WIFI CONNECTED ==========");

        Serial.print("Connected SSID : ");
        Serial.println(WiFi.SSID());

        Serial.print("IP Address     : ");
        Serial.println(WiFi.localIP());

        Serial.print("Gateway        : ");
        Serial.println(WiFi.gatewayIP());

        Serial.print("RSSI           : ");
        Serial.println(WiFi.RSSI());

        Serial.println("====================================");
    }
    else
    {
        Serial.println("wifi missing");
        startAPMode();
    }
    // else
    // {
    //     Serial.println("wifi missing - entering AP config mode");

    //     apconfig.attach(&storage);
    //     apconfig.begin();

    //     while(1)
    //     {
    //         apconfig.task();

    //         if(apconfig.isConfigSaved())
    //         {
    //             Serial.println("Config saved, rebooting...");
    //             delay(1000);
    //             ESP.restart();
    //         }
    //     }
    // }

    storage.savefile("/text.txt", "hello vtms");

    modbus.begin(DE_RE_PIN);
    delay(3000);

    mqtt.begin();

    Serial.println("MQTT initialized");

    String data = storage.readfile("/query.txt");

    Serial.print("saved query= ");
    Serial.println(data);

    if (data.length() > 0)
    {
        static char savedquery[8192];
        data.toCharArray(savedquery, sizeof(savedquery));
        mqtt.parsequery(savedquery); // mqtt.parsequery("1,4,1000,1500,15");
        Serial.println("query restored");
    }

    Serial.println("modbus started= ");
}

static unsigned long queryStartTime = 0;

void loop()
{
    static unsigned long lastpublish  = 0;
    static unsigned long buttonstart  = 0;
    static bool          apstarted    = false;
    static int           currentquery = -1;

    //--------------------------------------------------
    // Runtime AP mode trigger: hold D4 for 3 seconds
    //--------------------------------------------------
    if (digitalRead(AP_MODE) == LOW)
    {
        if (buttonstart == 0)
        {
            buttonstart = millis();
        }

        if (millis() - buttonstart >= 3000 && !apstarted)
        {
            // Serial.println("AP MODE REQUESTED (runtime button hold)");

            // // Force out of station mode / drop MQTT first
            // mqtt.disconnect();
            // wifi.disconnect();

            // apconfig.attach(&storage);
            // apconfig.begin();

            // apstarted = true;
            Serial.println("AP MODE REQUESTED (runtime button hold)");

            startAPMode();
        }
    }
    else
    {
        buttonstart = 0;
    }

    if (apstarted)
    {
        apconfig.task();

        if (apconfig.isConfigSaved())
        {
            Serial.println("Config saved, rebooting...");
            delay(1000);
            ESP.restart();
        }

        return; // don't run normal modbus/mqtt loop while in AP config mode
    }

    wifi.reconnect();

    if (mqtt.aprequested)
    {
        mqtt.aprequested = false;

        startAPMode();
    }

    mqtt.task();
    modbus.task();

    //--------------------------------------------------
    // Handle completed Modbus response
    //--------------------------------------------------
    if (modbus.isDataReady() && currentquery >= 0)
    {
        querydata* q = &mqtt.queries[currentquery];

        if (modbus.isSuccess())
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
        pollIndex++;
    }

    //--------------------------------------------------
    // Safety: force-clear a query that never got a response
    //--------------------------------------------------
    if (currentquery >= 0 && millis() - queryStartTime > 3000)
    {
        Serial.println("Query stuck, forcing reset");
        mqtt.queries[currentquery].valid = false;
        modbus.clearDataReady();
        currentquery = -1;
        pollIndex++;
    }

    //--------------------------------------------------
    // Sequential Sweep: read queries[0] -> queries[querycount-1] in order
    // Only starts the next read after the previous one finishes (or times out)
    //--------------------------------------------------
    if (currentquery == -1 && !sweepComplete)
    {
        if (pollIndex < mqtt.querycount)
        {
            querydata* q = &mqtt.queries[pollIndex];

            Serial.println("----------------");
            Serial.print("Index    : ");
            Serial.println(pollIndex);
            Serial.print("Slave ID : ");
            Serial.println(q->slaveid);
            Serial.print("FCode    : ");
            Serial.println(q->fcode);
            Serial.print("Address  : ");
            Serial.println(q->address);

            bool status = modbus.readRegister(q->slaveid, q->address);

            if (status)
            {
                q->lastread  = millis();
                currentquery = pollIndex;
                queryStartTime = millis();
            }
            else
            {
                // request failed to even send - mark invalid, move on
                q->valid = false;
                pollIndex++;
            }
        }
        else
        {
            sweepComplete = true; // full 0..querycount-1 sweep done
        }
    }

    //--------------------------------------------------
    // Publish Data: only once the full sweep is complete, in order
    //--------------------------------------------------
    if (sweepComplete)
    {
        Serial.println("====================================================");
        Serial.println("Sweep complete - publishing in order");

        for (uint16_t i = 0; i < mqtt.querycount; i++)
        {
            querydata* q = &mqtt.queries[i];
            mqtt.publishValue(q); // publishes even if !valid, so gaps are visible too
            q->valid = false;
        }

        Serial.println("Publish complete. Waiting before next sweep.");
        Serial.println("====================================================");

        lastpublish   = millis();

        pollIndex     = 0;
        sweepComplete = false;

        // block here until publish delay elapses, so next sweep starts clean
        // while(millis() - lastpublish < mqtt.getpublishdelay())
        // {
        //     modbus.task();
        //     mqtt.task();
        //     delay(10);
        // }
    }
}

// mosquitto_pub -h 192.168.1.231 -u Sarayu -P IOTteam@123 -r -t "vtms/query" -m "1,4,1036,15;1,4,1040,15;1,4,2058,15;1,4,1038,15"
// mosquitto_sub -h 192.168.1.231 -u Sarayu -P IOTteam@123 -t "vtms/query" -v