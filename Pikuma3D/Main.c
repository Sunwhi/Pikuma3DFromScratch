#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include <SDL.h>
#include "array.h"
#include "display.h"
#include "vector.h"
#include "mesh.h"
#include "matrix.h"
#include "light.h"
#include "texture.h"
#include "upng.h"
#include <windows.h>

/////////////////////////////////////////////////////////////
// Array of triangles that should be rendered frame by frame
/////////////////////////////////////////////////////////////
triangle_t* triangles_to_render = NULL;

/////////////////////////////////////////////////////////////
// Global variables for execution status and game loop
/////////////////////////////////////////////////////////////
vec3_t camera_position = { 0 ,0, 0 };
int previous_frame_time = 0;
bool is_running = false;

mat4_t proj_matrix;


////////////////////////////////////////////////////////////////
// Setup function to initialize variables and game objects
////////////////////////////////////////////////////////////////
void setup(void)
{
	// Allocate the required memory in bytes to hold the color buffer and the z-buffer
	color_buffer = (uint32_t*)malloc(sizeof(uint32_t) * window_width * window_height);
	z_buffer = (float*)malloc(sizeof(float) * window_width * window_height);

	// Creating a SDL texture that is used to display the color buffer
	color_buffer_texture = SDL_CreateTexture(
		renderer,
		SDL_PIXELFORMAT_RGBA32,
		SDL_TEXTUREACCESS_STREAMING,
		window_width,
		window_height
	);

	// Initialize the perspective projection matrix
	float fov = M_PI / 3.0;
	float aspect = (float)window_height / (float)window_width;
	float znear = 1.0;
	float zfar = 100.0;
	proj_matrix = mat4_make_perspective(fov, aspect, znear, zfar);

	// Manually load the hardcoded texture data from the static array
	//mesh_texture = (uint32_t*)REDBRICK_TEXTURE;
	//texture_width = 64;
	//texture_height = 64;
	 
	// Loads the cube values in the mesh data structure
	//load_cube_mesh_data();
	load_obj_file_data("./assets/f117.obj");

	// Load the texture information from an external PNG file
	load_png_texture_data("./assets/f117.png");
}

void process_input(void) 
{
	SDL_Event event;
	SDL_PollEvent(&event);

	switch (event.type)
	{
	case SDL_QUIT:
		is_running = false;
		break;
	case SDL_KEYDOWN:
		if (event.key.keysym.sym == SDLK_ESCAPE)
			is_running = false;

		switch (event.key.keysym.sym)
		{
		case SDLK_1:
			render_method = RENDER_WIRE_VERTEX;
			break;
		case SDLK_2:
			render_method = RENDER_WIRE;
			break;
		case SDLK_3:
			render_method = RENDER_FILL_TRIANGLE;
			break;
		case SDLK_4:
			render_method = RENDER_FILL_TRIANGLE_WIRE;
			break;
		case SDLK_5:
			render_method = RENDER_TEXTURED;
			break;
		case SDLK_6:
			render_method = RENDER_TEXTURED_WIRE;
			break;
		case SDLK_c:
			cull_method = CULL_BACKFACE;
			break;
		case SDLK_d:
			cull_method = CULL_NONE;
			break;
		}

		break;
	}
}


// 내림차순 quick sort
void swap_triangles(triangle_t* a, triangle_t* b)
{
	triangle_t temp = *a;
	*a = *b;
	*b = temp;
}
int partition(triangle_t* arr_triangles, int start, int end)
{
	int pivot_idx = start;
	float pivot_value = arr_triangles[pivot_idx].avg_depth;

	int left = start + 1;
	int right = end;

	while (left <= right)
	{
		while (left <= right && arr_triangles[left].avg_depth >= pivot_value) ++left;
		while (left <= right && arr_triangles[right].avg_depth < pivot_value) --right;

		if (left < right)
		{
			swap_triangles(&arr_triangles[left], &arr_triangles[right]);
		}
	}
	swap_triangles(&arr_triangles[pivot_idx], &arr_triangles[left - 1]);

	return left - 1;
}
void quick_sort(triangle_t* arr_triangles, int start, int end)
{
	if (start < end)
	{
		int p = partition(arr_triangles, start, end);

		quick_sort(arr_triangles, start, p - 1);
		quick_sort(arr_triangles, p + 1, end);
	}
}

void update(void)
{
	// Wait some time until the reach the target frame time in milliseconds
	double time_to_wait = FRAME_TARGET_TIME - (SDL_GetTicks() - previous_frame_time);
	char debug_msg[256];
	sprintf_s(debug_msg, sizeof(debug_msg), "현재 에러 코드: %lf\n", time_to_wait);
	OutputDebugStringA(debug_msg);

	// Only delay excution if we are running too fast
	if (time_to_wait > 0 && time_to_wait <= FRAME_TARGET_TIME)
	{
		SDL_Delay(time_to_wait);
	}
	previous_frame_time = SDL_GetTicks();



	// Initialize the array of triangles to render
	triangles_to_render = NULL;

	// Change the mesh scale/rotation values per animation frame
	mesh.rotation.x += 0.03;
	mesh.rotation.y += 0.0;
	mesh.rotation.z += 0.0;
	//mesh.scale.x += 0.002;
	//mesh.scale.y += 0.001;
	//mesh.translation.x += 0.01;
	mesh.translation.z = 7;

	// Create a scale, rotation, and translation matrix that will be used to multiply the mesh vertices
	mat4_t scale_matrix = mat4_make_scale(mesh.scale.x, mesh.scale.y, mesh.scale.z);
	mat4_t translation_matrix = mat4_make_translation(mesh.translation.x, mesh.translation.y, mesh.translation.z);
	mat4_t rotation_matrix_x = mat4_make_rotation_x(mesh.rotation.x);
	mat4_t rotation_matrix_y = mat4_make_rotation_y(mesh.rotation.y);
	mat4_t rotation_matrix_z = mat4_make_rotation_z(mesh.rotation.z);

	// Loop all triangle faces of our mesh
	int number_faces = array_length(mesh.faces);
	for (int i = 0; i < number_faces; i++)
	{
		// vertex indices
		face_t mesh_face = mesh.faces[i];

		vec3_t face_vertices[3];
		face_vertices[0] = mesh.vertices[mesh_face.a];
		face_vertices[1] = mesh.vertices[mesh_face.b];
		face_vertices[2] = mesh.vertices[mesh_face.c];


		//////////////////////////////
		// vertex transformation
		//////////////////////////////
		vec4_t transformed_vertices[3];

		// Loop all three vertices of this current face and apply transformations
		for (int j = 0; j < 3; j++)
		{
			vec4_t transformed_vertex = vec4_from_vec3(face_vertices[j]);

			// Creat a Wolrd Matrix combining scale, rotation, and translation matrices
			mat4_t world_matrix = mat4_identity();

			// Order matters: First scale, then rotate, then translate.  [T]*[R]*[S]*v
			world_matrix = mat4_mul_mat4(world_matrix, scale_matrix);
			world_matrix = mat4_mul_mat4(scale_matrix, world_matrix);
			world_matrix = mat4_mul_mat4(rotation_matrix_x, world_matrix);
			world_matrix = mat4_mul_mat4(rotation_matrix_y, world_matrix);
			world_matrix = mat4_mul_mat4(rotation_matrix_z, world_matrix);
			world_matrix = mat4_mul_mat4(translation_matrix, world_matrix);

			// Multiply the world matrix by the original vector
			transformed_vertex = mat4_mul_vec4(world_matrix, transformed_vertex);

			transformed_vertices[j] = transformed_vertex;
		}


	    ///////////////////////////
	    // Backface Culling
	    ///////////////////////////
	    
	    vec3_t vector_a = vec3_from_vec4(transformed_vertices[0]); /*  A  */
	    vec3_t vector_b = vec3_from_vec4(transformed_vertices[1]); /* / \  */
	    vec3_t vector_c = vec3_from_vec4(transformed_vertices[2]); /*C---B */
	    
	    // Get the vector subtraction of B-A and C-A
	    vec3_t vector_ab = vec3_sub(vector_b, vector_a);
	    vec3_t vector_ac = vec3_sub(vector_c, vector_a);
	    vec3_normalize(&vector_ab);
	    vec3_normalize(&vector_ac);
	    
	    
	    // Compoute the face normal (using cross product to find perpendicular)
	    vec3_t normal = vec3_cross(vector_ab, vector_ac);
	    
	    // Noramalize the face normal vector
	    vec3_normalize(&normal);
	    
	    // Find the vector between a point in a triangle and the camera origin
	    vec3_t camera_ray = vec3_sub(camera_position, vector_a);
	    
	    // Calculate how aligned the camera ray is with the face normal (using dot product)
	    float dot_normal_camera = vec3_dot(normal, camera_ray);
	    
	    if (cull_method == CULL_BACKFACE)
	    {
	    	// Bypass the triangles that are looking away from the camera
	    	if (dot_normal_camera < 0) continue;
	    }



		/////////////////////////////
		// Projection
		/////////////////////////////

		vec4_t projected_points[3];
		// Loop all three verices to perform projection
		for (int j = 0; j < 3; j++)
		{
			// Project the current vertex
			projected_points[j] = mat4_mul_vec4_project(proj_matrix, transformed_vertices[j]);

			// Scale into the view (1, -1로 이루어진 pixel들 거리 벌리기)
			projected_points[j].x *= (window_width / 2.0);
			projected_points[j].y *= (window_height / 2.0);

			// Invert the y values to account for flipped screen y coordinate
			projected_points[j].y *= -1;

			// Translate the projected points to the middle of the screen
			projected_points[j].x += (window_width / 2.0);
			projected_points[j].y += (window_height / 2.0);
		}

		// Calculate the average depth for each face based on the vertices after transformation
		float avg_depth = (transformed_vertices[0].z + transformed_vertices[1].z + transformed_vertices[2].z) / 3.0f;


		/////////////////
		// Light
		/////////////////
		// Calculate the shade intensity based on how aligned is the face normal and the opposite of the light direction
		float light_intensity_factor = -vec3_dot(normal, light.direction);

		// Calculate the triangle color based on the light angle
		uint32_t triangle_color = light_apply_intensity(mesh_face.color, light_intensity_factor);


		triangle_t projected_triangle =
		{
			.points = {
				{projected_points[0].x, projected_points[0].y, projected_points[0].z, projected_points[0].w},
				{projected_points[1].x, projected_points[1].y, projected_points[1].z, projected_points[1].w},
				{projected_points[2].x, projected_points[2].y, projected_points[2].z, projected_points[2].w}
			},
			.texcoords = {
				mesh_face.a_uv,
				mesh_face.b_uv,
				mesh_face.c_uv
			},
			.color = triangle_color,
			.avg_depth = avg_depth
		};

		// Save the projected triangle in the array of triangle to render
		array_push(triangles_to_render, projected_triangle);
	}
		
	// TODO: Sort the triangles to render by their avg_depth
	int len = array_length(triangles_to_render);
	quick_sort(triangles_to_render, 0, len - 1);
}


void render(void)
{
	draw_grid();

	int number_triangles = array_length(triangles_to_render);
	// Loop all projected points and render them
	for (int i = 0; i < number_triangles; i++)
	{
		triangle_t triangle = triangles_to_render[i];

		if (render_method == RENDER_WIRE_VERTEX)
		{
			for (int j = 0; j < 3; j++)
			{
				vec4_t triangle_point = triangle.points[j];
				draw_rect(
					triangle_point.x - 3,
					triangle_point.y - 3,
					6,
					6,
					0xFFFF0000
				);
			}
		}

		if (render_method == RENDER_FILL_TRIANGLE || render_method == RENDER_FILL_TRIANGLE_WIRE)
		{
			draw_filled_triangle(
				triangle.points[0].x, triangle.points[0].y,
				triangle.points[1].x, triangle.points[1].y,
				triangle.points[2].x, triangle.points[2].y,
				triangle.color
			);
		}

		if (render_method == RENDER_TEXTURED || render_method == RENDER_TEXTURED_WIRE)
		{
			draw_textured_triangle(
				triangle.points[0].x, triangle.points[0].y, triangle.points[0].z, triangle.points[0].w, triangle.texcoords[0].u, triangle.texcoords[0].v,
				triangle.points[1].x, triangle.points[1].y, triangle.points[1].z, triangle.points[1].w, triangle.texcoords[1].u, triangle.texcoords[1].v,
				triangle.points[2].x, triangle.points[2].y, triangle.points[2].z, triangle.points[2].w, triangle.texcoords[2].u, triangle.texcoords[2].v,
				mesh_texture
			);
		}

		if (render_method == RENDER_FILL_TRIANGLE_WIRE || render_method == RENDER_WIRE || render_method == RENDER_WIRE_VERTEX || render_method == RENDER_TEXTURED_WIRE)
		{
			draw_triangle(
				triangle.points[0].x, triangle.points[0].y,
				triangle.points[1].x, triangle.points[1].y,
				triangle.points[2].x, triangle.points[2].y,
				0xFFFFFFFF
			);
		}
	}


	// Clear the array of triangles to render every frame loop
	array_free(triangles_to_render);

	render_color_buffer();
	clear_color_buffer(0xFF000000);
	clear_z_buffer();

	SDL_RenderPresent(renderer);
}


//////////////////////////////////////////////////////////////////////
// Free the memory that was dynamically allocated by the program
//////////////////////////////////////////////////////////////////////
void free_resources(void)
{
	free(color_buffer);
	free(z_buffer);
	upng_free(png_texture);
	array_free(mesh.vertices);
	array_free(mesh.faces);
}

//////////////////////////////////////////////////////////////////////
// Main function
//////////////////////////////////////////////////////////////////////
int main(int argc, char* args[])
{
	is_running = initialize_window();

	setup();

	while (is_running)
	{
		process_input();
		update();
		render();
	}

	destroy_window();
	free_resources();

	return 0;
}