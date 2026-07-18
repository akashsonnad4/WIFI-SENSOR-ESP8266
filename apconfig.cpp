#include "apconfig.h"

APConfigHandler::APConfigHandler()
{
    storage = nullptr;
   
    configsaved = false;
}

void APConfigHandler::attach(Storage* s)
{
    storage = s;
}

void APConfigHandler::begin()
{
    configsaved = false;

    WiFi.mode(WIFI_AP);

    bool status = WiFi.softAP("vtms config","12345678");

    if(status)
    {
        Serial.println("----------AP CONFIG STARTED------------");
        Serial.print("AP IP: ");
        Serial.println(WiFi.softAPIP());

        server.on("/", HTTP_GET, [this]() { handleRoot(); });
        server.on("/savewifi", HTTP_POST, [this]() { handleSaveWifi(); });
        server.on("/deletewifi", HTTP_POST, [this]() { handleDeleteWifi(); });
       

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


String APConfigHandler::buildPage()
{
    String ssid = "";
    String wifipass = "";
    bool haswifi = false;

    if(storage != nullptr)
    {
        haswifi = storage->readwifi(ssid, wifipass);
    }

    String html = "<h1>VTMS Configuration</h1>";

    html += "<h3>WiFi Credentials</h3>";

    if(haswifi)
    {
        html += "<p>Saved SSID : " + ssid + "</p>";
    }
    else
    {
        html += "<p>No WiFi Saved</p>";
    }

    html += "<form action='/savewifi' method='POST'>";

    html += "SSID:<br>";
    html += "<input name='ssid' value='" + ssid + "'><br>";

    html += "Password:<br>";
    html += "<input name='password' type='password'><br><br>";

    html += "<input type='submit' value='Save WiFi'>";

    html += "</form>";

    html += "<br>";

    html += "<form action='/deletewifi' method='POST'>";
    html += "<input type='submit' value='Delete WiFi'>";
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



void APConfigHandler::task()
{
    server.handleClient();
}

bool APConfigHandler::isConfigSaved()
{
    return configsaved;
}