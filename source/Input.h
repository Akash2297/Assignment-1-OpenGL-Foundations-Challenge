#pragma once

#include <GLFW/glfw3.h>

class Input
{
private:

	GLFWwindow* window;

public:

	Input(GLFWwindow* window);

	bool IsKeyPreesed(int Key);

};