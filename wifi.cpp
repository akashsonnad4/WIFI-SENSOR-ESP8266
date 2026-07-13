#include "wifi.h"

WiFiHandler::WiFiHandler(const char* ssid,
                         const char* password)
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
void WiFiHandler::begin()
{
    WiFi.mode(WIFI_STA);

    WiFi.begin(ssid, password);

    Serial.print("Connecting WiFi");

    while(WiFi.status() != WL_CONNECTED)
    {
        delay(500);
        Serial.print(".");
    }

    Serial.println();

    Serial.println("WiFi Connected");

    Serial.print("IP Address : ");
    Serial.println(WiFi.localIP());

    Serial.print("Gateway : ");
    Serial.println(WiFi.gatewayIP());

    Serial.print("RSSI : ");
    Serial.println(WiFi.RSSI());
}

void WiFiHandler::reconnect()
{
    if(WiFi.status() != WL_CONNECTED)
    {
        Serial.println("WiFi Lost");

        WiFi.disconnect(true);

        delay(1000);

        WiFi.mode(WIFI_STA);

        WiFi.begin(ssid, password);

        unsigned long start = millis();

        while(WiFi.status() != WL_CONNECTED &&
              millis() - start < 15000)
        {
            delay(500);
            Serial.print(".");
        }

        if(WiFi.status() == WL_CONNECTED)
        {
            Serial.println();

            Serial.println("WiFi Reconnected");

            Serial.print("IP Address : ");
            Serial.println(WiFi.localIP());
        }
        else
        {
            Serial.println();
            Serial.println("WiFi Reconnect Failed");
        }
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
    return (WiFi.status() == WL_CONNECTED);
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