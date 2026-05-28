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
	{1, 2, 3, .color = 0xFFFF0000},
	{1, 3, 4, .color = 0xFFFF0000},
	// right
	{4, 3, 5, .color = 0xFF00FF00},
	{4, 5, 6, .color = 0xFF00FF00},
	// back
	{6, 5, 7, .color = 0xFF0000FF},
	{6, 7, 8, .color = 0xFF0000FF},
	// left
	{8, 7, 2, .color = 0xFFFFFF00},
	{8, 2, 1, .color = 0xFFFFFF00},
	// top
	{2, 7, 5, .color = 0xFFFF00FF},
	{2, 5, 3, .color = 0xFFFF00FF},
	// bottom
	{6, 8, 1, .color = 0xFF0000FF},
	{6, 1, 4, .color = 0xFF0000FF}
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
			face_t face = { a,b,c };
			array_push(mesh.faces, face);
		}
	}
}