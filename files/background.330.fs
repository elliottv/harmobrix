#version 330

in vec2 fragTexCoord;
out vec4 finalColor;

uniform float uTime;
uniform vec2  uResolution;    

#define MAX_RIPPLES 16
#define MAX_BALLS 16
#define RIPPLE_LIFE 2.2
uniform vec4 uRipples[MAX_RIPPLES];
uniform vec3 uBalls[MAX_BALLS];
uniform vec3 uPlayer;

#define OCTAVES 4

float hash21(vec2 p)
{
    p = fract(p * vec2(234.34, 435.345));
    p += dot(p, p + 34.23);
    return fract(p.x * p.y);
}

float vnoise(vec2 p)
{
    vec2 i = floor(p);
    vec2 f = fract(p);
    vec2 u = f * f * (3.0 - 2.0 * f);
    float a = hash21(i);
    float b = hash21(i + vec2(1.0, 0.0));
    float c = hash21(i + vec2(0.0, 1.0));
    float d = hash21(i + vec2(1.0, 1.0));
    return mix(mix(a, b, u.x), mix(c, d, u.x), u.y);
}

float fbm(vec2 p)
{
    mat2 rot = mat2(0.80, 0.60, -0.60, 0.80);
    float v = 0.0, amp = 0.5;
    for (int i = 0; i < OCTAVES; i++)
    {
        v += amp * vnoise(p);
        p = rot * p * 2.03;
        amp *= 0.5;
    }
    return v;
}

#define SHAPES_ATLAS_SIZE vec2(512.0, 256.0)
#define SHAPES_WHITE_REC  vec2(510.0, 254.0)

vec2 quadUV()
{
    return fragTexCoord * SHAPES_ATLAS_SIZE - SHAPES_WHITE_REC;
}

vec2 pixelToST(vec2 px, vec2 res)
{
    return (px * 2.0 - res) / min(res.x, res.y);
}

void main()
{
    vec2 res = uResolution;

    vec2 uv = quadUV(); 
    vec2 fc = uv * res; 
    vec2 st = pixelToST(fc, res);

    vec2  ripDisp = vec2(0.0);
    float ripGlow = 0.0;

    for (int i = 0; i < MAX_RIPPLES; i++)
    {
        vec4 R = uRipples[i];
        if (R.w <= 0.0) continue;

        float age = uTime - R.z;
        if (age < 0.0 || age > RIPPLE_LIFE) continue;

        vec2  rc  = pixelToST(R.xy, res);  
        vec2  dv  = st - rc;
        float d   = length(dv) + 1e-5;
        vec2  dir = dv / d;

        float radius = age * 1.7;
        float x      = d - radius;

        float band   = exp(-x * x * 22.0);
        float wave   = sin(x * 24.0);
        float decay  = exp(-age * 2.0) * (1.0 - age / RIPPLE_LIFE);

        float amp = R.w * decay;
        ripDisp += dir * band * wave * amp * 0.045;
        ripGlow += band * amp * 0.55;
    }

    for(int i = 0; i < MAX_BALLS; i++)
        if (uBalls[i].z > 0.0)
        {
            vec2  bc = pixelToST(uBalls[i].xy, res);
            vec2  dv = st - bc;
            float d  = length(dv) + 1e-5;

            ripDisp += (dv / d) * exp(-d * d * 9.0)  * uBalls[i].z * 0.06;
            ripGlow +=             exp(-d * d * 14.0) * uBalls[i].z * 0.35;
        }

    if (uPlayer.z > 0.0)
    {
        vec2  bc = pixelToST(uPlayer.xy, res);
        vec2  dv = st - bc;
        float d  = length(dv) + 1e-5;

        ripDisp += (dv / d) * exp(-d * d * 9.0)  * uPlayer.z * 0.06;
        ripGlow +=             exp(-d * d * 14.0) * uPlayer.z * 0.35;
    }

    float t   = uTime * 0.18;
    float ang = t * 0.12;
    mat2  Rm  = mat2(cos(ang), sin(ang), -sin(ang), cos(ang));

    vec2 sp = st + ripDisp * 2.0;

    vec2 p = Rm * (sp * 1.6) + vec2(sin(t * 0.7), cos(t * 0.5)) * 0.35;

    vec2 q = vec2(fbm(p + vec2(0.0, 0.0) + t),
                  fbm(p + vec2(5.2, 1.3) - t * 0.8));

    vec2 r = vec2(fbm(p + 3.0 * q + vec2(1.7, 9.2) + t * 1.1),
                  fbm(p + 3.0 * q + vec2(8.3, 2.8) - t * 0.9));

    float f = fbm(p + 3.0 * r);

    float pl = sin(p.x * 2.2 + f * 7.0 + uTime * 0.9)
             + sin(p.y * 2.9 - f * 6.0 - uTime * 0.7)
             + sin((p.x + p.y) * 1.6 + f * 5.0 + uTime * 1.3);
    pl = pl / 3.0 * 0.5 + 0.5;

    float v = clamp(0.55 * pl + 0.45 * smoothstep(0.15, 0.85, f), 0.0, 1.0);
    v += ripGlow * 0.35;

    vec3 cDeep   = vec3(0.015, 0.010, 0.055);
    vec3 cPurple = vec3(0.230, 0.045, 0.420);
    vec3 cBlue   = vec3(0.050, 0.180, 0.620);
    vec3 cCyan   = vec3(0.000, 0.780, 0.960);
    vec3 cPink   = vec3(0.950, 0.150, 0.560);

    vec3 col = mix(cDeep, cPurple, smoothstep(0.05, 0.50, v));
    col      = mix(col,   cBlue,   smoothstep(0.40, 0.75, v));
    col      = mix(col,   cCyan,   smoothstep(0.68, 1.00, v));

    float ridge = smoothstep(0.55, 0.95, length(q)) * smoothstep(0.30, 0.90, f);
    col += cPink * ridge * 0.45;

    float glint = pow(smoothstep(0.80, 1.00, v), 3.0);
    col += vec3(0.55, 0.95, 1.00) * glint * 0.40;

    // ripple crest highlight
    col += vec3(0.45, 0.90, 1.00) * (1.0 - exp(-ripGlow * 1.4)) * 0.65;

    col *= 0.5;
    col += (hash21(fc) - 0.5) * 0.015;

    finalColor = vec4(col, 1.0);
}