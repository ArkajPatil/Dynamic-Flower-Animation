#pragma once

#include "globalSpace.h"


    // VERTEX SHADER ----------------------------------------
    const GLchar *vertexShaderSourceCode =
        "#version 460 core\n" \
        "in vec4 aPosition;\n" \
        "uniform mat4 uMVPMatrix;\n" \
        "void main(void)\n" \
        "{\n" \
        "gl_Position = uMVPMatrix * aPosition;\n" \
        "gl_PointSize = 5.0f;\n" \
        "}\n";


    // FRAGMENT SHADER -----------------------------------------------------------------------------------------------
    const GLchar *fragmentShaderSourceCode =
        "#version 460 core\n"     \
        "out vec4 FragColor;\n"   \
        "uniform vec3 uColor;\n"   \
        "void main(void)\n"       \
        "{\n"                     \
        "FragColor = vec4(uColor, 1.0);\n" \
        "}\n";

