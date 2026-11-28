#ifndef DRAWHOUSE_H
#define DRAWHOUSE_H

//Homogenous vertex struct
typedef struct vertex{
	float x;
	float y;
	float z;
	float w;
} vertex;

//colors
typedef struct colortype{
	float red;
	float green;
	float blue;
}colortype;

//Using faces to draw house
void draw_wire_house(void);
void draw_fill_house(void);

//Drawing sign func
void draw_sign(float spin_angle);

#endif
