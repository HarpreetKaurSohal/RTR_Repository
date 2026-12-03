#include <GL/glut.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <windows.h> // For getting screen resolution

#define PI 3.14159265358979323846f

// Global variables for screen dimensions
int screenWidth;
int screenHeight;
float aspectRatio;

// Function to get screen resolution
void getScreenResolution() {
    RECT desktop;
    const HWND hDesktop = GetDesktopWindow();
    GetWindowRect(hDesktop, &desktop);
    screenWidth = desktop.right;
    screenHeight = desktop.bottom;
}

// Function to render text
void renderText(float x, float y, const char* text) {
    glRasterPos2f(x, y);
    for (int i = 0; i < strlen(text); i++) {
        glutBitmapCharacter(GLUT_BITMAP_8_BY_13, text[i]);
    }
}

void drawCircle(float centerX, float centerY) {
    float radius = 0.05f; float degree;
    glBegin(GL_TRIANGLE_FAN);
    glColor3f(1.0f, 1.0f, 1.0f); // Setting color to red with transparency 
    glVertex3f(centerX, centerY, 0.0f);
    for (degree = 0.0f; degree <= 360.0f; degree++)
    {
        glVertex3f(centerX + radius * cos(degree * PI / 180), centerY + radius * sin(degree * PI / 180), 0.0f);
    } glEnd();

    glLineWidth(2.0f);
    glBegin(GL_LINE_LOOP);
    glColor3f(0.0f, 0.0f, 1.0f); // Blue color
    for (float degree = 0.0f; degree < 360.0f; degree++) {
        glVertex3f(centerX + radius * cos(degree * PI / 180),
            centerY + radius * sin(degree * PI / 180),
            0.0f);
    }
    glEnd();
}

void drawAshokChakra(float centerX, float centerY) {
    float radius = 0.04f;
    int numberOfSpokes = 24;

    // Draw the circle
    drawCircle(centerX, centerY);

    // Draw the spokes
    glColor3f(0.0f, 0.0f, 1.0f); // blue color for spokes
    glLineWidth(1.0f);
    glBegin(GL_LINES);
    for (int i = 0; i < numberOfSpokes; i++) {
        float angle = i * (360.0f / numberOfSpokes) * PI / 180.0f;
        float x1 = centerX;
        float y1 = centerY;
        float x2 = centerX + radius * cos(angle);
        float y2 = centerY + radius * sin(angle);

        glVertex3f(x1, y1, 0.0f); // Center point
        glVertex3f(x2, y2, 0.0f); // Outer point on the circle
    }
    glEnd();
}

void drawFlag() {
    glColor3f(1.0f, 0.647f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(0.0f, 0.8f);  // Top-left
    glVertex2f(0.0f, 0.7f);  // Bottom-left
    glVertex2f(0.6f, 0.7f);  // Bottom-right
    glVertex2f(0.6f, 0.8f);  // Top-right
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(0.0f, 0.7f);  // Top-left
    glVertex2f(0.0f, 0.6f);  // Bottom-left
    glVertex2f(0.6f, 0.6f);  // Bottom-right
    glVertex2f(0.6f, 0.7f);  // Top-right
    glEnd();

    glColor3f(0.0f, 0.502f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(0.0f, 0.6f);  // Top-left
    glVertex2f(0.0f, 0.5f);  // Bottom-left
    glVertex2f(0.6f, 0.5f);  // Bottom-right
    glVertex2f(0.6f, 0.6f);  // Top-right
    glEnd();

    glColor3f(0.0f, 0.0f, 0.502f);  // Indigo color
    glPointSize(2.0f);
    glBegin(GL_POINTS);
    glVertex2f(0.3f, 0.65f);
    glEnd();
}

void drawPole() {
    // Save the current line width
    GLfloat currentLineWidth[1];
    glGetFloatv(GL_LINE_WIDTH, currentLineWidth);  // Store the current line width

    // Set the line width for the pole
    glLineWidth(5.0);  // Adjust to desired thickness for the pole

    // Set the color to brown (RGB values with alpha for transparency)
    glColor4f(0.65f, 0.16f, 0.16f, 1.0f);  // Brown color with alpha transparency

    // Draw the flag pole line
    glBegin(GL_LINES);
    glVertex2f(0.0f, 0.1f);  // Start point (x = 0, y = 0.2)
    glVertex2f(0.0f, 0.8f);  // End point (x = 0, y = 0.8)
    glEnd();

    // Restore the previous line width
    glLineWidth(currentLineWidth[0]);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // Draw components
    drawFlag();
    drawAshokChakra(0.3f, 0.65f);
    drawPole();

    glutSwapBuffers();
}

void reshape(int w, int h) {
    aspectRatio = (float)w / (float)h;

    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    // Maintain aspect ratio
    if (w <= h) {
        gluOrtho2D(-1.0, 1.0, -1.0 / aspectRatio, 1.0 / aspectRatio);
    }
    else {
        gluOrtho2D(-1.0 * aspectRatio, 1.0 * aspectRatio, -1.0, 1.0);
    }

    glMatrixMode(GL_MODELVIEW);
}

void initialize() {
    glEnable(GL_BLEND); //for transparancy
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); //for transparancy
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f); // White background
    glPointSize(5.0);  // Make points more visible
}

int main(int argc, char** argv) {
    // Get screen resolution before creating window
    getScreenResolution();

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);

    // Create window with screen dimensions
    glutInitWindowSize(screenWidth, screenHeight);
    glutInitWindowPosition(0, 0); // Start at top-left corner

    // Create window
    glutCreateWindow("Harpreet Kaur Sohal");

    // Make it full screen
    //glutFullScreen();

    initialize();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMainLoop();
    return 0;
}

// Compile with:
// cl.exe /c /EHsc /I C:\freeglut\include coordinate_system.c
// link.exe coordinate_system.obj /LIBPATH:C:\freeglut\lib\x64 /SUBSYSTEM:CONSOLE