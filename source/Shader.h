#pragma once

#include <GL/glew.h>
#include <string>
#include "Transform.h"

using namespace std;

class Shader
{
private:

	GLuint shaderProgram;

	GLuint CompileShader(GLenum type, const string& source);

public:

	Shader(const string& vertexSource, const string& fragmentSource);

	void Bind();

	bool IsValid();

	void SetColor(float R, float G, float B);

	void SetTransform(const Transform& transform);

	~Shader(); // destructor (the destructor is automatically called when the shader object is destroyed)

	Shader(const Shader&) = delete; // delete copy constructor 

	Shader& operator = (const Shader&) = delete; // deleted copy assignment operator

};