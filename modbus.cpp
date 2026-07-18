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

   value=0;
   lastaddress=0;
   dataready=false; 
   success=false;
}

// Initialize RS485 and Modbus
void ModbusHandler::begin(int deRePin)
{
  rs485.begin(9600);
  mb.begin(&rs485,deRePin);
  mb.master();
  gvalue=&value;
  gdataready=&dataready;gsuccess=&success;
}


// Run Modbus tasks
void ModbusHandler::task()
{
    mb.task();
}

// Read Modbus register
// Read Modbus register

 bool ModbusHandler::readRegister(uint8_t slaveId, uint16_t regaddress)
 {
    dataready=false;
    success=false;

    lastaddress=regaddress;

    Serial.println("---------------------");
    Serial.print("read register: ");
    Serial.println(regaddress);
    
      requestTime = millis();  
    bool status=mb.readIreg(slaveId, regaddress,&value,1,cb );
    Serial.print("read reg () returned : ");
    Serial.println(status);

    return status;
 }


// // Return register value
uint16_t ModbusHandler::getValue()
{
    return value;
}
uint16_t ModbusHandler::getAddress()
{
    return lastaddress;
}
bool ModbusHandler::isSuccess()
{
    return success;
}
 
void ModbusHandler::clearDataReady()
{
    dataready = false;
}
// Check data ready status
bool ModbusHandler::isDataReady()
{
    return dataready;
}
