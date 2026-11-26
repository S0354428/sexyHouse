//Axis Drawing program to have a clean main
#ifndef AXIS_H
#define AXIS_H

//Homogenous 3D vertex Struct
typedef struct vertex{
	float x;
	float y;
	float z;
	float w;
} vertex;

void drawAxes(int length);

#endif
