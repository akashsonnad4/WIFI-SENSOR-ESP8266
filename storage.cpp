#include "Storage.h"

bool Storage::begin()
{
  if (!LittleFS.begin())
  {
    Serial.println("LittleFS mount failed, formatting...");
    LittleFS.format();
    return LittleFS.begin();
  }
  return true;
}

bool Storage::savefile(String filename,String data)
{
  Serial.printf("[SAVEFILE START] Heap = %u\n",
              ESP.getFreeHeap());

Serial.printf("Data Length = %u\n",
              data.length());
  File file=LittleFS.open(filename,"w");

  if(!file)
  return false;
  
  file.print(data);

  file.close();

  return true;

}

String Storage::readfile(String filename)
{
  Serial.printf("[READFILE START] Heap = %u\n",
              ESP.getFreeHeap());
  File file=LittleFS.open(filename,"r");

  if(!file)
  return "";

  String data=file.readString();
  Serial.printf("[READFILE AFTER READ] Heap = %u\n",
              ESP.getFreeHeap());

Serial.printf("File Size = %u\n",
              data.length());
  file.close();

  return data;
}

bool Storage::savewifi(String ssid, String password)
{
  String data=ssid+"\n"+password;
  return savefile("/wifi.txt",data);
}
bool Storage::readwifi(String &ssid,String &password)
{
  String data=readfile("/wifi.txt");
  if(data.length()==0)
  {
    return false;
  }
  int pos=data.indexOf('\n');

  if (pos==-1)
  {
    return false;
  }

  ssid =data.substring(0,pos);
  password=data.substring(pos+1);

  return true;

}
bool Storage::savemqtt(String broker, String mqttuser, String mqttpassword)
{
  String data = broker + "\n" + mqttuser + "\n" + mqttpassword;
  return savefile("/mqtt.txt", data);
}

bool Storage::readmqtt(String &broker, String &mqttuser, String &mqttpassword)
{
  String data = readfile("/mqtt.txt");
  if(data.length() == 0)
  {
    return false;
  }

  int pos1 = data.indexOf('\n');
  if(pos1 == -1)
  {
    return false;
  }

  int pos2 = data.indexOf('\n', pos1 + 1);
  if(pos2 == -1)
  {
    return false;
  }

  broker       = data.substring(0, pos1);
  mqttuser     = data.substring(pos1 + 1, pos2);
  mqttpassword = data.substring(pos2 + 1);

  return true;
}

bool Storage::deletewifi()
{
  return LittleFS.remove("/wifi.txt");
}
bool Storage::deletemqtt()
{
  return LittleFS.remove("/mqtt.txt");
}

bool Storage::appendquery(String query)
{
  String existing = readfile("/query.txt");

  if(existing.length() == 0)
  {
    return savefile("/query.txt", query);
  }
  else
  {
    return savefile("/query.txt", existing + ";" + query);
  }
}

bool Storage::deletequeryindex(int index)
{
  String existing = readfile("/query.txt");

  if(existing.length() == 0)
  {
    return false;
  }

  String result = "";
  int start = 0;
  int currentIndex = 0;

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

    if(currentIndex != index && token.length() > 0)
    {
      if(result.length() > 0) result += ";";
      result += token;
    }

    currentIndex++;
  }

  return savefile("/query.txt", result);
}

bool Storage::clearqueries()
{
  return LittleFS.remove("/query.txt");
}

// bool Storage::appendquery(String query)
// {
//   String existing=readfile("/query text");
  
//   if(existing.length()==0)
//   {
//     return savefile("/query.txt",query);
//   }
//   else
//   {
//     return savefile("/query.text",existing + ";" + query);
//   }
// }

// bool Storage::deletequeryindex(int index) 
// {
//   String existing=readfile("/query text");

//   if(existing.length()==0)
//  {
//   return false;
//  }

//  String result="";
//  int start=0;
//  int currentindex=0;
 
//  while(start<int(existing).length())
//  {
//   int sep=existing.indexof(';',start);
//   String token;

//   start=existing.length();
//   if(sep==-1)
//   {

//     token = existing.substring();
//     start=existing.lengh();
//   }
//   else
//   {
//     token=existing.substring(start, sep);
//     start=sep+1;
//   }

//   if(currentindex!=index &&token.length()>0)
//   {
//     if(result.length()>0)
//     result +=token;

//   }
//   currentindex++;
//  }
//  return savefile("/query.text",result);

// }

// bool Storage::clearqueries()
// {
//   return LittleFS.remove("/query.text");
// }


