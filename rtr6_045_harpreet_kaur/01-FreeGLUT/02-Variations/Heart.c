// header files
#include<GL/freeglut.h>
#include <windows.h>  // Windows API
#include <mmsystem.h> // Audio API

#define MAX_HEARTS 5

typedef struct {
	float r;
	float g;
	float b;
} Color;

struct Heart {
	float opacity;
	float scale;
	int active;
} heart[MAX_HEARTS];
int currentHeart = 0;

int initialize(void)
{
	// code
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glClearColor(0.992, 0.914, 0.925, 1.0f);
	gluOrtho2D(-1, 1, -1, 1);
	return(0);
}

void resize(int width, int height)
{
	// code
	glViewport(0, 0, width, height);
}

void initHearts()
{
	for (int i = 0; i < MAX_HEARTS; i++)
	{
		heart[i].opacity = 1.0f;
		heart[i].scale = 0.1f;
		heart[i].active = (i == 0) ? 1 : 0;
	}
}

void updateSize(int value) {
	for (int i = 0; i < MAX_HEARTS; i++) 
	{
		if (heart[i].active)
		{
			heart[i].scale += 0.02f;
			heart[i].opacity -= 0.02f;
			if (heart[i].opacity <= 0.2f)
			{
				int nextHeart = (currentHeart + 1) % MAX_HEARTS;
				if (!heart[nextHeart].active) {
					heart[nextHeart].active = 1;
				}
			}
			if (heart[i].opacity <= 0.0f) 
			{ 
				heart[i].active = 0;
				heart[i].opacity = 1.0f;
				heart[i].scale = 0.1f;
				currentHeart = (currentHeart + 1) % MAX_HEARTS;
			}
		}
	}
	glutPostRedisplay();
	glutTimerFunc(50, updateSize, 0);
}

void drawHeart(float opacity) {
	glColor4f(1.0f, 0.0f, 0.0f, opacity);
	glBegin(GL_TRIANGLE_FAN);
	glVertex3f(0.0f, -0.4f, 0.0f);
	glVertex3f(0.0f, -0.8f, 0.0f);
	glVertex3f(0.25f, -0.6f, 0.0f);
	glVertex3f(0.5f, -0.4f, 0.0f);
	glVertex3f(0.75f, -0.1f, 0.0f);
	glVertex3f(0.8f, 0.35f, 0.0f);
	glVertex3f(0.7f, 0.6f, 0.0f);
	glVertex3f(0.55f, 0.75f, 0.0f);
	glVertex3f(0.35f, 0.8f, 0.0f);
	glVertex3f(0.15f, 0.7f, 0.0f);
	glVertex3f(0.0f, 0.5f, 0.0f);

	glVertex3f(-0.15f, 0.7f, 0.0f);
	glVertex3f(-0.35f, 0.8f, 0.0f);
	glVertex3f(-0.55f, 0.75f, 0.0f);
	glVertex3f(-0.7f, 0.6f, 0.0f);
	glVertex3f(-0.8f, 0.35f, 0.0f);
	glVertex3f(-0.75f, -0.1f, 0.0f);
	glVertex3f(-0.5f, -0.4f, 0.0f);
	glVertex3f(-0.25f, -0.6f, 0.0f);
	glVertex3f(0.0f, -0.8f, 0.0f);
	glEnd();
}

void display(void)
{
	//code
	glClear(GL_COLOR_BUFFER_BIT);

	for (int i = 0; i < MAX_HEARTS; i++)
	{
		if (heart[i].active)
		{
			glPushMatrix();
			glScalef(heart[i].scale, heart[i].scale, 1.0f);
			drawHeart(heart[i].opacity);
			glPopMatrix();
		}
	}

	glutSwapBuffers();
}

void uninitialize(void)
{
	// code
}

// Entry-point function
int main(int argc, char* argv[])
{
	// local function declarations
	int initialize(void);
	void resize(int, int);
	void display(void);
	void uninitialize(void);

	// code
	glutInit(&argc, argv);

	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);

	glutInitWindowSize(800, 600);
	glutInitWindowPosition(200, 50);
	glutCreateWindow("Harpreet Kaur Sohal");

	initialize();

	glutReshapeFunc(resize);//passing pointer to my defined resize() function to glutReshapeFunc. name of a function is itself its address
	initHearts();
	glutDisplayFunc(display);
	glutTimerFunc(50, updateSize, 0);
	glutCloseFunc(uninitialize);

	glutMainLoop();

	return(0);
}
