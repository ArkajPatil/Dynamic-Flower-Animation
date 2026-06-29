#pragma once

#include "globalSpace.h"
#define PI 3.1415

// provide vertex position, color, tex-coord, normal etc
const GLfloat line_position[] =
    {
        0.0f, 0.0f, 0.0f,
        8.0f, 0.0f, 0.0f,

        //2
        0.0f, 0.0f, 0.0f,
        8.98f, -4.0f, 0.0f,

        //3
        0.0f, 0.0f, 0.0f,
        5.4f, -6.0f, 0.0f,

        //4
        0.0f, 0.0f, 0.0f,
        2.599f, -8.0f, 0.0f,

        //5
        0.0f, 0.0f, 0.0f,
        -1.05f, -10.0f, 0.0f,

        //6
        0.0f, 0.0f, 0.0f,
        -5.77f, -10.0f, 0.0f,

        //7
        0.0f, 0.0f, 0.0f,
        -13.7638f, -10.0f, 0.0f,

        //8
        0.0f, 0.0f, 0.0f,
        -28.2277f, -6.0f, 0.0f,

        //9
        0.0f, 0.0f, 0.0f,
        -28.2277f, 6.0f, 0.0f,

        //10
        0.0f, 0.0f, 0.0f,
        -13.7638f, 10.0f, 0.0f,

        //11
        0.0f, 0.0f, 0.0f,
        -5.7735f, 10.0f, 0.0f,

        //12
        0.0f, 0.0f, 0.0f,
        -1.05104f, 10.0f, 0.0f,

        //13
        0.0f, 0.0f, 0.0f,
        3.2491969f, 10.0f, 0.0f,

        //14
        0.0f, 0.0f, 0.0f,
        9.0f, 10.0f, 0.0f,

        //15
        0.0f, 0.0f, 0.0f,
        17.968294f, 8.0f, 0.0f,
    };

const GLfloat line_color[] =
    {
        1.0f, 1.0f, 1.0f,
        1.0f, 1.0f, 1.0f,
    };

GLfloat upper[102];
GLfloat lower[102];
GLfloat circleArc1_position[24];
GLfloat circleArc2_position[24];
GLfloat circleArc3_position[24];

GLfloat color1[3] = {1.0f, 0.0f, 0.0f};
GLfloat color2[3] = {1.0, 0.4, 0.0};
GLfloat color3[3] = {1.0, 0.8, 0.0};
GLfloat color4[3] = {0.7, 1.0, 0.0};
GLfloat color5[3] = {0.3, 1.0, 0.0};
GLfloat color6[3] = {0.0, 1.0, 0.0};
GLfloat color7[3] = {0.0, 1.0, 0.4};
GLfloat color8[3] = {0.0, 1.0, 1.0};
GLfloat color9[3] = {0.0, 0.6, 1.0};
GLfloat color10[3] = {0.0, 0.2, 1.0};
GLfloat color11[3] = {0.3, 0.0, 1.0};
GLfloat color12[3] = {0.6, 0.0, 1.0};
GLfloat color13[3] = {0.8, 0.0, 1.0};
GLfloat color14[3] = {1.0, 0.0, 1.0};
GLfloat color15[3] = {1.0, 0.0, 0.5};
GLfloat whiteColor[3] = {1.0f, 1.0f, 1.0f};

void giveCC(GLfloat  startingAngle, GLfloat endAngle, GLfloat radius, GLfloat coordArray[])
{
    GLint index = 0;
    for (GLfloat fAngle = startingAngle; fAngle <= endAngle; fAngle += 3.0f)
    {
        coordArray[index++] = radius * cos(fAngle * PI / 180.0f);
        coordArray[index++] = radius * sin(fAngle * PI / 180.0f);
        coordArray[index++] = 0.0f;
    }
}
