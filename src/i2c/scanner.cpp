#include "i2c/scanner.h"

#include <avr/io.h>

namespace i2c
{
    #define STATE_START 0x08
    #define STATE_ACK 0x18
    #define STATE_NACK 0x20

    #define WRITE 0x00
    #define READ 0x01

    void init(uint32_t scl)
    {
        // prescaler
        TWSR &= ~(1 << TWPS1);
        TWSR &= ~(1 << TWPS0);
        // clock
        uint32_t twbr = ((F_CPU / scl) - 16) / 2;
        if (twbr > 255) twbr = 255;
        TWBR = twbr;
        // enable
        TWCR |= (1 << TWEN);
    }

    uint8_t start()
    {
        TWCR = (1<<TWINT)|(1<<TWSTA)|(1<<TWEN);
        while (!(TWCR & (1<<TWINT)));
        uint8_t status = (TWSR & 0xF8);
        return status;
    }

    void stop()
    {
        TWCR = (1<<TWINT)|(1<<TWEN)|(1<<TWSTO);
    }

    uint8_t send(uint8_t data)
    {
        TWDR = data;
        TWCR = (1<<TWINT) | (1<<TWEN);
        while (!(TWCR & (1<<TWINT)));
        uint8_t status = (TWSR & 0xF8);
        return status;
    }

    bool probe(uint8_t addr)
    {
        uint8_t status = start();
        if (status != STATE_START)
        {
            stop();
            return false;
        }

        status = send( (addr << 1) | WRITE );
        bool ack = (status == STATE_ACK);

        stop();

        return ack;
    }
}