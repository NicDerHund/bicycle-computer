

#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_PCD8544.h>
#include <config.h>
#include "Ayu.xbm"

//Putting the dispay on the SPI bus
Adafruit_PCD8544 display = Adafruit_PCD8544(DataClock, DisChipSelect, DisReset);

void setup()   {
  display.begin();
  display.setContrast(DisContrast);
  display.setRotation(DisRotation);
  display.clearDisplay();
  display.display();
  delay(500);
  display.drawXBitmap(0, 0, Ayu_bits, Ayu_width, Ayu_height, BLACK);
  display.display(); // show splashscreen
  delay(2000);
  //display.clearDisplay();   // clears the screen and buffer
  //display.display();
}


void loop() {
  
}