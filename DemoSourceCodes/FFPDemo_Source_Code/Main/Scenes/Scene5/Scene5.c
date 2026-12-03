// win32 headers
#include<windows.h>
//other header
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
//opengl related headers
#include<gl/GL.h>
#include<gl/GLU.h>
//icon header
#include "Scene5.h"
#include "../../SceneManager.h"
//functions from library 
//getStockObject(), LoadCursor(), LoadIcon(), RegisterClassEx(), CreateWindow()
//UpdateWindow(), ShowWindow(), GetMessage(), DispatchMessage(), TranslateMessage(),
//PostQuitMessage(), DefWindowProc()

//opengl realted libraries
#pragma comment(lib,"opengl32.lib")
#pragma comment(lib, "GLU32.lib")

//macros
#define WIN_WIDTH 800
#define WIN_HEIGHT 600
#define TEXTURE_WIDTH 200
#define TEXTURE_HEIGHT 200
#define PI 3.145

// Global variable declarations
//opengl related variables
extern GLUquadric* quadric;
extern GLfloat showDreamBubble;

static float gbShowSceneFive = 1.0f;
static float gbShowSceneFiveEnd = 0.0f;
static BOOL gbShowSceneEnd = FALSE;

//texture related global variables
GLubyte blanketScene5[TEXTURE_HEIGHT][TEXTURE_WIDTH][4];
GLubyte skyScene5[TEXTURE_HEIGHT][TEXTURE_WIDTH][4];
GLubyte wallpaperScene5[TEXTURE_HEIGHT][TEXTURE_WIDTH][4];
GLuint textureBlanketScene5;
GLuint textureSkyScene5;
GLuint textureWallpaperScene5;

//Variables for lights
GLfloat lightPositionScene5[] = { -1.0f, 1.0f, 1.0f, 0.0f };
GLfloat lightDiffusedScene5[] = { 0.7f, 0.7f, 0.7f, 1.0f };
GLfloat lightAmbientScene5[] = { 0.3f, 0.3f, 0.3f, 1.0f };
GLfloat lightSpecularScene5[] = { 0.6f, 0.6f, 0.6f, 1.0f };

//stub functions
int InitScene5(void)
{
	//function declaration
	void makeBlanketTexture(void);
	void makeSkyTexture(void);
	void makeWallpaperTexture(void);
	void loadGeneratedTexture(
		void (*textureGenerator)(void),
		GLubyte * buffer,
		GLuint * textureID
	);

	//loadTexture
	loadGeneratedTexture(makeBlanketTexture,
		&blanketScene5[0][0][0],
		&textureBlanketScene5);
	loadGeneratedTexture(makeSkyTexture,
		&skyScene5[0][0][0],
		&textureSkyScene5);
	loadGeneratedTexture(makeWallpaperTexture,
		&wallpaperScene5[0][0][0],
		&textureWallpaperScene5);

	//enable texturing
	glEnable(GL_TEXTURE_2D);

	//light configuration
	glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
	glLightfv(GL_LIGHT0, GL_POSITION, lightPositionScene5);
	glLightfv(GL_LIGHT0, GL_DIFFUSE, lightDiffusedScene5);
	glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmbientScene5);
	glLightfv(GL_LIGHT0, GL_SPECULAR, lightSpecularScene5);

	glEnable(GL_LIGHTING);
	glEnable(GL_LIGHT0);
	glEnable(GL_COLOR_MATERIAL);
	glEnable(GL_NORMALIZE);

	//InitScene5 quadric
	quadric = gluNewQuadric();
	return 0;
}

static void loadGeneratedTexture(
	void (*textureGenerator)(void),
	GLubyte* buffer,
	GLuint* textureID
)
{
	//code
	textureGenerator();
	//Generate OpenGl texture object
	glGenTextures(1, textureID);

	//bind to the newly created empty structure object
	glBindTexture(GL_TEXTURE_2D, *textureID);

	//unpack the image in memory for faster loading
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

	//mipmapping functions
	//we are using nearest method because now we are generating texture using maths 
	// so we dont want to extract image related high pixel values
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, TEXTURE_WIDTH, TEXTURE_HEIGHT, 0, GL_RGBA, GL_UNSIGNED_BYTE, buffer);

	glBindTexture(GL_TEXTURE_2D, 0);
}

static void makeBlanketTexture(void)
{
	// Fill with pink background
	for (int y = 0; y < TEXTURE_HEIGHT; y++) {
		for (int x = 0; x < TEXTURE_WIDTH; x++) {
			blanketScene5[y][x][0] = 255; // R
			blanketScene5[y][x][1] = 192; // G
			blanketScene5[y][x][2] = 203; // B
		}
	}

	// Add random soft-colored dots (white, soft yellow, soft blue)
	for (int i = 0; i < 300; i++) {
		int cx = rand() % TEXTURE_WIDTH;
		int cy = rand() % TEXTURE_HEIGHT;
		int radius = 2 + rand() % 2; // smaller dots (2 or 3 radius)

		// Choose from three soft dot colors
		GLubyte r, g, b;
		int colorChoice = rand() % 3;
		switch (colorChoice) {
		case 0: // white
			r = 255; g = 255; b = 255;
			break;
		case 1: // soft yellow (light pastel yellow)
			r = 255; g = 255; b = 204;
			break;
		case 2: // soft blue (light skyScene5 blue)
			r = 173; g = 216; b = 230;
			break;
		}

		for (int y = -radius; y <= radius; y++) {
			for (int x = -radius; x <= radius; x++) {
				int dx = cx + x;
				int dy = cy + y;
				if (dx >= 0 && dx < TEXTURE_WIDTH && dy >= 0 && dy < TEXTURE_HEIGHT && x * x + y * y <= radius * radius) {
					blanketScene5[dy][dx][0] = r;
					blanketScene5[dy][dx][1] = g;
					blanketScene5[dy][dx][2] = b;
				}
			}
		}
	}

}

static void makeSkyTexture(void)
{
	//variable declaration
	int sunCx = 200;
	int sunCy = 80;
	int sunRadius = 25;

	//code
	//background gradient (skyScene5 blue to lighter blue)
	for (int y = 0; y < TEXTURE_HEIGHT; y++) {
		float t = (float)y / TEXTURE_HEIGHT;
		GLubyte r = (GLubyte)(135 + t * 50);  // light blue to white-ish
		GLubyte g = (GLubyte)(206 + t * 49);  // skyScene5 blue gradient
		GLubyte b = (GLubyte)(235 + t * 20);  // blue component
		for (int x = 0; x < TEXTURE_WIDTH; x++) {
			skyScene5[y][x][0] = r;
			skyScene5[y][x][1] = g;
			skyScene5[y][x][2] = b;
			skyScene5[y][x][3] = 255;
		}
	}

	//clouds
	for (int i = 0; i < 8; i++) {
		int cloudX = (rand() % (TEXTURE_WIDTH - 60)) + 30;
		int cloudY = (rand() % 180) + 20; // clouds in upper portion
		int cloudSize = (rand() % 15) + 10;

		// main cloud body
		for (int y = -cloudSize; y <= cloudSize; y++) {
			for (int x = -cloudSize * 2; x <= cloudSize * 2; x++) {
				int dx = cloudX + x;
				int dy = cloudY + y;
				if (dx >= 0 && dx < TEXTURE_WIDTH && dy >= 0 && dy < TEXTURE_HEIGHT) {
					float distSq = (x * x) / 4.0f + (y * y);
					if (distSq <= cloudSize * cloudSize) {
						// soft cloud edges
						float alpha = 1.0f - (distSq / (cloudSize * cloudSize));
						alpha = alpha * alpha; // smoother falloff

						GLubyte cloudR = 255;
						GLubyte cloudG = 255;
						GLubyte cloudB = 255;

						// blend with background
						skyScene5[dy][dx][0] = (GLubyte)(skyScene5[dy][dx][0] * (1 - alpha) + cloudR * alpha);
						skyScene5[dy][dx][1] = (GLubyte)(skyScene5[dy][dx][1] * (1 - alpha) + cloudG * alpha);
						skyScene5[dy][dx][2] = (GLubyte)(skyScene5[dy][dx][2] * (1 - alpha) + cloudB * alpha);
					}
				}
			}
		}

		// additional cloud puffs
		for (int j = 0; j < 3; j++) {
			int puffX = cloudX + (rand() % 40) - 20;
			int puffY = cloudY + (rand() % 20) - 10;
			int puffSize = (rand() % 8) + 5;

			for (int y = -puffSize; y <= puffSize; y++) {
				for (int x = -puffSize; x <= puffSize; x++) {
					int dx = puffX + x;
					int dy = puffY + y;
					if (dx >= 0 && dx < TEXTURE_WIDTH && dy >= 0 && dy < TEXTURE_HEIGHT) {
						float distSq = x * x + y * y;
						if (distSq <= puffSize * puffSize) {
							float alpha = 1.0f - (distSq / (puffSize * puffSize));
							alpha = alpha * alpha * 0.7f; // lighter puffs

							skyScene5[dy][dx][0] = (GLubyte)(skyScene5[dy][dx][0] * (1 - alpha) + 255 * alpha);
							skyScene5[dy][dx][1] = (GLubyte)(skyScene5[dy][dx][1] * (1 - alpha) + 255 * alpha);
							skyScene5[dy][dx][2] = (GLubyte)(skyScene5[dy][dx][2] * (1 - alpha) + 255 * alpha);
						}
					}
				}
			}
		}
	}

	//sun
	// sun glow (outer)
	for (int y = -sunRadius * 2; y <= sunRadius * 2; y++) {
		for (int x = -sunRadius * 2; x <= sunRadius * 2; x++) {
			int dx = sunCx + x;
			int dy = sunCy + y;
			if (dx >= 0 && dx < TEXTURE_WIDTH && dy >= 0 && dy < TEXTURE_HEIGHT) {
				float distSq = x * x + y * y;
				float glowRadius = sunRadius * 1.8f;
				if (distSq <= glowRadius * glowRadius && distSq > sunRadius * sunRadius) {
					float alpha = 1.0f - (distSq / (glowRadius * glowRadius));
					alpha = alpha * alpha * 0.3f; // soft glow

					GLubyte glowR = 255;
					GLubyte glowG = 245;
					GLubyte glowB = 200;

					skyScene5[dy][dx][0] = (GLubyte)(skyScene5[dy][dx][0] * (1 - alpha) + glowR * alpha);
					skyScene5[dy][dx][1] = (GLubyte)(skyScene5[dy][dx][1] * (1 - alpha) + glowG * alpha);
					skyScene5[dy][dx][2] = (GLubyte)(skyScene5[dy][dx][2] * (1 - alpha) + glowB * alpha);
				}
			}
		}
	}

	// sun body
	for (int y = -sunRadius; y <= sunRadius; y++) {
		for (int x = -sunRadius; x <= sunRadius; x++) {
			int dx = sunCx + x;
			int dy = sunCy + y;
			if (dx >= 0 && dx < TEXTURE_WIDTH && dy >= 0 && dy < TEXTURE_HEIGHT) {
				float distSq = x * x + y * y;
				if (distSq <= sunRadius * sunRadius) {
					// gradient from center to edge
					float t = distSq / (sunRadius * sunRadius);
					GLubyte sunR = (GLubyte)(255 - t * 15);
					GLubyte sunG = (GLubyte)(255 - t * 30);
					GLubyte sunB = (GLubyte)(100 + t * 50);

					skyScene5[dy][dx][0] = sunR;
					skyScene5[dy][dx][1] = sunG;
					skyScene5[dy][dx][2] = sunB;
					skyScene5[dy][dx][3] = 255;
				}
			}
		}
	}
}

static void makeWallpaperTexture(void)
{
	// Soft yellow background (1.0, 1.0, 0.6)
	for (int y = 0; y < TEXTURE_HEIGHT; y++) {
		for (int x = 0; x < TEXTURE_WIDTH; x++) {
			wallpaperScene5[y][x][0] = 255;
			wallpaperScene5[y][x][1] = 255;
			wallpaperScene5[y][x][2] = 153;
			wallpaperScene5[y][x][3] = 255;
		}
	}

	// Triangle tiling parameters
	int spacing = 25;    //distance between triangle centers
	int size = 2;       //triangle half-size

	for (int ty = spacing / 2; ty < TEXTURE_HEIGHT; ty += spacing) {
		for (int tx = spacing / 2; tx < TEXTURE_WIDTH; tx += spacing) {

			// Random pastel triangle color (with alpha)
			GLubyte r, g, b, a;
			int choice = rand() % 3;
			if (choice == 0) { r = 255; g = 182; b = 193; a = 200; }  //pastel pink, semi-transparent
			if (choice == 1) { r = 200; g = 200; b = 200; a = 220; }  //soft grey
			if (choice == 2) { r = 173; g = 216; b = 230; a = 200; }  //pastel blue

			// Alternate triangle direction (up/down)
			int flip = ((tx / spacing) + (ty / spacing)) % 2;

			// Draw triangle centered at (tx, ty)
			for (int y = -size; y <= size; y++) {
				int rowWidth = flip ? (size - abs(y)) : (size - y);
				if (rowWidth < 0) continue;
				for (int x = -rowWidth; x <= rowWidth; x++) {
					int dx = tx + x;
					int dy = ty + (flip ? y : y);
					if (dx >= 0 && dx < TEXTURE_WIDTH && dy >= 0 && dy < TEXTURE_HEIGHT) {
						wallpaperScene5[dy][dx][0] = r;
						wallpaperScene5[dy][dx][1] = g;
						wallpaperScene5[dy][dx][2] = b;
						wallpaperScene5[dy][dx][3] = a;
					}
				}
			}
		}
	}
}


void DisplayScene5(void)
{
	//code
	// function declarations
	void drawBackground(void);
	void drawBed(void);
	void drawMattress(void);
	void drawPillow(void);
	void drawFrame(void);
	void drawWindow(void);
	void drawToyBox(void);

	gluLookAt(-0.2f, 0.6f, 1.9f, 1.0f, 0.5f, -1.0f, 0.0f, 1.0f, 0.0f);

	//draw background walls/floors
	drawBackground();

	//draw props, window/frame
	//window
	drawWindow();
	//frame
	drawFrame();
	drawToyBox();

	drawBed();
	drawMattress();
	drawPillow();
	drawPillow();

	if (gbShowSceneFive >= 0.0f) {
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		glPushMatrix();
		glColor4f(1.0f, 1.0f, 1.0f, gbShowSceneFive);
		glBegin(GL_QUADS);
		glNormal3f(0.0f, 0.0f, 1.0f);
		glVertex3f(-1.5f, -1.5f, 1.5f);
		glVertex3f(1.5f, -1.5f, 1.5f);
		glVertex3f(1.5f, 1.5f, 1.5f);
		glVertex3f(-1.5f, 1.5f, 1.5f);
		glEnd();
		glPopMatrix();
		glDisable(GL_BLEND);
	}
	if (gbShowSceneEnd) {
		glPushMatrix();
		glLoadIdentity(); // Reset transformations

		// Position camera for 2D overlay
		glTranslatef(0.0f, 0.0f, -1.0f); 

		glDisable(GL_DEPTH_TEST);
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

		glColor4f(0.0f, 0.0f, 0.0f, gbShowSceneFiveEnd);

		glBegin(GL_QUADS);
		glVertex3f(-10.0f, -10.0f, 0.0f);  
		glVertex3f(10.0f, -10.0f, 0.0f);
		glVertex3f(10.0f, 10.0f, 0.0f);
		glVertex3f(-10.0f, 10.0f, 0.0f);
		glEnd();

		glDisable(GL_BLEND);
		glEnable(GL_DEPTH_TEST);
		glPopMatrix();
	}	
}

static void drawBackground(void) {
	glColor3f(1.0f, 1.0f, 1.0f);
	glBindTexture(GL_TEXTURE_2D, textureWallpaperScene5);
	glBegin(GL_QUADS);
	//front
	glNormal3f(0.0f, 0.0f, 1.0f);
	glTexCoord2f(0.0f, 1.0f);
	glVertex3f(-1.5f, 1.5f, -1.0f);
	glTexCoord2f(1.0f, 1.0f);
	glVertex3f(1.5f, 1.5f, -1.0f);
	glTexCoord2f(1.0f, 0.0f);
	glVertex3f(1.5f, 0.0f, -1.0f);
	glTexCoord2f(0.0f, 0.0f);
	glVertex3f(-1.5f, 0.0f, -1.0f);
	glEnd();
	glBindTexture(GL_TEXTURE_2D, 0);
	glBegin(GL_QUADS);
	glColor3f(0.8f, 0.8f, 0.8f);
	//floor
	glNormal3f(0.0f, 1.0f, 0.0f);
	glVertex3f(-1.5f, 0.0f, -1.0f);
	glVertex3f(1.5f, 0.0f, -1.0f);
	glVertex3f(1.5f, 0.0f, 1.5f);
	glVertex3f(-1.5f, 0.0f, 1.5f);
	//top
	glNormal3f(0.0f, -1.0f, 0.0f);
	glVertex3f(-1.5f, 1.5f, -1.0f);
	glVertex3f(1.5f, 1.5f, -1.0f);
	glVertex3f(1.5f, 1.5f, 1.0f);
	glVertex3f(-1.5f, 1.5f, 1.0f);
	glEnd();
	glBegin(GL_QUADS);
	glColor3f(0.68f, 0.85f, 0.90f);
	//side
	glNormal3f(-1.0f, 0.0f, 0.0f);
	glVertex3f(1.5f, 1.5f, -1.0f);
	glVertex3f(1.5f, 1.5f, 1.0f);
	glVertex3f(1.5f, 0.0f, 1.0f);
	glVertex3f(1.5f, 0.0f, -1.0f);
	glEnd();
	glBegin(GL_LINES);
	glLineWidth(5.0f);
	glColor3f(1.0f, 1.0f, 1.0f);
	glVertex3f(1.49f, 1.5f, 0.4f);
	glVertex3f(1.49f, 0.0f, 0.4f);
	glVertex3f(1.49f, 1.5f, 0.0f);
	glVertex3f(1.49f, 0.0f, 0.0f);
	glVertex3f(1.49f, 1.5f, -0.5f);
	glVertex3f(1.49f, 0.0f, -0.5f);
	glEnd();
}

static void drawToyBox(void) {
	glColor3f(0.65f, 0.50f, 0.39f);
	glEnable(GL_POLYGON_OFFSET_FILL);
	glPolygonOffset(0.1f, 0.1f);
	//box
	glBegin(GL_QUADS);
	//front
	glNormal3f(0.0f, 0.0f, 1.0f);
	glVertex3f(1.45f, 0.15f, 0.25f);
	glVertex3f(1.3f, 0.15f, 0.25f);
	glVertex3f(1.3f, 0.001f, 0.25f);
	glVertex3f(1.45f, 0.001f, 0.25f);
	//right
	glNormal3f(-1.0f, 0.0f, 0.0f);
	glVertex3f(1.45f, 0.15f, 0.25f);
	glVertex3f(1.45f, 0.15f, 0.1f);
	glVertex3f(1.45f, 0.001f, 0.1f);
	glVertex3f(1.45f, 0.001f, 0.25f);
	//left
	glNormal3f(1.0f, 0.0f, 0.0f);
	glVertex3f(1.3f, 0.15f, 0.25f);
	glVertex3f(1.3f, 0.15f, 0.1f);
	glVertex3f(1.3f, 0.001f, 0.1f);
	glVertex3f(1.3f, 0.001f, 0.25f);
	//back
	glNormal3f(0.0f, 0.0f, 1.0f);
	glVertex3f(1.45f, 0.15f, 0.1f);
	glVertex3f(1.3f, 0.15f, 0.1f);
	glVertex3f(1.3f, 0.001f, 0.1f);
	glVertex3f(1.45f, 0.001f, 0.1f);
	glEnd();

	//toys
	//ball
	glPushMatrix();
	glTranslatef(1.34f, 0.17f, 0.18f);
	glColor3f(1.0f, 0.0f, 0.0f);
	gluSphere(quadric, 0.04, 20, 20);
	glPopMatrix();

	//cone
	glPushMatrix();
	glTranslatef(1.4f, 0.15f, 0.23f);
	glRotatef(-75, 1, 0, 0);
	glColor3f(0.0f, 0.8f, 0.2f);
	gluCylinder(quadric, 0.03, 0.0, 0.08, 20, 20);
	glPopMatrix();

	//cylinder
	glPushMatrix();
	glTranslatef(1.33f, 0.13f, 0.12f);
	glRotatef(-75, 1, 0, 0);
	glRotatef(-25, 0, 1, 0);
	glColor3f(1.0f, 1.0f, 0.0f);
	gluCylinder(quadric, 0.01, 0.01, 0.12, 20, 20);
	glPopMatrix();

	// cube toy
	float c = 0.025f;
	glPushMatrix();
	glTranslatef(1.42f, 0.14f, 0.12f);
	glColor3f(0.0f, 0.4f, 1.0f);
	glBegin(GL_QUADS);
	// front
	glVertex3f(-c, -c, c); glVertex3f(c, -c, c);
	glVertex3f(c, c, c); glVertex3f(-c, c, c);
	// back
	glVertex3f(-c, -c, -c); glVertex3f(c, -c, -c);
	glVertex3f(c, c, -c); glVertex3f(-c, c, -c);
	// left
	glVertex3f(-c, -c, -c); glVertex3f(-c, -c, c);
	glVertex3f(-c, c, c); glVertex3f(-c, c, -c);
	// right
	glVertex3f(c, -c, -c); glVertex3f(c, -c, c);
	glVertex3f(c, c, c); glVertex3f(c, c, -c);
	// top
	glVertex3f(-c, c, c); glVertex3f(c, c, c);
	glVertex3f(c, c, -c); glVertex3f(-c, c, -c);
	// bottom
	glVertex3f(-c, -c, c); glVertex3f(c, -c, c);
	glVertex3f(c, -c, -c); glVertex3f(-c, -c, -c);
	glEnd();
	glPopMatrix();

	glDisable(GL_POLYGON_OFFSET_FILL);
}


static void drawFrame(void)
{
	//functions 
	void drawChildFace(float, float, float);
	void commonCircle(float, float, float, float, float, BOOL);

	//code
	glBegin(GL_LINE_STRIP);
	glLineWidth(3);
	glColor3f(0.0f, 0.0f, 0.0f);
	glVertex3f(1.46f, 0.9f, 0.15f);
	glVertex3f(1.48f, 1.0f, 0.0f);
	glVertex3f(1.46f, 0.9f, -0.15f);
	glEnd();
	glBegin(GL_QUADS);
	//front face
	glColor3f(1.0f, 1.0f, 0.6f);
	glNormal3f(-1.0f, 0.0f, 0.0f);
	glVertex3f(1.45f, 0.9f, 0.15f);
	glVertex3f(1.45f, 0.9f, -0.15f);
	glColor3f(1.0f, 0.8f, 0.6f);
	glVertex3f(1.45f, 0.75f, -0.15f);
	glVertex3f(1.45f, 0.75f, 0.15f);
	//top
	glColor3f(0.5f, 0.5f, 0.5f);
	glNormal3f(0.0f, 1.0f, 0.0f);
	glVertex3f(1.45f, 0.9f, 0.15f);
	glVertex3f(1.47f, 0.9f, 0.15f);
	glVertex3f(1.47f, 0.9f, -0.15f);
	glVertex3f(1.45f, 0.9f, -0.15f);
	//side
	glNormal3f(0.0f, 0.0f, 1.0f);
	glVertex3f(1.45f, 0.9f, 0.15f);
	glVertex3f(1.47f, 0.9f, 0.15f);
	glVertex3f(1.47f, 0.75f, 0.15f);
	glVertex3f(1.45f, 0.75f, 0.15f);
	glEnd();

	glPushMatrix();
	glTranslatef(1.44f, 0.83f, 0.0f);
	glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
	//dress
	glBegin(GL_QUADS);
	glColor3f(1.0f, 0.75f, 0.8f);
	glNormal3f(0.0f, 0.0f, -1.0f);
	glVertex3f(-0.05f, -0.05f, 0.0f);
	glVertex3f(0.05f, -0.05f, 0.0f);
	glVertex3f(0.1f, -0.08f, 0.0f);
	glVertex3f(-0.1f, -0.08f, 0.0f);
	glEnd();
	//face
	glNormal3f(0.0f, 0.0f, -1.0f);
	drawChildFace(0.0f, 0.0f, 0.05f);
	//eyes
	glPointSize(2.0f);
	glBegin(GL_POINTS);
	glColor3f(0.0f, 0.0f, 0.0f);
	glNormal3f(0.0f, 0.0f, -1.0f);
	glVertex3f(-0.02f, 0.0f, 0.0f);
	glVertex3f(0.02f, 0.0f, 0.0f);
	glEnd();
	//mouth
	glColor3f(1.0f, 0.0f, 0.0f);
	commonCircle(0.0f, -0.02f, 0.01f, 180.0f, -0.001f, FALSE);
	glPopMatrix();
}

static void drawWindow(void)
{
	//function
	void drawGoldenCircle(void);
	void drawCurtain(void);

	//code
	glBindTexture(GL_TEXTURE_2D, textureSkyScene5);
	glBegin(GL_QUADS);
	glNormal3f(0.0f, 0.0f, 1.0f);
	glTexCoord2f(0.0f, 1.0f);
	glVertex3f(0.3f, 1.0f, -0.9f);
	glTexCoord2f(1.0f, 1.0f);
	glVertex3f(1.2f, 1.0f, -0.9f);
	glTexCoord2f(1.0f, 0.0f);
	glVertex3f(1.2f, 0.6f, -0.9f);
	glTexCoord2f(0.0f, 0.0f);
	glVertex3f(0.3f, 0.6f, -0.9f);
	glEnd();
	glBindTexture(GL_TEXTURE_2D, 0);

	//curtain
	//rod
	glColor3f(0.36f, 0.25f, 0.20f);
	glBegin(GL_QUADS);
	glNormal3f(0.0f, 0.0f, 1.0f);
	glVertex3f(0.3f, 1.055f, -0.9f);
	glVertex3f(0.3f, 1.03f, -0.9f);
	glVertex3f(1.2f, 1.03f, -0.9f);
	glVertex3f(1.2f, 1.055f, -0.9f);
	glEnd();
	glPushMatrix();
	glTranslatef(0.26f, 1.04f, -0.9f);
	drawGoldenCircle();
	glPopMatrix();
	glPushMatrix();
	glTranslatef(1.24f, 1.04f, -0.9f);
	drawGoldenCircle();
	glPopMatrix();

	//curtain
	glPushMatrix();
	glTranslatef(0.3f, 1.06f, -0.85f);
	drawCurtain();
	glPopMatrix();
	glPushMatrix();
	glTranslatef(1.08f, 1.06f, -0.85f);
	drawCurtain();
	glPopMatrix();
}

static void drawCurtain(void)
{
	//code
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glColor4f(0.65f, 0.50f, 0.39f, 0.8f);
	glBegin(GL_QUADS);
	glNormal3f(0.0f, 0.0f, 1.0f);
	glVertex3f(0.0f, 0.0f, 0.0f);
	glVertex3f(0.03f, 0.0f, 0.0f);
	glVertex3f(0.02f, -0.5f, 0.0f);
	glVertex3f(-0.03f, -0.5f, 0.0f);
	glVertex3f(0.02f, -0.02f, 0.02f);
	glVertex3f(0.06f, -0.02f, 0.02f);
	glVertex3f(0.062f, -0.53f, 0.02f);
	glVertex3f(0.0f, -0.53f, 0.02f);
	glVertex3f(0.06f, 0.0f, 0.0f);
	glVertex3f(0.09f, 0.0f, 0.0f);
	glVertex3f(0.12f, -0.5f, 0.0f);
	glVertex3f(0.05f, -0.5f, 0.0f);
	glEnd();
	glBegin(GL_LINES);
	glColor3f(0.6f, 0.45f, 0.37f);
	glVertex3f(0.025f, -0.02f, 0.06f);
	glVertex3f(0.02f, -0.15f, 0.06f);
	glVertex3f(0.015f, -0.4f, 0.06f);
	glVertex3f(0.01f, -0.5f, 0.06f);
	glVertex3f(0.045f, -0.43f, 0.06f);
	glVertex3f(0.05f, -0.5f, 0.06f);
	glEnd();
	glDisable(GL_BLEND);
}

static void drawPillow(void)
{
	//function
	void commonCircleOutline(float, float, float, float, float);
	void drawDreamBubble(void);

	glBegin(GL_QUADS);
	glColor3f(0.85f, 0.90f, 1.0f);
	glNormal3f(0.0f, 1.0f, 0.0f);
	glVertex3f(1.35f, 0.26f, -0.3f);
	glVertex3f(1.35f, 0.26f, -0.65f);
	glVertex3f(1.15f, 0.26f, -0.65f);
	glVertex3f(1.15f, 0.26f, -0.3f);
	glNormal3f(0.0f, -0.4f, 0.8f);
	glVertex3f(1.35f, 0.262f, -0.3f);
	glVertex3f(1.35f, 0.25f, -0.25f);
	glVertex3f(1.1f, 0.25f, -0.25f);
	glVertex3f(1.15f, 0.26f, -0.3f);
	glNormal3f(-0.8f, -0.4f, 0.0f);
	glVertex3f(1.15f, 0.26f, -0.3f);
	glVertex3f(1.1f, 0.25f, -0.25f);
	glVertex3f(1.1f, 0.25f, -0.65f);
	glVertex3f(1.15f, 0.26f, -0.65f);
	glEnd();

	glPushMatrix();
	glTranslatef(1.2f, 0.27f, -0.5f);
	glRotatef(80.0f, 0.0f, 0.0f, -1.0f);
	glRotatef(90.0f, 0.0f, -1.0f, 0.0f);
	//dress
	glBegin(GL_QUADS);
	glColor3f(0.56f, 0.93f, 0.56f);
	glNormal3f(0.0f, 0.0f, 1.0f);
	glVertex3f(-0.07f, -0.08f, 0.05f);
	glVertex3f(0.05f, -0.08f, 0.0f);
	glVertex3f(0.05f, -0.25f, 0.0f);
	glVertex3f(-0.1f, -0.25f, 0.05f);
	glEnd();
	//face
	glNormal3f(0.0f, 0.0f, 1.0f);
	glColor3f(1.0f, 0.8f, 0.6f);
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	gluSphere(quadric, 0.08f, 30, 30);
	//hair
	glColor3f(0.0f, 0.0f, 0.0f);
	glNormal3f(0.0f, 0.0f, 1.0f);
	glPushMatrix();
	glTranslatef(0.0f, 0.08f, 0.03f);
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	gluSphere(quadric, 0.03f, 30, 30);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(0.06f, 0.065f, 0.03f);
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	gluSphere(quadric, 0.03f, 30, 30);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(0.12f, 0.03f, 0.02f);
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	gluSphere(quadric, 0.03f, 30, 30);
	glPopMatrix();
	//eyes
	glPushMatrix();
	glLineWidth(2);
	glColor3f(0.0f, 0.0f, 0.0f);
	glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
	commonCircleOutline(-0.05f, -0.01f, 0.01f, 180.0f, 0.08f);
	glLineWidth(1);
	glPopMatrix();
	//mouth
	glPushMatrix();
	glColor3f(0.0f, 0.0f, 0.0f);
	glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
	commonCircle(-0.07f, -0.075f, 0.015f, 360.0f, 0.08f, FALSE);
	glPopMatrix();
	glPopMatrix();

	glPushMatrix();
	glTranslatef(1.2f, 0.6f, -0.1f);
	drawDreamBubble();
	glPopMatrix();
}

static void drawDreamBubble(void)
{
	//code
	void commonCircle(float, float, float, float, float, BOOL);

	//code
	glColor3f(1.0f, 1.0f, 1.0f);
	glNormal3f(0.0f, 0.0f, 1.0f);
	if (showDreamBubble <= 4.0f) {
		commonCircle(-0.085f, -0.245f, 0.01f, 360.0f, 0.0f, FALSE);
	}
	if (showDreamBubble <= 3.0f) {
		commonCircle(-0.06f, -0.22f, 0.015f, 360.0f, 0.0f, FALSE);
	}
	if (showDreamBubble <= 2.0f) {
		commonCircle(-0.035f, -0.18f, 0.02f, 360.0f, 0.0f, FALSE);
	}
	if (showDreamBubble <= 1.0f) {
		commonCircle(0.0f, 0.0f, 0.05f, 360.0f, 0.0f, FALSE);
		commonCircle(0.08f, -0.005f, 0.05f, 360.0f, 0.0f, FALSE);
		commonCircle(0.15f, -0.03f, 0.05f, 360.0f, 0.0f, FALSE);
		commonCircle(0.12f, -0.08f, 0.05f, 360.0f, 0.0f, FALSE);
		commonCircle(0.03f, -0.04f, 0.05f, 360.0f, 0.0f, FALSE);
		commonCircle(-0.06f, -0.04f, 0.05f, 360.0f, 0.0f, FALSE);
		commonCircle(-0.04f, -0.1f, 0.05f, 360.0f, 0.0f, FALSE);
		commonCircle(0.04f, -0.1f, 0.05f, 360.0f, 0.0f, FALSE);
	}
}

static void drawMattress(void)
{
	//function
	void commonCircle(float, float, float, float, float, BOOL);

	glBegin(GL_QUADS);
	//top
	glColor3f(1.0f, 1.0f, 1.0f);
	glNormal3f(0.0f, 1.0f, 0.0f);
	glVertex3f(1.35f, 0.25f, -1.0f);
	glVertex3f(1.35f, 0.25f, -0.05f);
	glVertex3f(0.2f, 0.25f, -0.05f);
	glVertex3f(0.2f, 0.25f, -1.0f);

	//front
	glNormal3f(0.0f, 0.0f, 1.0f);
	glVertex3f(1.35f, 0.25f, -0.05f);
	glVertex3f(1.35f, 0.2f, -0.05f);
	glVertex3f(0.2f, 0.2f, -0.05f);
	glVertex3f(0.2f, 0.25f, -0.05f);
	glEnd();

	glEnable(GL_POLYGON_OFFSET_FILL);
	glPolygonOffset(0.1f, 0.1f);
	glBindTexture(GL_TEXTURE_2D, textureBlanketScene5);
	glBegin(GL_POLYGON);
	//blanketScene5	
	glNormal3f(-0.2f, 0.4f, -0.2f);
	glTexCoord2f(1.0f, 0.0f); glVertex3f(1.1f, 0.25f, -1.0f);
	glTexCoord2f(0.8f, 0.5f); glVertex3f(0.8f, 0.36f, -0.5f);
	glTexCoord2f(0.5f, 0.7f); glVertex3f(0.4f, 0.36f, -0.35f);
	glTexCoord2f(0.2f, 0.6f); glVertex3f(0.2f, 0.326f, -0.35f);
	glTexCoord2f(0.2f, 0.0f); glVertex3f(0.2f, 0.255f, -1.0f);
	glEnd();
	glBegin(GL_TRIANGLES);
	glNormal3f(0.0f, 1.0f, 0.0f);
	glTexCoord2f(1.0f, 0.0f); glVertex3f(0.8f, 0.362f, -0.49f);
	glTexCoord2f(0.5f, 0.0f); glVertex3f(0.4f, 0.362f, -0.34f);
	glTexCoord2f(0.75f, 1.0f); glVertex3f(0.8f, 0.362f, -0.2f);
	glEnd();
	glBegin(GL_POLYGON);
	glNormal3f(-0.2f, 0.4f, 0.2f);
	glTexCoord2f(1.0f, 0.0f); glVertex3f(1.02f, 0.255f, 0.0f);
	glTexCoord2f(0.8f, 0.5f); glVertex3f(0.8f, 0.362f, -0.2f);
	glTexCoord2f(0.5f, 0.7f); glVertex3f(0.4f, 0.362f, -0.34f);
	glTexCoord2f(0.2f, 0.6f); glVertex3f(0.2f, 0.326f, -0.34f);
	glTexCoord2f(0.2f, 0.0f); glVertex3f(0.2f, 0.255f, 0.0f);
	glEnd();
	glBegin(GL_POLYGON);
	glNormal3f(0.0f, 0.0f, 0.1f);
	glTexCoord2f(1.0f, 1.0f); glVertex3f(1.02f, 0.255f, 0.0f);
	glTexCoord2f(1.0f, 0.0f); glVertex3f(1.02f, 0.15f, 0.0f);
	glTexCoord2f(0.0f, 0.0f); glVertex3f(0.22f, 0.15f, 0.0f);
	glTexCoord2f(0.0f, 1.0f); glVertex3f(0.19f, 0.255f, 0.0f);
	glEnd();
	commonCircle(0.92f, 0.15f, 0.1f, 360.0f, 0.0f, TRUE);
	commonCircle(0.72f, 0.15f, 0.1f, 360.0f, 0.0f, TRUE);
	commonCircle(0.52f, 0.15f, 0.1f, 360.0f, 0.0f, TRUE);
	commonCircle(0.32f, 0.15f, 0.1f, 360.0f, 0.0f, TRUE);
	glBindTexture(GL_TEXTURE_2D, 0);
	glDisable(GL_POLYGON_OFFSET_FILL);
}

static void drawBed(void)
{
	//function
	void drawBedEdge(void);

	glBegin(GL_QUADS);
	//bed
	//right plyboard
	glColor3f(0.65f, 0.50f, 0.39f);
	glNormal3f(-1.0f, 0.0f, 0.0f);
	glVertex3f(1.4f, 0.5f, -1.0f);
	glVertex3f(1.4f, 0.5f, 0.0f);
	glColor3f(0.36f, 0.25f, 0.20f);
	glVertex3f(1.4f, 0.0f, 0.0f);
	glVertex3f(1.4f, 0.0f, -1.0f);
	//front plyboard
	glColor3f(0.65f, 0.50f, 0.39f);
	glNormal3f(0.0f, 0.0f, 1.0f);
	glVertex3f(1.4f, 0.2f, -0.03f);
	glVertex3f(0.2f, 0.2f, -0.03f);
	glColor3f(0.36f, 0.25f, 0.20f);
	glVertex3f(0.2f, 0.0f, -0.03f);
	glVertex3f(1.4f, 0.0f, -0.03f);
	glEnd();

	//sticks
	glPushMatrix();
	glTranslatef(1.375f, 0.25f, -0.975f);
	drawBedEdge();
	glPopMatrix();
	glPushMatrix();
	glTranslatef(1.375f, 0.25f, -0.025f);
	drawBedEdge();
	glPopMatrix();

	glBegin(GL_QUADS);
	//left plyboard
	glColor3f(0.65f, 0.50f, 0.39f);
	glNormal3f(-1.0f, 0.0f, 0.0f);
	glVertex3f(0.17f, 0.5f, -1.0f);
	glVertex3f(0.17f, 0.5f, 0.0f);
	glColor3f(0.36f, 0.25f, 0.20f);
	glVertex3f(0.17f, 0.0f, 0.0f);
	glVertex3f(0.17f, 0.0f, -1.0f);
	glEnd();

	//sticks
	glPushMatrix();
	glTranslatef(0.175f, 0.25f, -0.025f);
	drawBedEdge();
	glPopMatrix();
	glPushMatrix();
	glTranslatef(0.175f, 0.25f, -0.975f);
	drawBedEdge();
	glPopMatrix();
}

static void drawBedEdge(void)
{
	//function
	void drawGoldenCircle(void);

	glBegin(GL_QUADS);
	glColor3f(0.36f, 0.25f, 0.20f);
	//front
	glNormal3f(0.0f, 0.0f, 1.0f);
	glVertex3f(0.025f, 0.25f, 0.025f);
	glVertex3f(-0.025f, 0.25f, 0.025f);
	glVertex3f(-0.025f, -0.25f, 0.025f);
	glVertex3f(0.025f, -0.25f, 0.025f);
	//left
	glNormal3f(-1.0f, 0.0f, 0.0f);
	glVertex3f(-0.025f, 0.25f, 0.025f);
	glVertex3f(-0.025f, 0.25f, -0.025f);
	glVertex3f(-0.025f, -0.25f, -0.025f);
	glVertex3f(-0.025f, -0.25f, 0.025f);
	glEnd();

	glPushMatrix();
	glTranslatef(0.0f, 0.29f, 0.0f);
	drawGoldenCircle();
	glPopMatrix();
}

static void drawGoldenCircle(void)
{
	glColor3f(1.0f, 0.84f, 0.0f);
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	gluSphere(quadric, 0.04f, 30, 30);
}

static void drawChildFace(float centerX, float centerY, float radius)
{
	//function declaration
	void commonCircle(float, float, float, float, float, BOOL);

	//face	
	glColor3f(1.0f, 0.8f, 0.6f);
	commonCircle(centerX, centerY, radius, 360.0f, 0.0f, FALSE);

	///hair
	glColor3f(0.0f, 0.0f, 0.0f);
	float hairRadius = radius / 2.7f;
	commonCircle(centerX, centerY + hairRadius * 2, hairRadius, 360.0f, -0.001f, FALSE);
	commonCircle(centerX + hairRadius + 0.017f, centerY + hairRadius + 0.01f, hairRadius, 360.0f, -0.001f, FALSE);
	commonCircle(centerX - hairRadius - 0.017f, centerY + hairRadius + 0.01f, hairRadius, 360.0f, -0.001f, FALSE);
	commonCircle(centerX - hairRadius - 0.037f, centerY + hairRadius + 0.02f, hairRadius, 360.0f, -0.001f, FALSE);
	commonCircle(centerX + hairRadius + 0.037f, centerY + hairRadius + 0.02f, hairRadius, 360.0f, -0.001f, FALSE);
}

static void commonCircle(float centerX, float centerY, float radius, float maxAngle, float zIndex, BOOL applyTexture)
{
	glBegin(GL_TRIANGLE_FAN);
	if (applyTexture) {
		glTexCoord2f(centerX, centerY);
	}
	glVertex3f(centerX, centerY, zIndex);

	for (float angle = 0.0f; angle >= -maxAngle; angle -= 1.0f) {
		float x = centerX + radius * cos(angle * PI / 180);
		float y = centerY + radius * sin(angle * PI / 180);

		if (applyTexture) {
			float s = 0.5f + 0.5f * cos(angle * PI / 180);
			float t = 0.5f + 0.5f * sin(angle * PI / 180);

			glTexCoord2f(s, t);
		}
		glVertex3f(x, y, zIndex);
	}
	glEnd();
}

static void commonCircleOutline(float centerX, float centerY, float radius, float maxAngle, float zIndex)
{
	glBegin(GL_LINE_STRIP);

	for (float angle = 0.0f; angle >= -maxAngle; angle -= 1.0f) {
		float x = centerX + radius * cos(angle * PI / 180);
		float y = centerY + radius * sin(angle * PI / 180);
		glVertex3f(x, y, zIndex);
	}

	glEnd();
}

void UpdateScene5(void)
{
	//code
	float speed = 0.01f;
	float transitionSpeed = 0.0005f;
	DWORD elapsedTime = GetCurrentSceneElapsedTime(); 

	if (gbShowSceneFive > 0.0f) {
		gbShowSceneFive -= transitionSpeed;
		if (gbShowSceneFive < 0.0f)
			gbShowSceneFive = 0.0f;
	}
	if (elapsedTime > 3000) {
		if (showDreamBubble <= 5.0f) showDreamBubble += speed;
	}
	if (elapsedTime > 7000 ) {
		gbShowSceneEnd = TRUE;
	}
	if (gbShowSceneFiveEnd < 1.0f && elapsedTime > 7000) {
		gbShowSceneFiveEnd += transitionSpeed;
		if (gbShowSceneFiveEnd > 1.0f)
			gbShowSceneFiveEnd = 1.0f;
	}
}

void CleanupScene5(void)
{
	//clear textures
	if (textureBlanketScene5) {
		glDeleteTextures(1, &textureBlanketScene5);
		textureBlanketScene5 = 0;
	}
	if (textureSkyScene5) {
		glDeleteTextures(1, &textureSkyScene5);
		textureSkyScene5 = 0;
	}
}

