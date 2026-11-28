#include <stdio.h>
#include <string.h>
#include <math.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>

//Header Files
#include "axis.h"
#include "drawhouse.h"

//House drawing 
static int DRAWAXIS = 0;
static int DRAWWIREHOUSE = 1;
static int DRAWFILLHOUSE = 0; 
static int DRAWSIGN = 0;

//Sexy zoom trick
static float zoom = 1.0f;

//Custom View parameters
static float custom_x = 10.0f;
static float custom_y = 10.0f;
static float custom_z = 10.0f;
static float custom_fov = 45.0f;

//View states 
typedef enum{
	
	VIEW_PERSPECTIVE,
	VIEW_ORTHOGRAPHIC,
	VIEW_CUSTOM,

} ViewMode;

static ViewMode view_mode = VIEW_PERSPECTIVE;

//Rotation States
typedef enum{
	
	AXIS_X,
	AXIS_Y,
	AXIS_Z
} RotationAxis;

static RotationAxis x_rotation_axis = AXIS_X;
static RotationAxis y_rotation_axis = AXIS_Y;
static RotationAxis z_rotation_axis = AXIS_Z;

//rotation angles
static float angle_x = 0.0f;
static float angle_y = 0.0f;
static float angle_z = 0.0f;

//from proj_2
static int is_animating = 0;
static float x_rotation_speed = 0.0f;
static float y_rotation_speed = 0.0f;
static float z_rotation_speed = 0.0f;

//Extra Credit sign spin vars
static float sign_spin_angle = 0.0f;
static float sign_spin_speed = 0.0f;

//windowspecs
static int window_w = 500;
static int window_h = 500;


void init(void){
	glClearColor(0.0, 0.0, 0.0, 0.0);
	glShadeModel(GL_FLAT);
	glEnable(GL_DEPTH_TEST);
}

//Mouse func
void mouse(int button, int state, int x, int y){

	if(state != GLUT_DOWN) return;

	//converting coords
	int glY = window_h -y;

	if(button == GLUT_LEFT_BUTTON ){

		//Some math to draw out the regions of the viewport
		float w = (float)window_w;
		float h = (float) window_h;
		//Mouse click coords
		float lx = (float) x;
		float ly = (float) glY;

		//Heights of the diagnols
		float left_diag_y = (h/w) * lx;
		float right_diag_y = (h / w) * (w - lx);

		//Changing rotation based off area clicked
		//Bottom Triangle
		if(ly < left_diag_y && ly < right_diag_y){
			z_rotation_axis = AXIS_Z;
			if(z_rotation_speed < 10.0f)z_rotation_speed += 1.0f;
		//Left triangle
		}else if(lx < (w / 2.0f)){
			y_rotation_axis = AXIS_Y;
			if(y_rotation_speed < 10.0f)y_rotation_speed += 1.0f;
		//Right triangle
		}else {
			x_rotation_axis = AXIS_X;
			if(x_rotation_speed < 10.0f)x_rotation_speed += 1.0f;
		}

		//Start animation
		is_animating = 1;

	//For the right button click
	//Assuming it was a typo in the assignment description "Clicking the left mouse button will decrement the rotation angle as in your last program."
	}else if (button == GLUT_RIGHT_BUTTON){
		//Coppied from previous, so we can decrement the correct axis
		//Some math to draw out the regions of the viewport
		float w = (float)window_w;
		float h = (float) window_h;
		//Mouse click coords
		float lx = (float) x;
		float ly = (float) glY;

		//Heights of the diagnols
		float left_diag_y = (h/w) * lx;
		float right_diag_y = (h / w) * (w - lx);

		//Changing rotation based off area clicked
		//Bottom Triangle
		if(ly < left_diag_y && ly < right_diag_y){
			z_rotation_axis = AXIS_Z;
			if(z_rotation_speed > 0.0f) z_rotation_speed -= 1.0f;
		//Left triangle
		}else if(lx < (w / 2.0f)){
			y_rotation_axis = AXIS_Y;
			if(y_rotation_speed > 0.0f) y_rotation_speed -= 1.0f;
		//Right triangle
		}else {
			x_rotation_axis = AXIS_X;
			if(x_rotation_speed > 0.0f) x_rotation_speed -= 1.0f; 
		}

		//All axis rotation_speed = 0, stop animation
		if(x_rotation_speed == 0 && y_rotation_speed ==0 && z_rotation_speed ==0) is_animating = 0;

	}

	glutPostRedisplay();
}

//Idle func adopted from proj_2
void idle(void){
	//glutIdleFunc for animation!
	if(is_animating){

		//Increment each axis
		angle_x += x_rotation_speed;
		angle_y += y_rotation_speed;
		angle_z += z_rotation_speed;

		//Wrap angles so they dont grow inf
		if(angle_x >= 360.0f) angle_x -= 360.0f;
		if(angle_x < 0.0f) angle_x += 360.0f;

		if(angle_y >= 360.0f) angle_y -= 360.0f;
		if(angle_y < 0.0f) angle_y += 360.0f;

		if(angle_z >= 360.0f) angle_z -= 360.0f;
		if(angle_z < 0.0f) angle_z += 360.0f;

		glutPostRedisplay();

	}

	//Extracredit sign spin stuff
	if(sign_spin_speed != 0.0f){
		sign_spin_angle += sign_spin_speed;
		if(sign_spin_angle >= 360.0f) sign_spin_angle -=360.0f;
		if(sign_spin_angle <= 0.0f) sign_spin_angle +=360;
		glutPostRedisplay();
	}
	
}

//Keyboard Func adopted from proj_2
void keyboard(unsigned char key, int x, int y){

	switch(key){
		//Stop animation
		case 's':
			is_animating = 0;
			x_rotation_speed = 0.0f;
			y_rotation_speed = 0.0f;
			z_rotation_speed = 0.0f;
			break;
		case 'r':
			is_animating = 0;
			angle_x = 0.0f;
		       	angle_y = 0.0f;
		       	angle_z = 0.0f;
			x_rotation_speed = 0.0f;
			y_rotation_speed = 0.0f;
			z_rotation_speed = 0.0f;
			break;
		//Online research says we need to make a new func for special keys using GLUT_SPECIAL_KEYS, will do that under this
		case 'R': 
			zoom = 1.0f;
			view_mode = VIEW_PERSPECTIVE;
			is_animating = 0;
			angle_x = 0.0f;
		       	angle_y = 0.0f;
		       	angle_z = 0.0f;
			x_rotation_speed = 0.0f;
			y_rotation_speed = 0.0f;
			z_rotation_speed = 0.0f;
			break;

		//Extra Credit Sign work
		case '+':
			//Required slow spin
			sign_spin_speed = 0.05f;
			break;
		case '-':
			//Required slow spin
			sign_spin_speed = -0.05f;
			break;
		case '.':
			//stop animation
			sign_spin_speed = 0.0f;
			break;
		case '=':
			//Stop the Animation
			sign_spin_speed = 0.0f;
			sign_spin_angle= 0.0f;
			break;
		case 'q':
			exit(0);
			break;
	}
}

void specialKeys(int key, int x, int y){

	//Quick google led me here
	if(key == GLUT_KEY_PAGE_UP){
		if(zoom > 0.3f) zoom-= 0.1f;
	}else if(key == GLUT_KEY_PAGE_DOWN){
		if(zoom < 2.5f) zoom += 0.1f;
	}
	glutPostRedisplay();
}

//View state helper func
void set_view(void){

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();

	if(view_mode == VIEW_PERSPECTIVE){
		//Some default values
		gluPerspective(45.0, 1.0, 1.5, 100.0);
	}else if(view_mode == VIEW_ORTHOGRAPHIC){
		glOrtho(-3.5*zoom, 3.5*zoom, -3.5*zoom, 3.5*zoom, 0.1, 100.0);
	//Custom fov here
	}else if(view_mode == VIEW_CUSTOM){
		gluPerspective(custom_fov, 1.0, 1.5, 100.0);
	}

	glMatrixMode(GL_MODELVIEW);
}

//Bitmapping function from slides
void drawString(GLuint x, GLuint y, void *font, const char* string){
	const char *c;
	glRasterPos2i(x, y);
	for(c=string; *c!= '\0'; c++){
		glutBitmapCharacter(font, *c);
	}
}

//Modified from Dr. Pounds menuexample.c
void display(void){

	//3d scene
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	
	//replaced with our custom view setter
	set_view();

	glLoadIdentity();
	if(view_mode == VIEW_CUSTOM){

		gluLookAt(custom_x * zoom, custom_y * zoom, custom_z * zoom, 0.0, 0.0, 0.0, 0.0, 0.0, 1.0);
	}else{ 
		gluLookAt(10.0 * zoom, 10.0 * zoom, 10.0 * zoom, 0.0, 0.0, 0.0, 0.0, 0.0, 1.0);
	}
	//Draw axis out of rotation
	if(DRAWAXIS)drawAxes(5);

	//Rotating our house using rotate
	//Save camera view
	glPushMatrix();
	glRotatef(angle_x, 1.0f, 0.0f, 0.0f);
	glRotatef(angle_y, 0.0f, 1.0f, 0.0f);
	glRotatef(angle_z, 0.0f, 0.0f, 1.0f);

	//Wire house displayed by default i think
	if(DRAWWIREHOUSE)draw_wire_house();
	//Filled house
	if(DRAWFILLHOUSE) draw_fill_house();
	//Draw Sign on roof
	if(DRAWSIGN) draw_sign(sign_spin_angle);

	//Restor camera
	glPopMatrix();

	//2d scene and saving our 3d scene
	glMatrixMode(GL_PROJECTION);
	glPushMatrix();
	glLoadIdentity();
	gluOrtho2D(0, window_w, 0, window_h);

	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glLoadIdentity();

	//Variables for bitmapping
	const char *viewName;
	switch (view_mode){
		case VIEW_PERSPECTIVE:
			viewName = "Perspective";
			break;
		case VIEW_ORTHOGRAPHIC:
			viewName = "Orthographic";
			break;
		case VIEW_CUSTOM: 
			viewName = "Custom";
			break;
	}
	glColor3f(1.0f, 1.0f, 1.0f);
	drawString(window_w - 150, window_h - 30, GLUT_BITMAP_TIMES_ROMAN_24, viewName);

	//Restoring 3d scene
	glPopMatrix();
	glMatrixMode(GL_PROJECTION);
	glPopMatrix();
	glMatrixMode(GL_MODELVIEW);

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
	case 3: 
		view_mode = VIEW_CUSTOM;
		//Ask for view parameters
		printf("Enter Custom View\n");
		//Ask for X
		printf("Custom_X: ");
		fflush(stdout);
		scanf("%f", &custom_x);

		//Ask for Y
		printf("Custom_Y: ");
		fflush(stdout);
		scanf("%f", &custom_y);

		//Ask for Z
		printf("Custom_Z: ");
		fflush(stdout);
		scanf("%f", &custom_z);

		//Ask for FOV
		printf("Custom_FOV: ");
		fflush(stdout);
		scanf("%f", &custom_fov);
		break;
	
	}
	glutPostRedisplay();
}

void onSign(int msg){

	//sign enabling
	switch(msg){
		case 1: 
			DRAWSIGN = 1;
			break;
		case 2: 
			DRAWSIGN = 0;
			break;
	}
	glutPostRedisplay();


}

void doNothing(int msg){
}

//Modified from Dr. Pounds menuexample.c
void reshape(int w, int h){
	window_w =w;
	window_h= h;
	glViewport(0, 0, (GLsizei)w, (GLsizei) h);
	glutPostRedisplay();
}

int main(int argc, char** argv){

	//Menu items are of type integer
	int menu, axis, wire, fill, view, sign;

	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
	glutInitWindowSize(window_w,window_h);
	glutInitWindowPosition(100,100);
	glutCreateWindow(argv[0]);
	init();
	glutDisplayFunc(display);
	glutReshapeFunc(reshape);
	glutMouseFunc(mouse);
	glutKeyboardFunc(keyboard);
	//Special keys
	glutSpecialFunc(specialKeys);
	glutIdleFunc(idle);

	//Modified from Dr. Pounds menuexample.c
	//Let's add a menu item
	sign = glutCreateMenu(onSign);
	glutAddMenuEntry("On", 1);
	glutAddMenuEntry("Off", 2);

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
	glutAddMenuEntry("Custom View", 3);
 
    	// And now create the menu 
    	menu = glutCreateMenu(doNothing);
    	glutAddSubMenu("Axes", axis);
    	glutAddSubMenu("Wire House", wire);
	glutAddSubMenu("Filled House",fill);
	glutAddSubMenu("View Type", view);
	glutAddSubMenu("Display Sign", sign);

    	glutAttachMenu(GLUT_MIDDLE_BUTTON);

	glutMainLoop();
	return 0;
}
