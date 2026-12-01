#version 440

layout( location = 0 ) in vec2 coord;
layout( location = 0 ) out vec4 fragColor;

layout( std140, binding = 0 ) uniform buf
{
    mat4 matrix;

    vec4 color1;        // vignette inner color (rgb)
    vec4 color2;        // vignette outer color (rgb)
    vec4 lightColor;    // light source color (rgb)

    vec4 params1;       // light.xy, light intensity, light spread
    vec4 params2;       // grain opacity, grain scale, grain contrast, grain octaves
    vec4 params3;       // aspect, vignette center.xy, vignette radius

    float opacity;
} ubuf;

/*
    A cheap value-noise fbm, desaturated and balanced around 0 so the grain
    neither darkens nor brightens the surface on average. Mirrors the mock
    (feTurbulence -> desaturate -> linear contrast) closely enough for a demo.
 */
float hash( vec2 p )
{
    p = fract( p * vec2( 123.34, 456.21 ) );
    p += dot( p, p + 45.32 );
    return fract( p.x * p.y );
}

float vnoise( vec2 p )
{
    vec2 i = floor( p );
    vec2 f = fract( p );
    f = f * f * ( 3.0 - 2.0 * f );

    float a = hash( i );
    float b = hash( i + vec2( 1.0, 0.0 ) );
    float c = hash( i + vec2( 0.0, 1.0 ) );
    float d = hash( i + vec2( 1.0, 1.0 ) );

    return mix( mix( a, b, f.x ), mix( c, d, f.x ), f.y );
}

float fbm( vec2 p, int octaves )
{
    float sum = 0.0;
    float amp = 0.5;
    float total = 0.0;

    for ( int i = 0; i < 4; i++ )
    {
        if ( i >= octaves )
            break;

        sum += amp * vnoise( p );
        total += amp;
        p *= 2.0;
        amp *= 0.5;
    }

    return sum / max( total, 1e-4 );
}

void main()
{
    vec2 uv = coord;
    float aspect = ubuf.params3.x;
    vec2 ar = vec2( aspect, 1.0 );

    // radial vignette
    vec2 vignetteCenter = ubuf.params3.yz;
    float vignetteRadius = ubuf.params3.w;
    float vd = length( ( uv - vignetteCenter ) * ar ) / max( vignetteRadius, 1e-4 );
    vec3 col = mix( ubuf.color1.rgb, ubuf.color2.rgb, clamp( vd, 0.0, 1.0 ) );

    // soft directional light source
    vec2 lightPos = ubuf.params1.xy;
    float lightIntensity = ubuf.params1.z;
    float lightSpread = ubuf.params1.w;
    float ld = length( ( uv - lightPos ) * ar ) / max( lightSpread, 1e-4 );
    float light = lightIntensity * ( 1.0 - smoothstep( 0.0, 1.0, ld ) );
    col += ubuf.lightColor.rgb * light;

    // film grain
    float grainOpacity = ubuf.params2.x;
    float grainScale = ubuf.params2.y;
    float grainContrast = ubuf.params2.z;
    int grainOctaves = int( ubuf.params2.w + 0.5 );
    float n = fbm( uv * ar * grainScale, grainOctaves ) - 0.5;
    n = clamp( n * grainContrast, -0.5, 0.5 );
    col += n * grainOpacity;

    col = clamp( col, 0.0, 1.0 );

    // premultiplied alpha, matching the other nodes in this example
    fragColor = vec4( col, 1.0 ) * ubuf.opacity;
}
