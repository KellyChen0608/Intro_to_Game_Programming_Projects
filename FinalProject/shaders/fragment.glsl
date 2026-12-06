#version 330

const float RED_LUM_CONSTANT   = 0.2126;
const float GREEN_LUM_CONSTANT = 0.7152;
const float BLUE_LUM_CONSTANT  = 0.0722;

const float LINEAR_TERM    = 0.0009;
const float QUADRATIC_TERM = 0.000012;
const float MIN_BRIGHTNESS = 0.08;

const float SELF_RADIUS      = 135.0;
const float SELF_BRIGHTNESS  = 0.55;
const float CONE_SOFTNESS    = 0.05;
const float RANGE_FALLOFF    = 0.72;
const float LAMP_RADIUS      = 210.0;
const float PULSE_WIDTH      = 46.0;
const float PULSE_BRIGHTNESS = 1.3;
const float ROOM_BRIGHTNESS  = 0.9;
const float RED_MINIMUM      = 0.45;
const float RED_OTHERS       = 0.25;

uniform sampler2D texture0;
uniform vec2  lightPosition;
uniform vec2  lightDirection;
uniform int   lightOn;
uniform float lightRange;
uniform float coneCosine;
uniform vec2  lampPosition;
uniform float lampCharge;
uniform float colourLevel;
uniform float pulseRadius;
uniform float pulseLevel;

in vec2 fragTexCoord;
in vec2 fragPosition;

out vec4 finalColor;

float attenuate(float distance, float linearTerm, float quadraticTerm)
{
    float attenuation = 1.0 / (1.0 +
                               linearTerm * distance +
                               quadraticTerm * distance * distance);

    return max(attenuation, MIN_BRIGHTNESS);
}

void main()
{
    vec4 color = texture(texture0, fragTexCoord);

    vec2  toFragment      = fragPosition - lightPosition;
    float distanceToLight = length(toFragment);
    float distanceToLamp  = distance(lampPosition, fragPosition);
    float brightness      = MIN_BRIGHTNESS;
    float level           = colourLevel;

    if (distanceToLight < SELF_RADIUS)
    {
        brightness = max(
            brightness, SELF_BRIGHTNESS * (1.0 - distanceToLight / SELF_RADIUS)
        );
    }

    if (lightOn == 1 && distanceToLight < lightRange && distanceToLight > 0.0)
    {
        float alignment = dot(toFragment / distanceToLight, lightDirection);

        if (alignment > coneCosine)
        {
            float edge  = clamp((alignment - coneCosine) / CONE_SOFTNESS, 0.0, 1.0);
            float reach = 1.0 - smoothstep(
                lightRange * RANGE_FALLOFF, lightRange, distanceToLight
            );

            brightness = max(
                brightness,
                attenuate(distanceToLight, LINEAR_TERM, QUADRATIC_TERM) * edge * reach
            );
        }
    }

    if (lampCharge > 0.0 && distanceToLamp < LAMP_RADIUS)
    {
        brightness = max(
            brightness, lampCharge * (1.0 - distanceToLamp / LAMP_RADIUS)
        );
    }

    if (pulseRadius > 0.0)
    {
        if (distanceToLamp < pulseRadius)
        {
            level      = pulseLevel;
            brightness = max(brightness, ROOM_BRIGHTNESS);
        }

        if (abs(distanceToLamp - pulseRadius) < PULSE_WIDTH)
        {
            brightness = PULSE_BRIGHTNESS;
        }
    }

    float luminance = dot(
        color.rgb,
        vec3(RED_LUM_CONSTANT, GREEN_LUM_CONSTANT, BLUE_LUM_CONSTANT)
    );
    vec3 result = mix(vec3(luminance), color.rgb, level);

    if (color.r > RED_MINIMUM && color.g < RED_OTHERS && color.b < RED_OTHERS)
    {
        result = color.rgb;
    }

    finalColor = vec4(result * brightness, color.a);
}
