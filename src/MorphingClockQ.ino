/*
Thanks to all who made this project possible!

This remix by Gary Quiring
https://github.com/gquiring/MorphingClockQ

Update 3/30/2025
Added OTA update ability. Updated component links and added diffuser link.  

Update: 5/21/2024
Animation weather needed additional code mapping since leaving OpenWeatherMap.  I think I got it this time!!
Frankly though I still can't make sense of this animation, it's showing yellow pixels for some of the night icons, that makes no sense.

Update: 5/20/2024
Added isDay flag for night time mode animation.  The issue was the animation will show the sunny icon at night time, it needs to know day vs night.
OpenWeatherMap used different codes for night time, these weather services do not.  OpenMeteo, WeatherAPI and WeatherBit support isDay to determine day/night.  

Update: 5/19/2024
No code changes, I finished the new Youtube vidoes and updated all the links.  Updated Google Drive Link.  

Update: 5/15/2024
Yesterday's change ended up being a very strange mess.  When I tested I was refreshing the page, I never opened a new tab in the browser
Today when I opened a new tab and tried to load the config page, it would not load the entire page and duplicated the time zone fields
ChatGPT was running me around in circles, I have to use ChatGPT because I know nothing about HTML
It finally said I had a span not with a corresponding /span.  I reviewed the code multiple times could not find it.
I gave up and removed all the div, span and style formatting, it works now

Update: 5/14/2024
Changed the web code to a script for save function to stay on the same URL

Update: 5/11/2024
OpenWeatherMap depreciated their 2.5 API. The 3.0 call requires a credit card on file to use the 'free' service.
If you go over the allotted amount of API calls per month you will be charged. I decided to discontinue using
their service because I cannot guarantee the code would stay under the allotment if there is an issue with
your Wifi connection or possible other modifications done to the code.  I also don't like the idea of having
a credit on file with them.

This new release requires you to setup a new params.h settings. So copy over paramsEDITTHISFIRST.h to params.h
Added Day/Night mode.  Setup options are in params.h or web interface.
Rewrote the entire getweather function.  It now supports multiple weather services, this requires an updated JSON library.
Weather logic can work with latitude/longtitude or postal code depending on weather service selected.
Fixed an old bug, the M.D.Y for date never looked at the web config if you changed it.  
Added logic if weather check is bad, don't wait the X interval, try getting weather on the next minute
Redid the entire web interface.  It's a lot faster and much easier to program in new settings
The Wifi library was changed over to the default Wifi Arduino library
Finally nailed the last bug with the config file not writing the full length of the variables

A note of recognition goes to Eric Olson for pushing me to use the Json library, this made the code a lot cleaner and easier to 
setup multiple weather services.  Also a nod to ChatGPT, it got me through a lot of issues getting the new web interface to work.


Update: 4/20/2024
OpenWeatherMap changed their GET request parsing with no notice. The City, Country code can no longer have a space in it.  That's not possible
since many cities use multiple names.  The temporary solution is to use a + sign between the words.  This explains the intermittent 400 Bad request
errors that have been popping up fairly often these past few months.
 
Update: 2/13/2024
Some more weather debugging try again logic.  I used Kali and WireShark to monitor the HTTP traffic to openweather.  It didn't reveal anything useful.
I still can't understand these HTTP 400 errors.  When the code does the GET it looks good on WireShark yet it returns an occasional 400 error.  

Update: 1/26/2024
Fixed web interface example: New York City,NY should have been New York City,USA

Update: 1/23/2024
There is an issue checking the weather that produces a HTTP 400 Bad request error after the code is running for many hours/days.  
Something internally must be overflowing and I don't know what it is.  So simple solution will be to auto reboot the ESP.  
Default weather refresh check will occur every 5 minutes (changed from 2 minutes)

Update: 2/20/2023
There was always a 5-6 second delay getting the weather.  It turns out it was not openweathermap.  The code was waiting for a newline response that never showed up
The default timeout was the issue, I lowered it to .5 seconds and it works perfectly now.  This caused the last digit in the seconds to morph incorrectly
The default interval for checking the weather is now every 2 minutes.  

Update: 2/18/2023
Added hostname: MorphClockQ  (helps insteading of using IP address for web config)
Changed the weather direction to a different color.  When the Wind is from the South the S looks like a 5
Fixed humidity if less than 10%, display issue 

3/2022
Changed NTP calls, would not compile
USA Daylight savings time won't work with NTPClientlib, it's default is EU DST, change the line below for USA default
library/NTPCLientlib/src/NTClientlib.h
#define DEFAULT_DST_ZONE        DST_ZONE_USA

Fixed Morphing for Hour change, it no longer clears the screen and starts over
Removed day/night mode
Changed some RGB colors and made default colors for each area (Wind, Weather Text, Clock, Date)
Changed Tiny font for number 1.  It looked weird with straight line always right justified
Removed leading zero from date display
Changed wind = 0 to display "CALM"
Add Weather text toggle for text or animation.  I found the animation hard to understand.  Text displays words like Cloudy
Weather Animation/text toggle can be changed from web and stored to config file
Fixed inconsistenty with web control variables.  The code was not always referencing the changed variable but the hardcoded
variables in params.h.  Another words changing the settings on the web had no effect on the clock/weather display.  
Fixed the config file writing.  location and apiKey were declared as Strings which was corrupting the file write.  No clue why
it was easier to declare them as char arrays and it worked.
Added Reset Config File to web options.  Most likely for developer use only.  It's handy when the file is corrupt.    
Added urldecode function to remove %20's from the web entries
Added day of week to the date line
Wind and humidity will be alternately displayed every 10 seconds
Created Wifi Connection function.  It will try config file first and then params.h for SSID and Password
Web logic was broken for changing SSID and Password, it never checked to see if it could connect before saving the settings
Added Metric/Imperial options to the web interface
Added brightness option to config file and web interface
Added Color Palettes to web and config file
Commented out OTA feature for the web interface, the code is not executed anywhere in the routines, not sure what it was for


=====================================================================
===  INSTALLATION INSTRUCTIONS  ===
=====================================================================
Youtube videos.  Two videos have been made, part 1 is the hardware and part 2 is the Arduino software
Part 1, how to build and wire the RGB board:
https://youtu.be/aNSt-cKgf9Y

Part 2, how to build and compile the program:
https://youtu.be/_MmN9ZMG3VI


copy paramsEDITTHISFIRST.h to params.h
Edit params.h and fill in your SSID, Password and other settings
Required libraries to compile:  (Recommend you use the Google drive link below)
AdaFruit GFX Library v1.16.0 (Install all dependancies)
PxMatrix LED Matrix Library by Dominic Buchstaller v1.8.1
Wifi Manager
NTPClientLib by German Martin 3.0.2 Beta
Time by Michael Margolis 1.6.1
ArduinoJson by Benoit Blanchon 7.0.4
ESP Async Webserver by Me-No-Dev 1.2.3

Download the Arduino IDE:
https://www.arduino.cc/en/software

If you don't want to manually download the libraries I have them all in a zip file
https://drive.google.com/file/d/1royuv-_O-ehIjqTNLIoRkp83xcF8EJH0/view?usp=sharing

From the File, Preferences menu, install this additional Link in the board
Manager URL option:
http://arduino.esp8266.com/stable/package_esp8266com_index.json

If you can't see the COM port on Windows 11 try this driver, it worked for me:
https://sparks.gogo.co.nz/assets/_site_/downloads/CH34x_Install_Windows_v3_4.zip


From the IDE Tools menu, Board Manager select ESP8266 2.7.4 anything 3.0 or greater won't compile  <<<<<<<READ THIS CLOSELY!!!!!!!!!!!!!!!!!!!!!!

To fix the Daylight Savings option for USA you must use an external editor
You need to edit this file: (located in your Arduino library directory)
library/NTPCLientlib/src/NTClientlib.h
#define DEFAULT_DST_ZONE        DST_ZONE_USA   //It's default is EU
======================================================================

///////////////////////////////////////////////////////////////////////////////////////////////////
                                COMPONENTS 
                Listed below are two options for the LED display and the optional power supply

P3 RGB Pixel panel HD Display 64x32 dot Matrix SMD2121 Led Module Indoor Screen Full Color Video Wall 192x96mm Message Board
https://www.aliexpress.com/item/32728985432.html

AZERONE Led Matrix Pixel 4MM Pitch led Panels Digital led Module Indoor led Display Screen RGB led Board 2121SMD 64x32 Dots (P4 256x128mm)
https://www.amazon.com/dp/B07F2JW8D3

NodeMCU CP2102 ESP-12E Development Board, USB-C
https://www.amazon.com/dp/B0D8S7XVWH

ALITOVE 5V 8A 40W AC to DC Adapter Power Supply Converter Transformer 5.5x2.5mm Plug AC 100V~240V Input
https://www.amazon.com/dp/B078RZBL8X

EDGELEC 120pcs Breadboard Jumper Wires 7.8 inch (7.8CM)
https://www.amazon.com/dp/B07GD2BWPY

Diffuser for LED display (Lystaii 9pcs Gel Light Filter Color Correction Colored Overlays Transparent Color Film) Tea Black
https://www.amazon.com/dp/B0CN2T59V7

///////////////////////////////////////////////////////////////////////////////////////////////////

Provided 'AS IS', use at your own risk
 
remix from HarryFun's great Morphing Digital Clock idea https://github.com/hwiguna/HariFun_166_Morphing_Clock
awesome build tutorial here:https://www.instructables.com/id/Morphing-Digital-Clock/

openweathermap compatibility added thanks to Imirel's remix https://github.com/lmirel/MorphingClockRemix
some bits and pieces from kolle86's MorphingClockRemixRemix https://github.com/kolle86/MorphingClockRemixRemix
small seconds by Trenck

this remix by timz3818 adds am/pm, working night mode (change brightness and colors), auto dissapearing first digit, and lower brightness icons
*/

// we need these:
#include <TimeLib.h>
#include <NtpClientLib.h>
#include <WiFiClient.h>
#include <LittleFS.h>
#include <PubSubClient.h>
#include <math.h>
#include <ctype.h>

#include <ESPAsyncWebServer.h>

#include <PxMatrix.h>
#include <ArduinoJson.h>
#include "TinyFont.h"
#include "Digit.h"
#include "Digitsec.h"
#include "params.h"    //File not found?  You have to rename paramsEDITTHISFIRST.h to params.h

//OTA wireless updates
#include <ArduinoOTA.h>



//ESP8266 setup
#ifdef ESP8266
#include <Ticker.h>
Ticker display_ticker;
#define P_LAT 16
#define P_A 5
#define P_B 4
#define P_C 15
#define P_D 12
#define P_E 0
#define P_OE 2
#endif

// Pins for LED MATRIX
PxMATRIX display(64, 32, P_LAT, P_OE, P_A, P_B, P_C, P_D, P_E);


// needed variables
byte hh;
byte hh24;
byte mm;
byte ss;
byte ntpsync = 1;
//  const char ntpsvr[]   = "pool.ntp.org";
const char ntpsvr[] = "time.google.com";


/////////==========NOTES==========//////////
// by default, this is setup for displays using FM6126A drivers and 1/16 scan
// if not using a display with FM6126A, remove/modify display.setDriverChip(FM6126A); and display.begin(16); as needed
// See PxMAtrix documentation for more info regarding getting your LED matrix working
//
// double reset will not work, set WIFI info in params.h instead



/////////========== CONFIGURATION ==========//////////
// Set your wifi info, api key, date format, unit type, weather service, lat/long, postal code in params.h


//If you have more than one Morphing Clock you will need to change the hostname
const char *WiFi_hostname = "MorphClockQ2";

//=== SEGMENTS ===
// This section determines the position of the HH:MM ss digits onscreen with format digit#(&display, 0, x_offset, y_offset, irrelevant_color)

byte digit_offset_amount;

byte Digitsec_x = 56 + digit_offset_amount;
byte Digit_x = 62 + digit_offset_amount;

Digitsec digit0(&display, 0, Digitsec_x - 7 * 1, 14, display.color565(255, 255, 255));
Digitsec digit1(&display, 0, Digitsec_x - 7 * 2, 14, display.color565(255, 255, 255));
Digit digit2(&display, 0, Digit_x - 4 - 9 * 3, 8, display.color565(255, 255, 255));
Digit digit3(&display, 0, Digit_x - 4 - 9 * 4, 8, display.color565(255, 255, 255));
Digit digit4(&display, 0, Digit_x - 7 - 9 * 5, 8, display.color565(255, 255, 255));
Digit digit5(&display, 0, Digit_x - 7 - 9 * 6, 8, display.color565(255, 255, 255));


//=== COLORS ===
// this defines the colors used for the time, date, and wind info
// format:  display.color565 (R,G,B), with RGB values from 0 to 255
// default is set really dim (~10% of max), increase for more brightness if needed

int color_disp = display.color565(40, 40, 50);  // primary color


// some other colors
// R G B
int cc_blk = display.color565(0, 0, 0);         // black
int cc_wht = display.color565(25, 25, 25);      // white
int cc_bwht = display.color565(255, 255, 255);  // bright white
int cc_red = display.color565(50, 0, 0);        // red
int cc_bred = display.color565(255, 0, 0);      // bright red
int cc_org = display.color565(25, 10, 0);       // orange
int cc_borg = display.color565(255, 165, 0);    // bright orange
int cc_grn = display.color565(0, 45, 0);        // green
int cc_bgrn = display.color565(0, 255, 0);      // bright green
int cc_blu = display.color565(0, 0, 150);       // blue
int cc_bblu = display.color565(0, 128, 255);    // bright blue
int cc_ylw = display.color565(45, 45, 0);       // yellow
int cc_bylw = display.color565(255, 255, 0);    // bright yellow
int cc_gry = display.color565(10, 10, 10);      // gray
int cc_bgry = display.color565(128, 128, 128);  // bright gray
int cc_dgr = display.color565(3, 3, 3);         // dark grey
int cc_cyan = display.color565(0, 30, 30);      // cyan
int cc_bcyan = display.color565(0, 255, 255);   // bright cyan
int cc_ppl = display.color565(25, 0, 25);       // purple
int cc_bppl = display.color565(255, 0, 255);    // bright purple

// Colors for time, wind, date and weather text  (Temperature color varies based on actual temp)
int cc_time;
int cc_wind;
int cc_date;
int cc_wtext;

//===OTHER SETTINGS===
int ani_speed = 500;      // sets animation speed
int weather_refresh = 10;  // sets weather refresh interval in minutes; cannot be less than 30 minutes for weatherbit.IO
int morph_off = 0;        // display issue due to weather check

//=== POSITION ===
// to stop seeing data use "nosee" to move its position outside of the display range
byte nosee = 100;

// Set weather icon position; TF_cols = 4 by default
byte img_x = 7 * TF_COLS + 1;
byte img_y = 2;

// Date position
byte date_x = 2;
byte date_y = 26;

// Temperature position
byte tmp_x = 12 * TF_COLS;
byte tmp_y = 2;

// Wind position and label
// I'm not clear on why the first position is shifted by TF_COLS wasting space
//  byte wind_x = 1*TF_COLS;
byte wind_x = 0;
byte wind_y = 2;

// Humidity postion and label
byte humi_x = 0;
byte humi_y = 2;
char humi_label[] = "%";

// Text weather condition
byte wtext_x = 5 * TF_COLS - 3;
byte wtext_y = 2;

String wind_lstr = "   ";
String humi_lstr = "   ";
int wind_humi = 0;   //Toggle display switch for Wind or Humidty
//bool UseWTcode = true;
bool drawWeather = false;
int lcc;
String wind_direction[10] = { "  ", "N ", "NE", "E ", "SE", "S ", "SW", "W ", "NW", "N " };
String weather_text[27] = {"        ","CLEARSKY","P-CLOUDY","OVERCAST","  RAIN  ","T-STORMS","  SNOW  ","  HAZY  "," CLEAR  "," FOGGY  "," CLOUDY ","BLIZZARD",
                           " MISTY  ", "FLURRIES", "  SLEET ", "FRZ RAIN", " SHOWER ", "DRIZZLE ", "  HAIL  ", "  SMOKE ", "SANDDUST", "FRZ FOG ", "FRZ DRIZ", "SNOWRAIN", "THUNDER ",
                           "ICE PELT", " SUNNY  " };

String weatherserver = "";
bool ForceWeatherCheck = false; //If unable to connect to weather service don't wait for the next check interval

//JSON 
JsonDocument doc;

WiFiClient client;

//MQTT / Home Assistant - separate connection from the weather client above,
//since this one needs to stay open persistently instead of connect-fetch-close.
WiFiClient mqttWifiClient;
PubSubClient mqttClient(mqttWifiClient);
String mqttNodeId;              //unique per-device id, set in setup() from the chip id
bool mqttDiscoveryPublished = false;
unsigned long mqttLastConnectAttempt = 0;
unsigned long mqttLastPublish = 0;
const unsigned long mqttReconnectInterval = 5000;   //don't hammer the broker if it's down
const unsigned long mqttPublishInterval = 60000;    //periodic state publish, besides the weather-refresh trigger

//MQTT-fed temperature feeds - up to 4 external sensors, shown on their own
//rotating matrix screen. Configured on the /temps web page, stored separately
//from the main settings so this feature stays fully optional.
#define NTEMPFEEDS 4
#define TOPICLEN 64
#define LABELLEN 9
char temp_topic[NTEMPFEEDS][TOPICLEN];
char temp_label[NTEMPFEEDS][LABELLEN];
char temp_unit[NTEMPFEEDS];   //'F' or 'C' - what unit this feed's own values are already in
float temp_feed_value[NTEMPFEEDS];
bool temp_feed_has_value[NTEMPFEEDS];
unsigned long temp_feed_last_update[NTEMPFEEDS];
const unsigned long tempFeedStaleAfter = 900000UL;  //15 min with no update = show as stale

//Clock <-> temps screen rotation: mostly clock, with a brief periodic peek at the feeds
enum ScreenMode { SCREEN_CLOCK, SCREEN_TEMPS };
ScreenMode screenMode = SCREEN_CLOCK;
unsigned long screenModeSince = 0;
const unsigned long tempsScreenInterval = 60000;  //show temps every 60s of clock time...
const unsigned long tempsScreenDuration = 15000;  //...for 15s

int tempM = -10000;
int humiM = -10000;
int wind_speed = -10000;
int wind_dir = -10000;

int codeWA = -1;
int codeWT = 0;
int isDay = -10000;
int weatherCode;
String tmp_line = "";  
String condS = "";


//Keep count on how many times it failed to connect to weather service
int failed_connect = 0;

//Weather fetch status, surfaced on the /status dashboard and over MQTT
bool lastWeatherOK = false;
unsigned long lastWeatherSuccessMillis = 0;


//settings
#define NVARS 19
#define LVARS 50
char c_vars[NVARS][LVARS];

enum e_vars {
  EV_SSID,
  EV_PASS,
  EV_TZ,
  EV_24H,
  EV_METRIC,
  EV_DATEFMT,
  EV_APIKEY,
  EV_POSTAL,
  EV_DST,
  EV_WANI,
  EV_PALET,
  EV_BRIGHT,
  EV_LONG,
  EV_LAT,
  EV_COUNTRY,
  EV_WSERVICE,
  EV_NIGHTB,
  EV_NIGHTE,
  EV_WDEFINE     //This var will be user definable based on weather service
};

AsyncWebServer server(80);
// Stored in flash (PROGMEM), not RAM - only copied to a heap String while a
// config page request is being served. See FPSTR(index_html) in handleRoot().
static const char index_html[] PROGMEM = "<!DOCTYPE html><html lang='en'><head>"
"<meta charset='UTF-8'>"
"<meta name='viewport' content='width=device-width,initial-scale=1'>"
"<title>Morphing ClockQ</title>"
"<style>"
":root{--bg:#f4f5f7;--card:#fff;--text:#1c1e21;--muted:#65676b;--border:#dcdfe3;--accent:#3b82f6;--accent-text:#fff;--ok:#16a34a;--warn:#b45309;--err:#dc2626;--radius:10px}"
"@media (prefers-color-scheme:dark){:root{--bg:#15181c;--card:#1e2127;--text:#e6e8eb;--muted:#9aa0a6;--border:#33373d;--accent:#5b9dff;--warn:#fbbf24}}"
"*{box-sizing:border-box}"
"body{margin:0;background:var(--bg);color:var(--text);font-family:-apple-system,BlinkMacSystemFont,'Segoe UI',Roboto,Arial,sans-serif;padding:24px 16px 90px}"
"h1{font-size:1.4rem;text-align:center;margin:0 0 4px}"
"p.sub{text-align:center;color:var(--muted);margin:0 0 24px;font-size:.9rem}"
"p.sub a{color:var(--accent);text-decoration:none}"
"p.sub a:hover{text-decoration:underline}"
"form{max-width:520px;margin:0 auto}"
".status{display:grid;grid-template-columns:repeat(auto-fit,minmax(122px,1fr));gap:10px;max-width:520px;margin:0 auto 16px}"
".stat{background:var(--card);border:1px solid var(--border);border-radius:var(--radius);padding:10px 12px}"
".stat .k{font-size:.7rem;color:var(--muted);text-transform:uppercase;letter-spacing:.04em}"
".stat .v{font-size:1rem;font-weight:600;margin-top:3px;font-variant-numeric:tabular-nums}"
".dot{display:inline-block;width:8px;height:8px;border-radius:50%;margin-right:5px}"
".dot.ok{background:var(--ok)}"
".dot.warn{background:var(--warn)}"
".dot.err{background:var(--err)}"
"fieldset{border:1px solid var(--border);border-radius:var(--radius);background:var(--card);margin:0 0 16px;padding:16px}"
"legend{padding:0 8px;font-weight:600;font-size:.95rem}"
".row{margin-bottom:14px}"
".row:last-child{margin-bottom:0}"
"label{display:block;font-size:.82rem;color:var(--muted);margin-bottom:4px}"
"input,select{width:100%;padding:9px 10px;border:1px solid var(--border);border-radius:8px;background:var(--bg);color:var(--text);font-size:.95rem;font-family:inherit}"
"input:focus,select:focus{outline:2px solid var(--accent);outline-offset:1px}"
".grid2{display:grid;grid-template-columns:1fr 1fr;gap:12px}"
".hint{font-size:.75rem;color:var(--muted);margin-top:3px}"
".actions{max-width:520px;margin:20px auto 0;text-align:center}"
"button{background:var(--accent);color:var(--accent-text);border:0;padding:12px 32px;border-radius:8px;font-size:1rem;font-weight:600;cursor:pointer}"
"button:disabled{opacity:.6;cursor:default}"
"#toast{position:fixed;left:50%;bottom:24px;transform:translate(-50%,150%);background:var(--card);border:1px solid var(--border);color:var(--text);padding:12px 20px;border-radius:8px;box-shadow:0 4px 16px rgba(0,0,0,.2);transition:transform .25s ease;max-width:90%;text-align:center;font-size:.9rem;z-index:1}"
"#toast.show{transform:translate(-50%,0)}"
"#toast.err{border-color:var(--err);color:var(--err)}"
"#toast.ok{border-color:var(--ok);color:var(--ok)}"
"</style>"
"</head><body>"
"<h1>Morphing ClockQ</h1>"
"<p class='sub'>Device configuration · <a href='/temps'>Temperature feeds</a></p>"

"<div class='status'>"
"<div class='stat'><div class='k'>WiFi Signal</div><div class='v' id='st_rssi'>—</div></div>"
"<div class='stat'><div class='k'>Free Memory</div><div class='v' id='st_heap'>—</div></div>"
"<div class='stat'><div class='k'>Uptime</div><div class='v' id='st_uptime'>—</div></div>"
"<div class='stat'><div class='k'>Weather</div><div class='v' id='st_weather'>—</div></div>"
"<div class='stat' id='st_mqtt_tile' style='display:none'><div class='k'>MQTT</div><div class='v' id='st_mqtt'>—</div></div>"
"</div>"

"<form id='configForm'>"

"<fieldset><legend>Wi-Fi</legend>"
"<div class='row'><label for='wifi_ssid'>SSID</label><input id='wifi_ssid' type='text' name='wifi_ssid' value='~WIFI_SSID~' maxlength='50' required></div>"
"<div class='row'><label for='wifi_pass'>Password</label><input id='wifi_pass' type='password' name='wifi_pass' value='~WIFI_PASS~' maxlength='50'></div>"
"</fieldset>"

"<fieldset><legend>Clock &amp; Date</legend>"
"<div class='row'><label for='timezone'>Timezone offset (UTC)</label><input id='timezone' type='number' name='timezone' value='~TIMEZONE~' min='-12' max='14'>"
"<div class='hint'>EST=-5, Central=-6, Mountain=-7, Pacific=-8</div></div>"
"<div class='grid2'>"
"<div class='row'><label for='military'>Time format</label><select id='military' name='military'>"
"<option value='N'>12-hour (AM/PM)</option>"
"<option value='Y'>24-hour</option>"
"</select></div>"
"<div class='row'><label for='dst_sav'>Daylight Saving</label><select id='dst_sav' name='dst_sav'>"
"<option value='true'>Observed</option>"
"<option value='false'>Not observed</option>"
"</select></div>"
"</div>"
"<div class='row'><label for='date_fmt'>Date order</label><input id='date_fmt' type='text' name='date_fmt' value='~DATE_FMT~' maxlength='5'>"
"<div class='hint'>e.g. M.D.Y, D.M.Y or Y.M.D</div></div>"
"</fieldset>"

"<fieldset><legend>Display</legend>"
"<div class='grid2'>"
"<div class='row'><label for='c_palet'>Color palette</label><select id='c_palet' name='c_palet'>"
"<option value='1'>Cyan</option>"
"<option value='2'>Red</option>"
"<option value='3'>Blue</option>"
"<option value='4'>Yellow</option>"
"<option value='5'>Bright Blue</option>"
"<option value='6'>Orange</option>"
"<option value='7'>Green</option>"
"</select></div>"
"<div class='row'><label for='brightness'>Brightness</label><input id='brightness' type='number' name='brightness' value='~BRIGHTNESS~' min='20' max='70'></div>"
"</div>"
"</fieldset>"

"<fieldset><legend>Night Dimming</legend>"
"<p class='hint' style='margin-top:0'>Dims the display between these hours (24-hour clock). Set both to 0 to disable.</p>"
"<div class='grid2'>"
"<div class='row'><label for='nightStart'>Start hour</label><input id='nightStart' type='number' name='nightStart' value='~NIGHT_START~' min='0' max='24'></div>"
"<div class='row'><label for='nightEnd'>End hour</label><input id='nightEnd' type='number' name='nightEnd' value='~NIGHT_END~' min='0' max='24'></div>"
"</div>"
"</fieldset>"

"<fieldset><legend>Weather</legend>"
"<div class='row'><label for='weatherservice'>Weather service</label><select id='weatherservice' name='weatherservice'>"
"<option value='1'>WeatherAPI.com</option>"
"<option value='2'>WeatherBit.io</option>"
"<option value='3'>PirateWeather.net</option>"
"<option value='4'>Open-Meteo (no API key needed)</option>"
"<option value='5'>WeatherUnlocked</option>"
"</select></div>"
"<div class='row'><label for='apiKey'>API key</label><input id='apiKey' type='text' name='apiKey' value='~API_KEY~' maxlength='50'></div>"
"<div class='grid2'>"
"<div class='row'><label for='postal_code'>Postal / ZIP code</label><input id='postal_code' type='text' name='postal_code' value='~POSTAL_CODE~'></div>"
"<div class='row'><label for='country_code'>Country code</label><input id='country_code' type='text' name='country_code' value='~COUNTRY_CODE~'></div>"
"</div>"
"<div class='grid2'>"
"<div class='row'><label for='latitude'>Latitude</label><input id='latitude' type='text' name='latitude' value='~LATITUDE~'></div>"
"<div class='row'><label for='longitude'>Longitude</label><input id='longitude' type='text' name='longitude' value='~LONGITUDE~'></div>"
"</div>"
"<div class='row'><label for='wdefine'>Define (service-specific)</label><input id='wdefine' type='text' name='wdefine' value='~WDEFINE~'></div>"
"<div class='grid2'>"
"<div class='row'><label for='u_metric'>Units</label><select id='u_metric' name='u_metric'>"
"<option value='Y'>Metric</option>"
"<option value='N'>Imperial</option>"
"</select></div>"
"<div class='row'><label for='w_animation'>Weather animation</label><select id='w_animation' name='w_animation'>"
"<option value='Y'>On</option>"
"<option value='N'>Off</option>"
"</select></div>"
"</div>"
"</fieldset>"

"</form>"
"<div class='actions'><button type='submit' form='configForm' id='saveBtn'>Save &amp; Restart</button></div>"
"<div id='toast'></div>"

"<script>"
"function fmtUptime(s){var d=Math.floor(s/86400);s%=86400;var h=Math.floor(s/3600);s%=3600;var m=Math.floor(s/60);"
"if(d>0)return d+'d '+h+'h';if(h>0)return h+'h '+m+'m';return m+'m';}"
"function fmtRSSI(r){var lbl=r>=-55?'Excellent':r>=-67?'Good':r>=-75?'Fair':'Weak';return lbl+' ('+r+' dBm)';}"
"function refreshStatus(){fetch('/status').then(function(r){return r.json();}).then(function(s){"
"document.getElementById('st_rssi').textContent=fmtRSSI(s.rssi);"
"document.getElementById('st_heap').textContent=(s.heap/1024).toFixed(1)+' KB free';"
"document.getElementById('st_uptime').textContent=fmtUptime(s.uptime);"
"var w=(s.temp===null)?'No data yet':(s.temp+'° / '+s.humidity+'%');"
"var wdot=s.weather_ok?'ok':(s.weather_age>1800?'err':'warn');"
"document.getElementById('st_weather').innerHTML='<span class=\"dot '+wdot+'\"></span>'+w;"
"var mt=document.getElementById('st_mqtt_tile');"
"if(s.mqtt_enabled){mt.style.display='';"
"var mdot=s.mqtt_connected?'ok':'err';"
"var mtxt=s.mqtt_connected?'Connected':'Offline';"
"document.getElementById('st_mqtt').innerHTML='<span class=\"dot '+mdot+'\"></span>'+mtxt;}"
"}).catch(function(){});}"
"refreshStatus();"
"setInterval(refreshStatus,10000);"
"function setV(id,val){var e=document.getElementById(id);if(!e)return;e.value=val;"
"if(e.tagName==='SELECT'&&e.value!==val){var o=document.createElement('option');o.value=val;o.textContent=val+' (custom)';e.insertBefore(o,e.firstChild);e.value=val;}}"
"setV('military','~MILITARY~');"
"setV('dst_sav','~DST_SAV~');"
"setV('c_palet','~C_PALET~');"
"setV('weatherservice','~WEATHER_SERVICE~');"
"setV('u_metric','~U_METRIC~');"
"setV('w_animation','~W_ANIMATION~');"
"function showToast(msg,kind){var t=document.getElementById('toast');t.textContent=msg;t.className='show '+kind;}"
"document.getElementById('configForm').addEventListener('submit',function(e){"
"e.preventDefault();"
"var form=e.target;"
"if(!form.reportValidity())return;"
"var btn=document.getElementById('saveBtn');"
"btn.disabled=true;btn.textContent='Saving...';"
"fetch('/save',{method:'POST',body:new FormData(form)}).then(function(r){"
"if(!r.ok)throw new Error('save failed');"
"showToast('Settings saved. Device is restarting…','ok');"
"}).catch(function(){"
"showToast('Could not save settings. Check your connection and try again.','err');"
"btn.disabled=false;btn.textContent='Save & Restart';"
"});"
"});"
"</script>"
"</body></html>";

// Second page: configure the MQTT-fed temperature feeds shown on their own
// rotating matrix screen. Same flash-resident/FPSTR approach as index_html.
static const char temps_html[] PROGMEM = "<!DOCTYPE html><html lang='en'><head>"
"<meta charset='UTF-8'>"
"<meta name='viewport' content='width=device-width,initial-scale=1'>"
"<title>Morphing ClockQ - Temperature Feeds</title>"
"<style>"
":root{--bg:#f4f5f7;--card:#fff;--text:#1c1e21;--muted:#65676b;--border:#dcdfe3;--accent:#3b82f6;--accent-text:#fff;--ok:#16a34a;--warn:#b45309;--err:#dc2626;--radius:10px}"
"@media (prefers-color-scheme:dark){:root{--bg:#15181c;--card:#1e2127;--text:#e6e8eb;--muted:#9aa0a6;--border:#33373d;--accent:#5b9dff;--warn:#fbbf24}}"
"*{box-sizing:border-box}"
"body{margin:0;background:var(--bg);color:var(--text);font-family:-apple-system,BlinkMacSystemFont,'Segoe UI',Roboto,Arial,sans-serif;padding:24px 16px 90px}"
"h1{font-size:1.4rem;text-align:center;margin:0 0 4px}"
"p.sub{text-align:center;color:var(--muted);margin:0 0 24px;font-size:.9rem}"
"p.sub a{color:var(--accent);text-decoration:none}"
"p.sub a:hover{text-decoration:underline}"
"form{max-width:520px;margin:0 auto}"
"fieldset{border:1px solid var(--border);border-radius:var(--radius);background:var(--card);margin:0 0 16px;padding:16px}"
"legend{padding:0 8px;font-weight:600;font-size:.95rem}"
".row{margin-bottom:14px}"
".row:last-child{margin-bottom:0}"
"label{display:block;font-size:.82rem;color:var(--muted);margin-bottom:4px}"
"input,select{width:100%;padding:9px 10px;border:1px solid var(--border);border-radius:8px;background:var(--bg);color:var(--text);font-size:.95rem;font-family:inherit}"
"input:focus,select:focus{outline:2px solid var(--accent);outline-offset:1px}"
".grid2{display:grid;grid-template-columns:2fr 1fr;gap:12px}"
".hint{font-size:.75rem;color:var(--muted);margin-top:3px}"
".actions{max-width:520px;margin:20px auto 0;text-align:center}"
"button{background:var(--accent);color:var(--accent-text);border:0;padding:12px 32px;border-radius:8px;font-size:1rem;font-weight:600;cursor:pointer}"
"button:disabled{opacity:.6;cursor:default}"
"#toast{position:fixed;left:50%;bottom:24px;transform:translate(-50%,150%);background:var(--card);border:1px solid var(--border);color:var(--text);padding:12px 20px;border-radius:8px;box-shadow:0 4px 16px rgba(0,0,0,.2);transition:transform .25s ease;max-width:90%;text-align:center;font-size:.9rem;z-index:1}"
"#toast.show{transform:translate(-50%,0)}"
"#toast.err{border-color:var(--err);color:var(--err)}"
"#toast.ok{border-color:var(--ok);color:var(--ok)}"
"</style>"
"</head><body>"
"<h1>Temperature Feeds</h1>"
"<p class='sub'><a href='/'>← Back to settings</a></p>"
"<p class='hint' style='max-width:520px;margin:0 auto 16px;text-align:center'>Each feed subscribes to an MQTT topic that publishes a plain numeric temperature (the usual convention for Home Assistant and most MQTT sensors). Up to 4 feeds are shown in a 2x2 grid on the matrix, rotating in every minute. Leave a topic blank to disable that slot.</p>"

"<form id='tempsForm'>"

"<fieldset><legend>Feed 1</legend>"
"<div class='row'><label for='topic0'>MQTT Topic</label><input id='topic0' type='text' name='topic0' value='~TOPIC0~' maxlength='63' placeholder='home/livingroom/temperature'></div>"
"<div class='grid2'>"
"<div class='row'><label for='label0'>Label</label><input id='label0' type='text' name='label0' value='~LABEL0~' maxlength='8' placeholder='LIVING'></div>"
"<div class='row'><label for='unit0'>Reported as</label><select id='unit0' name='unit0'><option value='F'>&deg;F</option><option value='C'>&deg;C</option></select></div>"
"</div>"
"</fieldset>"

"<fieldset><legend>Feed 2</legend>"
"<div class='row'><label for='topic1'>MQTT Topic</label><input id='topic1' type='text' name='topic1' value='~TOPIC1~' maxlength='63' placeholder='home/bedroom/temperature'></div>"
"<div class='grid2'>"
"<div class='row'><label for='label1'>Label</label><input id='label1' type='text' name='label1' value='~LABEL1~' maxlength='8' placeholder='BEDROOM'></div>"
"<div class='row'><label for='unit1'>Reported as</label><select id='unit1' name='unit1'><option value='F'>&deg;F</option><option value='C'>&deg;C</option></select></div>"
"</div>"
"</fieldset>"

"<fieldset><legend>Feed 3</legend>"
"<div class='row'><label for='topic2'>MQTT Topic</label><input id='topic2' type='text' name='topic2' value='~TOPIC2~' maxlength='63' placeholder='home/garage/temperature'></div>"
"<div class='grid2'>"
"<div class='row'><label for='label2'>Label</label><input id='label2' type='text' name='label2' value='~LABEL2~' maxlength='8' placeholder='GARAGE'></div>"
"<div class='row'><label for='unit2'>Reported as</label><select id='unit2' name='unit2'><option value='F'>&deg;F</option><option value='C'>&deg;C</option></select></div>"
"</div>"
"</fieldset>"

"<fieldset><legend>Feed 4</legend>"
"<div class='row'><label for='topic3'>MQTT Topic</label><input id='topic3' type='text' name='topic3' value='~TOPIC3~' maxlength='63' placeholder='home/outdoor/temperature'></div>"
"<div class='grid2'>"
"<div class='row'><label for='label3'>Label</label><input id='label3' type='text' name='label3' value='~LABEL3~' maxlength='8' placeholder='OUTSIDE'></div>"
"<div class='row'><label for='unit3'>Reported as</label><select id='unit3' name='unit3'><option value='F'>&deg;F</option><option value='C'>&deg;C</option></select></div>"
"</div>"
"</fieldset>"

"</form>"
"<div class='actions'><button type='submit' form='tempsForm' id='saveBtn'>Save Feeds</button></div>"
"<div id='toast'></div>"

"<script>"
"document.getElementById('unit0').value='~UNIT0~';"
"document.getElementById('unit1').value='~UNIT1~';"
"document.getElementById('unit2').value='~UNIT2~';"
"document.getElementById('unit3').value='~UNIT3~';"
"function showToast(msg,kind){var t=document.getElementById('toast');t.textContent=msg;t.className='show '+kind;}"
"document.getElementById('tempsForm').addEventListener('submit',function(e){"
"e.preventDefault();"
"var form=e.target;"
"if(!form.reportValidity())return;"
"var btn=document.getElementById('saveBtn');"
"btn.disabled=true;btn.textContent='Saving...';"
"fetch('/savetemps',{method:'POST',body:new FormData(form)}).then(function(r){"
"if(!r.ok)throw new Error('save failed');"
"showToast('Feeds saved.','ok');"
"btn.disabled=false;btn.textContent='Save Feeds';"
"}).catch(function(){"
"showToast('Could not save feeds. Check your connection and try again.','err');"
"btn.disabled=false;btn.textContent='Save Feeds';"
"});"
"});"
"</script>"
"</body></html>";

/*
String index_html = "<!DOCTYPE html><html><body>\
<form id='configForm'>\
SSID:     <input type='text' name='wifi_ssid' value='~WIFI_SSID~' maxlength='50'><br>\
Password: <input type='password' name='wifi_pass' value='~WIFI_PASS~' maxlength='50'><br><br>\
<div>\
<style>input[type='text'][maxlength='3'] {width: calc(3ch + 15px);}</style>\
Timezone: <input type='text' name='timezone' value='~TIMEZONE~' maxlength='3'>\
<span> EST=-5, Central=-6, Mountain=-7, Pacific=-8</span><br>\
</div>\
<div>\
<style>input[type='text'] {width: 20px;}</style>\
24 Hour format: <input type='text' name='military' value='~MILITARY~'>\
<span> Enter Y for 24 hour, Enter N for 12 hour</span><br><br>\
</div>\
<div>\
<style>input[type='text'] {width: 70px;}</style>\
Date Format: <input type='text' name='date_fmt' value='~DATE_FMT~'>\
<span>  M.D.Y,  D.M.Y,  Y.M.D</span><br>\
</div>\
<div>\
<style>input[type='text'] {width: 70px;}</style>\
Daylight Savings Time (true/false): <input type='text' name='dst_sav' value='~DST_SAV~'><br><br>\
</div>\
<div>\
<style>input[type='number'][maxlength='1'] {width: calc(2ch + 15px);}</style>\
Color Palette: <input type='number' name='c_palet' value='~C_PALET~' maxlength='3' min='1' max='7'>\
<span> 1=Cyan,2=Red,3=Blue,4=Yellow,5=Bright Blue,6=Orange,7=Green</span><br>\
</div>\
<div>\
<style>input[type='number'][maxlength='2'] {width: calc(2ch + 15px);}</style>\
Brightness: <input type='number' name='brightness' value='~BRIGHTNESS~' maxlength='2' min='20' max='70'>\
<span> Max is 70, min is 20</span><br><br>\
</div>\
<p>Dim the display for night time hours in 24hr format, enter 0 in both fields to disable</p>\
<div>\
<style>input[type='number'][maxlength='2'] {width: calc(4ch + 15px);}</style>\
Night Start: <input type='number' name='nightStart' value='~NIGHT_START~' maxlength='2' min='0' max='24'><br>\
</div>\
<div>\
<style>input[type='number'][maxlength='2'] {width: calc(4ch + 15px);}</style>\
Night End: <input type='number' name='nightEnd' value='~NIGHT_END~' maxlength='2' min='0' max='24'><br><br>\
</div>\
<p>Use OpenMeteo.io it does not require an account or API key</p>\
<p>Read the weather docs for all the details - weather.pdf</p>\
<div>\
<style>input[type='number'][maxlength='1'] {width: calc(1ch + 15px);}</style>\
Weather Service: <input type='number' name='weatherservice' value='~WEATHER_SERVICE~' maxlength='3' min='1' max='9'>\
<span> 1=WeatherAPI.com, 2=WeatherBit.io, 3=PirateWeather.net, 4=OpenMeteo.io, 5=WeatherUnlocked</span><br>\
</div>\
<div>\
<style>input[type='text'][maxlength='50'] {width: calc(50ch + 15px);}</style>\
API Key:         <input type='text' name='apiKey' value='~API_KEY~' maxlength='50'><br>\
</div>\
Postal Code:     <input type='text' name='postal_code' value='~POSTAL_CODE~'><br>\
Country Code:    <input type='text' name='country_code' value='~COUNTRY_CODE~'><br>\
Latitude:        <input type='text' name='latitude' value='~LATITUDE~'><br>\
Longitude:       <input type='text' name='longitude' value='~LONGITUDE~'><br>\
<div>\
Define:          <input type='text' name='wdefine' value='~WDEFINE~'>\
<span> For most weather services this field will not be used</span><br>\
</div>\
<div>\
<style>input[type='text'][maxlength='1'] {width: calc(1ch + 15px);}</style>\
Metric (Y/N):    <input type='text' name='u_metric' value='~U_METRIC~' maxlength='1'><br>\
</div>\
<div>\
<style>input[type='text'][maxlength='1'] {width: calc(1ch + 15px);}</style>\
Weather Animation (Y/N): <input type='text' name='w_animation' value='~W_ANIMATION~' maxlength='1'><br><br>\
</div>\
<input type='button' onclick='saveSettings()' value='Save'>\
</form>\
<script>\
function saveSettings() {\
console.log('saveSettings() function called');\
var form = document.getElementById('configForm');\
var formData = new FormData(form);\
fetch('/save', {method: 'POST',body: formData}).then(response => {}).catch(error => {});}\
}\
</script>\
</body></html>";

*/

/*
<script>\
function saveSettings() {\
console.log('saveSettings() function called');\
var form = document.getElementById('configForm');\
var formData = new FormData(form);\
fetch('/save', {method: 'POST',body: formData}).then(response => {}).catch(error => {});}\
}\
</script>\
*/

// Looked up per-token while the page streams out of PROGMEM (see handleRoot
// below) instead of building the whole ~10KB page as one heap String first -
// this device only has ~15-30KB of free heap at runtime once WiFi/MQTT/the
// weather client are all up, nowhere near enough to safely do the old
// String-and-replace() approach for a page this size.
String index_html_processor(const String& var) {
  if (var == "WIFI_SSID") return String(c_vars[EV_SSID]);
  if (var == "WIFI_PASS") return String(c_vars[EV_PASS]);
  if (var == "TIMEZONE") return String(c_vars[EV_TZ]);
  if (var == "MILITARY") return String(c_vars[EV_24H]);
  if (var == "DATE_FMT") return String(c_vars[EV_DATEFMT]);
  if (var == "DST_SAV") return String(c_vars[EV_DST]);
  if (var == "C_PALET") return String(c_vars[EV_PALET]);
  if (var == "BRIGHTNESS") return String(c_vars[EV_BRIGHT]);
  if (var == "NIGHT_START") return String(c_vars[EV_NIGHTB]);
  if (var == "NIGHT_END") return String(c_vars[EV_NIGHTE]);
  if (var == "WEATHER_SERVICE") return String(c_vars[EV_WSERVICE]);
  if (var == "API_KEY") return String(c_vars[EV_APIKEY]);
  if (var == "POSTAL_CODE") return String(c_vars[EV_POSTAL]);
  if (var == "COUNTRY_CODE") return String(c_vars[EV_COUNTRY]);
  if (var == "LATITUDE") return String(c_vars[EV_LAT]);
  if (var == "LONGITUDE") return String(c_vars[EV_LONG]);
  if (var == "U_METRIC") return String(c_vars[EV_METRIC]);
  if (var == "W_ANIMATION") return String(c_vars[EV_WANI]);
  if (var == "WDEFINE") return String(c_vars[EV_WDEFINE]);
  return String();
}

void handleRoot(AsyncWebServerRequest *request) {
  request->send_P(200, "text/html", index_html, index_html_processor);
}

// Handle save request
void handleSave(AsyncWebServerRequest *request) {
  for (uint8_t i = 0; i < request->params(); i++) {
    if (request->getParam(i)->name() == "wifi_ssid") {
      strcpy(c_vars[EV_SSID], request->getParam(i)->value().c_str());
    } else if (request->getParam(i)->name() == "wifi_pass") {
      strcpy(c_vars[EV_PASS], request->getParam(i)->value().c_str());
    } else if (request->getParam(i)->name() == "timezone") {
      strcpy(c_vars[EV_TZ], request->getParam(i)->value().c_str());
    } else if (request->getParam(i)->name() == "military") {
        String upperTMP = request->getParam(i)->value();
        upperTMP.toUpperCase();
        strcpy(c_vars[EV_24H], upperTMP.c_str());
    } else if (request->getParam(i)->name() == "date_fmt") {
        String upperTMP = request->getParam(i)->value();
        upperTMP.toUpperCase();
        strcpy(c_vars[EV_DATEFMT], upperTMP.c_str());
    } else if (request->getParam(i)->name() == "dst_sav") {
      strcpy(c_vars[EV_DST], request->getParam(i)->value().c_str());
    } else if (request->getParam(i)->name() == "c_palet") {
      strcpy(c_vars[EV_PALET], request->getParam(i)->value().c_str());
    } else if (request->getParam(i)->name() == "brightness") {
      strcpy(c_vars[EV_BRIGHT], request->getParam(i)->value().c_str());
    } else if (request->getParam(i)->name() == "nightStart") {
      strcpy(c_vars[EV_NIGHTB], request->getParam(i)->value().c_str());
    } else if (request->getParam(i)->name() == "nightEnd") {
      strcpy(c_vars[EV_NIGHTE], request->getParam(i)->value().c_str());
    } else if (request->getParam(i)->name() == "weatherservice") {
      strcpy(c_vars[EV_WSERVICE], request->getParam(i)->value().c_str());
    } else if (request->getParam(i)->name() == "apiKey") {
      strcpy(c_vars[EV_APIKEY], request->getParam(i)->value().c_str());
    } else if (request->getParam(i)->name() == "postal_code") {
      strcpy(c_vars[EV_POSTAL], request->getParam(i)->value().c_str());
    } else if (request->getParam(i)->name() == "country_code") {
      strcpy(c_vars[EV_COUNTRY], request->getParam(i)->value().c_str());
    } else if (request->getParam(i)->name() == "latitude") {
      strcpy(c_vars[EV_LAT], request->getParam(i)->value().c_str());
    } else if (request->getParam(i)->name() == "longitude") {
      strcpy(c_vars[EV_LONG], request->getParam(i)->value().c_str());
    } else if (request->getParam(i)->name() == "u_metric") {
        String upperTMP = request->getParam(i)->value();
        upperTMP.toUpperCase();
        strcpy(c_vars[EV_METRIC], upperTMP.c_str());
    } else if (request->getParam(i)->name() == "w_animation") {
        String upperTMP = request->getParam(i)->value();
        upperTMP.toUpperCase();
        strcpy(c_vars[EV_WANI], upperTMP.c_str());
    } else if (request->getParam(i)->name() == "wdefine") {
      strcpy(c_vars[EV_WDEFINE], request->getParam(i)->value().c_str());
    }
  }

  vars_write();
  request->send(200, "text/plain", "Settings saved");
  delay(1000);
  ESP.restart();  //Always restart device after changes


}

String temps_html_processor(const String& var) {
  for (int i = 0; i < NTEMPFEEDS; i++) {
    if (var == "TOPIC" + String(i)) return String(temp_topic[i]);
    if (var == "LABEL" + String(i)) return String(temp_label[i]);
    if (var == "UNIT" + String(i)) return String(temp_unit[i]);
  }
  return String();
}

void handleTemps(AsyncWebServerRequest *request) {
  request->send_P(200, "text/html", temps_html, temps_html_processor);
}

// Saves the feed topics/labels and, if MQTT is already connected, swaps the
// subscriptions live - no restart needed, unlike the main settings page.
void handleSaveTemps(AsyncWebServerRequest *request) {
  char oldTopic[NTEMPFEEDS][TOPICLEN];
  for (int i = 0; i < NTEMPFEEDS; i++) {
    strncpy(oldTopic[i], temp_topic[i], TOPICLEN - 1);
    oldTopic[i][TOPICLEN - 1] = 0;
  }

  for (uint8_t i = 0; i < request->params(); i++) {
    String pname = request->getParam(i)->name();
    String pval = request->getParam(i)->value();
    for (int f = 0; f < NTEMPFEEDS; f++) {
      if (pname == "topic" + String(f)) {
        strncpy(temp_topic[f], pval.c_str(), TOPICLEN - 1);
        temp_topic[f][TOPICLEN - 1] = 0;
      } else if (pname == "label" + String(f)) {
        // The onboard tiny font only reliably covers space..'Z' (see
        // TinyFont.cpp) - several lowercase letters are undefined/blank.
        // Uppercase here, same as military/date_fmt/u_metric/w_animation.
        pval.toUpperCase();
        strncpy(temp_label[f], pval.c_str(), LABELLEN - 1);
        temp_label[f][LABELLEN - 1] = 0;
      } else if (pname == "unit" + String(f)) {
        temp_unit[f] = (pval == "C") ? 'C' : 'F';
      }
    }
  }

  tempfeeds_save();

  if (mqttClient.connected()) {
    for (int i = 0; i < NTEMPFEEDS; i++) {
      if (oldTopic[i][0] && strcmp(oldTopic[i], temp_topic[i]) != 0) {
        mqttClient.unsubscribe(oldTopic[i]);
        temp_feed_has_value[i] = false;   //topic changed, old value no longer valid
      }
      if (temp_topic[i][0]) mqttClient.subscribe(temp_topic[i]);
    }
  }

  request->send(200, "text/plain", "Feeds saved");
}

void notFound(AsyncWebServerRequest *request) {
  request->send(404, "text/plain", "Not found");
}

// Live device status, polled by the config page's dashboard card
void handleStatus(AsyncWebServerRequest *request) {
  unsigned long weatherAge = lastWeatherOK ? (millis() - lastWeatherSuccessMillis) / 1000 : 0;
  String tempStr = (tempM == -10000) ? String("null") : String(tempM);
  String humiStr = (humiM == -10000) ? String("null") : String(humiM);

  String json = "{";
  json += "\"rssi\":" + String(WiFi.RSSI()) + ",";
  json += "\"heap\":" + String(ESP.getFreeHeap()) + ",";
  json += "\"uptime\":" + String(millis() / 1000) + ",";
  json += "\"temp\":" + tempStr + ",";
  json += "\"humidity\":" + humiStr + ",";
  json += "\"weather_ok\":" + String(lastWeatherOK ? "true" : "false") + ",";
  json += "\"weather_age\":" + String(weatherAge) + ",";
  json += "\"mqtt_enabled\":" + String(strlen(mqtt_broker) > 0 ? "true" : "false") + ",";
  json += "\"mqtt_connected\":" + String(mqttClient.connected() ? "true" : "false");
  json += "}";

  request->send(200, "application/json", json);
}

void web_server() {
  server.on("/", HTTP_GET, handleRoot);
  server.on("/save", HTTP_POST, handleSave);
  server.on("/status", HTTP_GET, handleStatus);
  server.on("/temps", HTTP_GET, handleTemps);
  server.on("/savetemps", HTTP_POST, handleSaveTemps);
  server.onNotFound(notFound);
  server.begin();
}

// MQTT / Home Assistant --------------------------------------------------
// Publish-only telemetry: temperature, humidity, WiFi signal, free memory
// and uptime, with Home Assistant MQTT Discovery so the device shows up
// automatically. Disabled entirely when mqtt_broker (params.h) is blank.

void mqtt_publish_discovery_sensor(String objectId, String name, String unit, String deviceClass, String stateTopic, bool diagnostic) {
  String cfgTopic = "homeassistant/sensor/" + mqttNodeId + "/" + objectId + "/config";
  String payload = "{";
  payload += "\"name\":\"" + name + "\",";
  payload += "\"uniq_id\":\"" + mqttNodeId + "_" + objectId + "\",";
  payload += "\"stat_t\":\"" + stateTopic + "\",";
  if (unit.length()) payload += "\"unit_of_meas\":\"" + unit + "\",";
  if (deviceClass.length()) payload += "\"dev_cla\":\"" + deviceClass + "\",";
  if (diagnostic) payload += "\"ent_cat\":\"diagnostic\",";
  payload += "\"avty_t\":\"" + String(mqtt_prefix) + "/status\",";
  payload += "\"dev\":{\"ids\":[\"" + mqttNodeId + "\"],\"name\":\"" + String(mqtt_device) + "\",\"mf\":\"DIY\",\"mdl\":\"Morphing ClockQ\"}";
  payload += "}";
  mqttClient.publish(cfgTopic.c_str(), payload.c_str(), true);  //retained
}

void mqtt_publish_discovery() {
  String prefix = String(mqtt_prefix);
  String devName = String(mqtt_device);
  String tempUnit = (String(c_vars[EV_METRIC]) == "Y") ? "°C" : "°F";
  mqtt_publish_discovery_sensor("temperature", devName + " Temperature", tempUnit, "temperature", prefix + "/temperature", false);
  mqtt_publish_discovery_sensor("humidity", devName + " Humidity", "%", "humidity", prefix + "/humidity", false);
  mqtt_publish_discovery_sensor("rssi", devName + " WiFi Signal", "dBm", "signal_strength", prefix + "/rssi", true);
  mqtt_publish_discovery_sensor("uptime", devName + " Uptime", "s", "duration", prefix + "/uptime", true);
  mqtt_publish_discovery_sensor("free_heap", devName + " Free Memory", "B", "data_size", prefix + "/free_heap", true);
  mqttDiscoveryPublished = true;
}

void mqtt_publish_state() {
  String prefix = String(mqtt_prefix);
  if (tempM != -10000) mqttClient.publish((prefix + "/temperature").c_str(), String(tempM).c_str(), true);
  if (humiM != -10000) mqttClient.publish((prefix + "/humidity").c_str(), String(humiM).c_str(), true);
  mqttClient.publish((prefix + "/rssi").c_str(), String(WiFi.RSSI()).c_str(), true);
  mqttClient.publish((prefix + "/uptime").c_str(), String(millis() / 1000).c_str(), true);
  mqttClient.publish((prefix + "/free_heap").c_str(), String(ESP.getFreeHeap()).c_str(), true);
  mqttLastPublish = millis();
}

// Incoming MQTT messages - matches the payload against the configured feed
// topics and stores the value for the temps screen. Payload is expected to
// be a plain number (the standard convention for Home Assistant / most
// MQTT temperature sensors), not JSON.
void mqtt_message_callback(char* topic, byte* payload, unsigned int length) {
  char buf[16];
  if (length >= sizeof(buf)) length = sizeof(buf) - 1;
  memcpy(buf, payload, length);
  buf[length] = 0;

  for (int i = 0; i < NTEMPFEEDS; i++) {
    if (temp_topic[i][0] && strcmp(topic, temp_topic[i]) == 0) {
      temp_feed_value[i] = atof(buf);
      temp_feed_has_value[i] = true;
      temp_feed_last_update[i] = millis();
      break;
    }
  }
}

void mqtt_subscribe_feeds() {
  for (int i = 0; i < NTEMPFEEDS; i++) {
    if (temp_topic[i][0]) mqttClient.subscribe(temp_topic[i]);
  }
}

void mqtt_reconnect() {
  String clientId = "MorphingClockQ-" + mqttNodeId;
  String availTopic = String(mqtt_prefix) + "/status";
  bool ok;
  if (strlen(mqtt_user) > 0) {
    ok = mqttClient.connect(clientId.c_str(), mqtt_user, mqtt_pass, availTopic.c_str(), 0, true, "offline");
  } else {
    ok = mqttClient.connect(clientId.c_str(), NULL, NULL, availTopic.c_str(), 0, true, "offline");
  }
  if (ok) {
    Serial.println("MQTT connected");
    mqttClient.publish(availTopic.c_str(), "online", true);
    if (!mqttDiscoveryPublished) mqtt_publish_discovery();
    mqtt_publish_state();
    mqtt_subscribe_feeds();
  } else {
    Serial.print("MQTT connect failed, rc=");
    Serial.println(mqttClient.state());
  }
}

void mqtt_setup() {
  if (strlen(mqtt_broker) == 0) return;   //MQTT disabled - leave mqtt_broker blank in params.h to opt out
  mqttNodeId = "morphingclockq_" + String(ESP.getChipId(), HEX);
  mqttClient.setServer(mqtt_broker, atoi(mqtt_port));
  mqttClient.setCallback(mqtt_message_callback);
}

//Setup Weather services
void select_weatherservice() {
  switch (atoi(c_vars[EV_WSERVICE])) {
    case 1:
      weatherserver = String("api.weatherapi.com");
      weather_refresh = 5;
      break;
    case 2:
      weatherserver = String("api.weatherbit.io");
      weather_refresh = 30;  //Must be at least 30 due to 50 calls per day limit
      break;
    case 3:
      weatherserver = String("api.pirateweather.net");
      weather_refresh = 5;
      break;
    case 4:
      weatherserver = String("api.open-meteo.com");
      weather_refresh = 5;
      break;
    case 5:
      weatherserver = String("api.weatherunlocked.com");
      weather_refresh = 5;
      break;
    case 7:  //Not working
      weatherserver = String("dataservice.accuweather.com");
      weather_refresh = 30;
      break;
    default:
      Serial.println("Invalid weather service setup");

  }
}


// Color palette
void select_palette() {
  int x;
  x = atoi(c_vars[EV_PALET]);

  switch (x) {
    case 1:
      cc_time = cc_cyan;
      cc_wind = cc_ylw;
      cc_date = cc_grn;
      cc_wtext = cc_wht;
      break;
    case 2:
      cc_time = cc_red;
      cc_wind = cc_ylw;
      cc_date = cc_blu;
      cc_wtext = cc_grn;
      break;
    case 3:
      cc_time = cc_blu;
      cc_wind = cc_grn;
      cc_date = cc_ylw;
      cc_wtext = cc_wht;
      break;
    case 4:
      cc_time = cc_ylw;
      cc_wind = cc_cyan;
      cc_date = cc_blu;
      cc_wtext = cc_grn;
      break;
    case 5:
      cc_time = cc_bblu;
      cc_wind = cc_grn;
      cc_date = cc_ylw;
      cc_wtext = cc_grn;
      break;
    case 6:
      cc_time = cc_org;
      cc_wind = cc_red;
      cc_date = cc_grn;
      cc_wtext = cc_ylw;
      break;
    case 7:
      cc_time = cc_grn;
      cc_wind = cc_ppl;
      cc_date = cc_cyan;
      cc_wtext = cc_ylw;
      break;
    default:
      cc_time = cc_cyan;
      cc_wind = cc_ylw;
      cc_date = cc_grn;
      cc_wtext = cc_wht;
      break;
  }
}

//#ifdef ESP8266
// ISR for display refresh
void display_updater() {
  int x;
  x = atoi(c_vars[EV_BRIGHT]);
  if (x > 70 or x < 0)
    x = 70;

//Change brightness for day/nightime

 if (atoi(c_vars[EV_NIGHTB]) != 0 && atoi(c_vars[EV_NIGHTE]) != 0) {
  if ( atoi(c_vars[EV_NIGHTE]) < atoi(c_vars[EV_NIGHTB]) ) {
    if (hh24 >= atoi(c_vars[EV_NIGHTB]) || hh24 < atoi(c_vars[EV_NIGHTE])) {
      x = 5;
    }
  } else {
    if ( hh24 >= atoi(c_vars[EV_NIGHTB]) && hh24 < atoi(c_vars[EV_NIGHTE]) ) {
      x = 5;
    }
  }
 }

  display.display(x);  //set brightness
}

//#endif

bool toBool(String s) {
  return s.equals("true");
}

int vars_read() {
  File varf = LittleFS.open("/mvars2.cfg", "r");
  if (!varf) {
    Serial.println("Failed to open config file");
    return 0;
  }
  //read vars
  for (int i = 0; i < NVARS; i++) {
    for (int j = 0; j < LVARS; j++) {
      c_vars[i][j] = (char)varf.read();
    //  Serial.print(c_vars[i][j]);
    }
  //  Serial.println(":");
  }

  varf.close();
  return 1;
}

int vars_write() {
  Serial.println("Writing config file ....");
  File varf = LittleFS.open("/mvars2.cfg", "w");
  
  for (int i = 0; i < NVARS; i++) {
    for (int j = 0; j < LVARS; j++) {
      if (varf.write(c_vars[i][j]) != 1)
        Serial.println("error writing var");
 //     else
 //       Serial.print(c_vars[i][j]);
    }

  }
  varf.close();
  Serial.println("Finished writing config");
  return 1;
}

//Routine to remove the config file - Used for development purposes
int vars_remove() {
 Serial.println("Remove config file");
 if (LittleFS.exists("/mvars2.cfg")) {
    if (LittleFS.remove("/mvars2.cfg")) {
      Serial.println("File deleted successfully");
    } else {
      Serial.println("Failed to delete file");
    }
 }
 return 0;
}

//MQTT temperature feeds: topic+label pairs, stored separately from the main
//config so this optional feature doesn't touch the NVARS/LVARS format above.
void tempfeeds_load() {
  char defaultUnit = (String(c_vars[EV_METRIC]) == "Y") ? 'C' : 'F';
  for (int i = 0; i < NTEMPFEEDS; i++) {
    temp_topic[i][0] = 0;
    temp_label[i][0] = 0;
    temp_unit[i] = defaultUnit;
  }
  File f = LittleFS.open("/mtemps.cfg", "r");
  if (!f) return;
  JsonDocument tdoc;
  DeserializationError err = deserializeJson(tdoc, f);
  f.close();
  if (err) {
    Serial.println("Temp feeds: config file unreadable, using defaults");
    return;
  }
  JsonArray arr = tdoc["feeds"];
  int i = 0;
  for (JsonObject o : arr) {
    if (i >= NTEMPFEEDS) break;
    const char* t = o["topic"] | "";
    const char* l = o["label"] | "";
    const char* u = o["unit"] | "";
    strncpy(temp_topic[i], t, TOPICLEN - 1);
    temp_topic[i][TOPICLEN - 1] = 0;
    strncpy(temp_label[i], l, LABELLEN - 1);
    temp_label[i][LABELLEN - 1] = 0;
    // Normalizes labels saved before this was fixed to uppercase on save.
    for (char *p = temp_label[i]; *p; p++) *p = toupper((unsigned char)*p);
    temp_unit[i] = (u[0] == 'C' || u[0] == 'F') ? u[0] : defaultUnit;
    i++;
  }
}

void tempfeeds_save() {
  JsonDocument tdoc;
  JsonArray arr = tdoc["feeds"].to<JsonArray>();
  for (int i = 0; i < NTEMPFEEDS; i++) {
    JsonObject o = arr.add<JsonObject>();
    o["topic"] = temp_topic[i];
    o["label"] = temp_label[i];
    o["unit"] = String(temp_unit[i]);
  }
  File f = LittleFS.open("/mtemps.cfg", "w");
  if (!f) {
    Serial.println("Temp feeds: unable to open config file for writing");
    return;
  }
  serializeJson(tdoc, f);
  f.close();
}

bool tempfeeds_any_configured() {
  for (int i = 0; i < NTEMPFEEDS; i++) {
    if (temp_topic[i][0]) return true;
  }
  return false;
}

/*  Not used
unsigned char h2int(char c) {
  if (c >= '0' && c <= '9') {
    return ((unsigned char)c - '0');
  }
  if (c >= 'a' && c <= 'f') {
    return ((unsigned char)c - 'a' + 10);
  }
  if (c >= 'A' && c <= 'F') {
    return ((unsigned char)c - 'A' + 10);
  }
  return (0);
}

//Strip out URL encoding
String urldecode(String str) {

  String encodedString = "";
  char c;
  char code0;
  char code1;
  for (int i = 0; i < str.length(); i++) {
    c = str.charAt(i);
    if (c == '+') {
      encodedString += ' ';
    } else if (c == '%') {
      i++;
      code0 = str.charAt(i);
      i++;
      code1 = str.charAt(i);
      c = (h2int(code0) << 4) | h2int(code1);
      encodedString += c;
    } else {

      encodedString += c;
    }

    yield();
  }

  return encodedString;
}
*/

//Debugging
void show_config_vars() {
  Serial.println("From config file ....");
  return;

  Serial.print("SSID=");
  Serial.println(c_vars[EV_SSID]);
  Serial.print("Password=");
  Serial.println(c_vars[EV_PASS]);
  Serial.print("Timezone=");
  Serial.println(c_vars[EV_TZ]);
  Serial.print("Military=");
  Serial.println(c_vars[EV_24H]);
  Serial.print("Metric=");
  Serial.println(c_vars[EV_METRIC]);
  Serial.print("Date-Format=");
  Serial.println(c_vars[EV_DATEFMT]);
  Serial.print("apiKey=");
  Serial.println(c_vars[EV_APIKEY]);
  Serial.print("Post Code=");
  Serial.println(c_vars[EV_POSTAL]);
  Serial.print("DST=");
  Serial.println(c_vars[EV_DST]);
  Serial.print("Weather Animation=");
  Serial.println(c_vars[EV_WANI]);
  Serial.print("Color Palette=");
  Serial.println(c_vars[EV_PALET]);
  Serial.print("Brightness=");
  Serial.println(c_vars[EV_BRIGHT]);
  Serial.print("Longitude=");
  Serial.println(c_vars[EV_LONG]);
  Serial.print("Latitude=");
  Serial.println(c_vars[EV_LAT]);
  Serial.print("Country Code=");
  Serial.print(c_vars[EV_COUNTRY]);
  Serial.print("Weather Service=");
  Serial.println(c_vars[EV_WSERVICE]);
  Serial.print("Night Begin=");
  Serial.println(c_vars[EV_NIGHTB]);
  Serial.print("Night End=");
  Serial.println(c_vars[EV_NIGHTE]);
  Serial.print("Weather Define=");
  Serial.println(c_vars[EV_WDEFINE]);
  
}

//If the config file is not setup copy from params.h
void init_config_vars() {
  Serial.println("Initialize vars from params.h");
  strcpy(c_vars[EV_SSID], wifi_ssid);
  strcpy(c_vars[EV_PASS], wifi_pass);
  strcpy(c_vars[EV_TZ], timezone);
  strcpy(c_vars[EV_24H], military);
  strcpy(c_vars[EV_METRIC], u_metric);
  strcpy(c_vars[EV_DATEFMT], date_fmt);
  strcpy(c_vars[EV_APIKEY], apiKey);
  strcpy(c_vars[EV_POSTAL], postal_code);
  strcpy(c_vars[EV_DST], dst_sav);
  strcpy(c_vars[EV_WANI], w_animation);
  strcpy(c_vars[EV_PALET], c_palet);
  strcpy(c_vars[EV_BRIGHT], brightness);
  strcpy(c_vars[EV_LONG], longitude);
  strcpy(c_vars[EV_LAT], latitude);
  strcpy(c_vars[EV_COUNTRY], country_code);
  strcpy(c_vars[EV_WSERVICE], weatherservice);
  strcpy(c_vars[EV_NIGHTB], nightStart);
  strcpy(c_vars[EV_NIGHTE], nightEnd);
  strcpy(c_vars[EV_WDEFINE], wdefine);

  vars_write();

}

//Wifi Connection
int connect_wifi(String n_wifi, String n_pass) {
  int c_cnt = 0;
  Serial.print("Trying WiFi Connect:");
  Serial.println(n_wifi);

  WiFi.hostname(WiFi_hostname);  //hostname not in params.h

  WiFi.begin(n_wifi, n_pass);
  WiFi.mode(WIFI_STA);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
    c_cnt++;
    if (c_cnt > 50) {
      Serial.println("Wifi Connect Failed");
      return 1;
    }
  }
  Serial.println("success!");
  Serial.print("IP Address is: ");
  Serial.println(WiFi.localIP());  //
  return 0;
}

void setup_OTA()
{
    ArduinoOTA.onStart([]() {
        Serial.println("Start updating...");
    });
    
    ArduinoOTA.onEnd([]() {
        Serial.println("\nUpdate Complete!");
    });

    ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
        Serial.printf("Progress: %u%%\r", (progress * 100) / total);
    });

    ArduinoOTA.onError([](ota_error_t error) {
        Serial.printf("Error[%u]: ", error);
        if (error == OTA_AUTH_ERROR) Serial.println("Auth Failed");
        else if (error == OTA_BEGIN_ERROR) Serial.println("Begin Failed");
        else if (error == OTA_CONNECT_ERROR) Serial.println("Connect Failed");
        else if (error == OTA_RECEIVE_ERROR) Serial.println("Receive Failed");
        else if (error == OTA_END_ERROR) Serial.println("End Failed");
    });

    ArduinoOTA.begin();
    Serial.println("Ready for OTA updates.");
}

//Convert wind direction from degrees to North,South etc...
int convert_windir(String x) {
  int w;
  w = round(((x.toInt() % 360)) / 45.0) + 1;
  return w;
}

//
//SETUP BEGIN
//
void setup() {
  Serial.begin(9600);
  while (!Serial)
    delay(500);  //delay for Leonardo
    display.begin(16);
  //     display.setDriverChip(FM6126A);
  //     display.setMuxDelay(0,1,0,0,0);

#ifdef ESP8266
  display_ticker.attach(0.002, display_updater);
#endif

  TFDrawText(&display, String(" MORPH CLOCKQ  "), 0, 1, cc_blu);
  TFDrawText(&display, String("  STARTING UP  "), 0, 10, cc_blu);

  //Use this for serial console delay to see all serial.prints for debugging
  //Serial.println("Waiting for input from keyboard before continuing .....");
  //while (Serial.available() == 0 ) {}
 

  Serial.println("Setup begin");

  // Read the config file
  if (LittleFS.begin()) {
    if (!vars_read()) {
      Serial.println("Unable to open config file, will create it");
      init_config_vars();  //Copy from params.h to EV array
    }
  } else {
    Serial.println("LittleFS Initialization...failed");
  }

  String lstr = String("TIMEZONE:") + String(c_vars[EV_TZ]);
  TFDrawText(&display, lstr, 4, 24, cc_cyan);

  //connect to wifi network

  if (connect_wifi(c_vars[EV_SSID], c_vars[EV_PASS]) == 1) {  // Try settings in config file
    TFDrawText(&display, String("WIFI FAILED CONFIG"), 1, 10, cc_grn);
    if (connect_wifi(wifi_ssid, wifi_pass) == 1) {  // Try settings in params.h
      Serial.println("Cannot connect to anything, RESTART ESP");
      TFDrawText(&display, String("WIFI FAILED PARAMS.H"), 1, 10, cc_grn);
      resetclock();
    }
  }

  TFDrawText(&display, String("WIFI CONNECTED "), 3, 10, cc_grn);
  TFDrawText(&display, String(WiFi.localIP().toString()), 4, 17, cc_grn);

  select_palette();
  select_weatherservice();
  tempfeeds_load();
  web_server();  //Start AsyncWebServer
  mqtt_setup();

  getWeather();

  //start NTP
  Serial.print("TimeZone for NTP.Begin:");
  Serial.println(c_vars[EV_TZ]);
  NTP.begin(ntpsvr, String(c_vars[EV_TZ]).toInt(), toBool(String(c_vars[EV_DST])));
  NTP.setInterval(10);  //force rapid sync in 10sec
  //
  NTP.onNTPSyncEvent([](NTPSyncEvent_t ntpEvent) {
    switch (ntpEvent) {
      case noResponse:
        Serial.print("Time Sync error: ");
        Serial.println("NTP server not reachable");
        break;
      case invalidAddress:
        Serial.print("Time Sync error: ");
        Serial.println("Invalid NTP server address");
        break;
      default:
        Serial.print("Got NTP time: ");
        Serial.println(NTP.getTimeDateString(NTP.getLastNTPSync()));
        ntpsync = 1;
        break;
    }
  });

  //prep screen for clock display

  display.fillScreen(0);

  setup_OTA();
}
// End Setup

//Get the weather, parse the JSON response
void getWeather() {

  weatherCode = -10000;
  humiM = -10000;
  wind_dir = -10000;
  wind_speed = -10000;
  isDay = -10000;
  float float_tmp;
  
  bool latlong;

  ForceWeatherCheck = false;  //If we don't get a valid response override the interval for checking the weather
  bool noTemp = false;
  String pod = "";
  String uom = "";
  String cord = "";
  String url = "";
  String loc = "";
  String WeatherTXT = "";
  
  //If the weather API keys are in the array it will use them instead of the config file
   if ( apikeys[atoi(c_vars[EV_WSERVICE]) - 1].length() != 0) {
     String apiKey = apikeys[ atoi(c_vars[EV_WSERVICE]) - 1 ] ;
     strcpy(c_vars[EV_APIKEY], apiKey.c_str());
   }

  if (!sizeof(apiKey) && String(c_vars[EV_WSERVICE]) != "4") {  //Open-meteo does not require API key
    Serial.println("Weather: Missing API KEY");
    lastWeatherOK = false;
    return;
  }

  if ( !client.connect(weatherserver, 80)) {
    Serial.print("Weather: Unable to connect ");
    Serial.println(weatherserver);
    ForceWeatherCheck = true;
    failed_connect++;
    lastWeatherOK = false;
    if (failed_connect >= 10) {
      Serial.println("Weather: 10 failed attempts to connect.  Reset");
      resetclock();
    }
    return;
  }

  //Is Latitude & Longtitude setup?
  loc = String(c_vars[EV_LAT]) + String(c_vars[EV_LONG]);
  if (loc.length() < 3)
    latlong = false;
  else
    latlong = true;

  //Build GET request per weather service API
  switch (atoi(c_vars[EV_WSERVICE])) {
    case 1:  //weatherAPI
      if (latlong)
        loc = String(c_vars[EV_LAT]) + "," + String(c_vars[EV_LONG]);
      else
        loc = String(c_vars[EV_POSTAL]);  //No lat/long so use the postal code for location

        url = "/v1/current.json?key=" + String(c_vars[EV_APIKEY]) + "&q=" +  String(loc);
      break;
    case 2:  //WeatherBit
      if (latlong)
        loc = "lat=" + String(c_vars[EV_LAT]) + "&lon=" + String(c_vars[EV_LONG]);
      else
        loc = "postal_code=" + String(c_vars[EV_POSTAL]);

      if (String(c_vars[EV_METRIC]) == "Y")
        uom = "&units=M";
      else
        uom = "&units=I";
      
      url = "/v2.0/current?" + String(loc) + String(uom) + "&key=" + String(c_vars[EV_APIKEY]) + "&include=minutely";
      break;
    case 3:  //PirateWeather
      loc = String(c_vars[EV_LAT]) + "," + String(c_vars[EV_LONG]);
      if (String(c_vars[EV_METRIC]) == "Y")
        uom = "?units=ca";
      else
        uom = "?units=us";
      
      url = "/forecast/" + String(c_vars[EV_APIKEY]) + "/" + String(loc) + String(uom) + "&exclude=minutely,hourly,daily";
      break;
    case 4:  //Openmeteo
      if (String(c_vars[EV_METRIC]) == "Y")
        uom = "&temperature_unit=celsius&wind_speed_unit=ms";
      else
        uom = "&temperature_unit=fahrenheit&wind_speed_unit=mph";
                                                            
       url = "/v1/forecast?latitude=" + String(c_vars[EV_LAT]) + "&longitude=" + String(c_vars[EV_LONG]) + "&current=temperature_2m,relative_humidity_2m,weather_code,wind_speed_10m,wind_direction_10m,is_day" + String(uom);
       break;
    case 5:  //WeatherUnlocked  this service requires a 2nd key, we will use WDEFINE to store it
      if (latlong)
        loc = String(c_vars[EV_LAT]) + "," + String(c_vars[EV_LONG]);
      else
        loc = String(c_vars[EV_COUNTRY]) + "." + String(c_vars[EV_POSTAL]);

      url = "/api/current/" + String(loc) + "?app_id=" + String(c_vars[EV_WDEFINE]) + "&app_key=" + String(c_vars[EV_APIKEY]);
      break;
    case 7:  //AccuWeather (not working)
      url = "/currentconditions/v1/" + String(c_vars[EV_POSTAL]) + "?apikey=" + String(c_vars[EV_APIKEY]) + "&details=true";
      break;
    default:
      Serial.println("Invalid weather service configured");
      lastWeatherOK = false;
      return;

  }

/*
  Serial.print("Host:");
  Serial.println(String(weatherserver));
  Serial.print("URL:");
  Serial.println(url);
*/

//Send GET Request
  client.print("GET " + url + " HTTP/1.1\r\n" + "Host: " + String(weatherserver) + "\r\n" + "Accept: application/json\r\n" + "Connection: close\r\n\r\n");



// Sample response from weatherbit.io
// {"count":1,"data":[{"app_temp":64.3,"aqi":42,"city_name":"Summerville","clouds":50,"country_code":"US","datetime":"2024-04-22:20",
//  "dewpt":42.5,"dhi":112.58,"dni":879.32,"elev_angle":48.07,"ghi":759.58,"gust":18.3,"h_angle":60,"lat":33.028,"lon":-80.1739,
//  "ob_time":"2024-04-22 20:43","pod":"d","precip":0,"pres":1016,"rh":42,"slp":1018.7451,"snow":0,"solar_rad":702,"sources":["rtma","radar","satellite"],
//  "state_code":"SC","station":"F7658","sunrise":"10:40","sunset":"23:56","temp":66,"timezone":"America/New_York","ts":1713818620,"uv":4.0905547,"vis":9.9,
//  "weather":{"code":802,"icon":"c02d","description":"Scattered clouds"},"wind_cdir":"NNW","wind_cdir_full":"north-northwest","wind_dir":344,"wind_spd":9}]}

// Sample response from api.weatherapi.com
// {"location":{"name":"Summerville","region":"South Carolina","country":"USA","lat":33,"lon":-80,"tz_id":"America/New_York","localtime_epoch":1714070832,
//  "localtime":"2024-04-25 14:47"},"current":{"temp_c":26.6,"temp_f":79.9,"is_day":1,"condition":{"text":"Sunny","icon":"//cdn.weatherapi.com/weather/64x64/day/113.png",
//  "code":1000},"wind_mph":4.3,"wind_kph":6.8,"wind_degree":3,"wind_dir":"N","humidity":34,"cloud":21}}

// Sample response from open-meteo
// {"latitude":33,"longitude":-80,"generationtime_ms":0.09107589721679688,"utc_offset_seconds":0,"timezone":"GMT","timezone_abbreviation":"GMT","elevation":29.0,
// "current_units":{"time":"iso8601","interval":"seconds","temperature_2m":"°F","relative_humidity_2m":"%","weather_code":"wmo code","wind_speed_10m":"mp/h","wind_direction_10m":"°"},
// "current":{"time":"2024-04-28T13:15","interval":900,"temperature_2m":70.3,"relative_humidity_2m":69,"weather_code":0,"wind_speed_10m":6.7,"wind_direction_10m":111}}

// Sample response from WeatherUnlocked
// {"lat":32,"lon":-80,"alt_m":14.0,"alt_ft":45.93,"wx_desc":"Mostly cloudy","wx_code":1,"wx_icon":"PartlyCloudyDay.gif","temp_c":28.3,"temp_f":82.94,"feelslike_c":29.39,
// "feelslike_f":84.9,"humid_pct":57.0,"windspd_mph":10.56,"windspd_kmh":17.0,"windspd_kts":9.18,"windspd_ms":4.72,"winddir_deg":200.0,"winddir_compass":"SSW","cloudtotal_pct":75.0,
// "vis_km":16.0,"vis_mi":9.94,"vis_desc":null,"slp_mb":1018.6,"slp_in":30.16,"dewpoint_c":18.98,"dewpoint_f":66.16}

// Sample response from PirateWeather
// {"latitude":33,"longitude":-80,"timezone":"America/New_York","offset":-4,"elevation":89,"currently":{"time":1716214260,"summary":"Clear","icon":"clear-day",
// "nearestStormDistance":120.8,"nearestStormBearing":23,"precipIntensity":0,"precipProbability":0,"precipIntensityError":0,"precipType":"none","temperature":71.42,
// "apparentTemperature":70.94,"dewPoint":58.37,"humidity":0.72,"pressure":1012.13,"windSpeed":10.34,"windGust":15.51,"windBearing":39,"cloudCover":0.12,"uvIndex":4.3,
// "visibility":10,"ozone":352.47},"alerts":[],"flags":{"sources":["ETOPO1","gfs","gefs","hrrrsubh","hrrr_0-18","nbm","nbm_fire","hrrr"],
// "sourceTimes":{"hrrr_subh":"2024-05-20 12Z","hrrr_0-18":"2024-05-20 11Z","nbm":"2024-05-20 11Z","nbm_fire":"2024-05-20 06Z","hrrr_18-48":"2024-05-20 06Z","gfs":"2024-05-20 06Z",
// "gefs":"2024-05-20 06Z"},"nearest-station":0,"units":"us","version":"V2.0.7"}}




//  Serial.print("Free heap memory: ");
//  Serial.print(ESP.getFreeHeap());
//  Serial.println(" bytes");
//  Serial.println(ESP.getMaxFreeBlockSize());


  client.setTimeout(600);    //We need to reduce the timeout delay for the readStringUntil
  Serial.print("Reading data from: ");
  Serial.println(weatherserver);

  tmp_line = client.readStringUntil('{');   //Toss header, eat all the data until first char of JSON data
  Serial.println(tmp_line);

// We need to restore the brace that was removed during the header strip
  tmp_line = "{" + client.readString(); // JSON string does not have a terminator, timeout will end readstring
  if (tmp_line.length() < 3) {
    Serial.println("Weather: Unable to retrieve JSON data");
    ForceWeatherCheck = true;
    lastWeatherOK = false;
    return;
  }

//  Serial.println(tmp_line);  //Take this out after debugging, it slows down the clock
  

//Parse JSON Weather response
  
DeserializationError error = deserializeJson(doc, tmp_line);
if (error) {
  Serial.print("ERROR: DeserializeJson() returned ");
  Serial.println(error.c_str());
  ForceWeatherCheck = true;
  lastWeatherOK = false;
  return;
}

switch (atoi(c_vars[EV_WSERVICE])) {
  case 1:  //weatherAPI
    if (String(c_vars[EV_METRIC]) == "Y") {
      if (!doc["current"]["temp_c"]) { noTemp = true; break; }
      tempM = doc["current"]["temp_c"];
      wind_speed = doc["current"]["wind_kph"];
    }
    else {
      if (!doc["current"]["temp_f"]) { noTemp = true; break; }
      tempM = doc["current"]["temp_f"];
      wind_speed = doc["current"]["wind_mph"];
    }
    humiM = doc["current"]["humidity"];
    wind_dir = convert_windir((doc["current"]["wind_degree"]));
    weatherCode = doc["current"]["condition"]["code"];
    isDay = doc["current"]["is_day"];
    break;
  case 2:  //WeatherBit
    if (!doc["data"][0]["app_temp"]) { noTemp = true; break; }
    tempM = doc["data"][0]["app_temp"];
    wind_speed = doc["data"][0]["wind_spd"];
    wind_dir = convert_windir((doc["data"][0]["wind_dir"]));
    humiM = doc["data"][0]["rh"];
    weatherCode = doc["data"][0]["weather"]["code"];
    pod = doc["data"][0]["pod"].as<String>();
    if (pod == "d")
      isDay = 1;
    else
      isDay = 0;
    break;
  case 3:  //PirateWeather
    if (!doc["currently"]["temperature"]) { noTemp = true; break; }
    tempM = doc["currently"]["temperature"];
    wind_speed = doc["currently"]["windSpeed"];
    wind_dir = convert_windir((doc["currently"]["windBearing"]));
    float_tmp = doc["currently"]["humidity"];
    humiM = float_tmp * 100;
    weatherCode = 0;  //They don't support it
    //const char *xyz = doc["currently"]["icon"];
    break;
  case 4:  //OpenMeteo
    if (!doc["current"]["temperature_2m"]) { noTemp = true; break; }
    tempM = doc["current"]["temperature_2m"];
    wind_speed = doc["current"]["wind_speed_10m"];
    wind_dir = convert_windir((doc["current"]["wind_direction_10m"]));
    humiM = doc["current"]["relative_humidity_2m"];
    weatherCode = doc["current"]["weather_code"];
    isDay = doc["current"]["is_day"];
    break;
  case 5:  //WeatherUnlocked
    if (String(c_vars[EV_METRIC]) == "Y") {
      if (!doc["temp_c"]) { noTemp = true; break; }
      tempM = doc["temp_c"];
      wind_speed = doc["current"]["wind_kph"];
      }
    else {
      if (!doc["temp_f"]) { noTemp = true; break; }
      tempM = doc["temp_f"];
      wind_speed = doc["windspd_mph"];
    }
    humiM = doc["humid_pct"];
    wind_dir = convert_windir((doc["winddir_deg"]));
    weatherCode = doc["wx_code"];
    break;
  case 7:  //Accuweather
    if (!doc["Temperature"]["Imperial"]["Value"]) { noTemp = true; break; }
    tempM = doc["Temperature"]["Imperial"]["Value"];
    humiM = doc["RelativeHumidity"];
    wind_dir = convert_windir((doc["Wind"]["Direction"]["Degrees"]));
    wind_speed = doc["Wind"]["Speed"]["Imperial"]["Value"];
    break;
}

//If we could not find the key for the temperature no sense in continuing
if (noTemp == true) {
  Serial.println("Unable to find temperature key in JSON table");
  lastWeatherOK = false;
  return;
}

lastWeatherOK = true;
lastWeatherSuccessMillis = millis();

//Convert weather codes to text or animation
  switch (atoi(c_vars[EV_WSERVICE])) {
    case 1:
      convert_weathercode_weatherAPI();
      break;
    case 2:
      convert_weathercode_weatherbitIO();
      break;
    case 4:
      convert_weathercode_openmeteo();
      break;
    case 5:
      convert_weathercode_weatherUnlocked();
      break;
  }

//  Need to check for night time and use different animation scenes
    if (isDay == 0) {      
      switch (codeWT) {
        case 1:
          codeWA = 8;    //Clear night
          break;
        case 2:
          codeWA = 10;   //Partly cloudy night
          break;
        case 3:
          codeWA = 11;   //Cloudy night
          break;
        case 8:
          codeWA = 8;    //Clear night
          break;
        case 9:
          codeWA = 9;    //Foggy night
          break;
        case 10:
          codeWA = 11;   //Cloudy night
          break;
      }
    }
  

/*
//Comment out after debugging is done all these Serial.print lines
  Serial.print("Temp:");
  Serial.println(tempM);
  Serial.print("Humidity:");
  Serial.println(humiM);
  Serial.print("Wind_mph:");
  Serial.println(wind_speed);
  Serial.print("Wind_Direction:");
  Serial.println(wind_dir);
  Serial.print("Weathercode:");
  Serial.println(weatherCode);
  Serial.print("isDay:");
  Serial.println(isDay);
  Serial.print("codeWT:");
  Serial.println(codeWT);
  Serial.print("codeWA:");
  Serial.println(codeWA);
*/

}
// End of Get Weather

#include "TinyIcons.h"
#include "WeatherIcons.h"

int xo = 1, yo = 26;
char use_ani = 0;

void convert_weathercode_weatherAPI() {

  codeWT = 0;
  codeWA = 0;
  switch (weatherCode) {
    case 1000:
      codeWT = 1;
      codeWA = 1;
      break;
    case 1003:
      codeWT = 2;
      codeWA = 2;
      break;
    case 1006:
      codeWT = 10;
      codeWA = 10;
      break;
    case 1009:
      codeWT = 3;
      codeWA = 3;
      break;
    case 1030:
      codeWT = 12;
      codeWA = 7;
    case 1063:
      codeWT = 4;
      codeWA = 4;
      break;
    case 1066:
      codeWT = 6;
      codeWA = 6;
      break;
    case 1069:
      codeWT = 14;
      codeWA = 4;
      break;
    case 1072:
      codeWT = 15;
      codeWA = 4;
      break;
    case 1087:
      codeWT = 24;
      codeWA = 5;
      break;
    case 1114:
      codeWT = 6;
      codeWA = 6;
      break;
    case 1117:
      codeWT = 11;
      codeWA = 6;
      break;
    case 1135:
      codeWT = 9;
      codeWA = 9;
      break;
    case 1147:
      codeWT = 21;
      codeWA = 9;
      break;
    case 1150:
      codeWT = 17;
      codeWA = 4;
      break;
    case 1153:
      codeWT = 17;
      codeWA = 4;
      break;
    case 1168:
      codeWT = 22;
      codeWA = 4;
      break;
    case 1171:
      codeWT = 22;
      codeWA = 4;
      break;
    case 1180 ... 1195:
      codeWT = 4;
      codeWA = 4;
      break;
    case 1198 ... 1201:
      codeWT = 15;
      codeWA = 4;
      break;
    case 1204 ... 1207:
      codeWT = 14;
      codeWA = 4;
      break;
    case 1210 ... 1225:
      codeWT = 6;
      codeWA = 6;
      break;
    case 1237:
      codeWT = 18;
      codeWA = 4;
      break;
    case 1240 ... 1243:
      codeWT = 16;
      codeWA = 4;
      break;
    case 1246:
      codeWT = 4;
      codeWA = 4;
      break;
    case 1249 ... 1252:
      codeWT = 14;
      codeWA = 4;
      break;
    case 1255 ... 1258:
      codeWT = 23;
      codeWA = 4;
      break;
    case 1261 ... 1264:
      codeWT = 18;
      codeWA = 4;
      break;
    case 1273 ... 1276:
      codeWT = 5;
      codeWA = 5;
      break;
    case 1279 ... 1282:
      codeWT = 6;
      codeWA = 6; 
      break;
    default:
      Serial.print("Weather code not mapped:");
      Serial.println(weatherCode);
      break;
  }

}

void convert_weathercode_openmeteo() {
  codeWT = 0;
  codeWA = 0;
  switch (weatherCode) {
    case 0:
      codeWT = 1;
      codeWA = 1;
      break;
    case 1:
      codeWT = 1;
      codeWA = 1;
      break;
    case 2:
      codeWT = 2;
      codeWA = 2;
      break;
    case 3:
      codeWT = 3;
      codeWA = 3;
      break;
    case 45 ... 48:
      codeWT = 9;
      codeWA = 9;
      break;
    case 51 ... 55:
      codeWT = 17;
      codeWA = 4;
      break;
    case 56 ... 57:
      codeWT = 22;
      codeWA = 4;
      break;
    case 61 ... 65:
      codeWT = 4;
      codeWA = 4;
      break;
    case 66 ... 67:
      codeWT = 15;
      codeWA = 4;
      break;
    case 71 ... 77:
      codeWT = 6;
      codeWA = 6;
      break;
    case 80 ... 86:
      codeWT = 16;
      codeWA = 4;
      break;
    case 95 ... 99:
      codeWT = 5;
      codeWA = 5;
      break;
    default:
      Serial.print("Weather code not mapped:");
      Serial.println(weatherCode);
      break;
  }

}


void convert_weathercode_weatherbitIO() {

  codeWA = 0;
  codeWT = 0;
      switch (weatherCode) {
        case 200 ... 232:
          codeWT = 5;
          codeWA = 5;
          break;
        case 233:
          codeWT = 18;
          codeWA = 4;
          break;
        case 300 ... 302:
          codeWT = 17;
          codeWA = 4;
          break;
        case 500 ... 502:
          codeWT = 4;
          codeWA = 4;
          break;
        case 511:
          codeWT = 15;
          codeWA = 4;
          break;
        case 520 ... 521:
          codeWT = 16;
          codeWA = 4;
          break;
        case 522:
          codeWT = 4;
          codeWA = 4;
          break;
        case 600 ... 610:
          codeWT = 6;
          codeWA = 6;
          break;
        case 611 ... 612:
          codeWT = 14;
          codeWA = 4;
          break;
        case 621 ... 622:
          codeWT = 6;
          codeWA = 6;
          break;
        case 623:
          codeWT = 13;
          codeWA = 6;
          break;
        case 700:
          codeWT = 12;
          codeWA = 4;
          break;
        case 711:
          codeWT = 19;
          codeWA = 9;
          break;
        case 721:
          codeWT = 7;
          codeWA = 7;
          break;
        case 731:
          codeWT = 20;
          codeWA = 9;
          break;
        case 741:
          codeWT = 9;
          codeWA = 9;
          break;
        case 800 ... 802:
          codeWT = 1;
          codeWA = 1;
          break;
        case 803:
          codeWT = 2;
          codeWA = 2;
          break;
        case 804:
          codeWT = 3;
          codeWA = 3;
          break;
        default:
          Serial.print("Weather code not mapped:");
          Serial.println(weatherCode);
          break;
      }

}

void convert_weathercode_weatherUnlocked() {

  codeWA = 0;
  codeWT = 0;
      switch (weatherCode) {
        case 0:
          codeWT = 1;
          codeWA = 1;
          break;
        case 1:
        case 2:
        case 3:
          codeWT = 2;
          codeWA = 2;
          break;
        case 10:
          codeWT = 12;
          codeWA = 7;
          break;
        case 21:
          codeWT = 4;
          break;
        case 22:
          codeWT = 6;
          break;
        case 23:
          codeWT = 14;
          break;
        case 24:
          codeWT = 15;
          break;
        case 29:
          codeWT = 5;
          break;
        case 38:
          codeWT = 6;
          break;
        case 39:
          codeWT = 11;
          break;
        case 45:
        case 46:
        case 47:
        case 48:
        case 49:
          codeWT = 9;
          break;
        case 50 ... 57:
          codeWT = 17;
          break;
        case 60:
        case 61:
        case 62:
        case 63:
        case 64:
        case 65:
          codeWT = 4;
          break;
        case 66:
        case 67:
          codeWT = 15;
          break;
        case 68:
        case 69:
          codeWT = 14;
          break;
        case 70:
        case 71:
        case 72:
        case 73:
        case 74:
        case 75:
          codeWT = 6;
          break;
        case 79:
          codeWT = 25;
          break;
        case 80:
        case 81:
        case 82:
          codeWT = 4;
          break;
        case 83:
        case 84:
          codeWT = 14;
          break;
        case 85 ... 86:
          codeWT = 6;
          break;
        case 87 ... 88:
          codeWT = 25;
          break;
        case 91 ... 93:
          codeWT = 5;
          break;
        case 94:
          codeWT = 6;
          break;
        default:
          Serial.print("Weather code not mapped:");
          Serial.println(weatherCode);
          break;
      }
}


void draw_wind_humidity() {
  //drawWeather checks to confirm if all the weather was actually displayed first. don't toggle if not true
  if (wind_speed < 0 || wind_dir < 0  || humiM < 0 || !drawWeather)
    return;

  switch (wind_humi) {
  case 0:  //Wind
    wind_humi = 1;
    wind_lstr = String(wind_speed);
    if (wind_speed != 0) {
      switch (wind_lstr.length()) {  //We have to pad the string to exactly 4 characters
        case 1:
          wind_lstr = String(wind_lstr) + String(" ");
          break;
      }
      TFDrawText(&display, wind_direction[wind_dir], wind_x, wind_y, cc_wht);  //Change Wind Direction color for readability
      TFDrawText(&display, wind_lstr, wind_x + 8, wind_y, cc_wind);

    } else {
      wind_lstr = String("CALM");
      TFDrawText(&display, wind_lstr, wind_x, wind_y, cc_wind);
    }
    break;
  case 1:  //Humidity
    wind_humi = 0;
    lcc = cc_red;
    if (humiM < 80)
      lcc = cc_ylw;
    if (humiM < 60)
      lcc = cc_grn;
    if (humiM < 40)
      lcc = cc_blu;
    if (humiM < 20)
      lcc = cc_wht;

    // Pad humi to exactly 4 characters
    humi_lstr = String(humiM) + String(humi_label);
    switch (humi_lstr.length()) {
      case 2:
        humi_lstr = String(humi_lstr) + String("  ");
        break;
      case 3:
        humi_lstr = String(humi_lstr) + String(" ");
        break;
    }
   TFDrawText(&display, humi_lstr, humi_x, humi_y, lcc);  // humidity
   break;
  }
}

//
void draw_weather() {
  drawWeather = true;   //if this was never called because the getweather failed, the 10 second flip on wind/humidity will still display
  wind_humi = 0;

  if (tempM == -10000 || humiM == -10000) {
     Serial.println("Weather: No data to display weather");
     return;
  }

    //-temperature
    lcc = cc_red;
    char tmp_Metric;
    if (String(c_vars[EV_METRIC]) == "Y") {
      tmp_Metric = 'C';
      lcc = cc_red;
      if (tempM < 30)
        lcc = cc_org;
      if (tempM < 25)
        lcc = cc_ylw;
      if (tempM < 20)
        lcc = cc_grn;
      if (tempM < 15)
        lcc = cc_blu;
      if (tempM < 10)
        lcc = cc_cyan;
      if (tempM < 1)
        lcc = cc_wht;
    } else {
      tmp_Metric = 'F';
      //F
      if (tempM < 90)
        lcc = cc_grn;
      if (tempM < 75)
        lcc = cc_blu;
      if (tempM < 43)
        lcc = cc_wht;
    }

    String lstr = String(tempM) + String(tmp_Metric);

    //Padding Temp with spaces to keep position the same
    switch (lstr.length()) {
      case 2:
        lstr = String("  ") + String(lstr);
        break;
      case 3:
        lstr = String(" ") + String(lstr);
        break;
    }

    TFDrawText(&display, lstr, tmp_x, tmp_y, lcc);  // draw temperature  

    draw_wind_humidity();

    if (String(c_vars[EV_WANI]) == "N") {
      if (isDay == 1  && codeWT == 1)    //If it's daytime and sunny use differnt code for clear skies
        codeWT = 26;
      TFDrawText(&display, weather_text[codeWT], wtext_x, wtext_y, cc_wtext);
    } else {
      draw_weather_conditions();
    }
}
// End display weather

// MQTT temperature feeds screen - 2x2 grid, one cell per configured feed.
// Called on a timer from loop() while it takes over the whole display.
void draw_temp_feeds() {
  const int cellW = 32, cellH = 16;

  for (int i = 0; i < NTEMPFEEDS; i++) {
    if (!temp_topic[i][0]) continue;   //empty slot, nothing to show

    int xo = (i % 2) * cellW + 1;
    int yo = (i / 2) * cellH;

    TFDrawText(&display, String(temp_label[i]), xo, yo + 1, cc_bcyan);

    String vstr;
    int vcolor;
    bool stale = temp_feed_has_value[i] && (millis() - temp_feed_last_update[i] > tempFeedStaleAfter);
    if (!temp_feed_has_value[i]) {
      vstr = "--";
      vcolor = cc_bgry;
    } else {
      vstr = String((int)round(temp_feed_value[i])) + String(temp_unit[i]);
      vcolor = stale ? cc_borg : cc_bwht;
    }
    TFDrawTextScaled(&display, vstr, xo, yo + 6, vcolor, 2);
  }
}

void draw_date() {
  //date below the clock
  long tnow = now();
  String lstr = "";

  for (int i = 0; i < 5; i += 2) {
    switch (c_vars[EV_DATEFMT][i]) {
      case 'D':
        lstr += (day(tnow) < 10 ? " " + String(day(tnow)) : String(day(tnow)));
        if (i < 4)
          lstr += date_fmt[i + 1];
        break;
      case 'M':  //Replaced leading 0 with space where double quotes are
        lstr += (month(tnow) < 10 ? " " + String(month(tnow)) : String(month(tnow)));
        if (i < 4)
          lstr += date_fmt[i + 1];
        break;
      case 'Y':
        lstr += String(year(tnow));
        if (i < 4)
          lstr += date_fmt[i + 1];
        break;
    }
  }
  //
  String DayofWeek = "  ";
  switch (weekday(tnow)) {
    case 1:
      DayofWeek = " SUN";
      break;
    case 2:
      DayofWeek = " MON";
      break;
    case 3:
      DayofWeek = " TUE";
      break;
    case 4:
      DayofWeek = " WED";
      break;
    case 5:
      DayofWeek = " THR";
      break;
    case 6:
      DayofWeek = " FRI";
      break;
    case 7:
      DayofWeek = " SAT";
      break;
  }

  lstr += String(DayofWeek);

  if (lstr.length())
    TFDrawText(&display, lstr, date_x, date_y, cc_date);
}


void draw_weather_conditions() {
  if (codeWA < 0)
    return;

  xo = img_x;
  yo = img_y;

  switch (codeWA) {
    case 1:  //sunny
      DrawIcon(&display, sunny_ico, xo, yo, 10, 5);
      use_ani = 1;
      break;
    case 2:  //cloudy
      DrawIcon(&display, cloudy_ico, xo, yo, 10, 5);
      use_ani = 1;
      break;
    case 3:  //overcast
      DrawIcon(&display, ovrcst_ico, xo, yo, 10, 5);
      use_ani = 1;
      break;
    case 4:  //rainy
      DrawIcon(&display, rain_ico, xo, yo, 10, 5);
      use_ani = 1;
      break;
    case 5:  //thunders
      DrawIcon(&display, thndr_ico, xo, yo, 10, 5);
      use_ani = 1;
      break;
    case 6:  //snow
      DrawIcon(&display, snow_ico, xo, yo, 10, 5);
      use_ani = 1;
      break;
    case 7:  //mist
      DrawIcon(&display, mist_ico, xo, yo, 10, 5);
      use_ani = 1;
      break;
    case 8:  //clear night
      DrawIcon(&display, moony_ico, xo, yo, 10, 5);
      use_ani = 1;
      break;
    case 9:  //fog night
      DrawIcon(&display, mistn_ico, xo, yo, 10, 5);
      use_ani = 1;
      break;
    case 10:  //partly cloudy night
      DrawIcon(&display, cloudyn_ico, xo, yo, 10, 5);
      use_ani = 1;
      break;
    case 11:  //cloudy night
      DrawIcon(&display, ovrcstn_ico, xo, yo, 10, 5);
      use_ani = 1;
      break;
    default:
	  TFDrawText (&display, String("     "), xo, yo, 0);
	  use_ani = 1;
      break;
  }
}



void draw_animations(int stp) {
  //weather icon animation
  String lstr = "";
  xo = img_x;
  yo = img_y;
  if (use_ani) {
    int *af = NULL;
	
    switch (codeWA) {
      case 1:  //Sunny
        af = suny_ani[stp % 5];
        break;
      case 2:  //Cloudy
        af = clod_ani[stp % 10];
        break;
      case 3:  //Overcast
        af = ovct_ani[stp % 5];
        break;
      case 4:  //Rainy
        af = rain_ani[stp % 5];
        break;
      case 5:  //Thunder
        af = thun_ani[stp % 5];
        break;
      case 6:  //Snow
        af = snow_ani[stp % 5];
        break;
      case 7:  //Mist
        af = mist_ani[stp % 4];
        break;
      case 8:  //Clear night
        af = mony_ani[stp % 17];
        break;
      case 9:  //Fog night
        af = mistn_ani[stp % 4];
        break;
      case 10:  //Partly Cloudy
        af = clodn_ani[stp % 10];
        break;
      case 11:  //Cloudy night
        af = ovctn_ani[stp % 1];
        break;
    }
    //draw animation
    if (af)
      DrawIcon(&display, af, xo, yo, 10, 5);
  }
}


byte prevhh = 0;
byte prevmm = 0;
byte prevss = 0;
long tnow;

/*
//convert hex letter to value
char hexchar2code(const char *hb) {
  if (*hb >= 'a')
    return *hb - 'a' + 10;
  if (*hb >= 'A')
    return *hb - 'A' + 10;
  return *hb - '0';
}
*/

//Restart Clock
void resetclock() {
  Serial.println("************Reset clock called*************");
  display.fillScreen(0);
  TFDrawText(&display, String("  RESTART  "), 10, 9, cc_blu);
  TFDrawText(&display, String("MORPH CLOCKQ"), 10, 16, cc_blu);
  delay(3000);
  ESP.restart();
}


void draw_am_pm() {
  // this sets AM/PM display and is disabled when military time is used
  if (String(c_vars[EV_24H]) == "N") {
    if (hh >= 12)
      TFDrawText(&display, String(" PM"), 42, 19, cc_time);
    else
      TFDrawText(&display, String(" AM"), 42, 19, cc_time);
  }
}

void set_digit_color() {
  digit0.SetColor(cc_time);
  digit1.SetColor(cc_time);
  digit2.SetColor(cc_time);
  digit3.SetColor(cc_time);
  digit4.SetColor(cc_time);

  // Don't print leading zero if not Military
  if (String(c_vars[EV_24H]) == "N" && hh < 10)
    digit5.SetColor(cc_blk);
  else
    digit5.SetColor(cc_time);
}

//
// Main program
//
void loop() {

  ArduinoOTA.handle();

  //MQTT: non-blocking connect/reconnect + periodic state publish
  if (strlen(mqtt_broker) > 0) {
    if (!mqttClient.connected()) {
      unsigned long nowMs = millis();
      if (nowMs - mqttLastConnectAttempt > mqttReconnectInterval) {
        mqttLastConnectAttempt = nowMs;
        mqtt_reconnect();
      }
    } else {
      mqttClient.loop();
      if (millis() - mqttLastPublish > mqttPublishInterval) {
        mqtt_publish_state();
      }
    }
  }

  //Clock <-> MQTT temps screen rotation
  bool tempsAvailable = (strlen(mqtt_broker) > 0) && tempfeeds_any_configured();
  unsigned long screenNowMs = millis();
  if (screenMode == SCREEN_CLOCK && tempsAvailable && (screenNowMs - screenModeSince > tempsScreenInterval)) {
    screenMode = SCREEN_TEMPS;
    screenModeSince = screenNowMs;
    display.fillScreen(0);
    draw_temp_feeds();
  } else if (screenMode == SCREEN_TEMPS && (screenNowMs - screenModeSince > tempsScreenDuration)) {
    screenMode = SCREEN_CLOCK;
    screenModeSince = screenNowMs;
    ntpsync = 1;  //force the normal clock-drawing path below to do a full redraw
  }
  if (screenMode == SCREEN_TEMPS) {
    return;  //temps screen is static for its dwell time - skip clock rendering this pass
  }

  digit1.DrawColon(cc_time);
  digit3.DrawColon(cc_time);

  static int i = 0;
  static int last = 0;
  static int cm;

  //animations?
  cm = millis();
  if ((cm - last) > ani_speed)  // animation speed
  {
    last = cm;
    i++;
  }
  //time changes every miliseconds, we only want to draw when digits actually change.

  tnow = now();
  hh = hour(tnow);
  hh24 = hh;        //Keep 24hr format for internal checks
  mm = minute(tnow);
  ss = second(tnow);
  //

  //GQGQ    if (ntpsync or (hh != prevhh))   Fixed morphing bug that required refreshing the screen for hh change
  if (ntpsync) {

    ntpsync = 0;
    //
    prevss = ss;
    prevmm = mm;
    prevhh = hh;

    //we had a sync so draw without morphing

    //clear screen
    display_updater();
    display.fillScreen(0);
 
    //date and weather
    draw_date();
    draw_am_pm();
    draw_weather();
    //

    //military time?
    if (hh > 12 && String(c_vars[EV_24H]) == "N")  // when not using military time
      hh -= 12;
    if (hh == 0 && String(c_vars[EV_24H]) == "N")  // this makes the first hour of the day 12a when military time isn't used.
      hh += 12;

    set_digit_color();

    digit0.Draw(ss % 10);
    digit1.Draw(ss / 10);
    digit2.Draw(mm % 10);
    digit3.Draw(mm / 10);
    digit4.Draw(hh % 10);
    digit5.Draw(hh / 10);
  } else {
    //seconds
    if (ss != prevss) {

      int s0 = ss % 10;
      int s1 = ss / 10;
      set_digit_color();

      //There is a delay problem when checking the weather site which causes the morph to scramble the digit
      //We must force no morphing to make sure the digit is displayed correctly

      if (morph_off == 0) {
        if (s0 != digit0.Value()) digit0.Morph(s0);
      } else {
        digit0.SetColor(cc_blk);                          //This else block is currently not used
        digit0.Draw(8);  //Turn off all segments to black
        morph_off = 0;
        digit0.SetColor(cc_time);
        digit0.Draw(s0);
      }
      if (s1 != digit1.Value()) digit1.Morph(s1);

      prevss = ss;
      //refresh weather at 31sec in the minute
      if ( ss == 31 && ( ((mm % weather_refresh) == 0) || ForceWeatherCheck) ) {
        getWeather();
        if (mqttClient.connected()) mqtt_publish_state();  //push fresh temp/humidity right away
        morph_off = 0;  //Currently not using, set to 0 this was to address weather delay
      } else if ((ss % 10) == 0) {  // Toggle display every 10 seconds between wind and humidity
          draw_wind_humidity();
      }
    }
    //minutes
    if (mm != prevmm) {
      int m0 = mm % 10;
      int m1 = mm / 10;
      if (m0 != digit2.Value()) digit2.Morph(m0);
      if (m1 != digit3.Value()) digit3.Morph(m1);
      prevmm = mm;
      draw_weather();
    }

    //hours
    if (hh != prevhh) {
      display_updater();
      prevhh = hh;

      draw_date();
      draw_am_pm();

      //military time?
      if (hh > 12 && String(c_vars[EV_24H]) == "N")
        hh -= 12;
      //
      if (hh == 0 && String(c_vars[EV_24H]) == "N")  // this makes the first hour of the day 12a when military time isn't used.
        hh += 12;


      int h0 = hh % 10;
      int h1 = hh / 10;
      set_digit_color();

      digit4.Morph(h0);

      if (String(c_vars[EV_24H]) == "N" && hh < 10)  //We have to clear leading zero to black
        digit5.Draw(h1);

      if (h1 != digit5.Value()) digit5.Morph(h1);
    }  //hh changed

    if (String(c_vars[EV_WANI]) == "Y")
      draw_animations(i);


    //set NTP sync interval as needed
    if (NTP.getInterval() < 3600 && year(now()) > 1970) {
      //reset the sync interval if we're already in sync
      NTP.setInterval(3600 * 24);  //re-sync once a day
      Serial.println("24h Sync Enabled");
    }
    //
    //delay (0);
  }
}
