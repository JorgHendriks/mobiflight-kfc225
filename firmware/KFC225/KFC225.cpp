#include "KFC225.h"
#include "allocateMem.h"
#include "commandmessenger.h"
#include <cstring>
#include <cstdlib>
#include <cstdio>

KFC225::KFC225() = default;

void KFC225::attach(uint16_t Pin_CS, uint16_t Pin_DC, uint16_t Pin_RST, char *init)
{
    _Pin_CS  = (uint8_t)Pin_CS;
    _Pin_DC  = (uint8_t)Pin_DC;
    _Pin_RST = (uint8_t)Pin_RST;
    if (u8g2 == nullptr) {
        u8g2 = new U8G2_SSD1322_NHD_256X64_F_4W_HW_SPI(U8G2_R2, _Pin_CS, _Pin_DC, _Pin_RST);
    }
    _initialised = true;
}

void KFC225::begin()
{
    if (u8g2 == nullptr) {
        u8g2 = new U8G2_SSD1322_NHD_256X64_F_4W_HW_SPI(U8G2_R2, _Pin_CS, _Pin_DC, _Pin_RST);
    }
    u8g2->begin();
    u8g2->setFont(KAP_140_20b_font);
    u8g2->setFontMode(1);
    u8g2->setDrawColor(1);

    // Run startup self-test
    _selfTestBool = true;
    drawDisplay();
    delay(3000);
    _selfTestBool = false;

    u8g2->clearBuffer();
    u8g2->sendBuffer();
}

void KFC225::detach()
{
    if (!_initialised)
        return;
    if (u8g2 != nullptr) {
        u8g2->clearBuffer();
        u8g2->sendBuffer();
    }
    _initialised = false;
}

void KFC225::set(int16_t messageID, char *setPoint)
{
    if (setPoint == NULL)
        return;

    auto copyStr = [](char *dest, size_t size, const char *src) {
        strncpy(dest, src, size - 1);
        dest[size - 1] = '\0';
    };

    switch (messageID) {
    case -1: // MobiFlight stopped
        if (u8g2 != nullptr) {
            u8g2->clearBuffer();
            u8g2->sendBuffer();
        }
        return;

    case -2: // PowerSavingMode
        if (u8g2 != nullptr) {
            u8g2->setPowerSave(atoi(setPoint) == 1);
        }
        return;

    case 0:  copyStr(_liveState.latActTxt,  sizeof(_liveState.latActTxt),  setPoint); break;
    case 1:  copyStr(_liveState.latArmTxt,  sizeof(_liveState.latArmTxt),  setPoint); break;
    case 2:  _liveState.latArmBool   = (atoi(setPoint) == 1); break;
    case 3:  copyStr(_liveState.vertActTxt, sizeof(_liveState.vertActTxt), setPoint); break;
    case 4:  copyStr(_liveState.vertArmTxt, sizeof(_liveState.vertArmTxt), setPoint); break;
    case 5:  _liveState.vertArmBool  = (atoi(setPoint) == 1); break;
    case 6:  _liveState.altAlertBool = (atoi(setPoint) == 1); break;
    case 7:  _liveState.apActBool    = (atoi(setPoint) == 1); break;
    case 8:  _liveState.ydActBool    = (atoi(setPoint) == 1); break;
    case 9:  _liveState.altVsVal     = strtol(setPoint, NULL, 10); break;
    case 10: _liveState.unitFtBool   = (atoi(setPoint) == 1); break;
    case 11: _liveState.unitFpmBool  = (atoi(setPoint) == 1); break;
    case 12: _liveState.ptUpBool     = (atoi(setPoint) == 1); break;
    case 13: _liveState.ptDnBool     = (atoi(setPoint) == 1); break;
    case 14: _liveState.unitHpaBool  = (atoi(setPoint) == 1); break;
    case 15: _liveState.unitInBool   = (atoi(setPoint) == 1); break;
    case 16: _liveState.unitHgBool   = (atoi(setPoint) == 1); break;
    case 17: _selfTestBool           = (atoi(setPoint) == 1); break;

    default:
        return;
    }

    drawDisplay();
}

void KFC225::update()
{
    // Redraw is triggered immediately in set() when new data arrives
}

void KFC225::drawDisplay()
{
    if (u8g2 == nullptr)
        return;

    u8g2->clearBuffer();

    if (_selfTestBool) {
        static const DisplayState selfTestState = {
            ":_:", ":8:", true,   // Lateral
            "8:;", ";8;", true,   // Vertical
            true, true, true,     // Alert, AP, YD
            88888,                // Alt/VS value
            true, true,           // ft, fpm
            true, true,           // Pitch up/down
            true, true, true      // hPa, in, Hg
        };
        renderState(selfTestState);
    } else {
        renderState(_liveState);
    }

    u8g2->sendBuffer();
}

void KFC225::renderState(const DisplayState &s)
{
    // Text fields
    if (s.latActTxt[0]  != '\0') u8g2->drawStr(KFC_LAT_X,  KFC_TOP_LINE_Y, s.latActTxt);
    if (s.latArmTxt[0]  != '\0') u8g2->drawStr(KFC_LAT_X,  KFC_BOT_LINE_Y, s.latArmTxt);
    if (s.vertActTxt[0] != '\0') u8g2->drawStr(KFC_VERT_X, KFC_TOP_LINE_Y, s.vertActTxt);
    if (s.vertArmTxt[0] != '\0') u8g2->drawStr(KFC_VERT_X, KFC_BOT_LINE_Y, s.vertArmTxt);

    // Annunciators & Glyphs
    if (s.latArmBool)   u8g2->drawGlyph(KFC_LAT_ARM_X,  KFC_BOT_LINE_Y, GLYPH_ARM);
    if (s.vertArmBool)  u8g2->drawGlyph(KFC_VERT_ARM_X, KFC_BOT_LINE_Y, GLYPH_ARM);
    if (s.altAlertBool) u8g2->drawGlyph(KFC_ALERT_X,    KFC_SUB_TOP_Y,  GLYPH_ALERT);
    if (s.apActBool)    u8g2->drawGlyph(KFC_AP_X,       KFC_AP_Y,       GLYPH_AP);
    if (s.ydActBool)    u8g2->drawGlyph(KFC_AP_X,       KFC_YD_Y,       GLYPH_YD);
    if (s.unitFtBool)   u8g2->drawGlyph(KFC_FT_X,       KFC_SUB_TOP_Y,  GLYPH_FT);
    if (s.unitFpmBool)  u8g2->drawGlyph(KFC_FPM_X,      KFC_SUB_TOP_Y,  GLYPH_FPM);
    if (s.ptUpBool)     u8g2->drawGlyph(KFC_PT_X,       KFC_YD_Y - 7,   GLYPH_PITCHUP);
    if (s.ptDnBool)     u8g2->drawGlyph(KFC_PT_X,       KFC_YD_Y,       GLYPH_PITCHDN);
    if (s.unitHpaBool)  u8g2->drawGlyph(KFC_HPA_X,      KFC_BOT_LINE_Y, GLYPH_HPA);
    if (s.unitInBool)   u8g2->drawGlyph(KFC_IN_X,       KFC_BOT_LINE_Y, GLYPH_IN);
    if (s.unitHgBool)   u8g2->drawGlyph(KFC_HG_X,       KFC_BOT_LINE_Y, GLYPH_HG);

    // Altitude / Vertical Speed value
    drawAltVs(s.altVsVal);
}

void KFC225::drawAltVs(int32_t altVsVal)
{
    char text[12];
    int32_t val = abs(altVsVal);

    if (val > 999) {
        snprintf(text, sizeof(text), "%s%ld,%03ld", (altVsVal < 0) ? "-" : "", (long)(val / 1000), (long)(val % 1000));
    } else {
        snprintf(text, sizeof(text), "%s%ld", (altVsVal < 0) ? "-" : "", (long)val);
    }

    int strWidth = u8g2->getStrWidth(text);
    u8g2->drawStr(ALT_VS_X - strWidth, KFC_TOP_LINE_Y, text);
}
