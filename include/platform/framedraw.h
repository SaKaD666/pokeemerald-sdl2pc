#ifndef GUARD_FRAMEDRAW_H
#define GUARD_FRAMEDRAW_H

#include "global.h"

void DrawFrame(uint16_t *pixels);
void SetFrameViewToGbaSize(bool8 enabled);
void SetFrameViewGbaZoom(bool8 enabled);
bool8 IsFrameViewGbaSize(void);
typedef struct LcdShaderParams
{
    float lcdStrength;
    float brightness;
    float contrast;
    float saturation;
    float gamma;
    float warmth;
} LcdShaderParams;

void Video_SetShaderParams(const LcdShaderParams *params);
void Video_GetShaderParams(LcdShaderParams *outParams);
void Video_ResetShaderParams(void);

#endif