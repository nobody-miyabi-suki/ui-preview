#pragma once
#include "Adafruit_GFX.h"
#include <cstdio>
#define ST77XX_BLACK 0
#define ST77XX_WHITE 0xFFFF
#define INITR_BLACKTAB 0
struct Adafruit_ST7735 {
 uint16_t col=0xFFFF; int sz=1, cx=0, cy=0;
 Adafruit_ST7735(int,int,int){} void initR(int){} void setRotation(int){}
 void fillScreen(uint16_t c){ printf("fill %u\n", c);} 
 int width(){return 128;} int height(){return 160;}
 void drawPixel(int16_t x,int16_t y,uint16_t c){ printf("px %d %d %u\n",x,y,c);}
 void drawLine(int16_t a,int16_t b,int16_t c2,int16_t d,uint16_t c){ printf("line %d %d %d %d %u\n",a,b,c2,d,c);}
 void drawRect(int16_t x,int16_t y,int16_t w,int16_t h,uint16_t c){ printf("rect %d %d %d %d %u\n",x,y,w,h,c);}
 void fillRect(int16_t x,int16_t y,int16_t w,int16_t h,uint16_t c){ printf("frect %d %d %d %d %u\n",x,y,w,h,c);}
 void drawCircle(int16_t x,int16_t y,int16_t r,uint16_t c){ printf("circ %d %d %d %u\n",x,y,r,c);}
 void fillCircle(int16_t x,int16_t y,int16_t r,uint16_t c){ printf("fcirc %d %d %d %u\n",x,y,r,c);}
 void drawRoundRect(int16_t x,int16_t y,int16_t w,int16_t h,int16_t r,uint16_t c){ printf("rrect %d %d %d %d %d %u\n",x,y,w,h,r,c);}
 void fillRoundRect(int16_t x,int16_t y,int16_t w,int16_t h,int16_t r,uint16_t c){ printf("frrect %d %d %d %d %d %u\n",x,y,w,h,r,c);}
 void drawTriangle(int16_t a,int16_t b,int16_t c2,int16_t d,int16_t e,int16_t f,uint16_t c){ printf("tri %d %d %d %d %d %d %u\n",a,b,c2,d,e,f,c);}
 void fillTriangle(int16_t a,int16_t b,int16_t c2,int16_t d,int16_t e,int16_t f,uint16_t c){ printf("ftri %d %d %d %d %d %d %u\n",a,b,c2,d,e,f,c);}
 void startWrite(){} void endWrite(){} void setAddrWindow(int,int,int,int){} void writePixels(uint16_t*,uint32_t,bool){}
 void setTextColor(uint16_t c){col=c;} void setTextSize(int s){sz=s;} void setCursor(int x,int y){cx=x;cy=y;}
 void print(String s){ printf("text %d %d %d %u %s\n",cx,cy,sz,col,s.s.c_str());}
 void print(const char* s){ printf("text %d %d %d %u %s\n",cx,cy,sz,col,s);} };
