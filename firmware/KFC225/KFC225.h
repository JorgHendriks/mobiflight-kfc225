#pragma once

#include "Arduino.h"
#include <U8g2lib.h>
#include "kap140_20b_font_constants.h"
#include "kap140_20b_font.h"

// Horizontal positions
#define KFC_LAT_X        1
#define KFC_AP_X         65
#define KFC_VERT_X       85
#define KFC_PT_X         151
#define KFC_ALERT_X      172
#define KFC_HPA_X        172
#define KFC_FPM_X        216
#define KFC_IN_X         216
#define KFC_FT_X         243
#define KFC_HG_X         243
#define KFC_VERT_ARM_X   141
#define KFC_LAT_ARM_X    57
#define ALT_VS_X         252

// Vertical positions
#define KFC_TOP_LINE_Y   27
#define KFC_AP_Y         27
#define KFC_YD_Y         47
#define KFC_PT_UP_Y      18
#define KFC_PT_DN_Y      60
#define KFC_SUB_TOP_Y    58
#define KFC_BOT_LINE_Y   62

class KFC225
{
public:
    KFC225();
    void begin();
    void attach(uint16_t Pin_CS, uint16_t Pin_DC, uint16_t Pin_RST, char *init);
    void detach();
    void set(int16_t messageID, char *setPoint);
    void update();

private:
    struct DisplayState {
        char    latActTxt[8]   = "";
        char    latArmTxt[8]   = "";
        bool    latArmBool     = false;
        char    vertActTxt[8]  = "";
        char    vertArmTxt[8]  = "";
        bool    vertArmBool    = false;
        bool    altAlertBool   = false;
        bool    apActBool      = false;
        bool    ydActBool      = false;
        int32_t altVsVal       = 0;
        bool    unitFtBool     = false;
        bool    unitFpmBool    = false;
        bool    ptUpBool       = false;
        bool    ptDnBool       = false;
        bool    unitHpaBool    = false;
        bool    unitInBool     = false;
        bool    unitHgBool     = false;
    };

    bool    _initialised = false;
    uint8_t _Pin_CS, _Pin_DC, _Pin_RST;

    U8G2_SSD1322_NHD_256X64_F_4W_HW_SPI *u8g2 = nullptr;

    DisplayState _liveState;
    bool         _selfTestBool = false;

    void drawDisplay();
    void renderState(const DisplayState &s);
    void drawAltVs(int32_t altVsVal);

};
