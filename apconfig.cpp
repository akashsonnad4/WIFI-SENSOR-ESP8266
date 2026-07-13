#include "apconfig.h"

APConfigHandler::APConfigHandler()
{
    storage = nullptr;
    mqtt = nullptr;
    configsaved = false;
}

void APConfigHandler::attach(Storage* s, MQTTHandler* m)
{
    storage = s;
    mqtt = m;
}

void APConfigHandler::begin()
{
    configsaved = false;

    WiFi.mode(WIFI_AP);

    bool status = WiFi.softAP("vtms config");

    if(status)
    {
        Serial.println("----------AP CONFIG STARTED------------");
        Serial.print("AP IP: ");
        Serial.println(WiFi.softAPIP());

        server.on("/", HTTP_GET, [this]() { handleRoot(); });
        server.on("/savewifi", HTTP_POST, [this]() { handleSaveWifi(); });
        server.on("/deletewifi", HTTP_POST, [this]() { handleDeleteWifi(); });
        server.on("/savemqtt", HTTP_POST, [this]() { handleSaveMqtt(); });
        server.on("/deletemqtt", HTTP_POST, [this]() { handleDeleteMqtt(); });
        server.on("/addquery", HTTP_POST, [this]() { handleAddQuery(); });
        server.on("/deletequery", HTTP_POST, [this]() { handleDeleteQuery(); });

        server.begin();

        Serial.println("Config Web Server Started");
    }
    else
    {
        Serial.println("AP failed to start");
    }
}

void APConfigHandler::end()
{
 server.stop();
 WiFi.softAPdisconnect(true);
 WiFi.mode(WIFI_STA);

 configsaved=false;

 Serial.println("AP MODE STOPPED");

}

String APConfigHandler::buildQueryListHtml()
{
    String html = "<h3>Current Queries</h3><table border='1' cellpadding='5'>";
    html += "<tr><th>#</th><th>Slave ID</th><th>FCode</th><th>Address</th><th>Delay</th><th></th></tr>";

    if(storage != nullptr)
    {
        String existing = storage->readfile("/query.txt");

        int start = 0;
        int index = 0;

        while(start < (int)existing.length())
        {
            int sep = existing.indexOf(';', start);
            String token;

            if(sep == -1)
            {
                token = existing.substring(start);
                start = existing.length();
            }
            else
            {
                token = existing.substring(start, sep);
                start = sep + 1;
            }

            if(token.length() > 0)
            {
                uint8_t slaveid = 0, fcode = 0;
                uint16_t address = 0;
                uint32_t delayv = 0;

                sscanf(token.c_str(), "%hhu,%hhu,%hu,%lu",
                       &slaveid, &fcode, &address, &delayv);

                html += "<tr>";
                html += "<td>" + String(index) + "</td>";
                html += "<td>" + String(slaveid) + "</td>";
                html += "<td>" + String(fcode) + "</td>";
                html += "<td>" + String(address) + "</td>";
                html += "<td>" + String(delayv) + "</td>";
                html += "<td><form action='/deletequery' method='POST' style='margin:0'>";
                html += "<input type='hidden' name='index' value='" + String(index) + "'>";
                html += "<input type='submit' value='Delete'>";
                html += "</form></td>";
                html += "</tr>";

                index++;
            }
        }
    }

    html += "</table>";
    return html;
}

String APConfigHandler::buildPage()
{
    String ssid = "";
    String wifipass = "";
    bool haswifi = false;

    String broker = "";
    String mqttuser = "";
    String mqttpass = "";
    bool hasmqtt = false;

    if(storage != nullptr)
    {
        haswifi = storage->readwifi(ssid, wifipass);
        hasmqtt = storage->readmqtt(broker, mqttuser, mqttpass);
    }

    String html = "<h1>VTMS Configuration</h1>";

    // ---------------- WiFi Section ----------------
    html += "<h3>WiFi Credentials</h3>";
    if(haswifi)
    {
        html += "<p>Saved SSID: " + ssid + "</p>";
    }
    else
    {
        html += "<p>No WiFi saved</p>";
    }

    html += "<form action='/savewifi' method='POST'>";
    html += "SSID:<br><input name='ssid' value='" + ssid + "'><br>";
    html += "Password:<br><input name='password' type='password'><br><br>";
    html += "<input type='submit' value='Save WiFi'>";
    html += "</form>";

    html += "<form action='/deletewifi' method='POST'>";
    html += "<input type='submit' value='Delete WiFi'>";
    html += "</form><br>";

    // ---------------- MQTT Section ----------------
    html += "<h3>MQTT Credentials</h3>";
    if(hasmqtt)
    {
        html += "<p>Saved Broker: " + broker + "</p>";
    }
    else
    {
        html += "<p>No MQTT saved</p>";
    }

    html += "<form action='/savemqtt' method='POST'>";
    html += "Broker IP:<br><input name='broker' value='" + broker + "'><br>";
    html += "MQTT User:<br><input name='mqttuser' value='" + mqttuser + "'><br>";
    html += "MQTT Password:<br><input name='mqttpassword' type='password'><br><br>";
    html += "<input type='submit' value='Save MQTT'>";
    html += "</form>";

    html += "<form action='/deletemqtt' method='POST'>";
    html += "<input type='submit' value='Delete MQTT'>";
    html += "</form><br>";

    // ---------------- Query Section ----------------
    html += buildQueryListHtml();

    html += "<h3>Add Query</h3>";
    html += "<form action='/addquery' method='POST'>";
    html += "Query (slaveid,fcode,address,delay):<br>";
    html += "<input name='query' placeholder='1,4,1036,15'><br><br>";
    html += "<input type='submit' value='Add Query'>";
    html += "</form>";

    return html;
}

void APConfigHandler::handleRoot()
{
    server.send(200, "text/html", buildPage());
}

void APConfigHandler::handleSaveWifi()
{
    String ssid = server.arg("ssid");
    String password = server.arg("password");

    if(storage != nullptr && ssid.length() > 0)
    {
        storage->savewifi(ssid, password);
        Serial.println("WiFi credentials saved");
        configsaved = true;
    }

    server.send(200, "text/html", "<p>WiFi saved. Rebooting...</p>");
}

void APConfigHandler::handleDeleteWifi()
{
    if(storage != nullptr)
    {
        storage->deletewifi();
        Serial.println("WiFi credentials deleted");
    }

    server.sendHeader("Location", "/");
    server.send(303);
}

void APConfigHandler::handleSaveMqtt()
{
    String broker = server.arg("broker");
    String mqttuser = server.arg("mqttuser");
    String mqttpassword = server.arg("mqttpassword");

    if(storage != nullptr && broker.length() > 0)
    {
        storage->savemqtt(broker, mqttuser, mqttpassword);
        Serial.println("MQTT credentials saved");
        configsaved = true;
    }

    server.send(200, "text/html", "<p>MQTT saved. Rebooting...</p>");
}

void APConfigHandler::handleDeleteMqtt()
{
    if(storage != nullptr)
    {
        storage->deletemqtt();
        Serial.println("MQTT credentials deleted");
    }

    server.sendHeader("Location", "/");
    server.send(303);
}

void APConfigHandler::handleAddQuery()
{
    String query = server.arg("query");

    if(storage != nullptr && query.length() > 0)
    {
        storage->appendquery(query);
        Serial.print("Query added: ");
        Serial.println(query);
    }

    server.sendHeader("Location", "/");
    server.send(303);
}

void APConfigHandler::handleDeleteQuery()
{
    String indexStr = server.arg("index");

    if(storage != nullptr && indexStr.length() > 0)
    {
        int index = indexStr.toInt();
        storage->deletequeryindex(index);
        Serial.print("Query deleted at index: ");
        Serial.println(index);
    }

    server.sendHeader("Location", "/");
    server.send(303);
}

void APConfigHandler::task()
{
    server.handleClient();
}

bool APConfigHandler::isConfigSaved()
{
    return configsaved;
}