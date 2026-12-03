// header files
#include<GL/freeglut.h>
#include<math.h>

#define PI 3.1415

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

	glutInitWindowSize(800, 800);
	glutInitWindowPosition(100, 100);
	glutCreateWindow("Harpreet Kaur Sohal");

	initialize();

	glutReshapeFunc(resize);
	glutDisplayFunc(display);
	glutCloseFunc(uninitialize);

	glutMainLoop();

	return(0);
}

int initialize(void)
{
	// code
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
	return(0);
}

void resize(int width, int height)
{
	// code
	glViewport(0, 0, width, height);
}

void display(void)
{
	//code
	float degree;
	float radius = 0.5f;
	glClear(GL_COLOR_BUFFER_BIT);

	glBegin(GL_TRIANGLE_FAN);
	glColor3f(1.0f, 1.0f, 1.0f);
	glVertex3f(0.0f, 0.0f, 0.0f);

	for (degree = 0.0f; degree <= 361.0f; degree++)
	{
		glVertex3f(radius*cos(degree * PI / 180), radius * sin(degree * PI / 180), 0.0f);
	}

	glEnd();

	glutSwapBuffers();
}

void uninitialize(void)
{
	// code
}