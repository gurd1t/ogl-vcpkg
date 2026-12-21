#include <shader.hpp>

#include <glad/glad.h>

#include <fstream>
#include <iostream>
#include <sstream>

Shader::Shader(const char *vertexPath, const char *fragmentPath,
               const char *geometryPath) {
  const unsigned int vShader = compileShader(GL_VERTEX_SHADER, vertexPath);
  const unsigned int fShader = compileShader(GL_FRAGMENT_SHADER, fragmentPath);
  unsigned int gShader = 0;

  programId = glCreateProgram();
  glAttachShader(programId, vShader);
  glAttachShader(programId, fShader);
  if (geometryPath != nullptr) {
    gShader = compileShader(GL_GEOMETRY_SHADER, geometryPath);
    glAttachShader(programId, gShader);
  }

  glLinkProgram(programId);
  std::string linkedPaths = std::string(vertexPath) + ", " + fragmentPath;
  if (geometryPath != nullptr)
    linkedPaths += std::string(", ") + geometryPath;
  checkCompileErrors(programId, "PROGRAM", linkedPaths);

  glDeleteShader(vShader);
  glDeleteShader(fShader);
  if (geometryPath != nullptr)
    glDeleteShader(gShader);
}

void Shader::use() const { glUseProgram(programId); }

void Shader::setBoolUniform(const std::string &name, const bool value) const {
  glUniform1i(glGetUniformLocation(programId, name.c_str()),
              static_cast<int>(value));
}

void Shader::setIntUniform(const std::string &name, const int value) const {
  glUniform1i(glGetUniformLocation(programId, name.c_str()), value);
}

void Shader::setFloatUniform(const std::string &name, const float value) const {
  glUniform1f(glGetUniformLocation(programId, name.c_str()), value);
}

void Shader::setVec2Uniform(const std::string &name,
                            const glm::vec2 &value) const {
  glUniform2fv(glGetUniformLocation(programId, name.c_str()), 1, &value[0]);
}

void Shader::setVec2Uniform(const std::string &name, const float x,
                            const float y) const {
  glUniform2f(glGetUniformLocation(programId, name.c_str()), x, y);
}

void Shader::setVec3Uniform(const std::string &name,
                            const glm::vec3 &value) const {
  glUniform3fv(glGetUniformLocation(programId, name.c_str()), 1, &value[0]);
}

void Shader::setVec3Uniform(const std::string &name, const float x,
                            const float y, const float z) const {
  glUniform3f(glGetUniformLocation(programId, name.c_str()), x, y, z);
}

void Shader::setVec4Uniform(const std::string &name,
                            const glm::vec4 &value) const {
  glUniform4fv(glGetUniformLocation(programId, name.c_str()), 1, &value[0]);
}

void Shader::setVec4Uniform(const std::string &name, const float x,
                            const float y, const float z, const float w) const {
  glUniform4f(glGetUniformLocation(programId, name.c_str()), x, y, z, w);
}

void Shader::setMat2Uniform(const std::string &name,
                            const glm::mat2 &mat) const {
  glUniformMatrix2fv(glGetUniformLocation(programId, name.c_str()), 1, GL_FALSE,
                     &mat[0][0]);
}

void Shader::setMat3Uniform(const std::string &name,
                            const glm::mat3 &mat) const {
  glUniformMatrix3fv(glGetUniformLocation(programId, name.c_str()), 1, GL_FALSE,
                     &mat[0][0]);
}

void Shader::setMat4Uniform(const std::string &name,
                            const glm::mat4 &mat) const {
  glUniformMatrix4fv(glGetUniformLocation(programId, name.c_str()), 1, GL_FALSE,
                     &mat[0][0]);
}

unsigned int Shader::compileShader(unsigned int type, const char *shaderPath) {
  std::string shaderCodeStream;
  std::ifstream shaderFile;
  shaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);

  try {
    shaderFile.open(shaderPath);
    std::stringstream shaderStream;
    shaderStream << shaderFile.rdbuf();
    shaderFile.close();
    shaderCodeStream = shaderStream.str();
  } catch (std::ifstream::failure &e) {
    std::cout << "ERROR::SHADER::FILE_NOT_SUCCESSFULLY_READ: " << e.what()
              << std::endl;
  }
  const char *shaderCode = shaderCodeStream.c_str();
  const unsigned int shader = glCreateShader(type);
  glShaderSource(shader, 1, &shaderCode, nullptr);
  glCompileShader(shader);
  checkCompileErrors(shader, "SHADER", shaderPath);
  return shader;
}

void Shader::checkCompileErrors(const unsigned int shader,
                                const std::string_view type,
                                const std::string &path) {
  GLint success;
  GLchar infoLog[1024];
  if (type != "PROGRAM") {
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
      glGetShaderInfoLog(shader, 1024, nullptr, infoLog);
      std::cout
          << "ERROR::SHADER_COMPILATION_ERROR of type: " << type << " (" << path
          << ")\n"
          << infoLog
          << "\n -- --------------------------------------------------- -- "
          << std::endl;
    }
  } else {
    glGetProgramiv(shader, GL_LINK_STATUS, &success);
    if (!success) {
      glGetProgramInfoLog(shader, 1024, nullptr, infoLog);
      std::cout
          << "ERROR::PROGRAM_LINKING_ERROR of type: " << type << " (" << path
          << ")\n"
          << infoLog
          << "\n -- --------------------------------------------------- -- "
          << std::endl;
    }
  }
}
