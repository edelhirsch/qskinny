#version 440

layout( location = 0 ) in vec4 in_vertex;
layout( location = 1 ) in vec2 in_coord;
layout( location = 0 ) out vec2 coord;

layout( std140, binding = 0 ) uniform buf
{
    mat4 matrix;        // 0

    vec4 color1;        // 64  vignette inner color (rgb)
    vec4 color2;        // 80  vignette outer color (rgb)
    vec4 lightColor;    // 96  light source color (rgb)

    vec4 params1;       // 112 light.xy, light intensity, light spread
    vec4 params2;       // 128 grain opacity, grain scale, grain contrast, grain octaves
    vec4 params3;       // 144 aspect, vignette center.xy, vignette radius

    float opacity;      // 160
} ubuf;

void main()
{
    coord = in_coord;
    gl_Position = ubuf.matrix * in_vertex;
}
