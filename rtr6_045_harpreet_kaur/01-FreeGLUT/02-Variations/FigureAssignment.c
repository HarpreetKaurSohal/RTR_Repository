// header files
#include<GL/freeglut.h>
#include<math.h>
#include <stdbool.h>

#define PI 3.14

// Animation variables
//float leftArmAngle = 0.0f;
//float rightArmAngle = 0.0f;
//bool increasing = true;

typedef struct {
	float x, y;
	float dx, dy;
} Points;

struct StickFigure {
	Points arms[5];
	Points legs[5];
	Points torso[2];
};

// Entry-point function
int main(int argc, char* argv[])
{
	// local function declarations
	int initialize(void);
	void resize(int, int);
	void display(void);
	void uninitialize(void);
	//void timer(int);

	// code
	glutInit(&argc, argv);

	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
	glutInitWindowSize(800, 600);
	glutInitWindowPosition(200, 50);
	glutCreateWindow("Harpreet Kaur Sohal");

	initialize();

	glutReshapeFunc(resize);//passing pointer to my defined resize() function to glutReshapeFunc. name of a function is itself its address
	glutDisplayFunc(display);
	//glutTimerFunc(100, timer, 0);
	glutCloseFunc(uninitialize);

	glutMainLoop();

	return(0);
}

int initialize(void)
{
	// code
	glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
	return(0);
}

void resize(int width, int height)
{
	// code
	glViewport(0, 0, width, height);
}

void drawFigure(struct StickFigure stickFig)
{

	//variable declaration
	float radius = 0.1f;
	int i = 0;

	//code
	//face outline
	glBegin(GL_LINE_LOOP);
	for (float angle = 0.0f; angle < 360.0f; angle += 1.0f) {
		float x = 0.0f + radius * cos(angle * PI / 180);
		float y = 0.5f + radius * sin(angle * PI / 180);
		glVertex2f(x, y);
	}
	glEnd();

	//arms
	glBegin(GL_LINE_STRIP);
	for (i = 0; i < 5; i++)
	{
		glVertex2f(stickFig.arms[i].x, stickFig.arms[i].y);
	}
	glEnd();

	//legs
	glBegin(GL_LINE_STRIP);
	for (i = 0; i < 5; i++)
	{
		glVertex2f(stickFig.legs[i].x, stickFig.legs[i].y);
	}
	glEnd();

	//torso
	glBegin(GL_LINE_STRIP);
	glVertex2f(stickFig.arms[2].x, stickFig.arms[2].y);
	glVertex2f(stickFig.torso[1].x, stickFig.torso[1].y);
	glVertex2f(stickFig.legs[2].x, stickFig.legs[2].y);
	glVertex2f(stickFig.torso[0].x, stickFig.torso[0].y);
	glEnd();
}

void display(void)
{
	//function declaration
	void drawFigure(struct StickFigure);

	// Variable declaration
	struct StickFigure stickFig = {
		{ { -0.3f, -0.3f }, { -0.3f, 0.0f }, { 0.0f, 0.3f }, { 0.3f, 0.0f }, { 0.6f, 0.3f } }, // arms
		{ { -0.2f, -1.0f }, { -0.2f, -0.6f }, { 0.0f, -0.3f }, { 0.2f, -0.6f }, { 0.2f, -1.0f } }, // legs
		{ { 0.0f, 0.0f }, { 0.0f, 0.4f } }  // torso
	};

	//code
	glClear(GL_COLOR_BUFFER_BIT);
	glLineWidth(3.0f);
	glColor3f(0.0f, 0.0f, 0.0f);

	//drawfigure
	drawFigure(stickFig);

	glutSwapBuffers();
}

//void timer(int value)
//{
//	if (increasing) {
//		leftArmAngle += 5;
//		rightArmAngle -= 5;
//		if (leftArmAngle >= 10) increasing = false;
//	}
//	else {
//		leftArmAngle -= 5;
//		rightArmAngle += 5;
//		if (leftArmAngle <= -10) increasing = true;
//	}
//
//	glutPostRedisplay();
//	glutTimerFunc(100, timer, 0);
//}

void uninitialize(void)
{
	// code
}