#pragma once
#include "Arduino.h"
#include <cassert>
struct GFXfont {unsigned w,h;};
// Test double of the subset of GFX APIs used by the firmware renderer. No target library is linked.
class Adafruit_GFX {
 const GFXfont* font=nullptr;int x=0,y=0;int size=1;
 void pixel(int a,int b){assert(a>=0&&a<240&&b>=0&&b<240);}
 void rect(int a,int b,int w,int h){assert(w>0&&h>0);pixel(a,b);pixel(a+w-1,b+h-1);++rects;}
 public:
 unsigned clears=0,rects=0,pixels=0,prints=0;
 void setTextWrap(bool){} void setTextSize(uint8_t v){size=v;}void setTextColor(uint16_t){}void setFont(const GFXfont* f){font=f;}void setCursor(int16_t a,int16_t b){x=a;y=b;}
 void getTextBounds(const char* v,int16_t,int16_t,int16_t* a,int16_t* b,uint16_t* w,uint16_t* h){*a=0;*b=0;*w=uint16_t(strlen(v)*(font?font->w:6)*size);*h=uint16_t((font?font->h:8)*size);}
 size_t print(const char* v){++prints;return strlen(v);}size_t print(char){++prints;return 1;}
 void fillScreen(uint16_t){++clears;}void fillRect(int16_t a,int16_t b,int16_t w,int16_t h,uint16_t){rect(a,b,w,h);}void drawRect(int16_t a,int16_t b,int16_t w,int16_t h,uint16_t){rect(a,b,w,h);}
 void fillRoundRect(int16_t a,int16_t b,int16_t w,int16_t h,int16_t,uint16_t){rect(a,b,w,h);}void drawPixel(int16_t a,int16_t b,uint16_t){pixel(a,b);++pixels;}
 void drawFastHLine(int16_t a,int16_t b,int16_t w,uint16_t){rect(a,b,w,1);}void drawFastVLine(int16_t a,int16_t b,int16_t h,uint16_t){rect(a,b,1,h);}
 void drawLine(int16_t a,int16_t b,int16_t c,int16_t d,uint16_t){pixel(a,b);pixel(c,d);}void drawTriangle(int16_t a,int16_t b,int16_t c,int16_t d,int16_t e,int16_t f,uint16_t){pixel(a,b);pixel(c,d);pixel(e,f);}
 void fillCircle(int16_t a,int16_t b,int16_t r,uint16_t){pixel(a-r,b-r);pixel(a+r,b+r);}void drawCircle(int16_t a,int16_t b,int16_t r,uint16_t){pixel(a-r,b-r);pixel(a+r,b+r);}
};
