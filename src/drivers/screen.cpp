/*Source for running the PCD8544 display and all it's functions*/

#include "screen.h"
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_PCD8544.h>
#include <config.h>


//Putting the dispay on the SPI bus
Adafruit_PCD8544 screen = Adafruit_PCD8544(DisDC, DisChipSelect, DisReset);

void Display::Init()
{
    screen.begin();
    screen.setContrast(DisContrast);
    screen.setRotation(DisRotation);
    pinMode(DisBackLight, OUTPUT);
    SetBackLight(true);
    screen.clearDisplay();
    screen.display();
}

void Display::RenderDisplay (float speed_mph, float distance_mi, uint8_t mode)
{
    screen.clearDisplay();
    screen.setCursor(0, 0);
    switch (mode) {
      case MODE_SPEED:
        screen.setTextSize(1);
        screen.print("Speed");
        screen.setCursor(10, 10);
        screen.setTextSize(3);
        screen.print(speed_mph, 1);
      break;

      case MODE_TRIP:
        screen.setTextSize(1);
        screen.print("Trip: ");
        screen.print(distance_mi, 2);
      break;

      case MODE_SETUP:
        screen.setTextSize(1);
        screen.print("Setup");
      break;
    }
    screen.display();
}

void Display::ImageFull (const uint8_t *bit_map)
{
    screen.clearDisplay();
    screen.drawXBitmap(0, 0, bit_map, Dis_width, Dis_height, BLACK);
    screen.display(); // show splashscreen
}

void Display::SetBackLight (bool back_light)
{
    //flips the value only when Dis_invert is true
    digitalWrite(DisBackLight, back_light != Dis_invert);
}

void Display::Clear()
{
    screen.clearDisplay();   // wipes the buffer in memory
    screen.display();        // pushes the blank buffer to the LCD
}