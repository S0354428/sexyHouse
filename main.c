#include <stdio.h>
#include <string.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>

//Header Files
#include "axis.h"
#include "drawhouse.h"

//House drawing 
static int DRAWAXIS = 0;
static int DRAWWIREHOUSE = 0;
static int DRAWFILLHOUSE = 0; 

//View states 
typedef enum{
	
	VIEW_PERSPECTIVE,
	VIEW_ORTHOGRAPHIC,
	VIEW_CUSTOM,

} ViewMode;

static ViewMode view_mode = VIEW_PERSPECTIVE;

//windowspecs
static int window_w = 500;
static int window_h = 500;


void init(void){
	glClearColor(0.0, 0.0, 0.0, 0.0);
	glShadeModel(GL_FLAT);
	glEnable(GL_DEPTH_TEST);
}

//View state helper func
void set_view(void){

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();

	if(view_mode == VIEW_PERSPECTIVE)
		//Some default values
		gluPerspective(45.0, 1.0, 1.5, 20.0);
	else if(view_mode == VIEW_ORTHOGRAPHIC)
		glOrtho(-3.5, 3.5, -3.5, 3.5, 0.1, 100.0);
	else
		gluPerspective(45.0, 1.0, 1.5, 20.0);

	glMatrixMode(GL_MODELVIEW);
}

//Modified from Dr. Pounds menuexample.c
void display(void){

	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	//replaced with our custom view setter
	set_view();
	glLoadIdentity();
	gluLookAt(6.0, 5.0, 3.0, 0.0, 0.0, 0.0, 0.0, 0.0, 1.0);

	//Draw the coordinate axis
	if(DRAWAXIS) drawAxes(5);
	//Wire house
	if(DRAWWIREHOUSE) draw_wire_house();
	//Filled house
	if(DRAWFILLHOUSE) draw_fill_house();

	glFlush();
	glutSwapBuffers();
}

//Adopted Menu thinking from Dr. Pounds menuexample.c
void onAxis(int msg){
	switch(msg){
		case 1: 
			DRAWAXIS = 1;
			break;
		case 2: 
			DRAWAXIS = 0;
			break;
	}
	glutPostRedisplay();
}

void onWire(int msg){
	switch(msg){
		case 1: 
			DRAWWIREHOUSE = 1;
			break;
		case 2: 
			DRAWWIREHOUSE = 0;
			break;
	}
	glutPostRedisplay();
}

void onFill(int msg){
	switch(msg){
		case 1: 
			DRAWFILLHOUSE = 1;
			break;
		case 2: 
			DRAWFILLHOUSE = 0;
			break;
	}
	glutPostRedisplay();
}

void onView(int msg){

	switch(msg){
	//Perspective
	case 1: 
		view_mode = VIEW_PERSPECTIVE;
		break;
	case 2:
		view_mode = VIEW_ORTHOGRAPHIC;
		break;
	}
	glutPostRedisplay();
}

void doNothing(int msg){
}

//Modified from Dr. Pounds menuexample.c
void reshape(int w, int h){
	glViewport(0, 0, (GLsizei)w, (GLsizei) h);
	glutPostRedisplay();
}

int main(int argc, char** argv){

	//Menu items are of type integer
	int menu, axis, wire, fill, view;

	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
	glutInitWindowSize(window_w,window_h);
	glutInitWindowPosition(100,100);
	glutCreateWindow(argv[0]);
	init();
	glutDisplayFunc(display);
	glutReshapeFunc(reshape);

	//Modified from Dr. Pounds menuexample.c
    	// Let's add a menu item //
    	axis = glutCreateMenu(onAxis);
    	glutAddMenuEntry("On", 1);
    	glutAddMenuEntry("Off", 2);

    	// Let's add another menu item
    	wire = glutCreateMenu(onWire);
    	glutAddMenuEntry("On", 1);
    	glutAddMenuEntry("Off", 2);

	//Let's add another menu item
	fill = glutCreateMenu(onFill);
	glutAddMenuEntry("On", 1);
	glutAddMenuEntry("Off", 2);

	//Let's add another menu item
	view = glutCreateMenu(onView);
	glutAddMenuEntry("Perspective View", 1);
	glutAddMenuEntry("Orthographic View", 2);
 
    	// And now create the menu 
    	menu = glutCreateMenu(doNothing);
    	glutAddSubMenu("Axes", axis);
    	glutAddSubMenu("Wire House", wire);
	glutAddSubMenu("Filled House",fill);
	glutAddSubMenu("View Type", view);

    	glutAttachMenu(GLUT_MIDDLE_BUTTON);

	glutMainLoop();
	return 0;
}
