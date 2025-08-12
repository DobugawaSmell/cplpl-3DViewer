// shader.frag
#version 410 core
out vec4 FragColor;
in vec3 FragPos;
in vec3 Normal;
void main() {
  FragColor = vec4(1.0, 0.5, 0.2, 1.0);
  FragColor = vec4(Normal, 1.0);
}