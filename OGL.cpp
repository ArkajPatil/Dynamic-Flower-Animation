#include "globalSpace.h"

// var
// win32 headers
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
// #include "rendering.h"

// OpenGL related libraries
#pragma comment(lib, "glew32.lib")
#pragma comment(lib, "opengl32.lib")

// macros
#define WIN_WIDTH 800
#define WIN_HEIGHT 600
#define PI 3.1415

// global function declarations
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

// global variable declrations
// variables releated with full screen
BOOL gbFullScreen = FALSE;
HWND ghwnd = NULL;
// fullscreen related

// variables realated with file I/O
char gszLogFileName[] = "Log.txt";
FILE *gpFile = NULL;

// active window related varibale
BOOL gbActiveWindow = FALSE;

// exit key press realted
BOOL gbEscapeKeyIsPress = FALSE;

// OpenGl related global varialbles
HDC ghdc = NULL;
HGLRC ghrc = NULL;

// shaders related variables
GLuint shaderProgramObject = 0;
DWORD dwStyle;
WINDOWPLACEMENT wpPrev;

// ENTRY POINT FUNCTION
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpszCmdLine, int iCmdShow)
{
    // function declarations
    int initialize(void);
    void display(void);
    void update(void);
    void uninitialize(void);

    // variables for centering the window
    int screenWidth = GetSystemMetrics(SM_CXSCREEN);
    int screenHeight = GetSystemMetrics(SM_CYSCREEN);
    // Calculate position to center the window
    int screenCenterX = (screenWidth - WIN_WIDTH) / 2;
    int screenCenterY = (screenHeight - WIN_HEIGHT) / 2;

    // variable declarations
    WNDCLASSEX wndclass;
    HWND hwnd;
    MSG msg;
    TCHAR szAppName[] = TEXT("RTR6");
    BOOL bDone = FALSE;

    // create log file
    gpFile = fopen(gszLogFileName, "w");
    if (gpFile == NULL)
    {
        MessageBox(NULL, TEXT("Log file creation failed"), TEXT("ERROR"), MB_OK);
        exit(0);
    }
    else
    {
        fprintf(gpFile, "Program Started Successfully\n");
    }

    // window class initialization
    wndclass.cbSize = sizeof(WNDCLASSEX);
    wndclass.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC;
    wndclass.cbClsExtra = 0;
    wndclass.cbWndExtra = 0;
    wndclass.lpfnWndProc = WndProc;
    wndclass.hInstance = hInstance;
    wndclass.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    wndclass.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(MYICON));
    wndclass.hCursor = LoadCursor(NULL, IDC_ARROW);
    wndclass.lpszClassName = szAppName;
    wndclass.lpszMenuName = NULL;
    wndclass.hIconSm = LoadIcon(hInstance, MAKEINTRESOURCE(MYICON));

    // registration of window class
    RegisterClassEx(&wndclass);

    // create window
    hwnd = CreateWindowEx(
        WS_EX_APPWINDOW,
        szAppName,
        TEXT("ARKAJ PATIL"),
        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN | WS_CLIPSIBLINGS | WS_VISIBLE,
        screenCenterX,
        screenCenterY,
        WIN_WIDTH,
        WIN_HEIGHT,
        NULL,
        NULL,
        hInstance,
        NULL);
    ghwnd = hwnd;

    // show window
    ShowWindow(hwnd, iCmdShow);

    // paint the background of window
    UpdateWindow(hwnd);

    // initialize
    int result = initialize();
    if (result != 0)
    {
        fprintf(gpFile, "Initialize () failed\n");
        DestroyWindow(hwnd);
        hwnd = NULL;
    }
    else
    {
        fprintf(gpFile, "initialize() completed successfully \n");
    }

    // SET THIS WINDOW AS FORGROUND AND ACTIVE WINDOW
    SetForegroundWindow(hwnd);
    SetFocus(hwnd);

    // game loop
    while (bDone == FALSE)
    {
        if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
        {
            if (msg.message == WM_QUIT)
            {
                bDone = TRUE;
            }
            else
            {
                TranslateMessage(&msg);
                DispatchMessage(&msg);
            }
        }
        else
        {
            if (gbActiveWindow == TRUE)
            {
                if (gbEscapeKeyIsPress == TRUE)
                {
                    bDone = TRUE;
                }
                // render
                display();

                // update
                update();
            }
        }
    }

    // uninitialize
    uninitialize();

    return ((int)msg.wParam);
}

// callback function
LRESULT CALLBACK WndProc(HWND hwnd, UINT iMsg, WPARAM wParam, LPARAM lParam)
{
    // function declarations
    void toggleFullScreen(void);
    void resize(int, int);
    void uninitialize(void);

    // code
    switch (iMsg)
    {
    case WM_CREATE:
        ZeroMemory((void *)&wpPrev, sizeof(WINDOWPLACEMENT));
        wpPrev.length = sizeof(WINDOWPLACEMENT);
        break;

    case WM_SETFOCUS:
        gbActiveWindow = TRUE;
        break;

    case WM_KILLFOCUS:
        gbActiveWindow = FALSE;
        break;

    case WM_ERASEBKGND:
        return (0);

    case WM_SIZE:
        resize(LOWORD(lParam), HIWORD(lParam));
        break;

    case WM_KEYDOWN:
        switch (wParam)
        {
        case VK_ESCAPE:
            gbEscapeKeyIsPress = TRUE;
            break;

        default:
            break;
        }
        break;

    case WM_CHAR:
        switch (wParam)
        {
        case 'F':
        case 'f':
            if (gbFullScreen == FALSE)
            {
                toggleFullScreen();
                gbFullScreen = TRUE;
            }
            else
            {
                toggleFullScreen();
                gbFullScreen = FALSE;
            }
            break;

        default:
            break;
        }
        break;

    case WM_CLOSE:
        uninitialize();
        break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;

    default:
        break;
    }
    return (DefWindowProc(hwnd, iMsg, wParam, lParam));
}

void toggleFullScreen(void)
{
    // variable declarations
    MONITORINFO mi;

    // code
    if (gbFullScreen == FALSE)
    {
        dwStyle = GetWindowLong(ghwnd, GWL_STYLE);
        if (dwStyle & WS_OVERLAPPEDWINDOW) // CHECK aapli stayle overlapped ahe ka
        {
            ZeroMemory((void *)&mi, sizeof(MONITORINFO));
            mi.cbSize = sizeof(MONITORINFO);
            if (GetWindowPlacement(ghwnd, &wpPrev) && GetMonitorInfo(MonitorFromWindow(ghwnd, MONITORINFOF_PRIMARY), &mi))
            {
                SetWindowLong(ghwnd, GWL_STYLE, dwStyle & ~WS_OVERLAPPEDWINDOW);
                SetWindowPos(ghwnd, HWND_TOP, mi.rcMonitor.left, mi.rcMonitor.top, mi.rcMonitor.right - mi.rcMonitor.left, mi.rcMonitor.bottom - mi.rcMonitor.top, SWP_NOZORDER | SWP_FRAMECHANGED);
            }
        }
        ShowCursor(FALSE);
    }
    else
    {
        SetWindowPlacement(ghwnd, &wpPrev);
        SetWindowLong(ghwnd, GWL_STYLE, dwStyle | WS_OVERLAPPEDWINDOW);
        SetWindowPos(ghwnd, HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOOWNERZORDER | SWP_NOZORDER | SWP_FRAMECHANGED);
        ShowCursor(TRUE);
    }
}

int initialize(void)
{
    // function declaration
    void printGLInfo(void);
    void resize(int, int);
    void uninitialize(void);
    void giveCC(GLfloat startingAngle, GLfloat endAngle, GLfloat radius, GLfloat coordArray[]);

    // variables declarations
    PIXELFORMATDESCRIPTOR pfd;
    int iPixelFormatIndex = 0;
    GLenum glewResult;

    // code
    //  PIXELFORMATDESCRIPTOR initialization
    ZeroMemory((void *)&pfd, sizeof(PIXELFORMATDESCRIPTOR));

    pfd.nSize = sizeof(PIXELFORMATDESCRIPTOR);
    pfd.nVersion = 1;
    pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
    pfd.iPixelType = PFD_TYPE_RGBA;
    pfd.cColorBits = 32;
    pfd.cRedBits = 8;
    pfd.cGreenBits = 8;
    pfd.cBlueBits = 8;
    pfd.cAlphaBits = 8;
    pfd.cDepthBits = 32;

    // GetDC
    ghdc = GetDC(ghwnd);
    if (ghdc == NULL)
    {
        fprintf(gpFile, "GetDC function failed\n");
        return (-1);
    }

    // Get maching pixel format index using hdc and pfd
    iPixelFormatIndex = ChoosePixelFormat(ghdc, &pfd);
    if (iPixelFormatIndex == 0)
    {
        fprintf(gpFile, "ChoosePixelFormat failed\n");
        return (-2);
    }

    // select the pixel format of found index
    if (SetPixelFormat(ghdc, iPixelFormatIndex, &pfd) == FALSE)
    {
        fprintf(gpFile, "SetPixelFormat function failed\n");
        return (-3);
    }

    // create rendering context using hdc, pfd, & choosen pixel format index
    ghrc = wglCreateContext(ghdc);
    if (ghrc == NULL)
    {
        fprintf(gpFile, "wglCreateContext() function failed\n");
        return (-4);
    }

    // make this rendering context as current context
    if (wglMakeCurrent(ghdc, ghrc) == FALSE)
    {
        fprintf(gpFile, "wglMakeCurrent function failed\n");
        return (-5);
    }

    // initialize GLEW
    glewResult = glewInit();
    if (glewResult != GLEW_OK)
    {
        fprintf(gpFile, "glewInit function failed\n");
        return (-6);
    }

    // prin21t GL info
    printGLInfo();

    // VERTEX SHADER ----------------------------------------

    GLuint vertexShaderObject = glCreateShader(GL_VERTEX_SHADER);

    glShaderSource(vertexShaderObject, 1, (const GLchar **)&vertexShaderSourceCode, NULL);

    glCompileShader(vertexShaderObject);

    GLint status = 0;
    GLint infoLogLength = 0;
    GLchar *szInfoLog = NULL;

    glGetShaderiv(vertexShaderObject, GL_COMPILE_STATUS, &status);
    if (status == GL_FALSE)
    {
        glGetShaderiv(vertexShaderObject, GL_INFO_LOG_LENGTH, &infoLogLength);
        if (infoLogLength > 0)
        {
            szInfoLog = (GLchar *)malloc(infoLogLength * sizeof(char));

            if (szInfoLog != NULL)
            {
                glGetShaderInfoLog(vertexShaderObject, infoLogLength, NULL, szInfoLog);
                fprintf(gpFile, "Vertex shader compilation log : %s", szInfoLog);
                free(szInfoLog);
                szInfoLog = NULL;
            }
        }
        uninitialize();
    }

    // FRAGMENT SHADER -----------------------------------------------------------------------------------------------

    GLuint fragmentShaderObject = glCreateShader(GL_FRAGMENT_SHADER);

    glShaderSource(fragmentShaderObject, 1, (const GLchar **)&fragmentShaderSourceCode, NULL);

    glCompileShader(fragmentShaderObject);

    status = 0;
    infoLogLength = 0;
    szInfoLog = NULL;

    glGetShaderiv(fragmentShaderObject, GL_COMPILE_STATUS, &status);

    if (status == GL_FALSE)
    {
        glGetShaderiv(fragmentShaderObject, GL_INFO_LOG_LENGTH, &infoLogLength);

        if (infoLogLength > 0)
        {
            szInfoLog = (GLchar *)malloc(infoLogLength * sizeof(GLchar));

            if (szInfoLog != NULL)
            {
                glGetShaderInfoLog(fragmentShaderObject, infoLogLength, NULL, szInfoLog);
                fprintf(gpFile, "Fragment Shader Compilation log : %s\n", szInfoLog);
                free(szInfoLog);
                szInfoLog = NULL;
            }
        }
        uninitialize();
    }

    // create, attach , link shader prgram object ------------------------------------------------------------------------------------------------
    shaderProgramObject = glCreateProgram();
    glAttachShader(shaderProgramObject, vertexShaderObject);
    glAttachShader(shaderProgramObject, fragmentShaderObject);
    // bind shader attribute at certain index in shader to same index in host program
    glBindAttribLocation(shaderProgramObject, AMC_ATTRIBUTE_POSITION, "aPosition");
    glBindAttribLocation(shaderProgramObject, AMC_ATTRIBUTE_COLOR, "aColor");
    glLinkProgram(shaderProgramObject);

    status = 0;
    infoLogLength = 0;
    szInfoLog = NULL;

    glGetProgramiv(shaderProgramObject, GL_LINK_STATUS, &status);

    if (status == GL_FALSE)
    {
        glGetProgramiv(shaderProgramObject, GL_INFO_LOG_LENGTH, &infoLogLength);

        if (infoLogLength > 0)
        {
            szInfoLog = (GLchar *)malloc(infoLogLength * sizeof(GLchar));

            if (szInfoLog != NULL)
            {
                glGetProgramInfoLog(shaderProgramObject, infoLogLength, NULL, szInfoLog);
                fprintf(gpFile, "Shader Program Link Log : %s", szInfoLog);
                free(szInfoLog);
                szInfoLog = NULL;
            }
        }
        uninitialize();
    }

    // get the required uniform location from the shader
    mvp_MatrixUniform = glGetUniformLocation(shaderProgramObject, "uMVPMatrix");
    colorUniform = glGetUniformLocation(shaderProgramObject, "uColor");

    // provide vertex position, color, tex-coord, normal etc
    // data is in vertices.h
    // circular arc
    giveCC(-12.0f, 12.0f, 1.0f, circleArc1_position);
    giveCC(-12.0f, 12.0f, 0.99f, circleArc2_position);
    giveCC(-12.0f, 12.0f, 0.979f, circleArc3_position);

    // petals
    giveCC(40.0f, 140.0f, 4.0f, upper);
    giveCC(220.0f, 320.0f, 4.0f, lower);

    // vertex array object for arrays of vertex attribute = vao

    // upper circle
    glGenVertexArrays(1, &vao_uppercircle); // vertex array ch object banav i.e vao
    glBindVertexArray(vao_uppercircle);     // vao la bind kr
    // position
    // vbo=vertex buffer object
    glGenBuffers(1, &vbo_uppercircle_position);                          // ethe aapan vbo_position navach jaga gpu madhe postion sathi generate kele
    glBindBuffer(GL_ARRAY_BUFFER, vbo_uppercircle_position);             // gpu madhle array buffer ya point shi vbo_position la bind kr
    glBufferData(GL_ARRAY_BUFFER, sizeof(upper), upper, GL_STATIC_DRAW); // GL_STATIC_DRAW ni aapan he sangtoy ki ha data aaplyala ekdach pathvaychay
    glVertexAttribPointer(
        AMC_ATTRIBUTE_POSITION, // ya vbo_position la AMC_ATTRIBUTE_POSITION ethe bind kr
        3,                      // jo data tula line_position madhun midallay tyala 3-3ch grp madhe divide kr
        GL_FLOAT,               // tu dilel data ch type kay ahe
        GL_FALSE,               // tu pathavlela data normalize ahe ka, asel tr GL_TRUE otherwise give GL_FALSE
        0,                      // ekach buffer madhe position aani color delete nahi fakt ekach positon dilay tyamule 0
        NULL);                  // buffer madhe fakt positon ahe tyamule NULL
    glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    // color
    glGenBuffers(1, &vbo_1color);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_1color);
    glBufferData(GL_ARRAY_BUFFER, sizeof(GLfloat) * 3 * 32, NULL, GL_DYNAMIC_DRAW);
    glVertexAttribPointer(AMC_ATTRIBUTE_COLOR, 3, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(AMC_ATTRIBUTE_COLOR);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    // lower circle
    glGenVertexArrays(1, &vao_lowercircle); // vertex array ch object banav i.e vao
    glBindVertexArray(vao_lowercircle);     // vao la bind kr
    // position
    // vbo=vertex buffer object
    glGenBuffers(1, &vbo_lowercircle_position);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_lowercircle_position);
    glBufferData(GL_ARRAY_BUFFER, sizeof(lower), lower, GL_STATIC_DRAW);
    glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    // color
    glGenBuffers(1, &vbo_1color);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_1color);
    glBufferData(GL_ARRAY_BUFFER, sizeof(GLfloat) * 3 * 32, NULL, GL_DYNAMIC_DRAW);
    glVertexAttribPointer(AMC_ATTRIBUTE_COLOR, 3, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(AMC_ATTRIBUTE_COLOR);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
    glBindVertexArray(0);

    // circular arc 1
    glGenVertexArrays(1, &vao_circleArc1); // vertex array ch object banav i.e vao
    glBindVertexArray(vao_circleArc1);     // vao la bind kr
    // position
    // vbo=vertex buffer object
    glGenBuffers(1, &vbo_circleArc1_position);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_circleArc1_position);
    glBufferData(GL_ARRAY_BUFFER, sizeof(circleArc1_position), circleArc1_position, GL_STATIC_DRAW);
    glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    // color
    glGenBuffers(1, &vbo_circleArc1_color);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_circleArc1_color);
    glBufferData(GL_ARRAY_BUFFER, sizeof(GLfloat) * 3 * 8, NULL, GL_DYNAMIC_DRAW);
    glVertexAttribPointer(AMC_ATTRIBUTE_COLOR, 3, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(AMC_ATTRIBUTE_COLOR);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    // circular arc 2
    glGenVertexArrays(1, &vao_circleArc2); // vertex array ch object banav i.e vao
    glBindVertexArray(vao_circleArc2);     // vao la bind kr
    // position
    // vbo=vertex buffer object
    glGenBuffers(1, &vbo_circleArc2_position);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_circleArc2_position);
    glBufferData(GL_ARRAY_BUFFER, sizeof(circleArc2_position), circleArc2_position, GL_STATIC_DRAW);
    glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    // color
    glGenBuffers(1, &vbo_circleArc2_color);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_circleArc2_color);
    glBufferData(GL_ARRAY_BUFFER, sizeof(GLfloat) * 3 * 8, NULL, GL_DYNAMIC_DRAW);
    glVertexAttribPointer(AMC_ATTRIBUTE_COLOR, 3, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(AMC_ATTRIBUTE_COLOR);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    // circular arc 3
    glGenVertexArrays(1, &vao_circleArc3); // vertex array ch object banav i.e vao
    glBindVertexArray(vao_circleArc3);     // vao la bind kr
    // position
    // vbo=vertex buffer object
    glGenBuffers(1, &vbo_circleArc3_position);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_circleArc3_position);
    glBufferData(GL_ARRAY_BUFFER, sizeof(circleArc3_position), circleArc3_position, GL_STATIC_DRAW);
    glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    // color
    glGenBuffers(1, &vbo_circleArc3_color);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_circleArc3_color);
    glBufferData(GL_ARRAY_BUFFER, sizeof(GLfloat) * 3 * 8, NULL, GL_DYNAMIC_DRAW);
    glVertexAttribPointer(AMC_ATTRIBUTE_COLOR, 3, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(AMC_ATTRIBUTE_COLOR);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    // line
    glGenVertexArrays(1, &vao_line); // vertex array ch object banav i.e vao
    glBindVertexArray(vao_line);     // vao la bind kr
    // position
    // vbo=vertex buffer object
    glGenBuffers(1, &vbo_line_position);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_line_position);
    glBufferData(GL_ARRAY_BUFFER, sizeof(line_position), line_position, GL_STATIC_DRAW);
    glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    // color
    glGenBuffers(1, &vbo_line_color);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_line_color);
    glBufferData(GL_ARRAY_BUFFER, sizeof(line_color), line_color, GL_STATIC_DRAW);
    glVertexAttribPointer(AMC_ATTRIBUTE_COLOR, 3, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(AMC_ATTRIBUTE_COLOR);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    // depth related code
    glClearDepth(1.0f);
    glEnable(GL_DEPTH_TEST); // depth test enable kele for resterixer
    glDepthFunc(GL_LEQUAL);

    // from here onwards OpenGL code starts
    // tell OpenGL to chhose the color to clear the screen
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f); // background

    // initialize orthographic prjection matrix
    perspectiveProjectionMatrix = mat4::identity(); // this is analous to glLoadIdentity()

    // warm up resize
    resize(WIN_WIDTH, WIN_HEIGHT);

    return (0);
}

void printGLInfo(void)
{
    // print opengl info
    fprintf(gpFile, "OpenGL Information :\n");
    fprintf(gpFile, "********************\n");
    fprintf(gpFile, "OpenGL Vendor : %s\n", glGetString(GL_VENDOR));
    fprintf(gpFile, "OpenGL Renderer : %s\n", glGetString(GL_RENDERER));
    fprintf(gpFile, "OpenGL Version : %s\n", glGetString(GL_VERSION));
    fprintf(gpFile, "GLSL Version : %s\n", glGetString(GL_SHADING_LANGUAGE_VERSION));
    fprintf(gpFile, "Developed by : Arkaj Patil\n");
    fprintf(gpFile, "********************\n\n");
}

void resize(int width, int height)
{
    // code
    //  reinitialize height to 1
    if (height <= 0)
    {
        height = 1;
    }

    // set the viewport
    glViewport(0, 0, (GLsizei)width, (GLsizei)height);

    perspectiveProjectionMatrix = vmath::perspective(
        45.0f,                            // FOV-Y = Field of View Y
        (GLfloat)width / (GLfloat)height, // Aspect ratio
        0.1f,                             // near
        100.0f);
}

void display(void)
{
    // functions declarations
    void drawPetals(GLint counter, GLfloat color[3]);
    void drawPetalsQuick(GLfloat color[3]);
    void drawFlower(void);

    // code
    //  clear OpenGL buffers
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_PROGRAM_POINT_SIZE);
    // use shader program object
    glUseProgram(shaderProgramObject);

    // standard transformations
    translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
    rotationMatrix = vmath::rotate(Angle, 0.0f, 0.0f, 1.0f);
    modelViewMatrix = translationMatrix * rotationMatrix;                      //* rotationMatrix;
    modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix; // order is important
    // send this matrix to the shader in uniform
    glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);

    // stage 1
    if (stage == 1)
    {
        translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
        modelViewMatrix = translationMatrix;                                       //* rotationMatrix;
        modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix; // order is important
        // send this matrix to the shader in uniform
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);

        translationMatrix = vmath::translate(4.21f, 2.55f, 0.0f);
        modelViewProjectionMatrix = modelViewProjectionMatrix * translationMatrix;
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
        // draw petals
        drawPetals(1, color1);
    }
    if (stage > 1 && stage < 17)
    {
        translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
        modelViewMatrix = translationMatrix;                                       //* rotationMatrix;
        modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix; // order is important
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);

        translationMatrix = vmath::translate(4.21f, 2.55f, 0.0f);
        modelViewProjectionMatrix = modelViewProjectionMatrix * translationMatrix;
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
        drawPetalsQuick(color1);
    }

    // stage 2
    if (stage == 2)
    {
        translationMatrix = vmath::translate(1.87f, 0.13f, -20.0f);
        modelViewMatrix = translationMatrix;
        modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;     // order is important
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix); // send this matrix to the shader in uniform

        translationMatrix = vmath::translate(3.0f, 0.5f, 0.0f);
        rotationMatrix = vmath::rotate(-24.0f, 0.0f, 0.0f, 1.0f);
        modelViewProjectionMatrix = modelViewProjectionMatrix * translationMatrix * rotationMatrix;
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
        // draw shape
        drawPetals(1, color2);
    }
    if (stage > 2 && stage < 17)
    {
        translationMatrix = vmath::translate(1.87f, 0.13f, -20.0f);
        modelViewMatrix = translationMatrix;
        modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;     // order is important
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix); // send this matrix to the shader in uniform

        translationMatrix = vmath::translate(3.0f, 0.5f, 0.0f);
        rotationMatrix = vmath::rotate(-24.0f, 0.0f, 0.0f, 1.0f);
        modelViewProjectionMatrix = modelViewProjectionMatrix * translationMatrix * rotationMatrix;
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
        // draw shape
        drawPetalsQuick(color2);
    }

    // stage 3
    if (stage == 3)
    {
        translationMatrix = vmath::translate(1.8f, 0.17f, -20.0f);
        modelViewMatrix = translationMatrix;
        modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;     // order is important
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix); // send this matrix to the shader in uniform

        translationMatrix = vmath::translate(2.92f, -1.58f, 0.0f);
        rotationMatrix = vmath::rotate(-48.0f, 0.0f, 0.0f, 1.0f);
        modelViewProjectionMatrix = modelViewProjectionMatrix * translationMatrix * rotationMatrix;
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
        // draw shape
        drawPetals(1, color3);
    }
    if (stage > 3 && stage < 17)
    {
        translationMatrix = vmath::translate(1.8f, 0.17f, -20.0f);
        modelViewMatrix = translationMatrix;
        modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;     // order is important
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix); // send this matrix to the shader in uniform

        translationMatrix = vmath::translate(2.92f, -1.58f, 0.0f);
        rotationMatrix = vmath::rotate(-48.0f, 0.0f, 0.0f, 1.0f);
        modelViewProjectionMatrix = modelViewProjectionMatrix * translationMatrix * rotationMatrix;
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
        // draw shape
        drawPetalsQuick(color3);
    }

    // stage 4
    if (stage == 4)
    {
        translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
        modelViewMatrix = translationMatrix;
        modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;     // order is important
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix); // send this matrix to the shader in uniform

        translationMatrix = vmath::translate(3.74f, -3.22f, 0.0f);
        rotationMatrix = vmath::rotate(-72.0f, 0.0f, 0.0f, 1.0f);
        modelViewProjectionMatrix = modelViewProjectionMatrix * translationMatrix * rotationMatrix;
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
        // draw shape
        drawPetals(1, color4);
    }
    if (stage > 4 && stage < 17)
    {
        translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
        modelViewMatrix = translationMatrix;
        modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;     // order is important
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix); // send this matrix to the shader in uniform

        translationMatrix = vmath::translate(3.74f, -3.22f, 0.0f);
        rotationMatrix = vmath::rotate(-72.0f, 0.0f, 0.0f, 1.0f);
        modelViewProjectionMatrix = modelViewProjectionMatrix * translationMatrix * rotationMatrix;
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
        // draw shape
        drawPetalsQuick(color4);
    }

    // stage 5
    if (stage == 5)
    {
        translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
        modelViewMatrix = translationMatrix;
        modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;     // order is important
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix); // send this matrix to the shader in uniform

        translationMatrix = vmath::translate(2.12f, -4.46f, 0.0f);
        rotationMatrix = vmath::rotate(-96.0f, 0.0f, 0.0f, 1.0f);
        modelViewProjectionMatrix = modelViewProjectionMatrix * translationMatrix * rotationMatrix;
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
        // draw shape
        drawPetals(1, color5);
    }
    if (stage > 5 && stage < 17)
    {
        translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
        modelViewMatrix = translationMatrix;
        modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;     // order is important
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix); // send this matrix to the shader in uniform

        translationMatrix = vmath::translate(2.12f, -4.46f, 0.0f);
        rotationMatrix = vmath::rotate(-96.0f, 0.0f, 0.0f, 1.0f);
        modelViewProjectionMatrix = modelViewProjectionMatrix * translationMatrix * rotationMatrix;
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
        // draw shape
        drawPetalsQuick(color5);
    }

    // stage 6
    if (stage == 6)
    {
        translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
        modelViewMatrix = translationMatrix;
        modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;     // order is important
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix); // send this matrix to the shader in uniform

        translationMatrix = vmath::translate(0.12f, -4.93f, 0.0f);
        rotationMatrix = vmath::rotate(-120.0f, 0.0f, 0.0f, 1.0f);
        modelViewProjectionMatrix = modelViewProjectionMatrix * translationMatrix * rotationMatrix;
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
        // draw shape
        drawPetals(1, color6);
    }
    if (stage > 6 && stage < 17)
    {
        translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
        modelViewMatrix = translationMatrix;
        modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;     // order is important
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix); // send this matrix to the shader in uniform

        translationMatrix = vmath::translate(0.12f, -4.93f, 0.0f);
        rotationMatrix = vmath::rotate(-120.0f, 0.0f, 0.0f, 1.0f);
        modelViewProjectionMatrix = modelViewProjectionMatrix * translationMatrix * rotationMatrix;
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
        // draw shape
        drawPetalsQuick(color6);
    }

    // stage 7
    if (stage == 7)
    {
        translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
        modelViewMatrix = translationMatrix;
        modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;     // order is important
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix); // send this matrix to the shader in uniform

        translationMatrix = vmath::translate(-1.905f, -4.535f, 0.0f);
        rotationMatrix = vmath::rotate(-144.0f, 0.0f, 0.0f, 1.0f);
        modelViewProjectionMatrix = modelViewProjectionMatrix * translationMatrix * rotationMatrix;
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
        // draw shape
        drawPetals(1, color7);
    }
    if (stage > 7 && stage < 17)
    {
        translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
        modelViewMatrix = translationMatrix;
        modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;     // order is important
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix); // send this matrix to the shader in uniform

        translationMatrix = vmath::translate(-1.905f, -4.535f, 0.0f);
        rotationMatrix = vmath::rotate(-144.0f, 0.0f, 0.0f, 1.0f);
        modelViewProjectionMatrix = modelViewProjectionMatrix * translationMatrix * rotationMatrix;
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
        // draw shape
        drawPetalsQuick(color7);
    }

    // stage 8
    if (stage == 8)
    {
        translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
        modelViewMatrix = translationMatrix;
        modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;     // order is important
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix); // send this matrix to the shader in uniform

        translationMatrix = vmath::translate(-3.59f, -3.42f, 0.0f);
        rotationMatrix = vmath::rotate(-168.0f, 0.0f, 0.0f, 1.0f);
        modelViewProjectionMatrix = modelViewProjectionMatrix * translationMatrix * rotationMatrix;
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
        // draw shape
        drawPetals(1, color8);
    }
    if (stage > 8 && stage < 17)
    {
        translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
        modelViewMatrix = translationMatrix;
        modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;     // order is important
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix); // send this matrix to the shader in uniform

        translationMatrix = vmath::translate(-3.59f, -3.42f, 0.0f);
        rotationMatrix = vmath::rotate(-168.0f, 0.0f, 0.0f, 1.0f);
        modelViewProjectionMatrix = modelViewProjectionMatrix * translationMatrix * rotationMatrix;
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
        // draw shape
        drawPetalsQuick(color8);
    }

    // stage 9
    if (stage == 9)
    {
        translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
        modelViewMatrix = translationMatrix;
        modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;     // order is important
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix); // send this matrix to the shader in uniform

        translationMatrix = vmath::translate(-4.65f, -1.6f, 0.0f);
        rotationMatrix = vmath::rotate(-192.0f, 0.0f, 0.0f, 1.0f);
        modelViewProjectionMatrix = modelViewProjectionMatrix * translationMatrix * rotationMatrix;
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
        // draw shape
        drawPetals(1, color9);
    }
    if (stage > 9 && stage < 17)
    {
        translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
        modelViewMatrix = translationMatrix;
        modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;     // order is important
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix); // send this matrix to the shader in uniform

        translationMatrix = vmath::translate(-4.65f, -1.6f, 0.0f);
        rotationMatrix = vmath::rotate(-192.0f, 0.0f, 0.0f, 1.0f);
        modelViewProjectionMatrix = modelViewProjectionMatrix * translationMatrix * rotationMatrix;
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
        // draw shape
        drawPetalsQuick(color9);
    }

    // stage 10
    if (stage == 10)
    {
        translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
        modelViewMatrix = translationMatrix;
        modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;     // order is important
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix); // send this matrix to the shader in uniform

        translationMatrix = vmath::translate(-4.88f, 0.42f, 0.0f);
        rotationMatrix = vmath::rotate(-216.0f, 0.0f, 0.0f, 1.0f);
        modelViewProjectionMatrix = modelViewProjectionMatrix * translationMatrix * rotationMatrix;
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
        // draw shape
        drawPetals(1, color10);
    }
    if (stage > 10 && stage < 17)
    {
        translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
        modelViewMatrix = translationMatrix;
        modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;     // order is important
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix); // send this matrix to the shader in uniform

        translationMatrix = vmath::translate(-4.88f, 0.42f, 0.0f);
        rotationMatrix = vmath::rotate(-216.0f, 0.0f, 0.0f, 1.0f);
        modelViewProjectionMatrix = modelViewProjectionMatrix * translationMatrix * rotationMatrix;
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
        // draw shape
        drawPetalsQuick(color10);
    }

    // stage 11
    if (stage == 11)
    {
        translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
        modelViewMatrix = translationMatrix;
        modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;     // order is important
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix); // send this matrix to the shader in uniform

        translationMatrix = vmath::translate(-4.35f, 2.35f, 0.0f);
        rotationMatrix = vmath::rotate(-240.0f, 0.0f, 0.0f, 1.0f);
        modelViewProjectionMatrix = modelViewProjectionMatrix * translationMatrix * rotationMatrix;
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
        // draw shape
        drawPetals(1, color11);
    }
    if (stage > 11 && stage < 17)
    {
        translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
        modelViewMatrix = translationMatrix;
        modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;     // order is important
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix); // send this matrix to the shader in uniform

        translationMatrix = vmath::translate(-4.35f, 2.35f, 0.0f);
        rotationMatrix = vmath::rotate(-240.0f, 0.0f, 0.0f, 1.0f);
        modelViewProjectionMatrix = modelViewProjectionMatrix * translationMatrix * rotationMatrix;
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
        // draw shape
        drawPetalsQuick(color11);
    }

    // stage 12
    if (stage == 12)
    {
        translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
        modelViewMatrix = translationMatrix;
        modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;     // order is important
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix); // send this matrix to the shader in uniform

        translationMatrix = vmath::translate(-3.0f, 3.9f, 0.0f);
        rotationMatrix = vmath::rotate(-264.0f, 0.0f, 0.0f, 1.0f);
        modelViewProjectionMatrix = modelViewProjectionMatrix * translationMatrix * rotationMatrix;
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
        // draw shape
        drawPetals(1, color12);
    }
    if (stage > 12 && stage < 17)
    {
        translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
        modelViewMatrix = translationMatrix;
        modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;     // order is important
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix); // send this matrix to the shader in uniform

        translationMatrix = vmath::translate(-3.0f, 3.9f, 0.0f);
        rotationMatrix = vmath::rotate(-264.0f, 0.0f, 0.0f, 1.0f);
        modelViewProjectionMatrix = modelViewProjectionMatrix * translationMatrix * rotationMatrix;
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
        // draw shape
        drawPetalsQuick(color12);
    }

    // stage 13
    if (stage == 13)
    {
        translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
        modelViewMatrix = translationMatrix;
        modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;     // order is important
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix); // send this matrix to the shader in uniform

        translationMatrix = vmath::translate(-1.13f, 4.8f, 0.0f);
        rotationMatrix = vmath::rotate(-288.0f, 0.0f, 0.0f, 1.0f);
        modelViewProjectionMatrix = modelViewProjectionMatrix * translationMatrix * rotationMatrix;
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
        // draw shape
        drawPetals(1, color13);
    }
    if (stage > 13 && stage < 17)
    {
        translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
        modelViewMatrix = translationMatrix;
        modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;     // order is important
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix); // send this matrix to the shader in uniform

        translationMatrix = vmath::translate(-1.13f, 4.8f, 0.0f);
        rotationMatrix = vmath::rotate(-288.0f, 0.0f, 0.0f, 1.0f);
        modelViewProjectionMatrix = modelViewProjectionMatrix * translationMatrix * rotationMatrix;
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
        // draw shape
        drawPetalsQuick(color13);
    }

    // stage 14
    if (stage == 14)
    {
        translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
        modelViewMatrix = translationMatrix;
        modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;     // order is important
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix); // send this matrix to the shader in uniform

        translationMatrix = vmath::translate(0.9f, 4.85f, 0.0f);
        rotationMatrix = vmath::rotate(-312.0f, 0.0f, 0.0f, 1.0f);
        modelViewProjectionMatrix = modelViewProjectionMatrix * translationMatrix * rotationMatrix;
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
        // draw shape
        drawPetals(1, color14);
    }
    if (stage > 14 && stage < 17)
    {
        translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
        modelViewMatrix = translationMatrix;
        modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;     // order is important
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix); // send this matrix to the shader in uniform

        translationMatrix = vmath::translate(0.9f, 4.85f, 0.0f);
        rotationMatrix = vmath::rotate(-312.0f, 0.0f, 0.0f, 1.0f);
        modelViewProjectionMatrix = modelViewProjectionMatrix * translationMatrix * rotationMatrix;
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
        // draw shape
        drawPetalsQuick(color14);
    }

    // stage 15
    if (stage == 15)
    {
        translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
        modelViewMatrix = translationMatrix;
        modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;     // order is important
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix); // send this matrix to the shader in uniform

        translationMatrix = vmath::translate(2.8f, 4.08f, 0.0f);
        rotationMatrix = vmath::rotate(-336.0f, 0.0f, 0.0f, 1.0f);
        modelViewProjectionMatrix = modelViewProjectionMatrix * translationMatrix * rotationMatrix;
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
        // draw shape
        drawPetals(1, color15);
    }
    if (stage > 15 && stage < 17)
    {
        translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
        modelViewMatrix = translationMatrix;
        modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;     // order is important
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix); // send this matrix to the shader in uniform

        translationMatrix = vmath::translate(2.8f, 4.08f, 0.0f);
        rotationMatrix = vmath::rotate(-336.0f, 0.0f, 0.0f, 1.0f);
        modelViewProjectionMatrix = modelViewProjectionMatrix * translationMatrix * rotationMatrix;
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
        // draw shape
        drawPetalsQuick(color15);
    }

    if (stage == 16)
    {
        if (wait > 1.0)
        {
            translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
            modelViewMatrix = translationMatrix;                                       //* rotationMatrix;
            modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix; // order is important
            // send this matrix to the shader in uniform
            glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);

            // draw centered circle
            translationMatrix = vmath::translate(-1.0f, 0.0f, 0.0f);
            scaleMatrix = vmath::scale(2.0f, 1.1f, 0.0f);
            modelViewProjectionMatrix = modelViewProjectionMatrix * translationMatrix * scaleMatrix;
            glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
            // bind with vao_uppercircle
            glBindVertexArray(vao_circleArc1); // draw arc 1
            glUniform3fv(colorUniform, 1, color1);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
            glBindVertexArray(vao_circleArc2); // draw arc 2
            glUniform3fv(colorUniform, 1, color1);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
            glBindVertexArray(vao_circleArc3); // draw arc 3
            glUniform3fv(colorUniform, 1, color1);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
        }

        if (wait > 2.0)
        {
            translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
            modelViewMatrix = translationMatrix;                                       //* rotationMatrix;
            modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix; // order is important
            glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);

            // draw centered circle
            translationMatrix = vmath::translate(-1.0f, 0.0f, 0.0f);
            scaleMatrix = vmath::scale(2.0f, 1.1f, 0.0f);
            rotationMatrix = vmath::rotate(-24.0f, 0.0f, 0.0f, 1.0f);
            modelViewProjectionMatrix = modelViewProjectionMatrix * rotationMatrix * translationMatrix * scaleMatrix;
            glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
            // bind with vao_uppercircle
            glBindVertexArray(vao_circleArc1); // draw arc 1
            glUniform3fv(colorUniform, 1, color2);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
            glBindVertexArray(vao_circleArc2); // draw arc 2
            glUniform3fv(colorUniform, 1, color2);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
            glBindVertexArray(vao_circleArc3); // draw arc 3
            glUniform3fv(colorUniform, 1, color2);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
        }

        if (wait > 3.0)
        {
            translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
            modelViewMatrix = translationMatrix;                                       //* rotationMatrix;
            modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix; // order is important
            // send this matrix to the shader in uniform
            glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);

            // draw centered circle
            translationMatrix = vmath::translate(-1.0f, 0.0f, 0.0f);
            scaleMatrix = vmath::scale(2.0f, 1.1f, 0.0f);
            rotationMatrix = vmath::rotate(-48.0f, 0.0f, 0.0f, 1.0f);
            modelViewProjectionMatrix = modelViewProjectionMatrix * rotationMatrix * translationMatrix * scaleMatrix;
            glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
            // bind with vao_uppercircle
            glBindVertexArray(vao_circleArc1); // draw arc 1
            glUniform3fv(colorUniform, 1, color3);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
            glBindVertexArray(vao_circleArc2); // draw arc 2
            glUniform3fv(colorUniform, 1, color3);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
            glBindVertexArray(vao_circleArc3); // draw arc 3
            glUniform3fv(colorUniform, 1, color3);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
        }

        if (wait > 4.0)
        {
            translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
            modelViewMatrix = translationMatrix;                                       //* rotationMatrix;
            modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix; // order is important
            // send this matrix to the shader in uniform
            glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);

            // draw centered circle
            translationMatrix = vmath::translate(-1.0f, 0.0f, 0.0f);
            scaleMatrix = vmath::scale(2.0f, 1.1f, 0.0f);
            rotationMatrix = vmath::rotate(-72.0f, 0.0f, 0.0f, 1.0f);
            modelViewProjectionMatrix = modelViewProjectionMatrix * rotationMatrix * translationMatrix * scaleMatrix;
            glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
            // bind with vao_uppercircle
            glBindVertexArray(vao_circleArc1); // draw arc 1
            glUniform3fv(colorUniform, 1, color4);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
            glBindVertexArray(vao_circleArc2); // draw arc 2
            glUniform3fv(colorUniform, 1, color4);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
            glBindVertexArray(vao_circleArc3); // draw arc 3
            glUniform3fv(colorUniform, 1, color4);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
        }

        if (wait > 5.0)
        {
            translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
            modelViewMatrix = translationMatrix;                                       //* rotationMatrix;
            modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix; // order is important
            // send this matrix to the shader in uniform
            glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);

            // draw centered circle
            translationMatrix = vmath::translate(-1.0f, 0.0f, 0.0f);
            scaleMatrix = vmath::scale(2.0f, 1.1f, 0.0f);
            rotationMatrix = vmath::rotate(-96.0f, 0.0f, 0.0f, 1.0f);
            modelViewProjectionMatrix = modelViewProjectionMatrix * rotationMatrix * translationMatrix * scaleMatrix;
            glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
            // bind with vao_uppercircle
            glBindVertexArray(vao_circleArc1); // draw arc 1
            glUniform3fv(colorUniform, 1, color5);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
            glBindVertexArray(vao_circleArc2); // draw arc 2
            glUniform3fv(colorUniform, 1, color5);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
            glBindVertexArray(vao_circleArc3); // draw arc 3
            glUniform3fv(colorUniform, 1, color5);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
        }

        if (wait > 6.0)
        {
            translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
            modelViewMatrix = translationMatrix;                                       //* rotationMatrix;
            modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix; // order is important
            // send this matrix to the shader in uniform
            glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);

            // draw centered circle
            translationMatrix = vmath::translate(-1.0f, 0.0f, 0.0f);
            scaleMatrix = vmath::scale(2.0f, 1.1f, 0.0f);
            rotationMatrix = vmath::rotate(-120.0f, 0.0f, 0.0f, 1.0f);
            modelViewProjectionMatrix = modelViewProjectionMatrix * rotationMatrix * translationMatrix * scaleMatrix;
            glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
            // bind with vao_uppercircle
            glBindVertexArray(vao_circleArc1); // draw arc 1
            glUniform3fv(colorUniform, 1, color6);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
            glBindVertexArray(vao_circleArc2); // draw arc 2
            glUniform3fv(colorUniform, 1, color6);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
            glBindVertexArray(vao_circleArc3); // draw arc 3
            glUniform3fv(colorUniform, 1, color6);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
        }

        if (wait > 7.0)
        {
            translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
            modelViewMatrix = translationMatrix;                                       //* rotationMatrix;
            modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix; // order is important
            // send this matrix to the shader in uniform
            glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);

            // draw centered circle
            translationMatrix = vmath::translate(-1.0f, 0.0f, 0.0f);
            scaleMatrix = vmath::scale(2.0f, 1.1f, 0.0f);
            rotationMatrix = vmath::rotate(-144.0f, 0.0f, 0.0f, 1.0f);
            modelViewProjectionMatrix = modelViewProjectionMatrix * rotationMatrix * translationMatrix * scaleMatrix;
            glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
            // bind with vao_uppercircle
            glBindVertexArray(vao_circleArc1); // draw arc 1
            glUniform3fv(colorUniform, 1, color7);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
            glBindVertexArray(vao_circleArc2); // draw arc 2
            glUniform3fv(colorUniform, 1, color7);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
            glBindVertexArray(vao_circleArc3); // draw arc 3
            glUniform3fv(colorUniform, 1, color7);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
        }

        if (wait > 8.0)
        {
            translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
            modelViewMatrix = translationMatrix;                                       //* rotationMatrix;
            modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix; // order is important
            // send this matrix to the shader in uniform
            glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);

            // draw centered circle
            translationMatrix = vmath::translate(-1.0f, 0.0f, 0.0f);
            scaleMatrix = vmath::scale(2.0f, 1.1f, 0.0f);
            rotationMatrix = vmath::rotate(-168.0f, 0.0f, 0.0f, 1.0f);
            modelViewProjectionMatrix = modelViewProjectionMatrix * rotationMatrix * translationMatrix * scaleMatrix;
            glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
            // bind with vao_uppercircle
            glBindVertexArray(vao_circleArc1); // draw arc 1
            glUniform3fv(colorUniform, 1, color8);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
            glBindVertexArray(vao_circleArc2); // draw arc 2
            glUniform3fv(colorUniform, 1, color8);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
            glBindVertexArray(vao_circleArc3); // draw arc 3
            glUniform3fv(colorUniform, 1, color8);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
        }

        if (wait > 9.0)
        {
            translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
            modelViewMatrix = translationMatrix;                                       //* rotationMatrix;
            modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix; // order is important
            // send this matrix to the shader in uniform
            glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);

            // draw centered circle
            translationMatrix = vmath::translate(-1.0f, 0.0f, 0.0f);
            scaleMatrix = vmath::scale(2.0f, 1.1f, 0.0f);
            rotationMatrix = vmath::rotate(-192.0f, 0.0f, 0.0f, 1.0f);
            modelViewProjectionMatrix = modelViewProjectionMatrix * rotationMatrix * translationMatrix * scaleMatrix;
            glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
            // bind with vao_uppercircle
            glBindVertexArray(vao_circleArc1); // draw arc 1
            glUniform3fv(colorUniform, 1, color9);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
            glBindVertexArray(vao_circleArc2); // draw arc 2
            glUniform3fv(colorUniform, 1, color9);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
            glBindVertexArray(vao_circleArc3); // draw arc 3
            glUniform3fv(colorUniform, 1, color9);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
        }

        if (wait > 10.0)
        {
            translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
            modelViewMatrix = translationMatrix;                                       //* rotationMatrix;
            modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix; // order is important
            // send this matrix to the shader in uniform
            glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);

            // draw centered circle
            translationMatrix = vmath::translate(-1.0f, 0.0f, 0.0f);
            scaleMatrix = vmath::scale(2.0f, 1.1f, 0.0f);
            rotationMatrix = vmath::rotate(-216.0f, 0.0f, 0.0f, 1.0f);
            modelViewProjectionMatrix = modelViewProjectionMatrix * rotationMatrix * translationMatrix * scaleMatrix;
            glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
            // bind with vao_uppercircle
            glBindVertexArray(vao_circleArc1); // draw arc 1
            glUniform3fv(colorUniform, 1, color10);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
            glBindVertexArray(vao_circleArc2); // draw arc 2
            glUniform3fv(colorUniform, 1, color10);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
            glBindVertexArray(vao_circleArc3); // draw arc 3
            glUniform3fv(colorUniform, 1, color10);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
        }

        if (wait > 11.0)
        {
            translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
            modelViewMatrix = translationMatrix;                                       //* rotationMatrix;
            modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix; // order is important
            // send this matrix to the shader in uniform
            glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);

            // draw centered circle
            translationMatrix = vmath::translate(-1.0f, 0.0f, 0.0f);
            scaleMatrix = vmath::scale(2.0f, 1.1f, 0.0f);
            rotationMatrix = vmath::rotate(-240.0f, 0.0f, 0.0f, 1.0f);
            modelViewProjectionMatrix = modelViewProjectionMatrix * rotationMatrix * translationMatrix * scaleMatrix;
            glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
            // bind with vao_uppercircle
            glBindVertexArray(vao_circleArc1); // draw arc 1
            glUniform3fv(colorUniform, 1, color11);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
            glBindVertexArray(vao_circleArc2); // draw arc 2
            glUniform3fv(colorUniform, 1, color11);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
            glBindVertexArray(vao_circleArc3); // draw arc 3
            glUniform3fv(colorUniform, 1, color11);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
        }

        if (wait > 12.0)
        {
            translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
            modelViewMatrix = translationMatrix;                                       //* rotationMatrix;
            modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix; // order is important
            // send this matrix to the shader in uniform
            glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);

            // draw centered circle
            translationMatrix = vmath::translate(-1.0f, 0.0f, 0.0f);
            scaleMatrix = vmath::scale(2.0f, 1.1f, 0.0f);
            rotationMatrix = vmath::rotate(-264.0f, 0.0f, 0.0f, 1.0f);
            modelViewProjectionMatrix = modelViewProjectionMatrix * rotationMatrix * translationMatrix * scaleMatrix;
            glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
            // bind with vao_uppercircle
            glBindVertexArray(vao_circleArc1); // draw arc 1
            glUniform3fv(colorUniform, 1, color12);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
            glBindVertexArray(vao_circleArc2); // draw arc 2
            glUniform3fv(colorUniform, 1, color12);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
            glBindVertexArray(vao_circleArc3); // draw arc 3
            glUniform3fv(colorUniform, 1, color12);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
        }

        if (wait > 13.0)
        {
            translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
            modelViewMatrix = translationMatrix;                                       //* rotationMatrix;
            modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix; // order is important
            // send this matrix to the shader in uniform
            glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);

            // draw centered circle
            translationMatrix = vmath::translate(-1.0f, 0.0f, 0.0f);
            scaleMatrix = vmath::scale(2.0f, 1.1f, 0.0f);
            rotationMatrix = vmath::rotate(-288.0f, 0.0f, 0.0f, 1.0f);
            modelViewProjectionMatrix = modelViewProjectionMatrix * rotationMatrix * translationMatrix * scaleMatrix;
            glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
            // bind with vao_uppercircle
            glBindVertexArray(vao_circleArc1); // draw arc 1
            glUniform3fv(colorUniform, 1, color13);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
            glBindVertexArray(vao_circleArc2); // draw arc 2
            glUniform3fv(colorUniform, 1, color13);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
            glBindVertexArray(vao_circleArc3); // draw arc 3
            glUniform3fv(colorUniform, 1, color13);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
        }

        if (wait > 14.0)
        {
            translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
            modelViewMatrix = translationMatrix;                                       //* rotationMatrix;
            modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix; // order is important
            // send this matrix to the shader in uniform
            glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);

            // draw centered circle
            translationMatrix = vmath::translate(-1.0f, 0.0f, 0.0f);
            scaleMatrix = vmath::scale(2.0f, 1.1f, 0.0f);
            rotationMatrix = vmath::rotate(-312.0f, 0.0f, 0.0f, 1.0f);
            modelViewProjectionMatrix = modelViewProjectionMatrix * rotationMatrix * translationMatrix * scaleMatrix;
            glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
            // bind with vao_uppercircle
            glBindVertexArray(vao_circleArc1); // draw arc 1
            glUniform3fv(colorUniform, 1, color14);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
            glBindVertexArray(vao_circleArc2); // draw arc 2
            glUniform3fv(colorUniform, 1, color14);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
            glBindVertexArray(vao_circleArc3); // draw arc 3
            glUniform3fv(colorUniform, 1, color14);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
        }

        if (wait > 15.0)
        {
            translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
            modelViewMatrix = translationMatrix;                                       //* rotationMatrix;
            modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix; // order is important
            // send this matrix to the shader in uniform
            glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);

            // draw centered circle
            translationMatrix = vmath::translate(-1.0f, 0.0f, 0.0f);
            scaleMatrix = vmath::scale(2.0f, 1.1f, 0.0f);
            rotationMatrix = vmath::rotate(-336.0f, 0.0f, 0.0f, 1.0f);
            modelViewProjectionMatrix = modelViewProjectionMatrix * rotationMatrix * translationMatrix * scaleMatrix;
            glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
            // bind with vao_uppercircle
            glBindVertexArray(vao_circleArc1); // draw arc 1
            glUniform3fv(colorUniform, 1, color15);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
            glBindVertexArray(vao_circleArc2); // draw arc 2
            glUniform3fv(colorUniform, 1, color15);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
            glBindVertexArray(vao_circleArc3); // draw arc 3
            glUniform3fv(colorUniform, 1, color15);
            glDrawArrays(GL_LINE_LOOP, 0, 8);
            glBindVertexArray(0);
        }
    }

    if (stage == 17)
    {
        // standard transformations
        translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
        globalRotationMatrix = vmath::rotate(-Angle, 0.0f, 0.0f, 1.0f);
        modelViewMatrix = globalRotationMatrix * translationMatrix;                //* rotationMatrix;
        modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix; // order is important
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);

        drawFlower();
    }

    // unuse shader program object
    glUseProgram(0);
    // swap the buffers
    SwapBuffers(ghdc);
}

void drawShape(GLfloat color[])
{
    // bind with vao_uppercircle
    glBindVertexArray(vao_uppercircle);
    glUniform3fv(colorUniform, 1, color);
    // draw the vertex array
    glDrawArrays(GL_LINE_STRIP, 0, 34);
    glBindVertexArray(0);

    translationMatrix = vmath::translate(0.05f, 5.195f, 0.0f);
    modelViewProjectionMatrix = modelViewProjectionMatrix * translationMatrix;
    glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix); // send this matrix to the shader in uniform

    // bind with vao_lowercircle
    glBindVertexArray(vao_lowercircle);
    glUniform3fv(colorUniform, 1, color);
    // draw the vertex array
    glDrawArrays(GL_LINE_STRIP, 0, 34);
    glBindVertexArray(0);
}

void drawPetals(GLint counter, GLfloat color[3])
{
    // functions declarations
    void drawShape(GLfloat color[]);

    if (wait > counter)
    {
        translationMatrix = vmath::translate(-0.21f, -5.063f, 0.0f);
        scaleMatrix = vmath::scale(0.95f, 0.95f, 0.0f);
        modelViewProjectionMatrix = modelViewProjectionMatrix * translationMatrix * scaleMatrix;
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
        drawShape(color);
        if (counter < 20)
        {
            counter += 1;
            drawPetals(counter, color);
        }
    }
}

void drawPetalsQuick(GLfloat color[3])
{
    // functions declarations
    void drawShape(GLfloat color[]);

    for (int i = 1; i < 20; i++)
    {
        translationMatrix = vmath::translate(-0.21f, -5.063f, 0.0f);
        scaleMatrix = vmath::scale(0.95f, 0.95f, 0.0f);
        modelViewProjectionMatrix = modelViewProjectionMatrix * translationMatrix * scaleMatrix;
        glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
        drawShape(color);
    }
}

void drawFlower(void)
{
    // stage 1
    modelViewMatrix = globalRotationMatrix;
    translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix;

    translationMatrix = vmath::translate(4.21f, 2.55f, 0.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix;
    modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;
    glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
    drawPetalsQuick(color1);

    // stage 2
    modelViewMatrix = globalRotationMatrix;
    translationMatrix = vmath::translate(1.87f, 0.13f, -20.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix;

    translationMatrix = vmath::translate(3.0f, 0.5f, 0.0f);
    rotationMatrix = vmath::rotate(-24.0f, 0.0f, 0.0f, 1.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix * rotationMatrix;
    modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;
    glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
    drawPetalsQuick(color2);

    // stage 3
    modelViewMatrix = globalRotationMatrix;
    translationMatrix = vmath::translate(1.8f, 0.17f, -20.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix;

    translationMatrix = vmath::translate(2.92f, -1.58f, 0.0f);
    rotationMatrix = vmath::rotate(-48.0f, 0.0f, 0.0f, 1.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix * rotationMatrix;
    modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;
    glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
    drawPetalsQuick(color3);

    // stage 4
    modelViewMatrix = globalRotationMatrix;
    translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix;

    translationMatrix = vmath::translate(3.74f, -3.22f, 0.0f);
    rotationMatrix = vmath::rotate(-72.0f, 0.0f, 0.0f, 1.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix * rotationMatrix;
    modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;
    glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
    drawPetalsQuick(color4);

    // stage 5
    modelViewMatrix = globalRotationMatrix;
    translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix;

    translationMatrix = vmath::translate(2.12f, -4.46f, 0.0f);
    rotationMatrix = vmath::rotate(-96.0f, 0.0f, 0.0f, 1.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix * rotationMatrix;
    modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;
    glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
    drawPetalsQuick(color5);

    // stage 6
    modelViewMatrix = globalRotationMatrix;
    translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix;

    translationMatrix = vmath::translate(0.12f, -4.93f, 0.0f);
    rotationMatrix = vmath::rotate(-120.0f, 0.0f, 0.0f, 1.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix * rotationMatrix;
    modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;
    glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
    drawPetalsQuick(color6);

    // stage 7
    modelViewMatrix = globalRotationMatrix;
    translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix;

    translationMatrix = vmath::translate(-1.905f, -4.535f, 0.0f);
    rotationMatrix = vmath::rotate(-144.0f, 0.0f, 0.0f, 1.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix * rotationMatrix;
    modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;
    glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
    drawPetalsQuick(color7);

    // stage 8
    modelViewMatrix = globalRotationMatrix;
    translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix;

    translationMatrix = vmath::translate(-3.59f, -3.42f, 0.0f);
    rotationMatrix = vmath::rotate(-168.0f, 0.0f, 0.0f, 1.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix * rotationMatrix;
    modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;
    glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
    drawPetalsQuick(color8);

    // stage 9
    modelViewMatrix = globalRotationMatrix;
    translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix;

    translationMatrix = vmath::translate(-4.65f, -1.6f, 0.0f);
    rotationMatrix = vmath::rotate(-192.0f, 0.0f, 0.0f, 1.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix * rotationMatrix;
    modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;
    glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
    drawPetalsQuick(color9);

    // stage 10
    modelViewMatrix = globalRotationMatrix;
    translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix;

    translationMatrix = vmath::translate(-4.88f, 0.42f, 0.0f);
    rotationMatrix = vmath::rotate(-216.0f, 0.0f, 0.0f, 1.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix * rotationMatrix;
    modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;
    glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
    drawPetalsQuick(color10);

    // stage 11
    modelViewMatrix = globalRotationMatrix;
    translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix;

    translationMatrix = vmath::translate(-4.35f, 2.35f, 0.0f);
    rotationMatrix = vmath::rotate(-240.0f, 0.0f, 0.0f, 1.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix * rotationMatrix;
    modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;
    glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
    drawPetalsQuick(color11);

    // stage 12
    modelViewMatrix = globalRotationMatrix;
    translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix;

    translationMatrix = vmath::translate(-3.0f, 3.9f, 0.0f);
    rotationMatrix = vmath::rotate(-264.0f, 0.0f, 0.0f, 1.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix * rotationMatrix;
    modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;
    glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
    drawPetalsQuick(color12);

    // stage 13
    modelViewMatrix = globalRotationMatrix;
    translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix;

    translationMatrix = vmath::translate(-1.13f, 4.8f, 0.0f);
    rotationMatrix = vmath::rotate(-288.0f, 0.0f, 0.0f, 1.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix * rotationMatrix;
    modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;
    glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
    drawPetalsQuick(color13);

    // stage 14
    modelViewMatrix = globalRotationMatrix;
    translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix;

    translationMatrix = vmath::translate(0.9f, 4.85f, 0.0f);
    rotationMatrix = vmath::rotate(-312.0f, 0.0f, 0.0f, 1.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix * rotationMatrix;
    modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;
    glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
    drawPetalsQuick(color14);

    // stage 15
    modelViewMatrix = globalRotationMatrix;
    translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix;

    translationMatrix = vmath::translate(2.8f, 4.08f, 0.0f);
    rotationMatrix = vmath::rotate(-336.0f, 0.0f, 0.0f, 1.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix * rotationMatrix;
    modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;
    glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
    drawPetalsQuick(color15);

    // stage 16
    // wait 1
    modelViewMatrix = globalRotationMatrix;
    translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix;

    translationMatrix = vmath::translate(-1.0f, 0.0f, 0.0f);
    scaleMatrix = vmath::scale(2.0f, 1.1f, 0.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix * scaleMatrix;
    modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix;
    glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
    // bind with vao_uppercircle
    glBindVertexArray(vao_circleArc1); // draw arc 1
    glUniform3fv(colorUniform, 1, color1);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);
    glBindVertexArray(vao_circleArc2); // draw arc 2
    glUniform3fv(colorUniform, 1, color1);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);
    glBindVertexArray(vao_circleArc3); // draw arc 3
    glUniform3fv(colorUniform, 1, color1);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);

    // wait 2
    modelViewMatrix = globalRotationMatrix;
    translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix;

    // draw centered circle
    translationMatrix = vmath::translate(-1.0f, 0.0f, 0.0f);
    scaleMatrix = vmath::scale(2.0f, 1.1f, 0.0f);
    rotationMatrix = vmath::rotate(-24.0f, 0.0f, 0.0f, 1.0f);
    modelViewMatrix = modelViewMatrix * rotationMatrix * translationMatrix * scaleMatrix;
    modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix; // order is important
    glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
    // bind with vao_uppercircle
    glBindVertexArray(vao_circleArc1); // draw arc 1
    glUniform3fv(colorUniform, 1, color2);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);
    glBindVertexArray(vao_circleArc2); // draw arc 2
    glUniform3fv(colorUniform, 1, color2);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);
    glBindVertexArray(vao_circleArc3); // draw arc 3
    glUniform3fv(colorUniform, 1, color2);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);

    // wait 3
    modelViewMatrix = globalRotationMatrix;
    translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix; //* rotationMatrix;

    // draw centered circle
    translationMatrix = vmath::translate(-1.0f, 0.0f, 0.0f);
    scaleMatrix = vmath::scale(2.0f, 1.1f, 0.0f);
    rotationMatrix = vmath::rotate(-48.0f, 0.0f, 0.0f, 1.0f);
    modelViewMatrix = modelViewMatrix * rotationMatrix * translationMatrix * scaleMatrix;
    modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix; // order is important
    glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
    // bind with vao_uppercircle
    glBindVertexArray(vao_circleArc1); // draw arc 1
    glUniform3fv(colorUniform, 1, color3);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);
    glBindVertexArray(vao_circleArc2); // draw arc 2
    glUniform3fv(colorUniform, 1, color3);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);
    glBindVertexArray(vao_circleArc3); // draw arc 3
    glUniform3fv(colorUniform, 1, color3);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);

    // wait 4
    modelViewMatrix = globalRotationMatrix;
    translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix; //* rotationMatrix;

    // draw centered circle
    translationMatrix = vmath::translate(-1.0f, 0.0f, 0.0f);
    scaleMatrix = vmath::scale(2.0f, 1.1f, 0.0f);
    rotationMatrix = vmath::rotate(-72.0f, 0.0f, 0.0f, 1.0f);
    modelViewMatrix = modelViewMatrix * rotationMatrix * translationMatrix * scaleMatrix;
    modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix; // order is important
    glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
    // bind with vao_uppercircle
    glBindVertexArray(vao_circleArc1); // draw arc 1
    glUniform3fv(colorUniform, 1, color4);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);
    glBindVertexArray(vao_circleArc2); // draw arc 2
    glUniform3fv(colorUniform, 1, color4);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);
    glBindVertexArray(vao_circleArc3); // draw arc 3
    glUniform3fv(colorUniform, 1, color4);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);

    // wait 5
    modelViewMatrix = globalRotationMatrix;
    modelViewMatrix = globalRotationMatrix;
    translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix; //* rotationMatrix;

    // draw centered circle
    translationMatrix = vmath::translate(-1.0f, 0.0f, 0.0f);
    scaleMatrix = vmath::scale(2.0f, 1.1f, 0.0f);
    rotationMatrix = vmath::rotate(-96.0f, 0.0f, 0.0f, 1.0f);
    modelViewMatrix = modelViewMatrix * rotationMatrix * translationMatrix * scaleMatrix;
    modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix; // order is important
    glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
    // bind with vao_uppercircle
    glBindVertexArray(vao_circleArc1); // draw arc 1
    glUniform3fv(colorUniform, 1, color5);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);
    glBindVertexArray(vao_circleArc2); // draw arc 2
    glUniform3fv(colorUniform, 1, color5);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);
    glBindVertexArray(vao_circleArc3); // draw arc 3
    glUniform3fv(colorUniform, 1, color5);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);

    // wait 6
    modelViewMatrix = globalRotationMatrix;
    translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix; //* rotationMatrix;

    // draw centered circle
    translationMatrix = vmath::translate(-1.0f, 0.0f, 0.0f);
    scaleMatrix = vmath::scale(2.0f, 1.1f, 0.0f);
    rotationMatrix = vmath::rotate(-120.0f, 0.0f, 0.0f, 1.0f);
    modelViewMatrix = modelViewMatrix * rotationMatrix * translationMatrix * scaleMatrix;
    modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix; // order is important
    glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
    // bind with vao_uppercircle
    glBindVertexArray(vao_circleArc1); // draw arc 1
    glUniform3fv(colorUniform, 1, color6);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);
    glBindVertexArray(vao_circleArc2); // draw arc 2
    glUniform3fv(colorUniform, 1, color6);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);
    glBindVertexArray(vao_circleArc3); // draw arc 3
    glUniform3fv(colorUniform, 1, color6);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);

    // wait 7
    modelViewMatrix = globalRotationMatrix;
    translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix; //* rotationMatrix;

    // draw centered circle
    translationMatrix = vmath::translate(-1.0f, 0.0f, 0.0f);
    scaleMatrix = vmath::scale(2.0f, 1.1f, 0.0f);
    rotationMatrix = vmath::rotate(-144.0f, 0.0f, 0.0f, 1.0f);
    modelViewMatrix = modelViewMatrix * rotationMatrix * translationMatrix * scaleMatrix;
    modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix; // order is important
    glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
    // bind with vao_uppercircle
    glBindVertexArray(vao_circleArc1); // draw arc 1
    glUniform3fv(colorUniform, 1, color7);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);
    glBindVertexArray(vao_circleArc2); // draw arc 2
    glUniform3fv(colorUniform, 1, color7);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);
    glBindVertexArray(vao_circleArc3); // draw arc 3
    glUniform3fv(colorUniform, 1, color7);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);

    // wait 8
    modelViewMatrix = globalRotationMatrix;
    translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix; //* rotationMatrix;

    // draw centered circle
    translationMatrix = vmath::translate(-1.0f, 0.0f, 0.0f);
    scaleMatrix = vmath::scale(2.0f, 1.1f, 0.0f);
    rotationMatrix = vmath::rotate(-168.0f, 0.0f, 0.0f, 1.0f);
    modelViewMatrix = modelViewMatrix * rotationMatrix * translationMatrix * scaleMatrix;
    modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix; // order is important
    glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
    // bind with vao_uppercircle
    glBindVertexArray(vao_circleArc1); // draw arc 1
    glUniform3fv(colorUniform, 1, color8);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);
    glBindVertexArray(vao_circleArc2); // draw arc 2
    glUniform3fv(colorUniform, 1, color8);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);
    glBindVertexArray(vao_circleArc3); // draw arc 3
    glUniform3fv(colorUniform, 1, color8);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);

    // wait 9
    modelViewMatrix = globalRotationMatrix;
    translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix; //* rotationMatrix;

    // draw centered circle
    translationMatrix = vmath::translate(-1.0f, 0.0f, 0.0f);
    scaleMatrix = vmath::scale(2.0f, 1.1f, 0.0f);
    rotationMatrix = vmath::rotate(-192.0f, 0.0f, 0.0f, 1.0f);
    modelViewMatrix = modelViewMatrix * rotationMatrix * translationMatrix * scaleMatrix;
    modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix; // order is important
    glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
    // bind with vao_uppercircle
    glBindVertexArray(vao_circleArc1); // draw arc 1
    glUniform3fv(colorUniform, 1, color9);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);
    glBindVertexArray(vao_circleArc2); // draw arc 2
    glUniform3fv(colorUniform, 1, color9);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);
    glBindVertexArray(vao_circleArc3); // draw arc 3
    glUniform3fv(colorUniform, 1, color9);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);

    // wait 10
    modelViewMatrix = globalRotationMatrix;
    translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix; //* rotationMatrix;

    // draw centered circle
    translationMatrix = vmath::translate(-1.0f, 0.0f, 0.0f);
    scaleMatrix = vmath::scale(2.0f, 1.1f, 0.0f);
    rotationMatrix = vmath::rotate(-216.0f, 0.0f, 0.0f, 1.0f);
    modelViewMatrix = modelViewMatrix * rotationMatrix * translationMatrix * scaleMatrix;
    modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix; // order is important
    glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
    // bind with vao_uppercircle
    glBindVertexArray(vao_circleArc1); // draw arc 1
    glUniform3fv(colorUniform, 1, color10);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);
    glBindVertexArray(vao_circleArc2); // draw arc 2
    glUniform3fv(colorUniform, 1, color10);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);
    glBindVertexArray(vao_circleArc3); // draw arc 3
    glUniform3fv(colorUniform, 1, color10);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);

    // wait 11
    modelViewMatrix = globalRotationMatrix;
    translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix; //* rotationMatrix;

    // draw centered circle
    translationMatrix = vmath::translate(-1.0f, 0.0f, 0.0f);
    scaleMatrix = vmath::scale(2.0f, 1.1f, 0.0f);
    rotationMatrix = vmath::rotate(-240.0f, 0.0f, 0.0f, 1.0f);
    modelViewMatrix = modelViewMatrix * rotationMatrix * translationMatrix * scaleMatrix;
    modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix; // order is important
    glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
    // bind with vao_uppercircle
    glBindVertexArray(vao_circleArc1); // draw arc 1
    glUniform3fv(colorUniform, 1, color11);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);
    glBindVertexArray(vao_circleArc2); // draw arc 2
    glUniform3fv(colorUniform, 1, color11);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);
    glBindVertexArray(vao_circleArc3); // draw arc 3
    glUniform3fv(colorUniform, 1, color11);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);

    // wait 12
    modelViewMatrix = globalRotationMatrix;
    translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix; //* rotationMatrix;

    // draw centered circle
    translationMatrix = vmath::translate(-1.0f, 0.0f, 0.0f);
    scaleMatrix = vmath::scale(2.0f, 1.1f, 0.0f);
    rotationMatrix = vmath::rotate(-264.0f, 0.0f, 0.0f, 1.0f);
    modelViewMatrix = modelViewMatrix * rotationMatrix * translationMatrix * scaleMatrix;
    modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix; // order is important
    glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
    // bind with vao_uppercircle
    glBindVertexArray(vao_circleArc1); // draw arc 1
    glUniform3fv(colorUniform, 1, color12);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);
    glBindVertexArray(vao_circleArc2); // draw arc 2
    glUniform3fv(colorUniform, 1, color12);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);
    glBindVertexArray(vao_circleArc3); // draw arc 3
    glUniform3fv(colorUniform, 1, color12);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);

    // wait 13
    modelViewMatrix = globalRotationMatrix;
    translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix;

    // draw centered circle
    translationMatrix = vmath::translate(-1.0f, 0.0f, 0.0f);
    scaleMatrix = vmath::scale(2.0f, 1.1f, 0.0f);
    rotationMatrix = vmath::rotate(-288.0f, 0.0f, 0.0f, 1.0f);
    modelViewMatrix = modelViewMatrix * rotationMatrix * translationMatrix * scaleMatrix;
    modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix; // order is important
    glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
    // bind with vao_uppercircle
    glBindVertexArray(vao_circleArc1); // draw arc 1
    glUniform3fv(colorUniform, 1, color13);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);
    glBindVertexArray(vao_circleArc2); // draw arc 2
    glUniform3fv(colorUniform, 1, color13);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);
    glBindVertexArray(vao_circleArc3); // draw arc 3
    glUniform3fv(colorUniform, 1, color13);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);

    // wait 14
    modelViewMatrix = globalRotationMatrix;
    translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix; //* rotationMatrix;

    // draw centered circle
    translationMatrix = vmath::translate(-1.0f, 0.0f, 0.0f);
    scaleMatrix = vmath::scale(2.0f, 1.1f, 0.0f);
    rotationMatrix = vmath::rotate(-312.0f, 0.0f, 0.0f, 1.0f);
    modelViewMatrix = modelViewMatrix * rotationMatrix * translationMatrix * scaleMatrix;
    modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix; // order is important
    glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
    // bind with vao_uppercircle
    glBindVertexArray(vao_circleArc1); // draw arc 1
    glUniform3fv(colorUniform, 1, color14);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);
    glBindVertexArray(vao_circleArc2); // draw arc 2
    glUniform3fv(colorUniform, 1, color14);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);
    glBindVertexArray(vao_circleArc3); // draw arc 3
    glUniform3fv(colorUniform, 1, color14);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);

    // wait 15
    modelViewMatrix = globalRotationMatrix;
    translationMatrix = vmath::translate(0.0f, 0.0f, -20.0f);
    modelViewMatrix = modelViewMatrix * translationMatrix; //* rotationMatrix;

    // draw centered circle
    translationMatrix = vmath::translate(-1.0f, 0.0f, 0.0f);
    scaleMatrix = vmath::scale(2.0f, 1.1f, 0.0f);
    rotationMatrix = vmath::rotate(-336.0f, 0.0f, 0.0f, 1.0f);
    modelViewMatrix = modelViewMatrix * rotationMatrix * translationMatrix * scaleMatrix;
    modelViewProjectionMatrix = perspectiveProjectionMatrix * modelViewMatrix; // order is important
    glUniformMatrix4fv(mvp_MatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);
    // bind with vao_uppercircle
    glBindVertexArray(vao_circleArc1); // draw arc 1
    glUniform3fv(colorUniform, 1, color15);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);
    glBindVertexArray(vao_circleArc2); // draw arc 2
    glUniform3fv(colorUniform, 1, color15);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);
    glBindVertexArray(vao_circleArc3); // draw arc 3
    glUniform3fv(colorUniform, 1, color15);
    glDrawArrays(GL_LINE_LOOP, 0, 8);
    glBindVertexArray(0);
}

void update(void)
{
    // code
    if (stage == 1)
    {
        if (wait < 20)
        {
            wait += 0.05 * speed;
        }
        else
        {
            wait = 0.0f;
            stage = 2;
        }
    }

    if (stage == 2)
    {
        if (wait < 20)
        {
            wait += 0.05 * speed;
        }
        else
        {
            wait = 0.0f;
            stage = 3;
        }
    }

    if (stage == 3)
    {
        if (wait < 20)
        {
            wait += 0.05 * speed;
        }
        else
        {
            wait = 0.0f;
            stage = 4;
        }
    }

    if (stage == 4)
    {
        if (wait < 20)
        {
            wait += 0.05 * speed;
        }
        else
        {
            wait = 0.0f;
            stage = 5;
        }
    }

    if (stage == 5)
    {
        if (wait < 20)
        {
            wait += 0.05 * speed;
        }
        else
        {
            wait = 0.0f;
            stage = 6;
        }
    }

    if (stage == 6)
    {
        if (wait < 20)
        {
            wait += 0.05 * speed;
        }
        else
        {
            wait = 0.0f;
            stage = 7;
        }
    }

    if (stage == 7)
    {
        if (wait < 20)
        {
            wait += 0.05 * speed;
        }
        else
        {
            wait = 0.0f;
            stage = 8;
        }
    }

    if (stage == 8)
    {
        if (wait < 20)
        {
            wait += 0.05 * speed;
        }
        else
        {
            wait = 0.0f;
            stage = 9;
        }
    }

    if (stage == 9)
    {
        if (wait < 20)
        {
            wait += 0.05 * speed;
        }
        else
        {
            wait = 0.0f;
            stage = 10;
        }
    }

    if (stage == 10)
    {
        if (wait < 20)
        {
            wait += 0.05 * speed;
        }
        else
        {
            wait = 0.0f;
            stage = 11;
        }
    }

    if (stage == 11)
    {
        if (wait < 20)
        {
            wait += 0.05 * speed;
        }
        else
        {
            wait = 0.0f;
            stage = 12;
        }
    }

    if (stage == 12)
    {
        if (wait < 20)
        {
            wait += 0.05 * speed;
        }
        else
        {
            wait = 0.0f;
            stage = 13;
        }
    }

    if (stage == 13)
    {
        if (wait < 20)
        {
            wait += 0.05 * speed;
        }
        else
        {
            wait = 0.0f;
            stage = 14;
        }
    }

    if (stage == 14)
    {
        if (wait < 20)
        {
            wait += 0.05 * speed;
        }
        else
        {
            wait = 0.0f;
            stage = 15;
        }
    }

    if (stage == 15)
    {
        if (wait < 20)
        {
            wait += 0.05 * speed;
        }
        else
        {
            wait = 0.0f;
            stage = 16;
        }
    }

    if (stage == 16)
    {
        if (wait < 16)
        {
            wait += 0.009 * speed;
        }
        else
        {
            // wait = 0.0f;
            stage = 17;
        }
    }

    if (stage == 17)
    {
        Angle += 0.25f * speed / 4.0f;
    }
}

void uninitialize(void)
{
    // function declarations
    void toggleFullScreen(void);

    // code
    // if user is exiting in full screen then restore fullscreen to normal
    if (gbFullScreen == TRUE)
    {
        toggleFullScreen();
        gbFullScreen = FALSE;
    }

    // free vbo
    if (vbo_uppercircle_position)
    {
        glDeleteBuffers(1, &vbo_uppercircle_position);
        vbo_uppercircle_position = 0;
    }
    if (vbo_lowercircle_position)
    {
        glDeleteBuffers(1, &vbo_lowercircle_position);
        vbo_lowercircle_position = 0;
    }
    if (vbo_1color)
    {
        glDeleteBuffers(1, &vbo_1color);
        vbo_1color = 0;
    }

    // free vao
    if (vao_uppercircle)
    {
        glDeleteVertexArrays(1, &vao_uppercircle);
        vao_uppercircle = 0;
    }
    if (vao_lowercircle)
    {
        glDeleteVertexArrays(1, &vao_lowercircle);
        vao_lowercircle = 0;
    }

    // detach , delete shader objects and delete shader program object
    if (shaderProgramObject)
    {
        glUseProgram(shaderProgramObject);
        GLint numShaders;
        glGetProgramiv(shaderProgramObject, GL_ATTACHED_SHADERS, &numShaders);
        if (numShaders > 0)
        {
            GLuint *pShaders = (GLuint *)malloc(numShaders * sizeof(GLuint));
            if (pShaders != NULL)
            {
                glGetAttachedShaders(shaderProgramObject, numShaders, NULL, pShaders);
                for (GLint i = 0; i < numShaders; i++)
                {
                    glDetachShader(shaderProgramObject, pShaders[i]);
                    glDeleteShader(pShaders[i]);
                    pShaders[i] = 0;
                }
            }
            free(pShaders);
            pShaders = NULL;
        }
        glUseProgram(0);
        glDeleteProgram(shaderProgramObject);
        shaderProgramObject = 0;
    }

    // make hdc as current context by realizing rendering context as current context
    if (wglGetCurrentContext() == ghrc)
    {
        wglMakeCurrent(NULL, NULL);
    }

    // delete the rendering context
    if (ghrc == 0)
    {
        wglDeleteContext(ghrc);
        ghrc = NULL;
    }

    // release the dc
    if (ghdc)
    {
        ReleaseDC(ghwnd, ghdc);
        ghdc = NULL;
    }

    // destroy window
    if (ghwnd)
    {
        DestroyWindow(ghwnd);
        ghwnd = NULL;
    }

    // close the file
    if (gpFile)
    {
        fprintf(gpFile, "Program terminated successfully\n");
        fclose(gpFile);
        gpFile = NULL;
    }
}
