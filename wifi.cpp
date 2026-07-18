#include "wifi.h"

WiFiHandler::WiFiHandler(const char* ssid, const char* password)
{
    this->ssid = ssid;
    this->password = password;
    mqtt=nullptr;
    storage=nullptr;
}

void WiFiHandler::attach(MQTTHandler* m,Storage* s)
{
    mqtt=m;
    storage=s;
}
void WiFiHandler::setCredentials(const char* ssid,
                                 const char* password)
{
    this->ssid = ssid;
    this->password = password;
}
void WiFiHandler::begin()
{
    WiFi.disconnect(true);
    delay(300);

    WiFi.mode(WIFI_STA);

    Serial.print("Connecting to ");
    Serial.println(ssid);

    WiFi.begin(ssid,password);

    connectInProgress = true;
    connectStart = millis();

    Serial.println("WiFi Connect Started");
}
void WiFiHandler::reconnect()
{
    static unsigned long lastattempt=0;

    if(WiFi.status()==WL_CONNECTED)
    {
        return;
    }

    if(millis()-lastattempt>5000)
    {
        lastattempt=millis();

        Serial.println("Retry WiFi");

         WiFi.reconnect();
        // WiFi.disconnect();
delay(100);

WiFi.begin(ssid,password);
    }
}
void WiFiHandler::disconnect()
{
    Serial.println("Disconnecting WiFi (forced)...");
    WiFi.softAPdisconnect(true);
    WiFi.disconnect(true);
    delay(200);
    Serial.println("WiFi disconnected");
}
// void WiFiHandler :: startap()
// {
//     WiFi.mode(WIFI_AP);
//     bool status=WiFi.softAP("vtms config");//create its own hotspot

//     if(status)
//     {
//         Serial.println("----------AP STARTED------------");
//         Serial.print("AP IP: ");
//         Serial.println(WiFi.softAPIP());
//          server.on("/", [this]()
//         {
//             server.send(200,
//                         "text/html",
//                         "<h1>VTMS Configuration Page</h1>");
//         });

//         server.begin();

//         Serial.println("Web Server Started");
//     }
//    else
//    {
//     Serial.println("AP failed");

//    }
// }
// void WiFiHandler::task()
// {
//     server.handleClient();
// }
bool WiFiHandler::isConnected()
{
    if(WiFi.status() == WL_CONNECTED)
    {
        static bool printed = false;

        if(!printed)
        {
            Serial.println("========== WIFI CONNECTED ==========");
            Serial.print("SSID     : ");
            Serial.println(WiFi.SSID());

            Serial.print("IP       : ");
            Serial.println(WiFi.localIP());

            Serial.print("Gateway  : ");
            Serial.println(WiFi.gatewayIP());

            Serial.print("RSSI     : ");
            Serial.println(WiFi.RSSI());

            Serial.println("====================================");

            printed = true;
        }

        return true;
    }

    return false;
}

IPAddress WiFiHandler::getIP()
{
    return WiFi.localIP();
}

IPAddress WiFiHandler::getGateway()
{
    return WiFi.gatewayIP();
}

long WiFiHandler::getRSSI()
{
    return WiFi.RSSI();
}

String WiFiHandler::getSSID()
{
    return WiFi.SSID();
}

String WiFiHandler::getMAC()
{
    return WiFi.macAddress();
}