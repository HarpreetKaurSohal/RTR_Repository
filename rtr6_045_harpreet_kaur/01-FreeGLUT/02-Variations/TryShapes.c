// header files
#include<GL/freeglut.h>
#include<math.h>

#define PI 3.14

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
	glClearColor(0.0f, 0.0f, 0.0f, 0.1f);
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
	glClear(GL_COLOR_BUFFER_BIT);
	glPointSize(2.0f);

	//points
	glBegin(GL_POINTS);
	glVertex3f(-0.8f, 0.6f, 0.0f);
	glVertex3f(-0.7f, 0.6f, 0.0f);
	glVertex3f(-0.75f, 0.5f, 0.0f);
	glEnd();

	//lines
	glBegin(GL_LINES);
	glVertex3f(-0.6, 0.6f, 0.0f);
	glVertex3f(-0.5, 0.6f, 0.0f);

	glVertex3f(-0.6, 0.5f, 0.0f);
	glVertex3f(-0.5, 0.5f, 0.0f);
	glEnd();

	//line strip
	glBegin(GL_LINE_STRIP);
	glVertex3f(-0.4, 0.6f, 0.0f);
	glVertex3f(-0.3, 0.5f, 0.0f);
	glVertex3f(-0.4, 0.5f, 0.0f);
	glVertex3f(-0.3, 0.6f, 0.0f);
	glEnd();

	//line loop
	glBegin(GL_LINE_LOOP);
	glVertex3f(-0.2, 0.6f, 0.0f);
	glVertex3f(-0.1, 0.6f, 0.0f);
	glVertex3f(-0.1, 0.5f, 0.0f);
	glVertex3f(-0.2, 0.5f, 0.0f);
	glEnd();

	//triangles
	//to only see lines
	//glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
	glBegin(GL_TRIANGLES);
	glVertex3f(0.05f, 0.6f, 0.0f);
	glVertex3f(0.1f, 0.5f, 0.0f);
	glVertex3f(0.0f, 0.5f, 0.0f);
	glEnd();

	//triangle strip
	glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
	glBegin(GL_TRIANGLE_STRIP);
	glVertex3f(0.2f, 0.5f, 0.0f);
	glVertex3f(0.25f, 0.6f, 0.0f);
	glVertex3f(0.3f, 0.5f, 0.0f);

	glVertex3f(0.35f, 0.6f, 0.0f);

	glVertex3f(0.4f, 0.5f, 0.0f);

	glVertex3f(0.45f, 0.6f, 0.0f);
	glEnd();

	//triangle fan
	glBegin(GL_TRIANGLE_FAN);
	glVertex3f(0.65f, 0.5f, 0.0f);
	glVertex3f(0.75f, 0.65f, 0.0f);
	glVertex3f(0.65f, 0.6f, 0.0f);

	glVertex3f(0.57f, 0.65f, 0.0f);

	glVertex3f(0.5f, 0.55f, 0.0f);
	glEnd();

	//quads
	glBegin(GL_QUADS);
	glVertex3f(-0.8f, 0.3f, 0.0f);
	glVertex3f(-0.7f, 0.4f, 0.0f);
	glVertex3f(-0.7f, 0.2f, 0.0f);
	glVertex3f(-0.8f, 0.2f, 0.0f);
	glEnd();

	//quad strip
	glBegin(GL_QUAD_STRIP);
	glVertex3f(-0.6f, 0.4f, 0.0f);
	glVertex3f(-0.6f, 0.25f, 0.0f);
	glVertex3f(-0.55f, 0.4f, 0.0f);
	glVertex3f(-0.55f, 0.3f, 0.0f);

	glVertex3f(-0.5f, 0.4f, 0.0f);
	glVertex3f(-0.5f, 0.25f, 0.0f);
	glEnd();

	//polygon
	glBegin(GL_POLYGON);
	glVertex3f(-0.25f, 0.4f, 0.0f);
	glVertex3f(-0.4f, 0.2f, 0.0f);
	glVertex3f(-0.3f, 0.25f, 0.0f);
	glVertex3f(-0.25f, 0.2f, 0.0f);
	glVertex3f(-0.2f, 0.25f, 0.0f);
	glVertex3f(-0.1f, 0.2f, 0.0f);
	glEnd();

	glutSwapBuffers();
}

void uninitialize(void)
{
	// code
}