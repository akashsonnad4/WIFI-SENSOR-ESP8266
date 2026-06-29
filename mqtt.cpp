#include "mqtt.h"

MQTTHandler* gMqtt = nullptr;

void mqttcallback(char* topic,byte* payload,unsigned int length)
{
 char msg[20];
 memcpy(msg,payload,length);
 msg[length]="\0";
 
 serial.print("topic received: ");
 serial.println(topic);
 serial.print("messege received: ");
 serial.println(msg);

 if (strcmp(topic,"vtms/delay")==0)
 {
  uint32_t delaysec=atoi(msg);
  if(delay>0)
  {
    gmqtt->publishdelay=delaysec*1000;
    serial.print("publish delay change to: ");
     serial.println(gmqtt->publishdelay);
  }
 }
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
   gMqtt = this;  
}
void MQTTHandler :: begin()
{
  WiFi.begin(ssid,password);
  Serial.print("ESP IP = ");
Serial.println(WiFi.localIP());
Serial.print("Broker = ");
Serial.println(broker);
  Serial.print("connecting wifi");
  
  while(WiFi.status()!=WL_CONNECTED){
    delay(1000);
    Serial.print("...");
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
  client.setCallback(mqttcallback);
  }
  void MQTTHandler :: reconnect(){
   if(!client.connected())
{
    Serial.print("connecting mqtt....");

    if(client.connect("ESP8266_D1",mqttuser,mqttpassword))
    {
        Serial.println("mqtt connection established...");
        client.subscribe("vtms/delay");
         serial.println("subscribe: vtms/delay");
     }
    else
    {
        Serial.print("failed, rc=");
        Serial.println(client.state());
    }
   }
  }
  void MQTTHandler::task()
  {
    if(!client.connected())
    {
      reconnect();
    }
    client.loop();
  }
  void MQTTHandler::publishvalues(uint8_t slaveid,RegisterData* regs,uint8_t registercount)
  {
    // char msg[200]
    char msg[200]="";//this prevent the buffer
    sprintf(msg,"slaveid=%d",slaveid);
    for (uint8_t i=0;i<registercount;i++)
    {
      // char temp[50];
      // sprintf(temp,",%s=%u",regs[i].name,regs[i].value);
      // strcat(msg,temp);
      char topicname[50];
       char valuestr[20];
       sprintf(topicname,"vtms:%s",regs[i].name);//this will became the topic vtms:rad1
      // sprintf(topicname,"vtms/%s",regs[i].name);//this line will segrate the topics under #
       sprintf(valuestr,"%u",regs[i].value);
       client.publish(topicname,valuestr);
       Serial.print("Published ");
        Serial.print(topicname);
        Serial.print(" = ");
        Serial.println(valuestr);

    }
    // client.publish(topic,msg);
    // Serial.print("published");
    // Serial.println(msg);
}
uint21_t MQTTHandler::getPublishDelay()
{
  return publishdelay();
}
