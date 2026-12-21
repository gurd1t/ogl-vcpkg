#pragma once

#include <glm/glm.hpp>

#include <string>
#include <string_view>

class Shader {
public:
  unsigned int programId;

  Shader(const char *vertexPath, const char *fragmentPath,
         const char *geometryPath = nullptr);

  // methods
  void use() const;

  void setBoolUniform(const std::string &name, bool value) const;
  void setIntUniform(const std::string &name, int value) const;
  void setFloatUniform(const std::string &name, float value) const;

  void setVec2Uniform(const std::string &name, const glm::vec2 &value) const;
  void setVec2Uniform(const std::string &name, float x, float y) const;

  void setVec3Uniform(const std::string &name, const glm::vec3 &value) const;
  void setVec3Uniform(const std::string &name, float x, float y, float z) const;

  void setVec4Uniform(const std::string &name, const glm::vec4 &value) const;
  void setVec4Uniform(const std::string &name, float x, float y, float z,
                      float w) const;

  void setMat2Uniform(const std::string &name, const glm::mat2 &mat) const;
  void setMat3Uniform(const std::string &name, const glm::mat3 &mat) const;
  void setMat4Uniform(const std::string &name, const glm::mat4 &mat) const;

private:
  static unsigned int compileShader(unsigned int type, const char *shaderPath);
  static void checkCompileErrors(unsigned int shader, std::string_view type,
                                 const std::string &path);
};
