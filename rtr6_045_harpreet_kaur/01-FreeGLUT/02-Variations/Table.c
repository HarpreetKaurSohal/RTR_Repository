// header files
#include<GL/freeglut.h>

typedef struct {
	float r;
	float g;
	float b;
} Color;

int main(int argc, char* argv[])
{
	// local function declarations
	int initialize(void);
	void resize(int, int);
	void display(void);
	void uninitialize(void);
	void drawTable(void);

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
	glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
	return(0);
}

void resize(int width, int height)
{
	// code
	glViewport(0, 0, width, height);
}

void drawQuad(float x, float y, float depth, float width, Color color1, Color color2)
{
	glBegin(GL_QUADS);
	glColor3f(color1.r, color1.g, color1.b);
	glVertex3f(x, y, 0.0f);
	glVertex3f(x + width, y, 0.0f);
	glColor3f(color2.r, color2.g, color2.b);
	glVertex3f(x + width, y - depth, 0.0f);
	glVertex3f(x, y - depth, 0.0f);
	glEnd();
}

void drawLines(float x, float y, float depth, float width, Color color)
{
	glColor3f(color.r, color.g, color.b);
	glLineWidth(0.3f);
	glBegin(GL_LINES);
	glVertex3f(x, y, 0.0f);
	glVertex3f(x + width, y + depth, 0.0f);
	glEnd();
}

void drawTable(void)
{
	Color color1 = { 0.396f, 0.208f, 0.059f };
	Color color2 = { 0.263f, 0.149f, 0.086f };
	//top
	drawQuad(-0.85f, -0.3f, 0.05f, (2 * 0.85f), color1, color2);
	//bottom
	drawQuad(-0.8f, -0.35f, 0.4f, (2 * 0.8f), color1, color2);
	//legs
	drawQuad(-0.75f, -0.75f, 0.05f, 0.1f, color1, color2);
	drawQuad(0.75f, -0.75f, 0.05f, -0.1f, color1, color2);
	//handles
	drawQuad(-0.65f, -0.37f, 0.05f, 0.1f, color1, color2);
	drawQuad(-0.65f, -0.52f, 0.05f, 0.1f, color1, color2);
	drawQuad(0.25f, -0.37f, 0.05f, -0.1f, color1, color2);
	drawQuad(0.25f, -0.52f, 0.05f, -0.1f, color1, color2);

	//internal divides
	drawLines(-0.4f, -0.35f, -0.4f, 0.0f, color2);
	drawLines(-0.8f, -0.5f, 0.0f, (2 * 0.8f), color2);
}

void drawItem1(void)
{
	Color color1 = { 0.36f, 0.36f, 0.36f };
	Color color2 = { 0.21f, 0.21f, 0.21f };
	//top
	drawQuad(0.64f, -0.12f, 0.04f, 0.2f, color1, color2);
	//bottom
	drawQuad(0.66f, -0.16f, 0.14f, 0.16f, color1, color2);
	//handle
	drawQuad(0.7f, -0.16f, 0.03f, 0.08f, color1, color2);
}

void drawItem2(void)
{
	Color brown1 = { 0.396f, 0.208f, 0.059f };
	Color brown2 = { 0.263f, 0.149f, 0.086f };
	Color blue1 = {0.776f, 0.894f, 0.933f};
	Color blue2 = { 0.870f, 0.937f, 0.960f };
	Color white = { 1.0f, 1.0f, 1.0f };

	//base
	drawQuad(0.5f, -0.26f, 0.04f, 0.1f, brown1, brown2);
	drawQuad(0.36f, -0.25f, 0.05f, 0.13f, brown1, brown2);

	//top
	//jar1
	drawQuad(0.51f, -0.14f, 0.12f, 0.08f, blue1, white);
	drawLines(0.51f, -0.14f, -0.12f, 0.0f, blue1);
	drawLines(0.51f, -0.14f, 0.0f, 0.08f, blue1);
	drawLines(0.59f, -0.14f, -0.12f, 0.0f, blue1);
	drawLines(0.52f, -0.15f, -0.11f, 0.0f, white);
	drawLines(0.52f, -0.15f, 0.0f, 0.06f, white);
	drawLines(0.58f, -0.15f, -0.11f, 0.0f, white);

	//jar2
	drawQuad(0.37f, -0.09f, 0.16f, 0.11f, blue1, white);
	drawLines(0.37f, -0.09f, -0.16f, 0.0f, blue1);
	drawLines(0.37f, -0.09f, 0.0f, 0.11f, blue1);
	drawLines(0.48f, -0.09f, -0.16f, 0.0f, blue1);
	drawLines(0.38f, -0.1f, -0.15f, 0.0f, white);
	drawLines(0.38f, -0.1f, 0.0f, 0.09f, white);
	drawLines(0.47f, -0.1f, -0.15f, 0.0f, white);
}

void display(void)
{
	//code
	glClear(GL_COLOR_BUFFER_BIT);

	drawTable();
	drawItem1();
	drawItem2();

	glutSwapBuffers();
}

void uninitialize(void)
{
	// code
}