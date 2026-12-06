#version 450

layout(location = 0) in vec2 vTexCoord;
layout(location = 0) out vec4 FragColor;

layout(binding = 0) uniform sampler2D uTex;

layout(push_constant) uniform PushConstants
{
    vec2 OutputSize;
    vec2 TextureSize;
    vec2 InputSize;
} pc;

#define lp_grid       0.30
#define lp_balance    0.60
#define lp_min_pitch  3.00
#define lp_subpixels  0.20
#define lp_layout     0.0
#define lp_brightness 1.25
#define lp_gamma      1.00

#define TAU 6.283185307
#define PI  3.141592654

#define COS_TAU_6 0.5
#define SIN_TAU_6 0.866025404

float boxSinc(float f)
{
    float x = PI * max(f, 1e-4);
    return sin(x) / x;
}

vec2 nyquistFade(vec2 f)
{
    return 1.0 - smoothstep(0.34, 0.5, f);
}

void main()
{
    vec2 p = vTexCoord * pc.TextureSize;
    vec2 d = max(pc.InputSize / pc.OutputSize, 1e-6);
    vec2 B = floor(p + 0.5);

    vec2 N = max(ceil(lp_min_pitch * d - 1e-4), 1.0);
    vec2 f = d / N;
    vec2 fade = nyquistFade(f);

    vec2 amp = clamp(lp_grid * 2.0 * vec2(lp_balance, 1.0 - lp_balance), 0.0, 1.0)
               * fade * (2.0 / (N + 1.0));

    vec2 phase = 0.5 * f;
    vec2 t = p / N;
    vec2 hh = 0.4995 * f;

    vec2 X = TAU * (t - phase);
    vec2 sinX = sin(X);
    vec2 cosX = cos(X);

    vec2 Y = TAU * hh;
    vec2 sinY = sin(Y);
    vec2 cosY = cos(Y);
    vec2 k = amp / TAU;

    vec2 Iraw = 2.0 * hh - k * (2.0 * cosX * sinY);
    vec2 Alo = t - 0.5 * Iraw - (k * cosY) * sinX;
    vec2 I = max(Iraw, 1e-6);

    vec2 g = I * (1.0 / (2.0 * hh * (1.0 + amp)));
    float gain = g.x * g.y;

    vec2 Bt = B / N;
    vec2 AB = Bt - k * sin(TAU * (Bt - phase));
    vec2 w = clamp((AB - Alo) / I, 0.0, 1.0);

    vec3 color = texture(uTex, (B + 0.5 - w) / pc.TextureSize).rgb;

    vec3 stripe = vec3(1.0);
    if (lp_subpixels > 0.0)
    {
        float sinc = boxSinc(f.x);
        float ac = lp_subpixels * sinc * fade.x;
        vec2 rg = 1.0 + ac * vec2(COS_TAU_6 * cosX.x + SIN_TAU_6 * sinX.x,
                                  -cosX.x);
        stripe = vec3(rg, 3.0 - rg.x - rg.y);

        float M = amp.x * sinc;
        vec3 corr = 1.0 - 0.5 * M * ac * vec3(COS_TAU_6, -1.0, COS_TAU_6);
        stripe /= sqrt(max(corr, 1e-3));

        if (lp_layout >= 0.5)
            stripe = stripe.bgr;
    }

    vec3 m = sqrt(max(stripe * (gain * lp_brightness), 0.0));

    if (abs(lp_gamma - 1.0) > 0.001)
        color = pow(max(color, 1e-8), vec3(lp_gamma));

    vec3 outc = color * m;
    FragColor = vec4(clamp(outc, 0.0, 1.0), 1.0);
}
