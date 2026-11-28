//Implemenation of our house
#include <GL/gl.h>
#include <GL/glut.h> // For stroke fonts

#include "drawhouse.h"

//Const immutable house vertices, no scaling needed
//Hardcoding each point of the house :(
static const vertex house_vertices[10] = {

	//Mapped and tracked on ipad
	[0] = {.x = 1.5 , .y= -1.5 , .z=0 , .w= 1},
	[1] = {.x = -1.5, .y= -1.5, .z= 0 , .w= 1},
	[2] = {.x = -1.5, .y= -1.5, .z= 2.0, .w= 1},
	[3] = {.x = 1.5, .y= -1.5, .z= 2.0, .w= 1},
	[4] = {.x = 1.5, .y= 1.5, .z= 0, .w= 1},
	[5] = {.x = -1.5, .y= 1.5, .z= 0, .w= 1},
	[6] = {.x = 1.5, .y= 1.5, .z= 2.0, .w= 1},
	[7] = {.x = -1.5, .y= 1.5, .z= 2.0, .w= 1},
	[8] = {.x = -1.5, .y= 0.0, .z= 3.0, .w= 1},
	[9] = {.x = 1.5, .y= 0.0, .z= 3.0, .w= 1}

};

//Hardcoding colors of the house, and being garish
static const colortype house_colors[7] = {
    
	//front face
	[0] = { .red = 0.9f, .green = 0.2f, .blue = 0.2f },
	
	//left face
	[1] = { .red = 0.2f, .green = 0.9f, .blue = 0.2f },
	
	//right face
	[2] = { .red = 0.2f, .green = 0.2f, .blue = 0.9f },
	
	//back face
	[3] = { .red = 0.9f, .green = 0.9f, .blue = 0.2f },
	
	//floor 
	[4] = { .red = 0.5f, .green = 0.2f, .blue = 0.6f },
	
	//left roof
	[5] = { .red = 1.0f, .green = 0.5f, .blue = 0.0f },
	
	//right roof
	[6] = { .red = 0.0f, .green = 0.8f, .blue = 0.8f },
};

//Extracting house faces from the vertices to be drawn
static const int house_faces[7][4] = {

	//front face
	{0, 3, 6, 4},

	//left face
	{0, 1, 2, 3},

	//right face
	{4, 5, 7, 6},

	//back face
	{1, 2, 7, 5},

	//floor face
	{0, 1, 5, 4},

	//left roof
	{2, 3, 9, 8},

	//right roof
	{6, 7, 8, 9}

};

void draw_wire_house(void){
	//Draw wirehouse by cycling through faces
	glColor3f(1.0f, 1.0f, 1.0f);
	glLineWidth(2.0f);

	for(int i =0; i<7; i++){
		glBegin(GL_LINE_LOOP);
		for(int j = 0; j<4; j++){
			glVertex3f(house_vertices[house_faces[i][j]].x, house_vertices[house_faces[i][j]].y, house_vertices[house_faces[i][j]].z);
		}
		glEnd();
	}
}

void draw_fill_house(void){
	//Draw filled house by cycline through faces

	for(int i = 0; i < 7; i++){
		//Set up colors
		glColor3f(
			house_colors[i].red,
			house_colors[i].green,
			house_colors[i].blue
		);
		glBegin(GL_QUADS);
		for(int j = 0; j < 4; j++){
			glVertex3f(house_vertices[house_faces[i][j]].x, house_vertices[house_faces[i][j]].y, house_vertices[house_faces[i][j]].z);
		}
		glEnd();
	}

}

void draw_sign(float spin_angle){

	//Using Dr. Pounds character string traversing method
	const char *msg = "Hello World!";

	//Use a stroke font to carry 3d geometry information
	glPushMatrix();

	//Move it to our desired coordinates (wow how much easier than writing our own translation func)
	glTranslatef(1.0f, 0.78f, 2.54f);

	//Tilt it backwards using rotate
	glRotatef(-30.0f, 1.0f, 0.0f, 0.0f);

	//Rotate our font upright
	glRotatef(180.0f, 0.0f, 0.0f, 1.0f);

	//Extra Credit sign spin
	glRotatef(spin_angle, 0.0f, 0.0f, 1.0f);

	//Scale our font
	glScalef(0.0030f, 0.0030f, 0.0030f);

	//Draw out or message
	glColor3f(1.0f, 1.0f, 0.0f);
	for(const char *c = msg; *c != '\0'; c++){
		glutStrokeCharacter(GLUT_STROKE_ROMAN, *c);
	}
	glPopMatrix();
}
