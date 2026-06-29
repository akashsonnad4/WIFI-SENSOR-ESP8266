#ifndef MODBUS_H
#define MODBUS_H

#include <SoftwareSerial.h>    // SoftwareSerial library for RS485 communication
#include <ModbusRTU.h>         // ModbusRTU library for Modbus master communication

struct RegisterData
{
    const char* name;      // Parameter name (rad1, rad2, etc.)
    uint16_t address;      // Modbus register address
    uint16_t value;        // Latest value read
};

// private -> Accessible only inside the class
// public  -> Accessible from outside the class

class ModbusHandler
{
private:

    SoftwareSerial rs485;          // RS485 SoftwareSerial object
    ModbusRTU mb;                  // Modbus master object

    RegisterData* registers;       // Pointer to register array
    uint8_t registercount;         // Number of registers

    uint16_t value;                // Temporary register value
    bool dataready;                // True when Modbus data is received
     bool success;
public:

    ModbusHandler(int rxPin, int txPin);                      // Constructor

    void begin(int deRePin);                                 // Initialize RS485 and Modbus

    void task();                                             // Execute Modbus background tasks

    bool readRegister(uint8_t slaveId, uint16_t regAddress);    // Read one register

    void setRegisters(RegisterData* regs,uint8_t count);    // Store register array

    bool readAllRegisters(uint8_t slaveId);                  // Read all configured registers

    RegisterData* getRegisters();                            // Return register array

    uint8_t getRegisterCount();                              // Return number of registers
     void clearDataReady();
    bool isDataReady();                                      // Check if new data is available
};

#endif