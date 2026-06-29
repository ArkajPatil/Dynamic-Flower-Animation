#pragma once

#include <windows.h>
#include <stdio.h>  // file read krne write krne open krne close krne
#include <stdlib.h> //exit vhaysathi

// OpenGL related header file GL.h
#include "glew.h" // this header file must be included before
#include <gl/GL.h>
#include "vmath.h" // for matric and transformations related functions
using namespace vmath;
// custom header file
#include "OGL.h"
#include "shaders.h"
#include "vertices.h"
//#include "rendering.h"

// OpenGL related libraries
#pragma comment(lib, "glew32.lib")
#pragma comment(lib, "opengl32.lib")

enum
{
    AMC_ATTRIBUTE_POSITION = 0,
    AMC_ATTRIBUTE_COLOR ,
};

// vertex array object
GLuint vao_uppercircle = 0;
GLuint vao_lowercircle = 0;
GLuint vao_circleArc1 = 0;
GLuint vao_circleArc2 = 0;
GLuint vao_circleArc3 = 0;
GLuint vao_line = 0;

// vertex buffer object
GLuint vbo_uppercircle_position = 0;
GLuint vbo_lowercircle_position = 0;
GLuint vbo_1color = 0;
GLuint vbo_circleArc1_position = 0;
GLuint vbo_circleArc1_color = 0;
GLuint vbo_circleArc2_position = 0;
GLuint vbo_circleArc2_color = 0;
GLuint vbo_circleArc3_position = 0;
GLuint vbo_circleArc3_color = 0;
GLuint vbo_line_position = 0;
GLuint vbo_line_color = 0;

GLuint mvp_MatrixUniform = 0;
GLuint colorUniform = 0;

mat4 perspectiveProjectionMatrix;

// project related variables
#define PI 3.1415
typedef struct{
    GLfloat x , y , z ;
} Point;
GLfloat Angle = 0.0f;
GLfloat wait = 0.0f;
GLfloat speed = 5.0f;
GLint stage = 1;

// transformations
mat4 modelViewMatrix = mat4::identity(); // this is analogus to glLoadIdentity() in display for ModelViewMatrix
mat4 translationMatrix = mat4::identity();
mat4 scaleMatrix = mat4::identity();
mat4 rotationMatrix = mat4::identity();
mat4 globalRotationMatrix = mat4::identity();
mat4 modelViewProjectionMatrix = mat4::identity();

