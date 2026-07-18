#ifndef MODBUS_H
#define MODBUS_H

#include <SoftwareSerial.h>
#include <ModbusRTU.h>

class ModbusHandler
{
private:

    SoftwareSerial rs485;      // RS485 SoftwareSerial object
    ModbusRTU mb;              // Modbus master object

    uint16_t value;            // Latest Modbus value
    uint16_t lastaddress;      // Last requested register address

    bool dataready;            // Response received
    bool success;              // Response status
     unsigned long requestTime;

public:
     bool isTimeout(uint32_t timeoutMs);
    ModbusHandler(int rxPin, int txPin);

    void begin(int deRePin);

    void task();

    bool readRegister(uint8_t slaveId,
                      uint16_t regaddress);

    uint16_t getValue();

    uint16_t getAddress();

    bool isSuccess();

    bool isDataReady();

    void clearDataReady();
};

#endif