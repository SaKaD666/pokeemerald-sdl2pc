// botis_lcd_perfect.frag
// Derived from lcd-perfect.glsl (https://github.com/sinedied/perfect-retroshaders)
// Original work: Copyright (c) 2026 sinedied
// Modifications: Copyright (c) 2026 [Ton Nom / Studio]
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

#version 450

// Mettre à 1 si Vulkan décode/encode déjà le sRGB via le format d'image (ex: *_SRGB)
#define INPUT_IS_LINEAR  0
#define OUTPUT_IS_LINEAR 0

layout(location = 0) in vec2 vTexCoord;
layout(location = 0) out vec4 FragColor;

layout(binding = 0) uniform sampler2D uTex;     // Frame courante (320x180, VK_FILTER_LINEAR)
layout(binding = 1) uniform sampler2D uPrevTex; // Frame jeu précédente (320x180, VK_FILTER_LINEAR)

// Taille totale : 56 octets exacts (alignement std430 multiple de 8, zéro padding perdu)
layout(push_constant, std430) uniform PushConstants
{
    vec2  OutputSize;     // offset  0 (8 B) : viewport 16:9 actif
    vec2  TextureSize;    // offset  8 (8 B) : taille réelle de l'image allouée
    vec2  InputSize;      // offset 16 (8 B) : 320x180
    float grid;           // offset 24 (4 B) : 0.40 (profondeur matrice LCD, 0 = désactivé)
    float gap;            // offset 28 (4 B) : 0.18 (épaisseur séparation, 0.14 à 0.24)
    float gridSoftness;   // offset 32 (4 B) : 0.35 (diffusion des zones claires dans la grille)
    float subpixels;      // offset 36 (4 B) : 0.18 (sous-pixels RGB)
    float colorProfile;   // offset 40 (4 B) : 0.65 (profil AGS-101 + fuite rétroéclairage)
    float ghosting;       // offset 44 (4 B) : 0.22 (rémanence LCD 60 fps, 0 = désactivé)
    float brightness;     // offset 48 (4 B) : 1.00 (neutre par défaut, auto-compensé)
    uint  subpixelLayout; // offset 52 (4 B) : 0 = RGB, 1 = BGR
} pc;

#define TAU 6.283185307
#define PI  3.141592654

#define COS_TAU_6 0.5
#define SIN_TAU_6 0.866025404

vec3 decodeInput(vec3 c)
{
#if INPUT_IS_LINEAR
    return c;
#else
    vec3 lo = c / 12.92;
    vec3 hi = pow(max((c + 0.055) / 1.055, 0.0), vec3(2.4));
    return mix(lo, hi, step(vec3(0.04045), c));
#endif
}

vec3 encodeOutput(vec3 c)
{
    c = max(c, 0.0);
#if OUTPUT_IS_LINEAR
    return c;
#else
    vec3 lo = c * 12.92;
    vec3 hi = 1.055 * pow(c, vec3(1.0 / 2.4)) - 0.055;
    return mix(lo, hi, step(vec3(0.0031308), c));
#endif
}

vec2 nyquistFade(vec2 d)
{
    return 1.0 - smoothstep(0.34, 0.50, d);
}

vec2 gridIntegral(vec2 z, vec2 amp, vec2 gap)
{
    vec2 n = floor(z);
    vec2 r = z - n;
    return z - amp * (n * gap + min(r, gap));
}

void main()
{
    vec2 p = vTexCoord * pc.InputSize;
    vec2 d = max(pc.InputSize / pc.OutputSize, 1e-6);
    vec2 B = floor(p + 0.5);
    vec2 u = p - B;

    // Matrice TFT carrée (balance 0.5 implicite)
    vec2 fade = nyquistFade(d);
    vec2 amp = clamp(pc.grid, 0.0, 1.0) * fade;
    vec2 gap = vec2(clamp(pc.gap, 0.01, 0.99));

    vec2 phase = 0.5 * d;
    vec2 hh = 0.4995 * d;
    vec2 shift = 0.5 * gap - phase;

    vec2 Alo = gridIntegral(u - hh + shift, amp, gap);
    vec2 Ahi = gridIntegral(u + hh + shift, amp, gap);
    vec2 AB  = gridIntegral(shift,          amp, gap);

    vec2 I = max(Ahi - Alo, 1e-6);
    vec2 g = I / (2.0 * hh);
    float gain = g.x * g.y;

    vec2 w = clamp((AB - Alo) / I, 0.0, 1.0);
    vec2 uv = clamp(B + 0.5 - w, vec2(0.5), pc.InputSize - 0.5) / pc.TextureSize;

    // 1. Rémanence LCD en lumière linéaire (légère asymétrie TN : sombre -> clair un peu plus lent)
    vec3 curr = decodeInput(texture(uTex, uv).rgb);
    vec3 color = curr;
    if (pc.ghosting > 0.001)
    {
        vec3 prev = decodeInput(texture(uPrevTex, uv).rgb);
        float currL = dot(curr, vec3(0.2126, 0.7152, 0.0722));
        float prevL = dot(prev, vec3(0.2126, 0.7152, 0.0722));
        float k = clamp(pc.ghosting * mix(0.85, 1.15, step(prevL, currL)), 0.0, 0.85);
        color = mix(curr, prev, k);
    }

    // 2. Profil AGS-101 modernisé : léger crosstalk RVB + fuite de rétroéclairage dans les noirs
    if (pc.colorProfile > 0.001)
    {
        // Somme de chaque ligne = 1.0 -> les gris et blancs neutres restent intacts
        const mat3 agsCrosstalk = mat3(
            vec3(0.92, 0.05, 0.01),
            vec3(0.06, 0.90, 0.07),
            vec3(0.02, 0.05, 0.92)
        );
        const vec3 backlightLeak = vec3(0.0018, 0.0020, 0.0023);
        vec3 profiled = (agsCrosstalk * color) * (1.0 - backlightLeak) + backlightLeak;
        color = mix(color, profiled, clamp(pc.colorProfile, 0.0, 1.0));
    }

    // 3. Grille organique : matrice carrée adoucie par la luminance + léger bombé interne filtré
    float luma = dot(color, vec3(0.2126, 0.7152, 0.0722));
    float soft = clamp(pc.gridSoftness, 0.0, 1.0) * luma;
    float effGain = mix(gain, 1.0, soft);

    vec2 X = TAU * fract(u - phase);
    vec2 cosX = cos(X);
    vec2 piD = PI * d;
    vec2 sinc = sin(piD) / max(piD, 1e-4);

    // Micro-bombé lumineux au centre de chaque pixel (moyenne = 1.0, nul si grid = 0)
    vec2 s = 0.14 * amp;
    vec2 pillow2 = 1.0 - s * cosX * sinc;
    float pillow = pillow2.x * pillow2.y;

    // Auto-compensation exacte de la perte de lumière moyenne (neutre quand grid = 0)
    float avgGain = (1.0 - amp.x * gap.x) * (1.0 - amp.y * gap.y);
    float autoComp = 1.0 / max(mix(avgGain, 1.0, soft), 0.25);

    // 4. Sous-pixels RGB corrigés contre la teinte verte (matrice + micro-bombé)
    vec3 stripe = vec3(1.0);
    if (pc.subpixels > 0.001)
    {
        float sinXx = sin(X.x);
        float ac = pc.subpixels * sinc.x * fade.x;

        vec2 rg = 1.0 + ac * vec2(COS_TAU_6 * cosX.x + SIN_TAU_6 * sinXx,
                                  -cosX.x);
        stripe = vec3(rg, 3.0 - rg.x - rg.y);

        float ampEffX = amp.x * (1.0 - soft);
        float avgGx = max(1.0 - ampEffX * gap.x, 1e-3);
        float M = (ampEffX * sin(PI * gap.x) / (PI * avgGx) + 0.5 * s.x) * sinc.x;
        vec3 corr = 1.0 - M * ac * vec3(COS_TAU_6, -1.0, COS_TAU_6);
        stripe /= max(corr, 1e-3);

        if (pc.subpixelLayout != 0u)
            stripe = stripe.bgr;
    }

    vec3 outLinear = color * stripe * (effGain * pillow * autoComp * pc.brightness);
    FragColor = vec4(clamp(encodeOutput(outLinear), 0.0, 1.0), 1.0);
}
