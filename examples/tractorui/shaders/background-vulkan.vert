#version 440

layout( location = 0 ) in vec4 in_vertex;
layout( location = 1 ) in vec2 in_coord;
layout( location = 0 ) out vec2 coord;

layout( std140, binding = 0 ) uniform buf
{
    mat4 matrix;        // 0

    vec4 color1;        // 64  vignette inner color (rgb)
    vec4 color2;        // 80  vignette outer color (rgb)

    vec4 grain;         // 96  resolution.xy (px), grain size (px), grain opacity
    vec4 vignette;      // 112 center.xy, radius, grain contrast

    float opacity;      // 128
} ubuf;

void main()
{
    coord = in_coord;
    gl_Position = ubuf.matrix * in_vertex;
}
