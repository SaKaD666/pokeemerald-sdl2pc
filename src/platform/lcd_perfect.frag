#version 450

layout(location = 0) in vec2 vTileCoord;
layout(location = 0) out vec4 FragColor;

layout(binding = 0) uniform sampler2D uTex;
layout(binding = 1) uniform sampler2D uTile;

layout(push_constant) uniform ShaderParams
{
    float lcdStrength;
    float brightness;
    float contrast;
    float saturation;
    float gamma;
    float warmth;
} uParams;

void main()
{
    vec3 color = texelFetch(uTex, ivec2(vTileCoord), 0).rgb;
    vec3 mask  = texture(uTile, vTileCoord).rgb;
    vec3 rgb   = mix(color, color * mask, uParams.lcdStrength);

    rgb = pow(max(rgb, 0.0), vec3(uParams.gamma));
    rgb = (rgb - 0.5) * uParams.contrast + 0.5;
    rgb *= uParams.brightness;

    float luma = dot(rgb, vec3(0.2126, 0.7152, 0.0722));
    rgb = mix(vec3(luma), rgb, uParams.saturation);

    rgb.r += uParams.warmth;
    rgb.b -= uParams.warmth;

    FragColor = vec4(clamp(rgb, 0.0, 1.0), 1.0);
}
