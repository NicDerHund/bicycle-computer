//debug stuff
#define DebugMode false
//Pin assignments for the screen
#define DisDC  D3
#define DisChipSelect -1 //not used, set to impossible pin, CS grounded on screen
#define DisReset D5
#define DisBackLight D6 //<this uses inverted logic
#define DisRotation 2
#define Dis_height 48
#define Dis_width 84
#define Dis_invert true //is the backlight inverted?
//settings for the screen
#define DisContrast 60 
//Button(s)
#define LeftButton D2
#define RightButton D1
#define BTN_Mode 0x01
#define BTN_Select 0x02
//Sensor(s)
#define WheelSense D0
#define PedalSense D4
//math stuff
#define WheelCircum 85.08//inches 27x1.25
#define MinPulse 80000 //80 ms lockout
#define StopTimeout 2500000 //2.5 second stop timeout (in us)
#define DisplayRefresh 250 // 4 hz refresh
#define US_Per_Hour 3.6e9
#define IN_per_Mile 63360.0f
#define IdleTimeout  300000UL
