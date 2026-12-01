varying mediump vec2 coord;

uniform lowp vec4 color1;       // vignette inner color (rgb)
uniform lowp vec4 color2;       // vignette outer color (rgb)
uniform lowp vec4 lightColor;   // light source color (rgb)

uniform mediump vec4 params1;   // light.xy, light intensity, light spread
uniform mediump vec4 params2;   // grain opacity, grain scale, grain contrast, grain octaves
uniform mediump vec4 params3;   // aspect, vignette center.xy, vignette radius

uniform lowp float opacity;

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
    float aspect = params3.x;
    vec2 ar = vec2( aspect, 1.0 );

    vec2 vignetteCenter = params3.yz;
    float vignetteRadius = params3.w;
    float vd = length( ( uv - vignetteCenter ) * ar ) / max( vignetteRadius, 1e-4 );
    vec3 col = mix( color1.rgb, color2.rgb, clamp( vd, 0.0, 1.0 ) );

    vec2 lightPos = params1.xy;
    float lightIntensity = params1.z;
    float lightSpread = params1.w;
    float ld = length( ( uv - lightPos ) * ar ) / max( lightSpread, 1e-4 );
    float light = lightIntensity * ( 1.0 - smoothstep( 0.0, 1.0, ld ) );
    col += lightColor.rgb * light;

    float grainOpacity = params2.x;
    float grainScale = params2.y;
    float grainContrast = params2.z;
    int grainOctaves = int( params2.w + 0.5 );
    float n = fbm( uv * ar * grainScale, grainOctaves ) - 0.5;
    n = clamp( n * grainContrast, -0.5, 0.5 );
    col += n * grainOpacity;

    col = clamp( col, 0.0, 1.0 );

    gl_FragColor = vec4( col, 1.0 ) * opacity;
}
