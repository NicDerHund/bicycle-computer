#pragma once
#include "Arduino.h"
#include <cstdint>
 
/*All main screen functions pass through here and the associated source.
12/29/26 all settings are currently handled in config.h*/
 
//Lives here so the main program can use the mode names too
enum ScreenMode : uint8_t { MODE_SPEED, MODE_TRIP, MODE_SETUP, MODE_COUNT };
 
class Display
{
    public:
    void Init();
    void ImageFull (const uint8_t *bit_map); //full screen image
    void RenderDisplay (float speed_mph, float distance_mi, uint8_t mode);
    void SetBackLight (bool back_light);
    void Clear();
};
 