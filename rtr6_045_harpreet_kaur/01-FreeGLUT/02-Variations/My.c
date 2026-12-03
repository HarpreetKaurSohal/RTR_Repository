// header files
#include<GL/freeglut.h>
#include<math.h>

#define PI 3.14

// global variable declarations
BOOL bFullScreen = FALSE;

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
	glutSetIconTitle("My Icon Title");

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
	glClear(GL_COLOR_BUFFER_BIT);

	//add text
	glColor3f(0.2f, 0.63f, 0.79f);
	glRasterPos2f(-0.3f, 0.9f);
	const char *text = "Hello OpenGL, I am Harpreet!";
	for (const char* t = text; *t != '\0'; ++t) {
		glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *t);
	}
	glFlush();

	//star shape using two triangles
	glBegin(GL_TRIANGLES);
	glVertex3f(0.0f, 0.7f, 0.0f);
	glColor3f(1.0f, 1.0f, 0.0f);
	glVertex3f(-0.4f, 0.0f, 0.0f);
	glColor3f(0.0f, 1.0f, 1.0f);
	glVertex3f(0.4f, 0.0f, 0.0f);
	glEnd();

	glBegin(GL_TRIANGLES);
	glVertex3f(0.4f, 0.5f, 0.0f);
	glColor3f(1.0f, 1.0f, 0.0f);
	glVertex3f(-0.4f, 0.5f, 0.0f);
	glColor3f(0.0f, 1.0f, 1.0f);
	glVertex3f(0.0f, -0.2f, 0.0f);
	glEnd();

	//design triangles
	glColor3f(1.0f, 1.0f, 1.0f);
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.5f, 1.0f, 0.0f);
	glVertex3f(-1.0f, 1.0f, 0.0f);
	glVertex3f(-1.0f, -1.0f, 0.0f);
	glEnd();

	glColor3f(1.0f, 1.0f, 1.0f);
	glBegin(GL_TRIANGLES);
	glVertex3f(1.0f, 0.0f, 0.0f);
	glVertex3f(-1.0f, -1.0f, 0.0f);
	glVertex3f(1.0f, -1.0f, 0.0f);
	glEnd();

	//circle flower
	glColor3f(1.0f, 0.4f, 0.7f);
	glPushMatrix();
	glTranslatef(-0.8f, 0.78f, 0.0f);
	glutSolidSphere(0.03f, 50, 50);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(-0.87f, 0.73f, 0.0f);
	glutSolidSphere(0.03f, 50, 50);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(-0.73f, 0.73f, 0.0f);
	glutSolidSphere(0.03f, 50, 50);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(-0.85f, 0.66f, 0.0f);
	glutSolidSphere(0.03f, 50, 50);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(-0.75f, 0.66f, 0.0f);
	glutSolidSphere(0.03f, 50, 50);
	glPopMatrix();

	//flower stem
	glColor3f(0.0f, 1.0f, 0.0f); 
	glLineWidth(5.0f); 
	float p0[2] = { -0.8f, 0.66f };
	float p1[2] = { -0.77f, 0.5f };   
	float p2[2] = { -0.85f, 0.3f };
	glPushMatrix(); 
	glBegin(GL_LINE_STRIP);
	for (float t = 0; t <= 1; t += 0.01f) {
		float x = (1 - t) * (1 - t) * p0[0] + 2 * (1 - t) * t * p1[0] + t * t * p2[0];
		float y = (1 - t) * (1 - t) * p0[1] + 2 * (1 - t) * t * p1[1] + t * t * p2[1];
		glVertex2f(x, y);
	}
	glEnd();
	glPopMatrix();

	//diamonds
	glColor3f(1.0f, 0.0f, 0.0f);
	glBegin(GL_POLYGON);
	glVertex2f(-0.4f, -0.85f);
	glVertex2f(-0.44f, -0.89f);
	glVertex2f(-0.4f, -0.93f);
	glVertex2f(-0.36f, -0.89f);
	glEnd();
	glBegin(GL_POLYGON);
	glVertex2f(-0.1f, -0.7f);  
	glVertex2f(-0.06f, -0.74f);  
	glVertex2f(-0.1f, -0.78f);
	glVertex2f(-0.14f, -0.74f);
	glEnd();
	glBegin(GL_POLYGON);
	glVertex2f(0.15f, -0.5f);
	glVertex2f(0.19f, -0.54f);
	glVertex2f(0.15f, -0.58f);
	glVertex2f(0.11f, -0.54f);
	glEnd();
	glBegin(GL_POLYGON);
	glVertex2f(0.3f, -0.8f);
	glVertex2f(0.34f, -0.84f);
	glVertex2f(0.3f, -0.88f);
	glVertex2f(0.26f, -0.84f);
	glEnd();
	glBegin(GL_POLYGON);
	glVertex2f(0.55f, -0.5f);
	glVertex2f(0.59f, -0.54f);
	glVertex2f(0.55f, -0.58f);
	glVertex2f(0.51f, -0.54f);
	glEnd();
	glBegin(GL_POLYGON);
	glVertex2f(0.75f, -0.2f);
	glVertex2f(0.79f, -0.24f);
	glVertex2f(0.75f, -0.28f);
	glVertex2f(0.71f, -0.24f);
	glEnd();
	glBegin(GL_POLYGON);
	glVertex2f(0.9f, -0.45f);
	glVertex2f(0.94f, -0.49f);
	glVertex2f(0.9f, -0.53f);
	glVertex2f(0.86f, -0.49f);
	glEnd();
	glBegin(GL_POLYGON);
	glVertex2f(0.7f, -0.85f);
	glVertex2f(0.74f, -0.89f);
	glVertex2f(0.7f, -0.93f);
	glVertex2f(0.66f, -0.89f);
	glEnd();

	glutSwapBuffers();
}

void uninitialize(void)
{
	// code
}