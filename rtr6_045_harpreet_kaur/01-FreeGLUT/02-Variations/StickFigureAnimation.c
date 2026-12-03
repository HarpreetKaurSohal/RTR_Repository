// header files
#include<GL/freeglut.h>
#include<math.h>
#include <stdbool.h>

#define PI 3.14

// Animation variables
float leftArmAngle = 0.0f;
float rightArmAngle = 0.0f;
bool increasing = true;

// Entry-point function
int main(int argc, char* argv[])
{
	// local function declarations
	int initialize(void);
	void resize(int, int);
	void display(void);
	void uninitialize(void);
	void timer(int);

	// code
	glutInit(&argc, argv);

	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);

	glutInitWindowSize(800, 600);
	glutInitWindowPosition(100, 100);
	glutCreateWindow("Harpreet Kaur Sohal");

	initialize();

	glutReshapeFunc(resize);//passing pointer to my defined resize() function to glutReshapeFunc. name of a function is itself its address
	glutDisplayFunc(display);
	glutTimerFunc(100, timer, 0);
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

void drawLines(float x1, float y1, float x2, float y2) 
{
	glColor3f(0.0f, 0.0f, 0.0f);
	glBegin(GL_LINES);
	glVertex2f(x1, y1);
	glVertex2f(x2, y2);
	glEnd();
}

void drawForeArm(int direction)
{
	glPushMatrix();
	glTranslatef(direction * 0.2f, 0.1f, 0.0f);
	drawLines(0.0f, 0.0f, 0.0f, 0.1f);
	glPopMatrix();
}

void drawArm(int direction, float angle)
{
	//function declaration
	void drawForeArm(int);

	//code
	glPushMatrix();
	glTranslatef(0.0f, 0.2f, 0.0f);
	glRotatef(angle, 0, 0, 1);
	drawLines(0.0f, 0.0f, direction * 0.2f, 0.1f);
	drawForeArm(direction);
	glPopMatrix();
}

void drawHair(int direction)
{
	drawLines(direction * 0.1f, 0.4f, direction * 0.16f, 0.375f);
	drawLines(direction * 0.1f, 0.4f, direction * 0.155f, 0.335f);
	drawLines(direction * 0.1f, 0.4f, direction * 0.125f, 0.3f);
}

void drawLegs(int direction)
{
	drawLines(direction * 0.05f, -0.2f, direction * 0.05f, -0.4f);
	drawLines(direction * 0.05f, -0.4f, direction * 0.1f, -0.4f);
}

void display(void)
{
	//function declaration
	void drawLines(float, float, float, float);
	void drawArm(int, float);
	void drawHair(int);
	void drawLegs(int);

	//variable declaration
	float radius = 0.1f;

	//code
	glClear(GL_COLOR_BUFFER_BIT);
	glLineWidth(3.0f);

	//face
	glColor3f(1.0f, 0.87f, 0.77f);
	glBegin(GL_TRIANGLE_FAN);
	glVertex2f(0.0f, 0.4f);
	for (float angle = 0.0f; angle <= 360.0f; angle += 1.0f) {
		float x = 0.0f + radius * cos(angle * PI / 180);
		float y = 0.4f + radius * sin(angle * PI / 180);
		glVertex2f(x, y);
	}
	glEnd();
	glColor3f(0.0f, 0.0f, 0.0f);

	//face outline
	glBegin(GL_LINE_LOOP);
	for (float angle = 0.0f; angle < 360.0f; angle += 1.0f) {
		float x = 0.0f + radius * cos(angle * PI / 180);
		float y = 0.4f + radius * sin(angle * PI / 180);
		glVertex2f(x, y);
	}
	glEnd();

	//hair
	drawHair(-1);
	drawHair(1);

	//body
	drawLines(0.0f, 0.3f, 0.0f, 0.0f);

	//hands
	drawArm(-1, leftArmAngle);
	drawArm(1, rightArmAngle);

	//legs
	drawLegs(-1);
	drawLegs(1);

	//skirt
	glColor3f(0.76f, 0.50f, 0.65f);
	glBegin(GL_TRIANGLES);
	glVertex2f(0.0f, 0.0f);
	glVertex2f(-0.2f, -0.2f);
	glVertex2f(0.2f, -0.2f);
	glEnd();

	glutSwapBuffers();
}

void timer(int value)
{
	if (increasing) {
		leftArmAngle += 5;
		rightArmAngle -= 5;
		if (leftArmAngle >= 10) increasing = false;
	}
	else {
		leftArmAngle -= 5;
		rightArmAngle += 5;
		if (leftArmAngle <= -10) increasing = true;
	}

	glutPostRedisplay();
	glutTimerFunc(100, timer, 0);
}

void uninitialize(void)
{
	// code
}