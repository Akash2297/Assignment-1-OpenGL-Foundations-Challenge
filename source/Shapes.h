#pragma once

#include <vector>

using namespace std;

// triangle
const vector<float> triangleVertices
{
	0.0f, 0.25f, 0.0f, 
	-0.2f, -0.25f, 0.0f,
	0.2f, -0.25f, 0.0f
};
const vector<unsigned int> triangleIndices
{
	0, 1, 2
};

// rectangle
const vector<float> rectangleVertices
{
	0.25f, 0.15f, 0.0f,
	0.25f, -0.15f, 0.0f,
	-0.25f, -0.15f, 0.0f,
	-0.25f, 0.15f, 0.0f
};

// squre
const vector<float> squareVertices
{
	0.18f, 0.18f, 0.0f,
	0.18f, -0.18f, 0.0f,
	-0.18f, -0.18f, 0.0f,
	-0.18f, 0.18f, 0.0f
};

// diamond
const vector<float> diamondVertices
{
	 0.0f,  0.25f, 0.0f,
	 0.2f,  0.0f,  0.0f,
	 0.0f, -0.25f, 0.0f,
	-0.2f,  0.0f,  0.0f
};

// shared indices for ractangle, squre and diamond
const vector<unsigned int> quadIndices
{
	0, 2, 1,
	0, 3, 2
};

// pantagon
const vector<float> pentagonVertices
{
	0.0f, 0.25f, 0.0f,
	0.2f, 0.08f, 0.0f,
	0.12f, -0.20f, 0.0f,
	-0.12f, -0.20f, 0.0f,
	-0.2f, 0.08f, 0.0f,
};
const vector<unsigned int> pentagonIndices
{
	0, 2, 1,
	0, 3, 2,
	0, 4, 3
};