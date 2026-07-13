#ifndef CONFIG_H
#define CONFIG_H

#define MAX_QUERIES 520

struct querydata
{
    uint8_t slaveid;
    uint8_t fcode;
    uint16_t address;
    uint32_t delay;

    uint16_t value;
    bool valid;
    unsigned long lastread;
};

#endif