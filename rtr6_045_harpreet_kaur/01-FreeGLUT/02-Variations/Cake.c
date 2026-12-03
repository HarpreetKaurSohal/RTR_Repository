// header files
#include<GL/freeglut.h>
#include <windows.h>  // Windows API

typedef struct {
	float r;
	float g;
	float b;
} Color;

int initialize(void)
{
	// code
	return(0);
}

void resize(int width, int height)
{
	// code
	glViewport(0, 0, width, height);
}

void drawCake()
{
	glLineWidth(3.0f);
	glColor3f(0.0f, 0.0f, 0.0f);
	glBegin(GL_LINES);
	glVertex2f(-0.8f, 0.0f);
	glVertex2f(0.8f, 0.0f);
	glEnd();

	glColor3f(0.82f, 0.60f, 0.67f);
	/*glColor3f(0.902, 0.698, 0.784);*/
	glBegin(GL_TRIANGLES);
	glVertex2f(-0.2f, 0.0f);
	glVertex2f(-0.2f, 0.2f);
	glVertex2f(-0.08f, 0.2f);
	glEnd();
	glColor3f(0.55f, 0.27f, 0.07f);
	//glColor3f(0.824, 0.706, 0.549);
	glBegin(GL_TRIANGLES);
	glVertex2f(-0.2f, 0.0f);
	glVertex2f(-0.08f, 0.2f);
	glVertex2f(0.08f, 0.0f);
	glEnd();
	glColor3f(0.82f, 0.60f, 0.67f);
	//glColor3f(0.902, 0.698, 0.784);
	glBegin(GL_TRIANGLES);
	glVertex2f(-0.08f, 0.2f);
	glVertex2f(0.08f, 0.0f);
	glVertex2f(0.2f, 0.2f);
	glEnd();
	glColor3f(0.55f, 0.27f, 0.07f);
	//glColor3f(0.824, 0.706, 0.549);
	glBegin(GL_TRIANGLES);
	glVertex2f(0.08f, 0.0f);
	glVertex2f(0.2f, 0.2f);
	glVertex2f(0.2f, 0.0f);
	glEnd();

	glColor3f(1.0f, 1.0f, 1.0f);
	glBegin(GL_QUADS);
	glVertex2f(-0.11f, 0.2f);
	glVertex2f(-0.11f, 0.3f);
	glVertex2f(-0.09f, 0.31f);
	glVertex2f(-0.09f, 0.2f);
	glEnd();
	glBegin(GL_QUADS);
	glVertex2f(-0.01f, 0.2f);
	glVertex2f(-0.01f, 0.3f);
	glVertex2f(0.01f, 0.31f);
	glVertex2f(0.01f, 0.2f);
	glEnd();
	glBegin(GL_QUADS);
	glVertex2f(0.09f, 0.2f);
	glVertex2f(0.09f, 0.3f);
	glVertex2f(0.11f, 0.31f);
	glVertex2f(0.11f, 0.2f);
	glEnd();

	glColor3f(1.0f, 0.65f, 0.0f);
	glBegin(GL_QUADS);
	glVertex2f(-0.09f, 0.32f);
	glVertex2f(-0.1f, 0.33f);
	glVertex2f(-0.09f, 0.35f);
	glVertex2f(-0.08f, 0.34f);
	glEnd();
	glColor3f(1.0f, 0.65f, 0.0f);
	glBegin(GL_QUADS);
	glVertex2f(0.01f, 0.32f);
	glVertex2f(0.0f, 0.33f);
	glVertex2f(0.01f, 0.35f);
	glVertex2f(0.02f, 0.34f);
	glEnd();
	glColor3f(1.0f, 0.65f, 0.0f);
	glBegin(GL_QUADS);
	glVertex2f(0.11f, 0.32f);
	glVertex2f(0.1f, 0.33f);
	glVertex2f(0.11f, 0.35f);
	glVertex2f(0.12f, 0.34f);
	glEnd();
}

void drawQuad(float x, float y, float depth, float width, Color color1)
{
	glBegin(GL_QUADS);
	glColor3f(color1.r, color1.g, color1.b);
	glVertex3f(x, y, 0.0f);
	glVertex3f(x + width, y + 0.01f, 0.0f);
	glVertex3f(x + width, y - depth + 0.01f, 0.0f);
	glVertex3f(x, y - depth, 0.0f);
	glEnd();
}

void display(void)
{
	//code
	glClear(GL_COLOR_BUFFER_BIT);

	drawCake();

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

	glutDisplayFunc(display);
	glutCloseFunc(uninitialize);

	glutMainLoop();

	return(0);
}
