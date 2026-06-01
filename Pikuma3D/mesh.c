#include "mesh.h"
#include "array.h"

// TODO: Create implementation for mesh.h functions

mesh_t mesh =
{
	.vertices = NULL,
	.faces = NULL,
	.rotation = {0,0,0},
	.scale = {1.0,1.0,1.0},
	.translation = {0,0,0}
};

vec3_t cube_vertices[N_CUBE_VERTICES] =
{
	{-1,-1,-1}, //1
	{-1, 1,-1}, //2
	{ 1, 1,-1}, //3
	{ 1,-1,-1}, //4
	{ 1, 1, 1}, //5
	{ 1,-1, 1}, //6
	{-1, 1, 1}, //7
	{-1,-1, 1}, //8 
};

face_t cube_faces[N_CUBE_FACES] =
{
	// front
		{.a = 1, .b = 2, .c = 3, .a_uv = { 0, 0 }, .b_uv = { 0, 1 }, .c_uv = { 1, 1 }, .color = 0xFFFFFFFF },
		{.a = 1, .b = 3, .c = 4, .a_uv = { 0, 0 }, .b_uv = { 1, 1 }, .c_uv = { 1, 0 }, .color = 0xFFFFFFFF },
		// right
		{.a = 4, .b = 3, .c = 5, .a_uv = { 0, 0 }, .b_uv = { 0, 1 }, .c_uv = { 1, 1 }, .color = 0xFFFFFFFF },
		{.a = 4, .b = 5, .c = 6, .a_uv = { 0, 0 }, .b_uv = { 1, 1 }, .c_uv = { 1, 0 }, .color = 0xFFFFFFFF },
		// back
		{.a = 6, .b = 5, .c = 7, .a_uv = { 0, 0 }, .b_uv = { 0, 1 }, .c_uv = { 1, 1 }, .color = 0xFFFFFFFF },
		{.a = 6, .b = 7, .c = 8, .a_uv = { 0, 0 }, .b_uv = { 1, 1 }, .c_uv = { 1, 0 }, .color = 0xFFFFFFFF },
		// left
		{.a = 8, .b = 7, .c = 2, .a_uv = { 0, 0 }, .b_uv = { 0, 1 }, .c_uv = { 1, 1 }, .color = 0xFFFFFFFF },
		{.a = 8, .b = 2, .c = 1, .a_uv = { 0, 0 }, .b_uv = { 1, 1 }, .c_uv = { 1, 0 }, .color = 0xFFFFFFFF },
		// top
		{.a = 2, .b = 7, .c = 5, .a_uv = { 0, 0 }, .b_uv = { 0, 1 }, .c_uv = { 1, 1 }, .color = 0xFFFFFFFF },
		{.a = 2, .b = 5, .c = 3, .a_uv = { 0, 0 }, .b_uv = { 1, 1 }, .c_uv = { 1, 0 }, .color = 0xFFFFFFFF },
		// bottom
		{.a = 6, .b = 8, .c = 1, .a_uv = { 0, 0 }, .b_uv = { 0, 1 }, .c_uv = { 1, 1 }, .color = 0xFFFFFFFF },
		{.a = 6, .b = 1, .c = 4, .a_uv = { 0, 0 }, .b_uv = { 1, 1 }, .c_uv = { 1, 0 }, .color = 0xFFFFFFFF }
};

void load_cube_mesh_data(void)
{
	// load vertices of cube to mesh
	for (int i = 0; i < N_CUBE_VERTICES; i++)
	{
		array_push(mesh.vertices, cube_vertices[i]);
	}
	// load faces of cube to mesh
	for (int i = 0; i < N_CUBE_FACES; i++)
	{
		array_push(mesh.faces, cube_faces[i]);
	}
}

void load_obj_file_data(char* filename)
{
	// TODO:
	// Read the contents of the .obj file
	// and load the vertices and faces in
	// our mesh.vertices and mesh.faces
	FILE* file;
	fopen_s(&file, filename, "r");
	//if (file == NULL) assert(NULL);

	char line[1024];
	while (fgets(line, sizeof(line), file))
	{
		int line_idx = 0;
		if (line[0] == 'v' && line[1] == ' ')
		{
			float a, b, c;
			sscanf_s(line, "v %f %f %f", &a, &b, &c);
			vec3_t vertex = { a,b,c };
			array_push(mesh.vertices, vertex);
		}
		if (line[0] == 'f')
		{
			float a, b, c;
			sscanf_s(line, "f %f/%*f/%*f %f/%*f/%*f %f/%*f/%*f", &a, &b, &c);
			face_t face = { a,b,c,0xFFFFFFFF};
			array_push(mesh.faces, face);
		}
	}
}