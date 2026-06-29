#include "modbus.h"
#include "mqtt.h"

#define RX_PIN     13
#define TX_PIN     15
#define DE_RE_PIN  16
ModbusHandler modbus(RX_PIN, TX_PIN);
RegisterData registers[]=
{
    {"rad1",1036,0},
     {"rad2",1038,0},
      {"rad3",1040,0},
      {"axl2",2058,0},
    //    {"rad5",2060,0},
};
const uint8_t registercount=sizeof(registers)/sizeof(registers[0]);
MQTTHandler mqtt{
    // "DESKTOP-1U7G15",
    // "20022002",
    "LUCKY",
    "12345678",
    "192.168.1.231",
//    "13.206.135.248",
    "Sarayu",
    "IOTteam@123",
    "vtms/2058"
};

void setup()
{
    Serial.begin(115200);
    delay(1000);
    modbus.begin(DE_RE_PIN);
    modbus.setRegisters(registers, registercount);
     mqtt.begin();
    Serial.println("Modbus Started");
}
// void loop()
// {
//     static unsigned long lastRead = 0;

//     modbus.task();
//     mqtt.task();
//     if (millis() - lastRead >= 10000)
//     {
//         lastRead = millis();
//         Serial.println("---------------");
//     Serial.println("MODBUS QUERY");
//     Serial.println("Slave ID : 1");
//     //Serial.println("Register : 2058");

//         modbus.readAllRegisters(1);//slave id 
//     }
//   if (modbus.isDataReady())
// {
//     Serial.print("Register all  5 register  = ");

//     RegisterData* regs = modbus.getRegisters();

//     for(uint8_t i=0;i<modbus.getRegisterCount();i++)
//     {
//         Serial.print(regs[i].name);
//         Serial.print("=");
//         Serial.println(regs[i].value);
//     }

//     modbus.clearDataReady();   // IMPORTANT
// }
// }
void loop()
{
    static unsigned long lastcycle = 0;
static unsigned long lastPublish = 0;

    modbus.task();
    mqtt.task();

    if(millis() - lastRead >= mqtt.getPublishDelay())
    {
        lastRead = millis();

        Serial.println("---------------");
        Serial.println("MODBUS QUERY");
        Serial.println("Slave ID : 1");

        modbus.readAllRegisters(1);
        mqtt.publishvalues(1,modbus.getRegisters(),modbus.getRegisterCount());
        RegisterData* regs = modbus.getRegisters();

        Serial.println("---------------");

        for(uint8_t i = 0; i < modbus.getRegisterCount(); i++)
        {
            Serial.print(regs[i].name);
            Serial.print(" = ");
            Serial.println(regs[i].value);
        }

        Serial.println("------------------------------");
    }
}