#version 330 core

// Освітлення Блінна-Фонга з кількома точковими джерелами
#define MAX_LIGHTS 8

struct PointLight {
    vec3 position;
    vec3 color;
    float intensity;
    // затухання: 1 / (1 + linear*d + quadratic*d^2)
    float linear;
    float quadratic;
};

in vec3 vWorldPos;
in vec3 vNormal;
in vec2 vUV;

uniform sampler2D uTexture;
uniform vec3 uViewPos;
uniform int uLightCount;
uniform PointLight uLights[MAX_LIGHTS];

uniform float uAmbient;        // фонове освітлення
uniform float uShininess;
uniform bool uEmissive;        // об'єкт сам світиться (сонце): освітлення не рахуємо
uniform vec3 uEmissiveColor;

out vec4 FragColor;

void main() {
    vec3 albedo = texture(uTexture, vUV).rgb;

    if (uEmissive) {
        FragColor = vec4(albedo * uEmissiveColor, 1.0);
        return;
    }

    vec3 N = normalize(vNormal);
    vec3 V = normalize(uViewPos - vWorldPos);
    vec3 result = uAmbient * albedo;

    for (int i = 0; i < uLightCount; ++i) {
        vec3 toLight = uLights[i].position - vWorldPos;
        float d = length(toLight);
        vec3 L = toLight / d;
        vec3 H = normalize(L + V);

        float atten = 1.0 / (1.0 + uLights[i].linear * d + uLights[i].quadratic * d * d);
        float diff = max(dot(N, L), 0.0);
        float spec = diff > 0.0 ? pow(max(dot(N, H), 0.0), uShininess) : 0.0;

        vec3 light = uLights[i].color * uLights[i].intensity * atten;
        result += (diff * albedo + spec * 0.5) * light;
    }

    FragColor = vec4(result, 1.0);
}
