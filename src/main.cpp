#include <config.h>
#include <cstdint>
#include "Arduino.h"
#include "splash/Ayu.xbm"
#include "driver/gpio.h"
#include "esp32-hal-gpio.h"
#include "esp32-hal.h"
#include "esp_attr.h"
#include "esp_sleep.h"
#include "hal/gpio_types.h"
#include "soc/gpio_num.h"
#include "drivers/screen.h"


//setting objects (only took 10 years to learn)
Display lcd;

volatile uint32_t LastPulse_us = 0;
volatile uint32_t PulseDelta_us = 0;
volatile bool     NewPulse = false;
volatile uint8_t  BtnMask = 0;

uint32_t LastActivity_ms = 0;
bool StayAwake = false;

uint32_t LastDisplay_ms = 0;
uint8_t UImode = 0;
float Speed_mph = 0.0f;
float Trip_mi = 0.00f;

uint8_t BtnHeld =  0;
bool LightState = false;

// one press = one event, including bounce on release
uint8_t debounce(uint8_t mask, uint32_t now) {
  static uint32_t lastLow[2];
  const uint8_t pins[2] = {LeftButton, RightButton};
  uint8_t pressed = 0;

  for (int i = 0; i < 2; i++) {
    uint8_t bit = 1 << i;
    if (digitalRead(pins[i]) == LOW) lastLow[i] = now;

    if (BtnHeld & bit) {
      if (now - lastLow[i] > 30) BtnHeld &= ~bit;  // released
    } else if (mask & bit) {
      pressed |= bit;
      BtnHeld |= bit;
      lastLow[i] = now;
    }
  }
  return pressed;
}

//handle wheel pulse
void IRAM_ATTR onWheelPulse(){
  uint32_t now = micros();                            //it's now, right now
  uint32_t delta = now - LastPulse_us;                //when was then?
  if (LastPulse_us !=0 && delta < MinPulse) return;   //is then now?
  PulseDelta_us = delta;                              //how long it has been since then
  LastPulse_us = now;                                 //then is now
  NewPulse = true;                                    //we know how long it's been!
  }

//handle button pulse
void IRAM_ATTR onLeftButton() {BtnMask |=0x01;}
void IRAM_ATTR onRightButton() {BtnMask |=0x02;}

void goToSleep() {
  const gpio_num_t pins[] = {(gpio_num_t)WheelSense, (gpio_num_t)LeftButton, (gpio_num_t)RightButton};

  digitalWrite(DisBackLight, HIGH);  // off (inverted)
  for (auto pin : pins) {
    gpio_intr_disable(pin);
    // wake on any change from the current level, even if parked on the magnet
    gpio_wakeup_enable(pin, gpio_get_level(pin) ? GPIO_INTR_LOW_LEVEL : GPIO_INTR_HIGH_LEVEL);
  }
  esp_sleep_enable_gpio_wakeup(); //prepare for sleep
  lcd.Clear();
  lcd.SetBackLight(false);
  esp_light_sleep_start();//night night

  //insert code to turn of display here
  lcd.Init();
  LastDisplay_ms = 0;                // redraw right away

  for (auto pin : pins) {
    gpio_wakeup_disable(pin);
    gpio_set_intr_type(pin, GPIO_INTR_NEGEDGE);
    gpio_intr_enable(pin);
  }
  BtnMask = 0;  // waking press shouldn't change mode
  LastActivity_ms = millis();
}

void setup()   {
  if (DebugMode == true) Serial.begin(9600);
  //setting some pins
  pinMode(WheelSense,INPUT_PULLUP);
  pinMode(LeftButton, INPUT_PULLUP);
  pinMode(RightButton,INPUT_PULLUP);
  pinMode(DisBackLight,OUTPUT);

  //setting up interrupts
  attachInterrupt(digitalPinToInterrupt(WheelSense), onWheelPulse, FALLING);
  attachInterrupt(digitalPinToInterrupt(LeftButton), onLeftButton,FALLING);
  attachInterrupt(digitalPinToInterrupt(RightButton), onRightButton, FALLING);

  BtnMask = 0;                 // ignore presses made during boot
  LastActivity_ms = millis();  // start the idle timer now
  
  //initiate and set up the display, then throw up a splash
  lcd.Init();
  lcd.SetBackLight(true);
  lcd.ImageFull(Ayu_bits);
  delay (5000);
  lcd.SetBackLight(false);
  lcd.Clear();
}


void loop() {
  uint32_t Now_us = micros();
  uint32_t Now_ms = millis();

  // 1. Snapshot pulse timing atomically
  bool GotPulse = false;
  uint32_t Delta_us = 0;
  uint32_t Last_us = 0;

  noInterrupts();
  GotPulse = NewPulse;
  NewPulse = false;
  Delta_us = PulseDelta_us;
  Last_us = LastPulse_us;
  uint8_t Btns = BtnMask;
  BtnMask = 0;
  interrupts();

  if (GotPulse && Delta_us > 0){
    Speed_mph = (WheelCircum * US_Per_Hour)/(IN_per_Mile * (float)Delta_us);
    Trip_mi += (WheelCircum/IN_per_Mile);
  }
  else if (Last_us == 0 || (Now_us - Last_us)>StopTimeout) {
    Speed_mph = 0.0f;
  }
// 2. Handle buttons & debounce in main loop
  bool ui_dirty = false;
  uint8_t Press = debounce(Btns, Now_ms);

if (Press & BTN_Mode) 
{
  UImode = (UImode + 1) % MODE_COUNT;
  ui_dirty = true;
}
if (Press & BTN_Select) 
{
  
  switch (UImode) {
    case MODE_SPEED:
    LightState = !LightState; //toggle backlight
    break;

    case MODE_TRIP:  
    Trip_mi = 0.0f; //reset trip
    break;

    case MODE_SETUP: 
    goToSleep();
    break;
  }
  ui_dirty = true;
}

// 3. 4 Hz display update
  if (ui_dirty || (Now_ms - LastDisplay_ms) >= DisplayRefresh) {
    LastDisplay_ms = Now_ms;
    lcd.RenderDisplay(Speed_mph, Trip_mi, UImode);
    lcd.SetBackLight(LightState);
  }

  // 4. Sleep until next GPIO wake or next 250 ms frame
  if (GotPulse || Btns) LastActivity_ms = millis();

  if (!StayAwake && millis() - LastActivity_ms >= IdleTimeout) goToSleep();
  else delay(10);
}
  