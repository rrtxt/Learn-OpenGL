#version 330
layout (location = 0) in vec3 pos;
layout (location = 1) in vec3 color;
layout (location = 2) in vec2 texture;

out vec4 vColor;
out vec2 texCoord;

uniform mat4 model;
uniform mat4 projection;
uniform mat4 view;
void main(){
    gl_Position = projection * view * model * vec4(pos, 1.0);
    vColor = vec4(color, 1.0);

    texCoord = texture;
}
