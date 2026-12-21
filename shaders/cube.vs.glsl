#version 460 core

layout(location = 0) in vec3 aPos;

out vec3 vColor;

void main() {
  // aPos is already in NDC; w = 1.0 makes the perspective divide a no-op
  gl_Position = vec4(aPos, 1.0);
  vColor = aPos + 0.5;
}
