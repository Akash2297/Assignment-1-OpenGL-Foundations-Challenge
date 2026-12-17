#include "Shader.h"

#include <iostream>
#include <stdexcept>

using namespace std;

Shader::Shader(const string& vertexSource, const string& fragmentSource)
{
	shaderProgram = 0;

	// compile vertex shader
	GLuint vertexShader = CompileShader(GL_VERTEX_SHADER, vertexSource);

	if (!vertexShader) return;

	// compile fragment shader
	GLuint fragmentShader = CompileShader(GL_FRAGMENT_SHADER, fragmentSource);

	if (!fragmentShader) 
	{
		glDeleteShader(vertexShader);
		return;
	}

	// create shader program
	shaderProgram = glCreateProgram();

	// attach shader
	glAttachShader(shaderProgram, vertexShader);
	glAttachShader(shaderProgram, fragmentShader);

	// link shader program
	glLinkProgram(shaderProgram);

	// check linking errors
	GLint success;
	char infoLog[512];

	glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);

	if (!success)
	{
		glGetProgramInfoLog(shaderProgram, 512, nullptr, infoLog);
		cout << "ERROR::Shader linking faield: " << infoLog << endl;

		glDeleteProgram(shaderProgram);
		shaderProgram = 0;
	}

	// delete individual shader
	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);
}

// compile shader
GLuint Shader::CompileShader(GLenum type, const string& source)
{
	GLuint shader = glCreateShader(type);

	const char* shaderSource = source.c_str();

	glShaderSource(shader, 1, &shaderSource, nullptr);

	glCompileShader(shader);

	// check compilation errors
	GLint success;
	char infoLog[512];

	glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

	if (!success)
	{
		glGetShaderInfoLog(shader, 512, nullptr, infoLog);

		cout << "ERROR::Shader compilation failed: " << infoLog << endl;

		glDeleteShader(shader);

		return 0;
	}

	return shader;
}

// bind shader
void Shader::Bind()
{
	glUseProgram(shaderProgram);
}

// valid or not
bool Shader::IsValid()
{
	return shaderProgram != 0;
}

// set color
void Shader::SetColor(float R, float G, float B)
{
	if (shaderProgram == 0) return;

	int location = glGetUniformLocation(shaderProgram, "uColor");

	glUniform3f(location, R, G, B);

}

// set transform
void Shader::SetTransform(const Transform& transform)
{
	if (shaderProgram == 0) return;

	int position = glGetUniformLocation(shaderProgram, "uPosition");
	glUniform2f(position, transform.x, transform.y);

	int rotation = glGetUniformLocation(shaderProgram, "uRotation");
	glUniform1f(rotation, transform.rotation);

	int scale = glGetUniformLocation(shaderProgram, "uScale");
	glUniform1f(scale, transform.scale);
}

// Destructor
Shader::~Shader()
{
	glDeleteProgram(shaderProgram);
}