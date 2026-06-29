  #include "modbus.h"

// Global pointers
static uint16_t *gvalue;
static bool *gdataready;

// Callback function
// bool cb(Modbus::ResultCode event, uint16_t, void*)
// {
//   if(event ==  Modbus::EX_SUCCESS)
//   {
//     *gdataready=true;
//   }
//     return true;
// }
static bool *gsuccess;

bool cb(Modbus::ResultCode event, uint16_t, void*)
{
    Serial.print("Callback Event = ");
    Serial.println((int)event);

    if(event == Modbus::EX_SUCCESS)
    {
        Serial.println("SUCCESS");
        *gsuccess = true;
    }
    else
    {
        Serial.println("FAILED");
        *gsuccess = false;
    }

    *gdataready = true;

    return true;
}
// Constructor
ModbusHandler::ModbusHandler(int rxPin, int txPin)
    : rs485(rxPin, txPin)
{
  registers = nullptr;
  registercount = 0;
   value=0;
   dataready=false; 
   success=false;
}

// Initialize RS485 and Modbus
void ModbusHandler::begin(int deRePin)
{
  rs485.begin(115200);
  mb.begin(&rs485,deRePin);
  mb.master();
  gvalue=&value;
  gdataready=&dataready;gsuccess=&success;
}
void ModbusHandler::setRegisters(RegisterData* regs,uint8_t count)
{
  registers=regs;
  registercount=count;
}

// Run Modbus tasks
void ModbusHandler::task()
{
    mb.task();
}

// Read Modbus register
// Read Modbus register
bool ModbusHandler::readRegister(uint8_t slaveid,
                                 uint16_t regaddress)
{
    dataready = false;
    success = false;

    Serial.println("-------------------");
    Serial.print("Reading Register : ");
    Serial.println(regaddress);

    bool status = mb.readIreg(
        slaveid,
        regaddress,
        &value,
        1,
        cb);

    Serial.print("readIreg() returned : ");
    Serial.println(status);

    return status;
}

bool ModbusHandler::readAllRegisters(uint8_t slaveId)
{
    if(registers == nullptr)
        return false;

    for(uint8_t i = 0; i < registercount; i++)
    {
        if(!readRegister(slaveId, registers[i].address))
        {
            Serial.println("QUERY START FAILED");
            continue;
        }

        unsigned long startTime = millis();

        while(!dataready)
        {
            task();
            yield();

            if(millis() - startTime > 3000)
            {
                Serial.println("TIMEOUT WAITING FOR RESPONSE");
                break;
            }
        }

        if(success)
        {
            registers[i].value = value;

            Serial.print("Stored ");
            Serial.print(registers[i].name);
            Serial.print(" = ");
            Serial.println(registers[i].value);
        }
        else
        {
            Serial.print("FAILED REGISTER : ");
            Serial.println(registers[i].address);
        }

        delay(200);
    }

    dataready = true;

    return true;
}
RegisterData* ModbusHandler::getRegisters()
{
    return registers;
}
uint8_t ModbusHandler::getRegisterCount()
{
    return registercount;
}
// // Return register value
// uint16_t ModbusHandler::getValue()
// {
//     return value;
// }
void ModbusHandler::clearDataReady()
{
    dataready = false;
}
// Check data ready status
bool ModbusHandler::isDataReady()
{
    return dataready;
}
