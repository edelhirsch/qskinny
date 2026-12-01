#version 440

layout( location = 0 ) in vec2 coord;
layout( location = 0 ) out vec4 fragColor;

layout( std140, binding = 0 ) uniform buf
{
    mat4 matrix;

    vec4 color1;     // vignette inner color (rgb)
    vec4 color2;     // vignette outer color (rgb)

    vec4 grain;      // resolution.xy (px), grain size (px), grain opacity
    vec4 vignette;   // center.xy, radius, grain contrast

    float opacity;
} ubuf;

// crisp, high-frequency hash - film grain, not smoothed value-noise clouds
float hash( vec2 p )
{
    p = fract( p * vec2( 123.34, 456.21 ) );
    p += dot( p, p + 45.32 );
    return fract( p.x * p.y );
}

void main()
{
    vec2 uv = coord;
    vec2 res = ubuf.grain.xy;
    float aspect = ( res.y > 0.0 ) ? res.x / res.y : 1.0;
    vec2 ar = vec2( aspect, 1.0 );

    // radial vignette
    vec2 vignetteCenter = ubuf.vignette.xy;
    float vignetteRadius = ubuf.vignette.z;
    float vd = length( ( uv - vignetteCenter ) * ar ) / max( vignetteRadius, 1e-4 );
    vec3 col = mix( ubuf.color1.rgb, ubuf.color2.rgb, clamp( vd, 0.0, 1.0 ) );

    // film grain in pixel space (resolution independent in appearance),
    // overlay-blended around mid-grey so it adds texture without shifting
    // the overall brightness
    float grainSize = max( ubuf.grain.z, 1.0 );
    float grainOpacity = ubuf.grain.w;
    float grainContrast = ubuf.vignette.w;

    vec2 cell = floor( uv * res / grainSize );
    float g = hash( cell );
    g = clamp( 0.5 + ( g - 0.5 ) * grainContrast, 0.0, 1.0 );

    vec3 overlay = mix( 2.0 * col * g, 1.0 - 2.0 * ( 1.0 - col ) * ( 1.0 - g ), step( 0.5, col ) );
    col = mix( col, overlay, grainOpacity );

    col = clamp( col, 0.0, 1.0 );

    // premultiplied alpha, matching the other nodes in this example
    fragColor = vec4( col, 1.0 ) * ubuf.opacity;
}
