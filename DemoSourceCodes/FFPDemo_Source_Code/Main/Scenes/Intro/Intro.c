// win32 headers
#include<windows.h>
//other header
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
//opengl related headers
#include<gl/GL.h>
#include<gl/GLU.h>
//icon header
#include "Intro.h"
#include "../../SceneManager.h"

#define STB_IMAGE_IMPLEMENTATION 
#include "stb_image.h"
//functions from library 
//getStockObject(), LoadCursor(), LoadIcon(), RegisterClassEx(), CreateWindow()
//UpdateWindow(), ShowWindow(), GetMessage(), DispatchMessage(), TranslateMessage(),
//PostQuitMessage(), DefWindowProc()

//opengl realted libraries
#pragma comment(lib,"opengl32.lib")
#pragma comment(lib, "GLU32.lib")

//macros
#define WIN_WIDTH 800
#define WIN_HEIGHT 600
#define TEXTURE_WIDTH  200
#define TEXTURE_HEIGHT 200

// Global function declarations
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

// Global variable declarations
extern FILE* gpFile;
int gbShowScene = 0;

GLuint textureScene1;
GLuint textureScene2;

//stub functions
int InitIntroScene(void)
{
	//function declaration
	BOOL loadPNGTexture(GLuint * texture, const char*);

	//variables
	BOOL bResult = FALSE;

	// code
	stbi_set_flip_vertically_on_load(TRUE);
	bResult = loadPNGTexture(&textureScene1, "Scenes/Intro/Intro.png");
	if (bResult == FALSE)
	{
		fprintf(gpFile, "Loading of scene1 texture failed!\n");
		return(-7);
	}
	bResult = loadPNGTexture(&textureScene2, "Scenes/Intro/poem_title.png");
	if (bResult == FALSE)
	{
		fprintf(gpFile, "Loading of scene2 texture failed!\n");
		return(-8);
	}	

	glEnable(GL_TEXTURE_2D);

	return 0;
}

BOOL loadPNGTexture(GLuint* texture, const char* path)
{
	// Local Variable Declarations
	int width = 0, height = 0, bitDepth = 0;

	// Code
	unsigned char* texData = stbi_load(path, &width, &height, &bitDepth, STBI_rgb_alpha);
	if (!texData)
	{
		fprintf(gpFile, "Failed to load image!\n");
		return FALSE;
	}

	glGenTextures(1, texture);

	glPixelStorei(GL_UNPACK_ALIGNMENT, 4);

	glBindTexture(GL_TEXTURE_2D, *texture);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

	if (bitDepth == 3)
	{
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, (void*)texData);
	}
	else if (bitDepth == 4)
	{
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, (void*)texData);
	}
	else
	{
		fprintf(gpFile, "Texture InitScene4 image invalid!\n");
		return FALSE;
	}

	glBindTexture(GL_TEXTURE_2D, 0);

	stbi_image_free(texData);
	texData = NULL;

	return TRUE;
}

void DisplayIntroScene(void)
{
	//code
	gluLookAt(0.0f, 0.0f, -3.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);

	glColor3f(1.0f, 1.0f, 1.0f);
	//draw scene
	if (gbShowScene == 0) {
		glBindTexture(GL_TEXTURE_2D, textureScene1);
	}
	else {
		glBindTexture(GL_TEXTURE_2D, textureScene2);
	}
	glBegin(GL_QUADS);
	glNormal3f(0.0f, 0.0f, -1.0f);
	glTexCoord2f(1.0f, 1.0f);
	glVertex3f(-2.3f, 1.3f, 0.0f);
	glTexCoord2f(0.0f, 1.0f);
	glVertex3f(2.3f, 1.3f, 0.0f);
	glTexCoord2f(0.0f, 0.0f);
	glVertex3f(2.3f, -1.4f, 0.0f);
	glTexCoord2f(1.0f, 0.0f);
	glVertex3f(-2.3f, -1.4f, 0.0f);
	glEnd();
	glBindTexture(GL_TEXTURE_2D, 0);
}

void UpdateIntroScene(void)
{
	//code
	DWORD elapsedTime = GetCurrentSceneElapsedTime();

	if (elapsedTime > 4500) {
		gbShowScene += 1;
	}
}

void CleanupIntroScene(void)
{
	// code
	if (textureScene1) {
		glDeleteTextures(1, &textureScene1);
		textureScene1 = 0;
	}
	if (textureScene2) {
		glDeleteTextures(1, &textureScene2);
		textureScene2 = 0;
	}
}

