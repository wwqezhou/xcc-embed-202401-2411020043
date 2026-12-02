#include "display.h"
#include "fonts.h"
#include <stdio.h>
#include <string.h>

enum { WHITE = 0xFFFF, BLUE = 0x001F, NAVY = 0x0011, RED = 0xB800, GREEN = 0xCFF6 };
static const char *const weekdays[] = {"Monday","Tuesday","Wednesday","Thursday","Friday","Saturday","Sunday"};
static const char *const states[] = {"WAIT","OK","TIMEOUT","TIMING ERROR","CHECKSUM ERROR"};

static void fill(unsigned x, unsigned y, unsigned w, unsigned h, uint16_t color)
{
    Panel_Window(x,y,w,h);
    for (unsigned i = 0; i < w*h; ++i) Panel_Pixel(color);
}

/* Each row is padded to whole bytes, most significant pixel first. */
static void text(unsigned x, unsigned y, const char *s, const sFONT *font,
                 unsigned w, unsigned h, uint16_t fg, uint16_t bg)
{
    unsigned stride = (font->Width + 7U) / 8U;
    for (; *s; ++s, x += w) {
        const uint8_t *glyph = font->table + ((unsigned)*s - ' ') * font->Height * stride;
        Panel_Window(x,y,w,h);
        for (unsigned row = 0; row < h; ++row) {
            const uint8_t *bits = glyph + (row * font->Height / h) * stride;
            for (unsigned col = 0; col < w; ++col) {
                unsigned bit = col * font->Width / w;
                Panel_Pixel(bits[bit/8] & (0x80U >> (bit%8)) ? fg : bg);
            }
        }
    }
}

static void centered(unsigned y, const char *s)
{
    text((320U - strlen(s)*Font16.Width)/2U,y,s,&Font16,Font16.Width,16,NAVY,WHITE);
}

void Display_Init(void)
{
    Panel_Init();
    fill(0,0,320,120,WHITE);
    fill(0,120,320,120,BLUE);
    centered(24,"USART Clock + DHT11 Monitor");
}

void Display_Update(Clock c, Climate sensor)
{
    static bool drawn;
    static Clock old;
    static Climate previous;
    char buf[40];
    if (!drawn || c.hour != old.hour || c.minute != old.minute || c.second != old.second) {
        snprintf(buf,sizeof buf,"%02u:%02u:%02u",c.hour,c.minute,c.second);
        text(80,64,buf,&Font16,20,32,RED,GREEN);
    }
    if (!drawn || c.year != old.year || c.month != old.month || c.day != old.day || c.weekday != old.weekday) {
        snprintf(buf,sizeof buf,"%04u-%02u-%02u  %s",2000U+c.year,c.month,c.day,weekdays[c.weekday-1]);
        fill(0,100,320,16,WHITE);
        centered(100,buf);
    }
    if (!drawn || sensor.valid != previous.valid || sensor.temperature10 != previous.temperature10 ||
        sensor.humidity10 != previous.humidity10) {
        unsigned t = sensor.temperature10 < 0 ? -sensor.temperature10 : sensor.temperature10;
        if (sensor.valid) snprintf(buf,sizeof buf,"Temp: %s%u.%u C",sensor.temperature10 < 0 ? "-" : "",t/10,t%10);
        else strcpy(buf,"Temp: --.- C");
        fill(0,120,320,24,BLUE);
        text(8,120,buf,&Font24,Font24.Width,24,WHITE,BLUE);
        if (sensor.valid) snprintf(buf,sizeof buf,"Humi: %u.%u %%RH",sensor.humidity10/10,sensor.humidity10%10);
        else strcpy(buf,"Humi: --.- %RH");
        fill(0,144,320,24,BLUE);
        text(8,144,buf,&Font24,Font24.Width,24,WHITE,BLUE);
    }
    if (!drawn || sensor.status != previous.status) {
        snprintf(buf,sizeof buf,"DHT11: %s",states[sensor.status]);
        fill(0,208,320,16,BLUE);
        text(8,208,buf,&Font16,Font16.Width,16,WHITE,BLUE);
    }
    old = c;
    previous = sensor;
    drawn = true;
}
