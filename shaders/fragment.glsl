#version 330

in vec4 vColor;
in vec2 texCoord;
in vec3 normal;
in vec3 fragPos;

const int MAX_POINT_LIGHTS = 3;

struct DirectionalLight {
    vec3 color;
    float ambientIntensity;
    vec3 direction;
    float diffuseIntensity;
};

struct PointLight {
    vec3 color;
    float ambientIntensity;
    float diffuseIntensity;
    vec3 position;
    float constant;
    float linear;
    float exponent;
};

struct SpotLight {
    vec3 color;
    float ambientIntensity;
    float diffuseIntensity;
    vec3 position;
    vec3 direction;
    float constant;
    float linear;
    float exponent;
    float edge;
};

struct Material {
    float specularIntensity;
    float shininess;
};

out vec4 color;
uniform sampler2D theTexture;
uniform DirectionalLight directionalLight;
uniform int pointLightCount;
uniform PointLight pointLights[MAX_POINT_LIGHTS];
uniform SpotLight spotLight;
uniform Material material;
uniform vec3 eyePosition;

vec4 calcLightByDirection(vec3 lightColor, float ambientIntensity, float diffuseIntensity, vec3 direction) {
    vec4 ambientColor = vec4(lightColor, 1.0f) * ambientIntensity;

    float diffuseFactor = max(dot(normalize(normal), normalize(direction)), 0.0f);
    vec4 diffuseColor = vec4(lightColor, 1.0f) * diffuseIntensity * diffuseFactor;

    vec4 specularColor = vec4(0.0, 0.0, 0.0, 0.0);
    if (diffuseFactor > 0.0f) {
        vec3 fragToEye = normalize(eyePosition - fragPos);
        vec3 reflectedVertex = normalize(reflect(-direction, normalize(normal)));

        float specularFactor = dot(fragToEye, reflectedVertex);
        if (specularFactor > 0.0f) {
            specularFactor = pow(specularFactor, material.shininess);
            specularColor = vec4(lightColor * material.specularIntensity * specularFactor, 1.0);
        }
    }

    return ambientColor + diffuseColor + specularColor;
}

vec4 calcDirectionalLight() {
    return calcLightByDirection(directionalLight.color, directionalLight.ambientIntensity,
                                 directionalLight.diffuseIntensity, directionalLight.direction);
}

vec4 calcPointLight(PointLight pLight) {
    vec3 direction = normalize(pLight.position - fragPos);
    vec4 lightColor = calcLightByDirection(pLight.color, pLight.ambientIntensity,
                                            pLight.diffuseIntensity, direction);

    // Attenuation based on distance
    float distance = length(pLight.position - fragPos);
    float attenuation = pLight.constant +
                       pLight.linear * distance +
                       pLight.exponent * distance * distance;

    return lightColor / attenuation;
}

vec4 calcPointLights() {
    vec4 totalColor = vec4(0.0, 0.0, 0.0, 0.0);
    for (int i = 0; i < pointLightCount; i++) {
        totalColor += calcPointLight(pointLights[i]);
    }
    return totalColor;
}

vec4 calcSpotLight() {
    vec3 rayDirection = normalize(fragPos - spotLight.position);
    float spotLightFactor = dot(rayDirection, normalize(spotLight.direction));

    if (spotLightFactor > spotLight.edge) {
        vec3 direction = normalize(spotLight.position - fragPos);
        vec4 lightColor = calcLightByDirection(spotLight.color, spotLight.ambientIntensity,
                                                spotLight.diffuseIntensity, direction);

        // Attenuation based on distance
        float distance = length(spotLight.position - fragPos);
        float attenuation = spotLight.constant +
                           spotLight.linear * distance +
                           spotLight.exponent * distance * distance;

        // Soft edge falloff
        float fadeFactor = 1.0 - ((1.0 - spotLightFactor) / (1.0 - spotLight.edge));

        return (lightColor / attenuation) * fadeFactor;
    }

    return vec4(0.0, 0.0, 0.0, 0.0);
}

void main() {
    vec4 finalColor = calcDirectionalLight();
    finalColor += calcPointLights();
    finalColor += calcSpotLight();

    color = texture(theTexture, texCoord) * finalColor;
}
