/*
My Portfolio
https://akash2297.github.io/PortfolioV0.1/
*/

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <string>

#include "Shader.h"
#include "Mesh.h"
#include "Transform.h"
#include "Shapes.h"
#include "Input.h"

using namespace std;

// reusable draw function
void DrawObject(Shader& shader, Mesh& mesh, const Transform& transform, float R, float G, float B)
{
	shader.SetColor(R, G, B);

	shader.SetTransform(transform);

	mesh.Draw();
}

int main()
{
	// GLFW initilization
	if (!glfwInit())
	{
		cout << "ERROR::GLFW_INITIALIZATION_FAILED." << endl;
		return -1;
	}

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	const int windowWidth = 1200;
	const int windowHeight = 720;

	GLFWwindow* window = glfwCreateWindow(windowWidth, windowHeight, "Mini Render Lab", nullptr, nullptr);

	if (window == nullptr)
	{
		cout << "ERROE::WINDOW_CREATION_FAILED." << endl;
		glfwTerminate();
		return -1;
	}

	glfwMakeContextCurrent(window);

	if (glewInit() != GLEW_OK)
	{
		cout << "ERROR::GLEW_INITIALIZATION_FAILED." << endl;
		glfwDestroyWindow(window);
		glfwTerminate();
		return -1;
	}

	// vertex shader
	string vertexShaderSource = R"(

		#version 330 core

		layout (location = 0) in vec3 aPos;

		uniform vec2 uPosition;
		uniform float uRotation;
		uniform float uScale;

		void main()
		{

			float x = aPos.x * uScale;
			float y = aPos.y * uScale;

			float c = cos(uRotation);
			float s = sin(uRotation);

			float rotatedX = x * c - y * s;
			float rotatedY = x * s + y * c;

			rotatedX += uPosition.x;
			rotatedY += uPosition.y;
			
			gl_Position = vec4(rotatedX, rotatedY, aPos.z, 1.0);
		}
	)";

	// Fragment Shader

	string fragmentShaderSource = R"(

        #version 330 core

        out vec4 FragColor;

        uniform vec3 uColor;

        void main()
        {
            FragColor = vec4(uColor, 1.0);
        }

    )";

	// object scope
	{
		// create input
		Input input(window);

		// create shader
		Shader shader(vertexShaderSource, fragmentShaderSource);

		// create meshes
		Mesh triangle(triangleVertices, triangleIndices);
		Mesh rectangle(rectangleVertices, quadIndices);
		Mesh pentagon(pentagonVertices, pentagonIndices);
		Mesh square(squareVertices, quadIndices);
		Mesh diamond(diamondVertices, quadIndices);

		// triagle transform
		Transform triangleTransform;
		triangleTransform.x = -0.65f;
		triangleTransform.y = 0.45f;

		// rectangle transform
		Transform rectangleTransform;
		rectangleTransform.x = -0.0f;
		rectangleTransform.y = 0.45f;

		// pentagon transform
		Transform pentagonTransform;
		pentagonTransform.x = 0.65f;
		pentagonTransform.y = 0.45f;

		// square transform
		Transform squareTransform;
		squareTransform.x = -0.35f;
		squareTransform.y = -0.45f;

		// diamond Transform
		Transform diamondTransform;
		diamondTransform.x = 0.35f;
		diamondTransform.y = -0.45f;

		// time
		float lastFrame = (float)glfwGetTime();

		// render loop
		while (shader.IsValid() && !glfwWindowShouldClose(window))
		{
			// delta time
			float currentFrame = (float)glfwGetTime();
			float deltaTime = currentFrame - lastFrame;
			lastFrame = currentFrame;

			// animate square
			squareTransform.rotation += deltaTime;

			// keyboard input
			if (input.IsKeyPreesed(GLFW_KEY_W) || input.IsKeyPreesed(GLFW_KEY_UP))
			{
				diamondTransform.y += 0.0001f;
			}
			if (input.IsKeyPreesed(GLFW_KEY_A) || input.IsKeyPreesed(GLFW_KEY_LEFT))
			{
				diamondTransform.x -= 0.0001f;
			}
			if (input.IsKeyPreesed(GLFW_KEY_S) || input.IsKeyPreesed(GLFW_KEY_DOWN))
			{
				diamondTransform.y -= 0.0001f;
			}
			if (input.IsKeyPreesed(GLFW_KEY_D) || input.IsKeyPreesed(GLFW_KEY_RIGHT))
			{
				diamondTransform.x += 0.0001f;
			}

			// clear screen
			glClearColor(0.192f, 0.302f, 0.475f, 1.0f);
			glClear(GL_COLOR_BUFFER_BIT);

			// bind shader
			shader.Bind();

			// draw red triangle
			DrawObject(shader, triangle, triangleTransform, 1.0f, 0.0f, 0.0f);

			// draw green rectangle
			DrawObject(shader, rectangle, rectangleTransform, 0.0f, 1.0f, 0.0f);

			// draw blue wireframe pentagon
			glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
			DrawObject(shader, pentagon, pentagonTransform, 1.0f, 0.647f, 0.0f);
			glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

			// draw rotating yellow square

			DrawObject(shader, square, squareTransform, 1.0f, 1.0f, 0.0f);


			// draw movable purple diamond

			DrawObject(shader, diamond, diamondTransform, 0.7f, 0.2f, 1.0f);

			glfwSwapBuffers(window);

			glfwPollEvents();
		}
	}

	glfwDestroyWindow(window);

	glfwTerminate();

	return 0;
}