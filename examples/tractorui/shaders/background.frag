varying mediump vec2 coord;

uniform lowp vec4 color1;     // vignette inner color (rgb)
uniform lowp vec4 color2;     // vignette outer color (rgb)

uniform mediump vec4 grain;    // resolution.xy (px), grain size (px), grain opacity
uniform mediump vec4 vignette; // center.xy, radius, grain contrast

uniform lowp float opacity;

float hash( vec2 p )
{
    p = fract( p * vec2( 123.34, 456.21 ) );
    p += dot( p, p + 45.32 );
    return fract( p.x * p.y );
}

void main()
{
    vec2 uv = coord;
    vec2 res = grain.xy;
    float aspect = ( res.y > 0.0 ) ? res.x / res.y : 1.0;
    vec2 ar = vec2( aspect, 1.0 );

    vec2 vignetteCenter = vignette.xy;
    float vignetteRadius = vignette.z;
    float vd = length( ( uv - vignetteCenter ) * ar ) / max( vignetteRadius, 1e-4 );
    vec3 col = mix( color1.rgb, color2.rgb, clamp( vd, 0.0, 1.0 ) );

    float grainSize = max( grain.z, 1.0 );
    float grainOpacity = grain.w;
    float grainContrast = vignette.w;

    vec2 cell = floor( uv * res / grainSize );
    float g = hash( cell );
    g = clamp( 0.5 + ( g - 0.5 ) * grainContrast, 0.0, 1.0 );

    vec3 overlay = mix( 2.0 * col * g, 1.0 - 2.0 * ( 1.0 - col ) * ( 1.0 - g ), step( 0.5, col ) );
    col = mix( col, overlay, grainOpacity );

    col = clamp( col, 0.0, 1.0 );

    gl_FragColor = vec4( col, 1.0 ) * opacity;
}
