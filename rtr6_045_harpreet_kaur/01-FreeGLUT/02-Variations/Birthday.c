#include<GL/freeglut.h>
#include<math.h>

#define PI 3.14
#define NUM_COLORS 13

float colors[NUM_COLORS][3] = {
    {1.0f, 0.0f, 0.0f},  // Red
    {0.0f, 1.0f, 0.0f},  // Green
    {0.0f, 0.0f, 1.0f},  // Blue
    {1.0f, 1.0f, 0.0f},  // Yellow
    {0.0f, 1.0f, 1.0f},  // Cyan
    {1.0f, 0.0f, 1.0f},  // Magenta
    {0.0f, 0.5f, 0.5f},  // Bluish green
    {1.0f, 1.0f, 1.0f},  // White
    {1.0f, 0.647f, 0.0f},  // Orange
    {0.5f, 0.0f, 0.5f},  // Purple
    {1.0f, 0.3f, 0.3f},  // Pink
    {0.6f, 0.3f, 0.0f},  // Brown
    {0.5f, 0.5f, 0.5f}   // Gray
};

char initials[13][3] = { "PV", "RM", "AW", "HB", "PS", "PI", "NI", "SJ", "VU", "HK", "PW", "RA", "YL" };

int displayedMen = 0;  
const int timerInterval = 500;  
float centerX = -1.0f;
float speed = 0.0005f;   
float targetX = -0.2f;

void addBackground() {
    glColor4f(1.0f, 0.8f, 0.86f, 0.5f);
    glBegin(GL_QUADS);
    glVertex3f(-1.0f, 1.0f, 0.0f);
    glVertex3f(1.0f, 1.0f, 0.0f);
    glVertex3f(1.0f, -1.0f, 0.0f);
    glVertex3f(-1.0f, -1.0f, 0.0f);
    glEnd();
}

void drawCircleCommon(float xVertex, float yVertex, float startRotate, float endRotate, float radius)
{
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(xVertex, yVertex);

    for (float angle = startRotate; angle <= endRotate; angle += 1.0f) {
        float x = xVertex + radius * cos(angle * PI / 180);
        float y = yVertex + radius * sin(angle * PI / 180);
        glVertex2f(x, y);
    }

    glEnd();
}

void drawBody(float centerX, float centerY, int index) {
    float radius = 0.07f;
    if (index == -1)
    {
        glColor3f(0.2f, 0.2f, 0.9f);
    }
    else 
    {
        glColor3f(colors[index][0], colors[index][1], colors[index][2]);
    }
    drawCircleCommon(centerX, centerY, 0.0f, 180.0f, radius);

    glColor3f(0.0f, 0.0f, 0.0f);
    glRasterPos2f(centerX - 0.02f, centerY + 0.02f);
    if (index != -1)
    {
        const char* text = initials[index];
            for (const char* t = text; *t != '\0'; ++t) {
                glutBitmapCharacter(GLUT_BITMAP_HELVETICA_10, *t);
            }
        }
        glFlush();
    }

void drawFace(float centerX, float centerY, int index) {
    float radius = 0.04f;
    if (index != -1)
    {
        glColor3f(0.0f, 0.0f, 0.0f);
    }
    else
    {
        glColor3f(1.0f, 0.87f, 0.77f);
    }
    drawCircleCommon(centerX, centerY, 0.0f, 360.0f, radius);

    if (index == -1)
    {
        glColor3f(0.0f, 0.0f, 0.0f);
        glBegin(GL_LINE_LOOP);

        for (float angle = 0.0f; angle < 360.0f; angle += 1.0f) {
            float x = centerX + radius * cos(angle * PI / 180);
            float y = centerY + radius * sin(angle * PI / 180);
            glVertex2f(x, y);
        }

        glEnd();
    }

    if (index == 8 || index == 9)
    {

        float newradius = 0.02f;
        float newcenterx1 = centerX + 0.05;
        float newcenterx2 = centerX - 0.05;
        float newcentery1 = centerY - 0.03;

        drawCircleCommon(newcenterx1, newcentery1, 0.0f, 360.f, newradius);
        drawCircleCommon(newcenterx2, newcentery1, 0.0f, 360.f, newradius);
    }
}

void drawMan(float centerX, float centerY, int id) {
    drawFace(centerX, centerY, id);
    drawBody(centerX, centerY - 0.11f, id);
}

void drawCake() {
    //bottom layer with cream
    glColor3f(0.2431f, 0.1529f, 0.1373f);
    glBegin(GL_QUADS);
    glVertex3f(-0.15f, -0.2f, 0.0f);
    glVertex3f(0.15f, -0.2f, 0.0f);
    glVertex3f(0.15f, 0.0f, 0.0f);
    glVertex3f(-0.15f, 0.0f, 0.0f);
    glEnd();

    glColor3f(0.1f, 0.1f, 0.1f);
    glBegin(GL_QUADS);
    glVertex3f(-0.15f, -0.07f, 0.0f);
    glVertex3f(0.15f, -0.07f, 0.0f);
    glVertex3f(0.15f, 0.0f, 0.0f);
    glVertex3f(-0.15f, 0.0f, 0.0f);
    glEnd();

    glColor3f(0.2431f, 0.1529f, 0.1373f);
    glBegin(GL_QUADS);
    glVertex3f(-0.1f, 0.0f, 0.0f);
    glVertex3f(0.1f, 0.0f, 0.0f);
    glVertex3f(0.1f, 0.1f, 0.0f);
    glVertex3f(-0.1f, 0.1f, 0.0f);
    glEnd();

    float radius = 0.0375f;

    for (float f = -0.1125; f <= 0.15; f += 0.075)
    {
        glColor3f(0.1f, 0.1f, 0.1f);
        drawCircleCommon(f, -0.07f, 180.0f, 360.0f, radius);
    }

    //top layer with candle
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex3f(-0.005f, 0.1f, 0.0f);
    glVertex3f(0.005f, 0.1f, 0.0f);
    glVertex3f(0.005f, 0.2f, 0.0f);
    glVertex3f(-0.005f, 0.2f, 0.0f);
    glEnd();

    float newradius = 0.01f;
    glColor3f(1.0f, 1.0f, 0.0f);
    drawCircleCommon(0.0f, 0.22f, 0.0f, 360.0f, newradius);
}

void birthdayText() {
    glLineWidth(3.0f);
    
    //H
    glBegin(GL_LINES);
    glVertex2f(-0.9f, 0.5f);
    glVertex2f(-0.9f, 0.6f);
    glVertex2f(-0.9f, 0.55f);
    glVertex2f(-0.85f, 0.55f);
    glVertex2f(-0.85f, 0.5f);
    glVertex2f(-0.85f, 0.6f);
    glEnd();

    //A
    glBegin(GL_LINE_STRIP);
    glVertex2f(-0.8f, 0.55f);
    glVertex2f(-0.75f, 0.55f);
    glVertex2f(-0.75f, 0.5f);
    glVertex2f(-0.8f, 0.5f);
    glVertex2f(-0.8f, 0.525f);
    glVertex2f(-0.75f, 0.525f);
    glEnd();

    //P
    glBegin(GL_LINE_STRIP);
    glVertex2f(-0.7f, 0.45f);
    glVertex2f(-0.7f, 0.55f);
    glVertex2f(-0.675f, 0.56f);
    glVertex2f(-0.65f, 0.525f);
    glVertex2f(-0.675f, 0.49f);
    glVertex2f(-0.7f, 0.5f);
    glEnd();

    //P
    glBegin(GL_LINE_STRIP);
    glVertex2f(-0.6f, 0.45f);
    glVertex2f(-0.6f, 0.55f);
    glVertex2f(-0.575f, 0.56f);
    glVertex2f(-0.55f, 0.525f);
    glVertex2f(-0.575f, 0.49f);
    glVertex2f(-0.6f, 0.5f);
    glEnd();

    //Y
    glBegin(GL_LINE_STRIP);
    glVertex2f(-0.5f, 0.55f);
    glVertex2f(-0.49f, 0.5f);
    glVertex2f(-0.46f, 0.5f);
    glEnd();
    glBegin(GL_LINE_STRIP);
    glVertex2f(-0.45f, 0.55f);
    glVertex2f(-0.47f, 0.45f);
    glVertex2f(-0.49f, 0.45f);
    glEnd();

    //B
    glBegin(GL_LINE_STRIP);
    glVertex2f(-0.3f, 0.5f);
    glVertex2f(-0.3f, 0.6f);
    glVertex2f(-0.275f, 0.61f);
    glVertex2f(-0.25f, 0.575f);
    glVertex2f(-0.263f, 0.55f);
    glVertex2f(-0.25f, 0.525f);
    glVertex2f(-0.275f, 0.49f);
    glVertex2f(-0.3f, 0.5f);
    glEnd();
    glBegin(GL_LINES);
    glVertex2f(-0.263, 0.55);
    glVertex2f(-0.3, 0.55);
    glEnd();

    //'
    glBegin(GL_LINES);
    glVertex2f(-0.225f, 0.61f);
    glVertex2f(-0.226f, 0.59f);
    glEnd();

    //D
    glBegin(GL_LINES);
    glVertex2f(-0.15f, 0.6f);
    glVertex2f(-0.15f, 0.5f);
    glEnd();
    glBegin(GL_LINE_STRIP);
    glVertex2f(-0.15f, 0.55f);
    glVertex2f(-0.175f, 0.56f);
    glVertex2f(-0.2f, 0.525f);
    glVertex2f(-0.175f, 0.5f);
    glVertex2f(-0.15f, 0.51f);
    glEnd();

    //A
    glBegin(GL_LINE_STRIP);
    glVertex2f(-0.1f, 0.55f);
    glVertex2f(-0.05f, 0.55f);
    glVertex2f(-0.05f, 0.5f);
    glVertex2f(-0.1f, 0.5f);
    glVertex2f(-0.1f, 0.525f);
    glVertex2f(-0.05f, 0.525f);
    glEnd();

    //Y
    glBegin(GL_LINE_STRIP);
    glVertex2f(-0.0f, 0.55f);
    glVertex2f(0.01f, 0.5f);
    glVertex2f(0.04f, 0.5f);
    glEnd();
    glBegin(GL_LINE_STRIP);
    glVertex2f(0.05f, 0.55f);
    glVertex2f(0.03f, 0.45f);
    glVertex2f(0.01f, 0.45f);
    glEnd();
}

void updateManPosition(void) {
    if (centerX < targetX) {
        centerX += speed; 
        glutPostRedisplay(); 
    }
}

void display(void) {
    glClear(GL_COLOR_BUFFER_BIT);
    addBackground();

    int index = 0;

    for (float f = -0.6f; f <= 0.6f; f += 0.2f) {
        if (index >= displayedMen) break;  
        drawMan(f, -0.6f, index);
        index++;
    }

    for (float f = -0.5f; f <= 0.5f; f += 0.2f) {
        if (index >= displayedMen) break;  
        drawMan(f, -0.4f, index);
        index++;
    }

    drawCake();
    drawMan(centerX, 0.3f, -1);
    birthdayText();
    glutSwapBuffers();
}

void updateDisplayedMen(int value) {
    if (displayedMen < NUM_COLORS) {
        displayedMen++;  
        glutPostRedisplay();  
        glutTimerFunc(timerInterval, updateDisplayedMen, 0); 
    }
}

int initialize(void) {
    glClearColor(0.0f, 0.0f, 0.0f, 0.1f);
    return 0;
}

void resize(int width, int height) {
    glViewport(0, 0, width, height);
}

int main(int argc, char* argv[]) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 0);
    glutCreateWindow("Harpreet Kaur Sohal");

    initialize();

    glutReshapeFunc(resize);
    glutDisplayFunc(display);
    glutIdleFunc(updateManPosition);
    glutTimerFunc(timerInterval, updateDisplayedMen, 0);  
    glutMainLoop();

    return 0;
}
