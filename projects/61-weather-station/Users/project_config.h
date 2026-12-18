#ifndef PROJECT_CONFIG_H
#define PROJECT_CONFIG_H
/* Define USE_LOCAL_CONFIG in Keil to use a private local_config.h. */
#ifdef USE_LOCAL_CONFIG
#include "local_config.h"
#else
#define WIFI_SSID "YOUR_WIFI"
#define WIFI_PWD "YOUR_PASSWORD"
#define WEATHER_KEY "YOUR_API_KEY"
#define WEATHER_LOCATION "beijing"
#endif
#endif
