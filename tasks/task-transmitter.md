# UART Labor – Protokoll
```
   Name: Simon Glösl 

  Datum: 14.11.2025

 Gruppe: [X] Transmitter / [ ] Receiver / [ ] Measurement
```

## 1. Aufgabenstellung
Implementiere einen UART-Sender anhand des ATMega2560 Datenblatts.
Sende periodisch Bytes oder Zeichen (z. B. alle 100–300 ms).
Dokumentiere die Vorgehensweise sowie die Ergebnisse.


## 2. Kurzbeschreibung der eigenen Lösung
_(3–5 Sätze: Was wurde implementiert? Welche Bytes wurden gesendet?)_


## 3. Quellcode

uart.cpp
```cpp
#include "uart/uart.h"
#include <avr/io.h>
#include <util/delay.h>
#include "LiquidCrystalDisplay.h"

namespace uart {

  void init()
  {
    /*
    LCD::display.init();
    LCD::display.setBacklight(50);
    LCD::display.setCursor(0,0);
    LCD::display.clear();
    LCD::display.print("Test");
    */
    DDRF = 0xFF;
    //Baud Rate
    unsigned int ubrr = 103;
    UBRR0H = (unsigned char)(ubrr>>8);
    UBRR0L = (unsigned char)ubrr;
    /* Enable receiver and transmitter */
    UCSR0B = (1<<RXEN0)|(1<<TXEN0);
    /* Set frame format: 8data, 2stop bit */
    UCSR0C = (1<<USBS0)|(3<<UCSZ00);

    PORTF = 0xFF;
    _delay_ms(500);
    PORTF = 0x00;
    _delay_ms(500);
  }

  void send(uint8_t data)
  {
    PORTF = 0x0F;
    _delay_ms(500);
    PORTF = 0x00;
    _delay_ms(500);

    /* Wait for empty transmit buffer */
    while ( !( UCSR0A & (1<<UDRE0)) )
    ;
    /* Put data into buffer, sends the data */
    UDR0 = data;

    
    PORTF = 0xFF;
    _delay_ms(500);
    PORTF = 0x00;
  }

  uint8_t receive()
  {
    // TODO: Implement
  }
}
```
main.cpp
```cpp
#include "uart/uart.h"
#include <stdint.h>
#include <util/delay.h>
#include "LiquidCrystalDisplay.h"

/*
void setup()
{
  LCD::display.init();
  LCD::display.setBacklight(50);
  LCD::display.setCursor(0,0);
  LCD::display.clear();
  LCD::display.print("Test");
}*/
int main()
{
  uart::init();
  //LCD::display.print("Initated");
  while(1)
  {
    // examples:
    //LCD::display.clear();
    //LCD::display.print("Sending");
    uart::send('H');
    uart::send('o');
    uart::send('g');
    uart::send(' ');
    uart::send('R');
    uart::send('i');
    uart::send('d');
    uart::send('e');
    uart::send('r');
    uart::send('#');
    //LCD::display.clear();
    //LCD::display.print("Printed");
    // uint8_t data = uart::receive();
    _delay_ms(200);
  }
  return 0;
}

```

## 4. Gesendete Daten
 - Gesendetes Byte 1: `__________`
 - Gesendetes Byte 2: `__________`

Erklärung, warum diese gewählt wurden: `___________________________`

## 5. Funktionstest
Wurde das Byte beim Empfänger korrekt empfangen? `[ ]` Ja `[ ]` Nein
Tests mit verschiedenen Bytes durchgeführt? `[ ]` Ja `[ ]` Nein
Probleme / Beobachtungen: `_______________________________________`

## 6. Erkenntnisse
(4–6 Bullet Points)

## 7. Zusammenfassung
(3–5 Sätze: Was habe ich technisch gelernt?)
