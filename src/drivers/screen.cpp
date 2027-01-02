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
    SetBackLight(false);
    screen.clearDisplay();
    screen.display();
}

void Display::RenderDisplay (float speed_mph, float distance_mi, uint8_t mode)
{
    
    screen.clearDisplay();

    //separating out whole and tenths
    float clamped = (speed_mph < 0.0f) ? 0.0f : speed_mph;
    uint32_t tenths_total = (uint32_t)lroundf(clamped * 10.0f);

    uint16_t whole = tenths_total / 10;   // e.g. 12 for 12.3
    uint8_t  tenths = tenths_total % 10; // e.g. 3  for 12.3

    screen.setCursor(0, 0);
    switch (mode) {
      case MODE_SPEED:
        
        //Set some things
        screen.setTextColor(BLACK, WHITE);
        
        //top line
        screen.setTextSize(1);
        screen.setCursor(0, 0);
        screen.print("Speed");

        //middle line
        screen.setCursor(16, 8);
        screen.setTextSize(3);
        screen.printf("%02d",whole);
        
        screen.setTextSize(2);
        screen.setCursor((screen.getCursorX()-2), (screen.getCursorY()+8)); // nudge Y to match visual baseline
        screen.print('.');
        screen.print(tenths);

        //bottom line
        screen.setCursor(0,35);
        screen.setTextSize(1);
        screen.print("Trip:");
        screen.print(distance_mi,2);
      break;

      case MODE_TRIP:
        //Set some things
        screen.setTextColor(BLACK, WHITE);
        
        //top line
        screen.setTextSize(1);
        screen.setCursor(0, 0);
        screen.print("Speed");

        //middle line
        screen.setCursor(16, 8);
        screen.setTextSize(3);
        screen.printf("%02d",whole);
        
        screen.setTextSize(2);
        screen.setCursor((screen.getCursorX()-2), (screen.getCursorY()+8)); // nudge Y to match visual baseline
        screen.print('.');
        screen.print(tenths);

        //bottom line
        screen.setTextColor(WHITE,BLACK); //invert color for indication
        screen.setCursor(0,35);
        screen.setTextSize(1);
        screen.print("Trip:");
        screen.print(distance_mi,2);
      break;

      case MODE_SETUP:

        //Set some things
        screen.setTextColor(BLACK, WHITE);

        screen.setTextSize(1);
        screen.println("Setup");
        screen.print("Sleep?");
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