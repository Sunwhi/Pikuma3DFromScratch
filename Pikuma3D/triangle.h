#pragma once
#include "vector.h"

// 3 index of face composing triangle
typedef struct
{
	int a;
	int b;
	int c;
} face_t;

// 3 vertices composing triangle 
typedef struct
{
	vec2_t points[3];
} triangle_t;