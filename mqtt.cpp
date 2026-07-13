#include "mqtt.h"

MQTTHandler* gmqtt = nullptr;

void mqttcallback(char* topic,byte* payload,unsigned int length)
{
 char msg[300];
 if(length >= sizeof(msg))
{
    length = sizeof(msg)-1;
}
 memcpy(msg,payload,length);
 msg[length]='\0';
 
 Serial.print("topic received: ");
 
 Serial.println(topic);
 
 Serial.print("messege received: ");
 
 Serial.println(msg);

 if (strcmp(topic,"vtms/delay")==0)
 {
  uint32_t delaysec=atoi(msg);
  if(delaysec>0)
  {
    gmqtt->pubdelay=delaysec*1000;
        Serial.print("publish delay change to: ");
     
     Serial.println(gmqtt->pubdelay);
  }
 }

  if(strcmp(topic,"vtms/query")==0)
  {
     if(length == 0)
    {
        // this is the echo of our own retained-clear publish, not a real command — ignore it
        Serial.println("Ignoring empty query message (echo of retained clear)");
    }
    else
    {
        gmqtt->storage.savefile("/query.txt",msg);
        Serial.println("query saved");

        gmqtt->parsequery(msg);
        gmqtt->newconfig=true;

        gmqtt->clearRetained("vtms/query");
    }
  }

}

void MQTTHandler::parsequery(char *msg)
{
  querycount = 0;

  char* token = strtok(msg, ";");

  while(token != NULL && querycount < MAX_QUERIES)
  {
    uint8_t slaveid = 0, fcode = 0;
    uint16_t startaddr = 0, endaddr = 0;
    uint32_t delayv = 0;

    // RANGE format: slaveid,fcode,startaddr,endaddr,delay
    int n = sscanf(token, "%hhu,%hhu,%hu,%hu,%lu",
                   &slaveid, &fcode, &startaddr, &endaddr, &delayv);

    if(n == 5)
    {
        for(uint16_t addr = startaddr; addr <= endaddr && querycount < MAX_QUERIES; addr++)
        {
            querydata* q = &queries[querycount];
            q->slaveid = slaveid;
            q->fcode   = fcode;
            q->address = addr;
            q->delay   = delayv;
            q->value   = 0;
            q->valid   = false;
            q->lastread = 0;
            querycount++;
        }
    }
    else
    {
        // SINGLE format: slaveid,fcode,address,delay (still works as before)
        uint16_t address = 0;
        n = sscanf(token, "%hhu,%hhu,%hu,%lu", &slaveid, &fcode, &address, &delayv);

        if(n == 4)
        {
            querydata* q = &queries[querycount];
            q->slaveid = slaveid;
            q->fcode   = fcode;
            q->address = address;
            q->delay   = delayv;
            q->value   = 0;
            q->valid   = false;
            q->lastread = 0;
            querycount++;
        }
    }

    token = strtok(NULL, ";");
  }

  Serial.print("number of queries= ");
  Serial.println(querycount);
}


MQTTHandler::MQTTHandler(const char* ssid,
                          const char* password,
                          const char* broker,
                          const char* mqttuser,
                          const char* mqttpassword,
                          const char* topic)
                          :client(espclient)
{
  this->ssid = ssid;
  this->password = password;
  this->broker = broker;
  this->mqttuser = mqttuser;
  this->mqttpassword = mqttpassword;
  this->topic = topic;
   gmqtt = this;  
}

void MQTTHandler :: begin()
{
  storage.begin();
  WiFi.mode(WIFI_STA);
    
  WiFi.begin(ssid,password);
  
  Serial.print("ESP IP = ");

  Serial.println(WiFi.localIP());

  Serial.print("Broker = ");

  Serial.println(broker);
  
  Serial.print("connecting wifi");
  
  unsigned long wifistart=millis();

  while(WiFi.status()!=WL_CONNECTED){
    delay(1000);
    
    Serial.print(".");

    if(millis()-wifistart>15000)
    {
      Serial.println();
      Serial.println("wifi timeout");
      return;
    }
  }
  
  Serial.println();
  
  Serial.println("connected");
  
  Serial.print("ESP IP = ");

Serial.println(WiFi.localIP());

Serial.print("Gateway = ");

Serial.println(WiFi.gatewayIP());

Serial.print("Broker = ");

Serial.println(broker);
  client.setServer(broker,1883);
  client.setBufferSize(1024);
  client.setCallback(mqttcallback);
  }

void MQTTHandler::clearRetained(const char* topic)
{
    if(client.connected())
    {
        client.publish(topic, "", true);

        Serial.print("Cleared retained message: ");
        Serial.println(topic);
    }
}

  void MQTTHandler :: reconnect(){
   if(!client.connected())
{
    
    Serial.print("connecting mqtt....");

    if(client.connect("ESP8266_D1",mqttuser,mqttpassword))
    {
        
        Serial.println("mqtt connection established...");
        client.subscribe("vtms/delay");
         client.subscribe("vtms/query");
         
         Serial.println("subscribe: vtms/delay");
         Serial.println("subscribe: vtms/query");
     }
    else
    {
        
        Serial.print("failed, rc=");
        
        Serial.println(client.state());
    }
   }
  }

  void MQTTHandler :: wifireconnect()
  {
  if(WiFi.status()!=WL_CONNECTED)
  {
         Serial.println("wifi lost");
          WiFi.disconnect(true);
              delay(1000);

              WiFi.mode(WIFI_STA);
              WiFi.begin(ssid,password);
            unsigned long start= millis();

    while(WiFi.status()!= WL_CONNECTED && millis()-start<15000)
    {
      delay(500);
      Serial.print(".");
    }

    if(WiFi.status()==WL_CONNECTED)
    {
      Serial.println();
      Serial.println("wifi connected");

      Serial.print("ESP IP= ");
      Serial.println(WiFi.localIP());
    }
  }

  }

  void MQTTHandler::task()
{
    wifireconnect();

    if(WiFi.status() == WL_CONNECTED)
    {
        if(!client.connected())
        {
            unsigned long now = millis();
            if(now - lastReconnectAttempt >= 5000)
            {
                lastReconnectAttempt = now;
                reconnect();
            }
        }
        client.loop();
    }
}
//   void MQTTHandler::publishvalues(uint8_t slaveid,RegisterData* regs,uint8_t registercount)
//   {
//     // char msg[200]
//     char msg[200]="";//this prevent the buffer
//     sprintf(msg,"slaveid=%d",slaveid);
//     for (uint8_t i=0;i<registercount;i++)
//     {
//       // char temp[50];
//       // sprintf(temp,",%s=%u",regs[i].name,regs[i].value);
//       // strcat(msg,temp);
//       char topicname[50];
//        char valuestr[20];
//        sprintf(topicname,"vtms:%s",regs[i].name);//this will became the topic vtms:rad1
//       // sprintf(topicname,"vtms/%s",regs[i].name);//this line will segrate the topics under #
//        sprintf(valuestr,"%u",regs[i].value);
//        client.publish(topicname,valuestr);
       
//        Serial.print("Published ");
        
//         Serial.print(topicname);
        
//         Serial.print(" = ");
        
//         Serial.println(valuestr);

//     }
//     // client.publish(topic,msg);
//     // 
//     Serial.print("published");
//     // 
//     Serial.println(msg);
// }
void MQTTHandler::publishValue(querydata* q)
{
    char payload[200];

    sprintf(payload,
            "{\"slaveid\":%u,\"fcode\":%u,\"address\":%u,\"delay\":%lu,\"value\":%u}",
            q->slaveid,
            q->fcode,
            q->address,
            q->delay,
            q->value);

    client.publish("vtms/data", payload);

    Serial.print("Published : ");
    Serial.println(payload);
}
uint32_t MQTTHandler::getpublishdelay()
{
  return pubdelay;
}
void MQTTHandler::disconnect()
{
    if(client.connected())
    {
        client.disconnect();
        Serial.println("MQTT client disconnected");
    }
}