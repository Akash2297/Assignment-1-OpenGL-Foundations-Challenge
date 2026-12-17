#pragma once

#include <GL/glew.h>
#include <vector>

using namespace std;

class Mesh
{
private:

	GLuint VBO;
	GLuint VAO;
	GLuint EBO;

	int indexCount;

public:

	Mesh(const vector<float>& vertices, const vector<unsigned int>& indices);

	void Draw();

	~Mesh();

	Mesh(const Mesh&) = delete;

	Mesh& operator = (const Mesh&) = delete;

};