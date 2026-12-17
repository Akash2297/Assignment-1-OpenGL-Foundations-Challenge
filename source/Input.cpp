#include "Input.h"

// constructor
Input::Input(GLFWwindow* window)
{
	this->window = window;
}

bool Input::IsKeyPreesed(int key)
{
	return glfwGetKey(window, key) == GLFW_PRESS;
}