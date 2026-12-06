#version 450

layout(location = 0) in vec2 vTileCoord;
layout(location = 0) out vec4 FragColor;

layout(binding = 0) uniform sampler2D uTex;
layout(binding = 1) uniform sampler2D uTile;

void main()
{
    vec3 color = texelFetch(uTex, ivec2(vTileCoord), 0).rgb;
    vec3 mask  = texture(uTile, vTileCoord).rgb;
    FragColor  = vec4(clamp(color * mask, 0.0, 1.0), 1.0);
}
