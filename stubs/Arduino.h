#pragma once
#include <cstdint>
#include <cstring>
#include <cstdio>
#include <cstddef>
#include <string>
#include <strings.h>
#define IRAM_ATTR
#define DRAM_ATTR
#define PROGMEM
#define HIGH 1
#define LOW 0
#define INPUT 0
#define INPUT_PULLUP 2
#define CHANGE 3
struct SerialStub { template<class T> void print(T){} template<class T> void println(T){} void println(){} void begin(int){} };
static SerialStub Serial;
inline void dacWrite(int,int){}
inline void delay(unsigned long){}
static unsigned long g_ms=0; inline unsigned long millis(){return g_ms;}
inline void pinMode(int,int){}
inline int digitalRead(int){return 0;}
inline int digitalPinToInterrupt(int p){return p;}
inline void attachInterrupt(int, void(*)(), int){}
typedef int portMUX_TYPE;
#define portMUX_INITIALIZER_UNLOCKED 0
#define portENTER_CRITICAL(x) ((void)(x))
#define portEXIT_CRITICAL(x) ((void)(x))
struct String { std::string s; String(){} String(const char*c):s(c){} };
struct hw_timer_t{};
#if ESP_ARDUINO_VERSION_MAJOR >= 3
inline hw_timer_t* timerBegin(uint32_t){return nullptr;}
inline void timerAttachInterrupt(hw_timer_t*, void(*)()){}
inline void timerAlarm(hw_timer_t*, uint64_t, bool, uint64_t){}
inline void timerStart(hw_timer_t*){}
inline void timerStop(hw_timer_t*){}
#else
inline hw_timer_t* timerBegin(int,int,bool){return nullptr;}
inline void timerAttachInterrupt(hw_timer_t*, void(*)(), bool){}
inline void timerAlarmWrite(hw_timer_t*, uint64_t, bool){}
inline void timerAlarmEnable(hw_timer_t*){}
inline void timerAlarmDisable(hw_timer_t*){}
#endif
