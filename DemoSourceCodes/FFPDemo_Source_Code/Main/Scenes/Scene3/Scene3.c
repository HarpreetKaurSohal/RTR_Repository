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
#include "Scene3.h"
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
#define TEXTURE_WIDTH  200
#define TEXTURE_HEIGHT 200
#define PI 3.14159265f

// Global variable declarations
//opengl related variables
extern GLUquadric* quadric;

static float gbShowSceneThree = 1.0f;
static BOOL gbShowSceneEnd = FALSE;

//camera movements
float gbCameraX_Scene3 = 0.0f;        // X
float gbCameraY_Scene3 = -0.2f;       // Y   
float gbCameraZ_Scene3 = 0.5f;        // Z 
float gbLookAtX_Scene3 = 0.0f;        // Look-at X target
float gbLookAtY_Scene3 = -0.19f;      // Look-at Y target
float gbLookAtZ_Scene3 = 0.05f;        // Look-at Z target

// Camera animation states
typedef enum {
	CAMERA_IDLE = 0,           // 0-2s: Static view
	CAMERA_ZOOM_IN,				//2-6s: Move forward
	CAMERA_ZOOM_OUT,           // 6-9s: Move back to initial
	CAMERA_PAN_RIGHT,          // 9-11s: Move to right
	CAMERA_FINAL_ZOOM,			//11-15s: Move forward
} CameraState_Scene3;

CameraState_Scene3 gCameraState_Scene3 = CAMERA_IDLE;

//texture related
GLubyte biscuitScene3[TEXTURE_HEIGHT][TEXTURE_WIDTH][4];
GLubyte candyCaneScene3[TEXTURE_HEIGHT][TEXTURE_WIDTH][4];
GLubyte sprinkleTextureScene3[TEXTURE_HEIGHT][TEXTURE_WIDTH][4];
GLubyte candyTexture1Scene3[TEXTURE_HEIGHT][TEXTURE_WIDTH][4];
GLubyte candyTexture2Scene3[TEXTURE_HEIGHT][TEXTURE_WIDTH][4];
GLuint textureBiscuitScene3;
GLuint textureCandyCaneScene3;
GLuint textureSprinkleScene3;
GLuint textureCandy1Scene3;
GLuint textureCandy2Scene3;

//Variables for lights
GLfloat lightPositionScene3[] = { 0.0f, 0.0f, 1.0f, 0.0f };
GLfloat lightDiffusedScene3[] = { 1.0f, 1.0f, 1.0f, 1.0f };
GLfloat lightAmbientScene3[] = { 0.5f, 0.5f, 0.5f, 1.0f };
GLfloat lightSpecularScene3[] = { 0.6f, 0.6f, 0.6f, 1.0f };

// For smooth glowing
GLfloat emissionStrengthScene3 = 0.0f;
BOOL increasingScene3 = TRUE;

//Variables for lights-christmas lights
GLfloat lightAmbientBulbsScene3[] = { 0.05f, 0.05f, 0.03f, 1.0f };
GLfloat lightDiffusedBulbsScene3[] = { 0.2f, 0.2f, 0.1f, 1.0f };
GLfloat lightSpecularBulbsScene3[] = { 0.0f, 0.0f, 0.0f, 1.0f };
GLfloat lightPositionBulbsScene3[] = { 0.0f, 2.0f, 1.0f, 1.0f };

GLfloat materialDiffusedScene3[] = { 0.8f, 0.5f, 0.3f, 1.0f };
GLfloat materialSpecularScene3[] = { 1.0f, 1.0f, 1.0f, 1.0f };
GLfloat materialShininessScene3[] = { 50.0f };

//Rotation angles
GLfloat angleTelephone = 0.0f;
int rotationFlag = 0;
int rotationPauseFlag = 0;
float pauseCounter = 0;
int isPaused = 0;

int InitScene3(void)
{
	//function declaration
	void makeBiscuitTexture(void);
	void makeCandyCaneTexture(void);
	void makeSprinkleTexture(void);
	void makeCandyTexture1(void);
	void makeCandyTexture2(void);
	void loadGeneratedTexture(
		void (*textureGenerator)(void),
		GLubyte * buffer,
		GLuint * textureID
	);

	loadGeneratedTexture(makeBiscuitTexture,
		&biscuitScene3[0][0][0],
		&textureBiscuitScene3);
	loadGeneratedTexture(makeCandyCaneTexture,
		&candyCaneScene3[0][0][0],
		&textureCandyCaneScene3);
	loadGeneratedTexture(makeSprinkleTexture,
		&sprinkleTextureScene3[0][0][0],
		&textureSprinkleScene3);
	loadGeneratedTexture(makeCandyTexture1,
		&candyTexture1Scene3[0][0][0],
		&textureCandy1Scene3);
	loadGeneratedTexture(makeCandyTexture2,
		&candyTexture2Scene3[0][0][0],
		&textureCandy2Scene3);

	glEnable(GL_TEXTURE_2D);

	//light configuration
	glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
	glLightfv(GL_LIGHT0, GL_POSITION, lightPositionScene3);
	glLightfv(GL_LIGHT0, GL_DIFFUSE, lightDiffusedScene3);
	glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmbientScene3);
	glLightfv(GL_LIGHT0, GL_SPECULAR, lightSpecularScene3);

	//light configuration for christmas lights
	glLightfv(GL_LIGHT1, GL_AMBIENT, lightAmbientBulbsScene3);
	glLightfv(GL_LIGHT1, GL_DIFFUSE, lightDiffusedBulbsScene3);
	glLightfv(GL_LIGHT1, GL_SPECULAR, lightSpecularBulbsScene3);
	glLightfv(GL_LIGHT1, GL_POSITION, lightPositionBulbsScene3);
	glLightf(GL_LIGHT1, GL_CONSTANT_ATTENUATION, 1.0f);   // base brightness
	glLightf(GL_LIGHT1, GL_LINEAR_ATTENUATION, 0.2f);     // fades gently with distance
	glLightf(GL_LIGHT1, GL_QUADRATIC_ATTENUATION, 0.01f);

	glEnable(GL_LIGHTING);
	glEnable(GL_LIGHT0);
	glEnable(GL_LIGHT1);
	glEnable(GL_COLOR_MATERIAL);
	glEnable(GL_NORMALIZE);

	//InitScene3 quadric
	quadric = gluNewQuadric();
	gluQuadricNormals(quadric, GLU_SMOOTH);
	gluQuadricTexture(quadric, GL_TRUE);

	//initialize camera positions
	gbCameraX_Scene3 = 0.0f;
	gbCameraY_Scene3 = -0.2f;
	gbCameraZ_Scene3 = 0.5f;
	gbLookAtX_Scene3 = 0.0f;
	gbLookAtY_Scene3= -0.19f;
	gbLookAtZ_Scene3 = 0.05f;
	gCameraState_Scene3 = CAMERA_IDLE;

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

static void makeBiscuitTexture(void)
{
	for (int y = 0; y < TEXTURE_HEIGHT; y++) {
		for (int x = 0; x < TEXTURE_WIDTH; x++) {
			// Distance from edge (for square edge browning)
			int minDistX = x < TEXTURE_WIDTH / 2 ? x : (TEXTURE_WIDTH - 1 - x);
			int minDistY = y < TEXTURE_HEIGHT / 2 ? y : (TEXTURE_HEIGHT - 1 - y);
			int edgeDist = minDistX < minDistY ? minDistX : minDistY;
			float edgeFactor = (float)edgeDist / (TEXTURE_WIDTH / 2);
			edgeFactor = powf(edgeFactor, 1.5f);  // emphasize corners a bit

			// Base color: light golden brown
			GLubyte baseR = 235;
			GLubyte baseG = 205;
			GLubyte baseB = 160;

			// Edge darkening
			float darken = 0.9f + 0.1f * edgeFactor;

			// Add noise
			int noise = rand() % 16 - 8;  // +/- 8 variation

			GLubyte r = (GLubyte)fminf(255, fmaxf(0, baseR * darken + noise));
			GLubyte g = (GLubyte)fminf(255, fmaxf(0, baseG * darken + noise));
			GLubyte b = (GLubyte)fminf(255, fmaxf(0, baseB * darken + noise));

			// Add random dark pore spots
			if (rand() % 2000 < 3) {
				r = (GLubyte)fmaxf(0, r - 50);
				g = (GLubyte)fmaxf(0, g - 50);
				b = (GLubyte)fmaxf(0, b - 50);
			}

			biscuitScene3[y][x][0] = r;
			biscuitScene3[y][x][1] = g;
			biscuitScene3[y][x][2] = b;
		}
	}
}

void makeCandyCaneTexture() {
	for (int y = 0; y < TEXTURE_HEIGHT; y++) {
		for (int x = 0; x < TEXTURE_WIDTH; x++) {
			// Diagonal coordinate
			int diag = (x + y) % 64;

			// Red and white stripe logic (mimicking candy cane pattern)
			BOOL isRed =
				(diag >= 0 && diag < 24) ||
				(diag >= 28 && diag < 32) ||  // small red
				(diag >= 36 && diag < 60);    // another red band

			if (isRed) {
				candyCaneScene3[y][x][0] = 255;   // R
				candyCaneScene3[y][x][1] = 0;     // G
				candyCaneScene3[y][x][2] = 0;     // B
			}
			else {
				candyCaneScene3[y][x][0] = 255;   
				candyCaneScene3[y][x][1] = 255;
				candyCaneScene3[y][x][2] = 255;
			}

			candyCaneScene3[y][x][3] = 255; 
		}
	}
}

static void makeSprinkleTexture(void) {
	// Background: gradient pink
	for (int y = 0; y < TEXTURE_HEIGHT; y++) {
		GLubyte r = (GLubyte)(255); // soft pink gradient
		GLubyte g = (GLubyte)(192);
		GLubyte b = (GLubyte)(217);

		for (int x = 0; x < TEXTURE_WIDTH; x++) {
			sprinkleTextureScene3[y][x][0] = r;
			sprinkleTextureScene3[y][x][1] = g;
			sprinkleTextureScene3[y][x][2] = b;
			sprinkleTextureScene3[y][x][3] = 255;
		}
	}

	// Sprinkles: draw small rounded rectangles in random colors
	for (int i = 0; i < 100; i++) {
		int cx = rand() % 256;
		int cy = rand() % 256;
		int length = 6 + rand() % 4;
		int width = 2 + rand() % 2;
		float angle = ((float)(rand() % 360)) * 3.14f / 180.0f;

		//Choose random pastel color (yellow, pink, purple)
		GLubyte color[3];
		switch (rand() % 3) {
		case 0: color[0] = 255; color[1] = 230; color[2] = 90; break;     //yellow
		case 1: color[0] = 255; color[1] = 150; color[2] = 200; break;    //pink
		case 2: color[0] = 190; color[1] = 140; color[2] = 255; break;    //purple
		}

		//Draw capsule shape (ellipse + body)
		for (int y = -width; y <= width; y++) {
			for (int x = -length; x <= length; x++) {
				float rx = cosf(angle) * x - sinf(angle) * y;
				float ry = sinf(angle) * x + cosf(angle) * y;
				int dx = cx + (int)rx;
				int dy = cy + (int)ry;
				if (dx >= 0 && dx < TEXTURE_WIDTH && dy >= 0 && dy < TEXTURE_HEIGHT) {
					if ((rx * rx) / (length * length) + (ry * ry) / (width * width) <= 1.0f) {
						sprinkleTextureScene3[dy][dx][0] = color[0];
						sprinkleTextureScene3[dy][dx][1] = color[1];
						sprinkleTextureScene3[dy][dx][2] = color[2];
						sprinkleTextureScene3[dy][dx][3] = 255;
					}
				}
			}
		}
	}
}

static void makeCandyTexture1(void) {
	// Pastel stripe colors (RGBA)
	GLubyte stripeColors[4][4] = {
		{255, 240, 120, 255},  // Yellow
		{140, 220, 180, 255},  // Mint Green
		{255, 180, 220, 255},  // Pink
		{102, 191, 242, 255}   // Sky Blue
	};

	// Stripe width in diagonal axis
	int stripeSize = 32;

	for (int y = 0; y < TEXTURE_HEIGHT; y++) {
		for (int x = 0; x < TEXTURE_WIDTH; x++) {
			// Diagonal index (use modulo for repeat)
			int stripeIndex = ((x + y) / stripeSize) % 4;
			GLubyte* color = stripeColors[stripeIndex];

			// Add sugar sparkle effect (grainy noise)
			int sparkle = rand() % 20;
			GLubyte r = (GLubyte)fminf(255, color[0] + sparkle);
			GLubyte g = (GLubyte)fminf(255, color[1] + sparkle);
			GLubyte b = (GLubyte)fminf(255, color[2] + sparkle);

			// Assign to texture with alpha = 255 (fully opaque)
			candyTexture1Scene3[y][x][0] = r;
			candyTexture1Scene3[y][x][1] = g;
			candyTexture1Scene3[y][x][2] = b;
			candyTexture1Scene3[y][x][3] = 255;
		}
	}
}

static void makeCandyTexture2(void) {
	const int numWedges = 24;  // total number of stripes
	const float twoPI = 6.28318530718f;
	const float centerX = TEXTURE_WIDTH / 2.0f;
	const float centerY = TEXTURE_HEIGHT / 2.0f;

	for (int y = 0; y < TEXTURE_HEIGHT; y++) {
		for (int x = 0; x < TEXTURE_WIDTH; x++) {
			float dx = x - centerX;
			float dy = y - centerY;

			// Angle in radians (range: -PI to PI)
			float angle = atan2f(dy, dx);
			if (angle < 0) angle += twoPI;

			// Which wedge this pixel is in
			int wedgeIndex = (int)(angle / (twoPI / numWedges));

			// Alternate between two pinks
			GLubyte r, g, b;
			if (wedgeIndex % 2 == 0) {
				r = 255; g = 150; b = 200;  // Light pink
			}
			else {
				r = 240; g = 60;  b = 140;  // Darker pink
			}

			candyTexture2Scene3[y][x][0] = r;
			candyTexture2Scene3[y][x][1] = g;
			candyTexture2Scene3[y][x][2] = b;
			candyTexture2Scene3[y][x][3] = 255;
		}
	}
}

void DisplayScene3(void)
{
	//function declarations
	void drawRoom(void);
	void drawMat(void);
	void drawTable(void);
	void drawSofa(void);
	void drawTelephone(void);

	//code
	gluLookAt(gbCameraX_Scene3, gbCameraY_Scene3, gbCameraZ_Scene3,
		gbLookAtX_Scene3, gbLookAtY_Scene3, gbLookAtZ_Scene3,
		0.0f, 1.0f, 0.0f);
	//gluLookAt(0.0f, -0.2f, 0.5f, 0.0f, -0.19f, 0.0f, 0.0f, 1.0f, 0.0f);

	//room
	drawRoom();
	drawTable();
	drawMat();
	drawSofa();
	drawTelephone();

	if (gbShowSceneThree >= 0.0f || gbShowSceneEnd) {
		glPushMatrix();
		glLoadIdentity();  //Reset transformations

		// Position camera for 2D overlay
		glTranslatef(0.0f, 0.0f, -1.0f);

		glDisable(GL_DEPTH_TEST);
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

		glColor4f(0.0f, 0.0f, 0.0f, gbShowSceneThree);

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

void drawTelephone(void) {
	//function declaration
	void commonCircle(float, float, float, float, float, BOOL);
	void drawTelephoneHandle(void);

	glPushMatrix();
	glTranslatef(0.25f, -0.305f, -0.2f);
	glBindTexture(GL_TEXTURE_2D, textureSprinkleScene3);
	glBegin(GL_QUADS);
	glNormal3f(0.0f, 0.0f, 0.9f);
	glTexCoord2f(0.0f, 1.0f);
	glVertex3f(0.0f, 0.0f, 0.0f);
	glTexCoord2f(1.0f, 1.0f);
	glVertex3f(0.02f, 0.0f, 0.0f);
	glTexCoord2f(1.0f, 0.0f);
	glVertex3f(0.025f, -0.025f, 0.005f);
	glTexCoord2f(0.0f, 0.0f);
	glVertex3f(-0.005f, -0.025f, 0.005f);

	glNormal3f(-0.9f, 0.0f, 0.0f);
	glTexCoord2f(1.0f, 1.0f);
	glVertex3f(0.0f, 0.0f, 0.0f);
	glTexCoord2f(0.0f, 1.0f);
	glVertex3f(0.0f, 0.0f, -0.02f);
	glTexCoord2f(0.0f, 0.0f);
	glVertex3f(-0.005f, -0.025f, -0.025f);
	glTexCoord2f(1.0f, 0.0f);
	glVertex3f(-0.005f, -0.025f, 0.005f);

	glNormal3f(0.0f, 0.0f, -0.9f);
	glTexCoord2f(1.0f, 1.0f);
	glVertex3f(0.0f, 0.0f, -0.02f);
	glTexCoord2f(0.0f, 1.0f);
	glVertex3f(0.02f, 0.0f, -0.02f);
	glTexCoord2f(0.0f, 0.0f);
	glVertex3f(0.025f, -0.025f, -0.025f);
	glTexCoord2f(1.0f, 0.0f);
	glVertex3f(0.005f, -0.025f, -0.025f);

	glNormal3f(0.9f, 0.0f, 0.0f);
	glTexCoord2f(0.0f, 1.0f);
	glVertex3f(0.02f, 0.0f, 0.0f);
	glTexCoord2f(1.0f, 1.0f);
	glVertex3f(0.02f, 0.0f, -0.02f);
	glTexCoord2f(1.0f, 0.0f);
	glVertex3f(0.025f, -0.025f, -0.025f);
	glTexCoord2f(0.0f, 0.0f);
	glVertex3f(0.025f, -0.025f, -0.005f);

	glNormal3f(0.0f, 1.0f, 0.0f);
	glTexCoord2f(0.0f, 0.0f);
	glVertex3f(0.0f, 0.0f, 0.0f);
	glTexCoord2f(1.0f, 0.0f);
	glVertex3f(0.02f, 0.0f, 0.0f);
	glTexCoord2f(1.0f, 1.0f);
	glVertex3f(0.02f, 0.0f, -0.02f);
	glTexCoord2f(0.0f, 1.0f);
	glVertex3f(0.0f, 0.0f, -0.02f);
	glEnd();
	glBindTexture(GL_TEXTURE_2D, 0);

	glBindTexture(GL_TEXTURE_2D, textureCandy2Scene3);
	glNormal3f(0.0f, 0.0f, 0.9f);
	commonCircle(0.01f, -0.01f, 0.007f, 360.0f, 0.005f, TRUE);
	glBindTexture(GL_TEXTURE_2D, 0);
	glPopMatrix();	

	drawTelephoneHandle();
}

void drawTelephoneHandle(void) {
	glPushMatrix();
	//glTranslatef(0.247f, -0.303f, -0.22f);
	glTranslatef(0.2635f, -0.303f, -0.22f);
	glRotatef(angleTelephone, 0.0f, 0.0f, 1.0f);
	glColor3f(1.0f, 1.0f, 1.0f);
	glPushMatrix();
	glTranslatef(-0.0165f, 0.0f, 0.0f);
	glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
	glBindTexture(GL_TEXTURE_2D, textureCandyCaneScene3);
	glNormal3f(0.0f, 0.0f, 1.0f);
	gluCylinder(quadric, 0.0025f, 0.0025f, 0.033f, 32, 8);
	glBindTexture(GL_TEXTURE_2D, 0);
	glPopMatrix();

	//microphone
	glPushMatrix();
	glTranslatef(-0.0205f, -0.002f, 0.0f);
	glBindTexture(GL_TEXTURE_2D, textureCandy1Scene3);
	glNormal3f(0.0f, 0.0f, 1.0f);
	gluSphere(quadric, 0.007f, 32, 8);
	glBindTexture(GL_TEXTURE_2D, 0);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(0.0205f, -0.002f, 0.0f);
	glBindTexture(GL_TEXTURE_2D, textureCandy1Scene3);
	glNormal3f(0.0f, 0.0f, 1.0f);
	gluSphere(quadric, 0.007f, 32, 8);
	glBindTexture(GL_TEXTURE_2D, 0);
	glPopMatrix();
	glPopMatrix();
}

void drawSofa(void) {
	//function declaration
	void drawTV(float, float, float);
	void drawSofaHandle(float);

	glPushMatrix();
	glTranslatef(-0.22f, -0.35f, -0.35f);
	glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
	drawTV(0.049f, 0.25f, -1.0f);
	glPopMatrix();

	//left side handle
	drawSofaHandle(-0.09);
	//right side handle
	drawSofaHandle(-0.34);

	//cushion below
	glBindTexture(GL_TEXTURE_2D, textureSprinkleScene3);
	glColor3f(1.0f, 1.0f, 1.0f);
	glBegin(GL_QUADS);
	glNormal3f(0.0f, 1.0f, 0.0f);
	glTexCoord2f(1.0f, 1.0f);
	glVertex3f(-0.29f, -0.34f, -0.339);
	glTexCoord2f(1.0f, 0.0f);
	glVertex3f(-0.22f, -0.34f, -0.339);
	glTexCoord2f(0.0f, 0.0f);
	glVertex3f(-0.22f, -0.34f, -0.115);
	glTexCoord2f(0.0f, 1.0f);
	glVertex3f(-0.29f, -0.34f, -0.115);

	glNormal3f(1.0f, 0.0f, 0.0f);
	glTexCoord2f(1.0f, 0.0f);
	glVertex3f(-0.22f, -0.34f, -0.339);
	glTexCoord2f(1.0f, 1.0f);
	glVertex3f(-0.22f, -0.351f, -0.339);
	glTexCoord2f(0.0f, 1.0f);
	glVertex3f(-0.22f, -0.351f, -0.115);
	glTexCoord2f(0.0f, 0.0f);
	glVertex3f(-0.22f, -0.34f, -0.115);
	glEnd();
	glBindTexture(GL_TEXTURE_2D, 0);

	//cushion back
	glColor3f(1.0f, 1.0f, 1.0f);
	glPushMatrix();
	glTranslatef(-0.25f, -0.3f, -0.14f);
	glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
	glScalef(1.0f, 0.2f, 0.2f);
	glBindTexture(GL_TEXTURE_2D, textureCandyCaneScene3);
	gluSphere(quadric, 0.12f, 30, 30);
	glBindTexture(GL_TEXTURE_2D, 0);
	glPopMatrix();
}

void drawSofaHandle(float zindex) {
	glColor3f(0.18f, 0.10f, 0.05f);
	glBegin(GL_QUADS);
	glNormal3f(0.0f, 0.0f, -1.0f);
	glVertex3f(-0.29f, -0.33f, zindex);
	glVertex3f(-0.22f, -0.33f, zindex);
	glVertex3f(-0.22f, -0.4f, zindex);
	glVertex3f(-0.29f, -0.4f, zindex);

	glNormal3f(1.0f, 0.0f, 0.0f);
	glVertex3f(-0.22f, -0.33f, zindex);
	glVertex3f(-0.22f, -0.33f,  zindex - 0.02f);
	glVertex3f(-0.22f, -0.4f,  zindex - 0.02f);
	glVertex3f(-0.22f, -0.4f, zindex);

	glNormal3f(0.0f, 0.0f, -1.0f);
	glVertex3f(-0.29f, -0.33f, zindex);
	glVertex3f(-0.22f, -0.33f, zindex);
	glVertex3f(-0.22f, -0.33f,  zindex - 0.02f);
	glVertex3f(-0.29f, -0.33f,  zindex - 0.02f);
	glEnd();
}

void drawRoom(void) {
	//function declaration
	void drawCandyCane(void);
	void drawWindow(void);
	void drawTV(float, float, float);
	void addChristmasLights(float, float, float, int);
		
	//code
	glBegin(GL_QUADS);
	//floor
	glColor3f(1.0f, 1.0f, 1.0f);
	glNormal3f(0.0f, 1.0f, 0.0f);
	glVertex3f(-0.3f, -0.4f, 0.5f);
	glVertex3f(0.3f, -0.4f, 0.5f);
	glVertex3f(0.3f, -0.4f, -0.6f);
	glVertex3f(-0.3f, -0.4f, -0.6f);
	glColor3f(1.0f, 0.8f, 0.82f);
	//right
	glNormal3f(-1.0f, 0.0f, 0.0f);
	glVertex3f(0.3f, 0.0f, 0.5f);
	glVertex3f(0.3f, -0.4f, 0.5f);
	glVertex3f(0.3f, -0.4f, -0.6f);
	glVertex3f(0.3f, 0.0f, -0.6f);
	//left
	glNormal3f(1.0f, 0.0f, 0.0f);
	glVertex3f(-0.3f, 0.0f, 0.5f);
	glVertex3f(-0.3f, -0.4f, 0.5f);
	glVertex3f(-0.3f, -0.4f, -0.6f);
	glVertex3f(-0.3f, 0.0f, -0.6f);
	//front
	glColor3f(1.0f, 0.8f, 0.5f);
	glNormal3f(0.0f, 0.0f, -1.0f);
	glVertex3f(-0.3f, 0.0f, -0.6f);
	glVertex3f(0.3f, 0.0f, -0.6f);
	glVertex3f(0.3f, -0.4f, -0.6f);
	glVertex3f(-0.3f, -0.4f, -0.6f);
	//top
	glColor3f(1.0f, 1.0f, 1.0f);
	glNormal3f(0.0f, 1.0f, 0.5f);
	glVertex3f(-0.3f, 0.0f, 0.5f);
	glVertex3f(0.3f, 0.0f, 0.5f);
	glVertex3f(0.3f, 0.0f, -0.6f);
	glVertex3f(-0.3f, 0.0f, -0.6f);

	//decor
	//right
	glColor3f(1.0f, 0.9f, 0.93f);
	glNormal3f(1.0f, 0.0f, 0.0f);
	glVertex3f(0.295f, 0.0f, -0.5f);
	glVertex3f(0.295f, -0.4f, -0.5f);
	glVertex3f(0.295f, -0.4f, -0.59f);
	glVertex3f(0.295f, 0.0f, -0.59f);

	glVertex3f(0.295f, 0.0f, 0.5f);
	glVertex3f(0.295f, -0.05f, 0.5f);
	glVertex3f(0.295f, -0.05f, -0.59f);
	glVertex3f(0.295f, 0.0f, -0.59f);
	//left
	glNormal3f(-1.0f, 0.0f, 0.0f);
	glVertex3f(-0.295f, 0.0f, -0.5f);
	glVertex3f(-0.295f, -0.4f, -0.5f);
	glVertex3f(-0.295f, -0.4f, -0.59f);
	glVertex3f(-0.295f, 0.0f, -0.59f);

	glVertex3f(-0.295f, 0.0f, 0.5f);
	glVertex3f(-0.295f, -0.05f, 0.5f);
	glVertex3f(-0.295f, -0.05f, -0.59f);
	glVertex3f(-0.295f, 0.0f, -0.59f);
	glEnd();
	
	//tv
	glPushMatrix();
	glTranslatef(0.29f, -0.1f, -0.2f);
	drawTV(0.1f, 0.15f, 1.0f);
	glPopMatrix();

	//window
	glPushMatrix();
	glTranslatef(-0.2f, -0.2f, -0.57f);
	drawWindow();
	glPopMatrix();

	glPushMatrix();
	glTranslatef(0.06f, -0.2f, -0.57f);
	drawWindow();
	glPopMatrix();

	//christmas lights
	glPushMatrix();
	glTranslatef(-0.285f, -0.02f, 0.3f);
	glRotatef(90.0f, 0, 1, 0);

	glPushAttrib(GL_LIGHTING_BIT);
	glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffusedScene3);
	glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecularScene3);
	glMaterialfv(GL_FRONT, GL_SHININESS, materialShininessScene3);
	addChristmasLights(0.0f, 0.0f, 0.0f, 30);
	glPopAttrib();

	glPopMatrix();
}

static void addChristmasLights(float startX, float startY, float startZ, int numBulbs) {
	//function declaration
	void drawBulb(float, float, float, GLfloat, GLfloat, GLfloat, GLfloat);

	for (int i = 0; i < numBulbs; i++) {
		float x = startX + i * 0.03f;
		float y = startY + 0.01f * sin(i);

		if (i % 3 == 0)
			drawBulb(x, y, startZ, 1.0f, 1.0f, 0.0f, emissionStrengthScene3); // dim yellow
		else if (i % 3 == 1)
			drawBulb(x, y, startZ, 1.0f, 0.0f, 0.0f, emissionStrengthScene3); // dim red
		else
			drawBulb(x, y, startZ, 0.0f, 1.0f, 0.0f, emissionStrengthScene3); // dim green
	}
	glBegin(GL_LINE_STRIP);
	glLineWidth(3);
	glColor3f(0.25f, 0.25f, 0.25f);
	for (int i = 0; i < numBulbs; i++) {
		float x = startX + i * 0.03f;
		float y = startY + 0.01f * sin(i);
		glNormal3f(0.0f, 1.0f, 1.0f);
		glVertex3f(x, y, startZ);
	}
	glEnd();
}

static void drawBulb(float x, float y, float z, GLfloat r, GLfloat g, GLfloat b, GLfloat brightness) {
	glPushMatrix();
	glTranslatef(x, y, z);

	GLfloat emission[] = { r * brightness, g * brightness, b * brightness, 1.0f };   // glowing bulb color
	glMaterialfv(GL_FRONT, GL_EMISSION, emission);

	gluQuadricNormals(quadric, GLU_SMOOTH);
	gluSphere(quadric, 0.01f, 16, 16);

	GLfloat noEmission[] = { 0.0f, 0.0f, 0.0f, 1.0f };
	glMaterialfv(GL_FRONT, GL_EMISSION, noEmission);

	glPopMatrix();
}

static void drawWindow(void) {
	//function declaration
	void drawDecoratedSemiCircleWindow(float, float, float, float, float, float, float);

	glBegin(GL_QUADS);
	glColor3f(0.3529f, 0.2353f, 0.1373f);
	glVertex3f(0.0f, 0.0f, 0.0f);
	glVertex3f(0.14f, 0.0f, 0.0f);
	glVertex3f(0.14f, -0.03f, 0.0f);
	glVertex3f(0.0f, -0.03f, 0.0f);
	glEnd();
	drawDecoratedSemiCircleWindow(0.07f, 0.0f, 0.07f, 0.0f, 0.0f, 180.0f, 0.6f);
}

void drawTable(void) {
	//function declaration
	void drawTV(float, float, float);

	glPushMatrix();
	glTranslatef(0.29f, -0.33f, -0.15f);
	glRotatef(90.0f, 0.0f, 0.0f, -1.0f);
	drawTV(0.07f, 0.25f, 1.0f);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(0.22f, -0.33f, -0.15f);
	drawTV(0.07f, 0.25f, 1.0f);
	glPopMatrix();

	glColor3f(0.18f, 0.10f, 0.05f);
	glBegin(GL_QUADS);
	glNormal3f(0.0f, 0.0f, -1.0f);
	glVertex3f(0.29f, -0.33f, -0.15f);
	glVertex3f(0.22f, -0.33f, -0.15f);
	glVertex3f(0.22f, -0.4f, -0.15f);
	glVertex3f(0.29f, -0.4f, -0.15f);
	glEnd();
}

void drawMat(void) {
	glColor3f(1.0f, 1.0f, 1.0f);
	glBindTexture(GL_TEXTURE_2D, textureBiscuitScene3);
	glBegin(GL_QUADS);
	glNormal3f(0.0f, 1.0f, 0.0f);
	glTexCoord2f(1.0f, 0.0f);
	glVertex3f(0.1f, -0.397f, -0.1f);
	glTexCoord2f(1.0f, 1.0f);
	glVertex3f(0.1f, -0.397f, -0.4f);
	glTexCoord2f(0.0f, 1.0f);
	glVertex3f(-0.1f, -0.397f, -0.4f);
	glTexCoord2f(0.0f, 0.0f);
	glVertex3f(-0.1f, -0.397f, -0.1f);
	glEnd();
	glBindTexture(GL_TEXTURE_2D, 0);
}

void drawCandyCane(void) {
	glBindTexture(GL_TEXTURE_2D, textureCandyCaneScene3);
	glBegin(GL_QUADS);
	glTexCoord2f(0.0f, 1.0f);
	glVertex3f(0.0f, -0.01f, 0.0f);
	glTexCoord2f(1.0f, 1.0f);
	glVertex3f(0.0f, -0.01f, 0.005f);
	glTexCoord2f(1.0f, 0.0f);
	glVertex3f(0.0f, -0.39f, 0.005f);
	glTexCoord2f(0.0f, 0.0f);
	glVertex3f(0.0f, -0.39f, 0.0f);
	glEnd();
	glBindTexture(GL_TEXTURE_2D, 0);
}

void drawTV(float width, float height, float direction) {
	//variable declarations
	int sections = height / 0.04f;
	float counter = 0.0f;

	glColor3f(0.18f, 0.10f, 0.05f);
	glBegin(GL_QUADS);
	glNormal3f(0.0f, 0.0f, -1.0f);
	glVertex3f(0.0f, 0.0f, 0.0f);
	glVertex3f(-0.008f, 0.0f, 0.0f);
	glVertex3f(-0.008f, -width, 0.0f);
	glVertex3f(0.0f, -width, 0.0f);

	glNormal3f(0.0f, 0.0f, direction * -1.0f);
	glVertex3f(0.0f, 0.0f, -height);
	glVertex3f(-0.008f, 0.0f, -height);
	glVertex3f(-0.008f, -width, -height);
	glVertex3f(0.0f, -width, -height);

	glNormal3f(0.0f, 1.0f, 0.0f);
	glVertex3f(0.0f, 0.0f, 0.0f);
	glVertex3f(-0.008f, 0.0f, 0.0f);
	glVertex3f(-0.008f, 0.0f,-height);
	glVertex3f(0.0f, 0.0f,-height);

	glNormal3f(0.0f, -1.0f, 0.0f);
	glVertex3f(0.0f, -width, 0.0f);
	glVertex3f(-0.008f, -width, 0.0f);
	glVertex3f(-0.008f, -width,-height);
	glVertex3f(0.0f, -width,-height);

	glColor3f(0.535f, 0.306f, 0.216f);
	glNormal3f(-1.0f, 0.0f, 0.0f);
	glVertex3f(-0.005f, 0.0f, 0.0f);
	glVertex3f(-0.005f, 0.0f,-height);
	glVertex3f(-0.005f, -width,-height);
	glVertex3f(-0.005f, -width, 0.0f);
	glEnd();

	glColor3f(0.635f, 0.406f, 0.316f);
	glBegin(GL_LINES);
	glNormal3f(-1.0f, 0.0f, 0.0f);

	for (int i = 0; i < sections; i++) {
		glVertex3f(-0.0057f, 0.0f, -(counter + 0.04f));
		glVertex3f(-0.0057f, -width, -(counter + 0.04f));
		counter = counter + 0.04;
	}
	glVertex3f(-0.0057f, -(width/2), 0.0f);
	glVertex3f(-0.0057f, -(width/2),-height);
	glEnd();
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

static void drawDecoratedSemiCircleWindow(float centerX, float centerY, float radius, float zIndex, float startAngle, float endAngle, float colorDepth)
{
	// --- Draw semi-circle filled in orange ---
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	glColor4f(1.0f, 0.5f, 0.0f, colorDepth); // Bright orange
	glBegin(GL_TRIANGLE_FAN);
	glVertex3f(centerX, centerY, zIndex); // Center
	for (float angle = startAngle; angle <= endAngle; angle += 1.0f) {
		float rad = angle * PI / 180.0f;
		float x = centerX + radius * cosf(rad);
		float y = centerY + radius * sinf(rad);
		glVertex3f(x, y, zIndex);
	}
	glEnd();
	glDisable(GL_BLEND);

	// --- Draw radial dividing lines in darker orange ---
	glColor3f(0.6f, 0.3f, 0.0f); // Darker orange
	glPushMatrix();
	glTranslatef(centerX, centerY, zIndex);
	glRotatef(startAngle, 0.0f, 0.0f, 1.0f);
	glBegin(GL_LINES);
	for (int i = 0; i < 4; i++) {
		float angle = (i * 180.0f / 4.0f) * PI / 180.0f; // 0°, 45°, 90°, 135°
		float x = 0.0f + radius * cosf(angle);
		float y = 0.0f + radius * sinf(angle);
		glVertex3f(0.0f, 0.0f, 0.0f);
		glVertex3f(x, y, 0.0f);
	}
	glEnd();
	glPopMatrix();
}

void UpdateCameraScene3(DWORD elapsedTime) {
	//functions declare
	float Lerp(float, float, float);
	float SmoothStep(float);

	float t; // Interpolation factor (0.0 to 1.0)

	if (elapsedTime < 2000) {
		gCameraState_Scene3 = CAMERA_IDLE;
	}
	else if (elapsedTime < 6000) {
		gCameraState_Scene3 = CAMERA_ZOOM_IN;
	}
	else if (elapsedTime < 9000) {
		gCameraState_Scene3 = CAMERA_ZOOM_OUT;
	}
	else if (elapsedTime < 11000) {
		gCameraState_Scene3 = CAMERA_PAN_RIGHT;
	}
	else {
		gCameraState_Scene3 = CAMERA_FINAL_ZOOM;
	}

	// Execute camera movements based on state
	switch (gCameraState_Scene3) {
	case CAMERA_IDLE:
		// Static camera for first 2 seconds
		gbCameraX_Scene3 = 0.0f;
		gbCameraY_Scene3 = -0.2f;
		gbCameraZ_Scene3 = 0.5f;
		gbLookAtX_Scene3 = 0.0f;
		gbLookAtY_Scene3 = -0.19f;
		gbLookAtZ_Scene3 = 0.05f;
		break;

	case CAMERA_ZOOM_IN:
		// Zoom in / move forward (2-6 seconds)
		t = (float)(elapsedTime - 2000) / 4000.0f;
		t = SmoothStep(t);
		gbCameraX_Scene3 = 0.0f;
		gbCameraY_Scene3 = -0.2;
		gbCameraZ_Scene3 = Lerp(0.5f, 0.3f, t); // Move forward from 0.5 to 0.3
		gbLookAtX_Scene3 = 0.0f;
		gbLookAtY_Scene3 = -0.19f;
		gbLookAtZ_Scene3 = Lerp(0.05f, 0.03f, t);
		break;

	case CAMERA_ZOOM_OUT:
		// Zoom out / move back (6-9 seconds)
		t = (float)(elapsedTime - 6000) / 3000.0f;
		t = SmoothStep(t);
		gbCameraX_Scene3 = 0.0f;
		gbCameraY_Scene3 = -0.2f;
		gbCameraZ_Scene3 = Lerp(0.3f, 0.4f, t); // Move back from 0.3 to 0.5
		gbLookAtX_Scene3 = 0.0f;
		gbLookAtY_Scene3 = -0.19f;
		gbLookAtZ_Scene3 = Lerp(0.03f, 0.04f, t);
		break;

	case CAMERA_PAN_RIGHT:
		// Pan to right (9-11 seconds)
		t = (float)(elapsedTime - 9000) / 2000.0f; // 0.0 to -0. over 3 seconds
		t = SmoothStep(t);
		gbCameraX_Scene3 = 0.0f;
		gbCameraY_Scene3 = -0.2f;
		gbCameraZ_Scene3 = 0.4f; 
		gbLookAtX_Scene3 = Lerp(0.0f, 0.07f, t); // Look from left to right
		gbLookAtY_Scene3 = -0.19f;
		gbLookAtZ_Scene3 = 0.04f;
		break;

	case CAMERA_FINAL_ZOOM:
		// Final dramatic zoom in (11-13 seconds)
		t = (float)(elapsedTime - 11000) / 4000.0f;
		t = SmoothStep(t);
		gbCameraX_Scene3 = 0.0f;
		gbCameraY_Scene3 = -0.2f;
		gbCameraZ_Scene3 = Lerp(0.4f, 0.2f, t); // Close zoom
		gbLookAtX_Scene3 = Lerp(0.07f, 0.07f, t); // Keep the panned look position
		gbLookAtY_Scene3 = -0.19f;
		gbLookAtZ_Scene3 = Lerp(0.04f, 0.02f, t);
		break;
	}
}

void UpdateScene3(void)
{
	//transition
	float transitionSpeed = 0.0005f;
	DWORD elapsedTime = GetCurrentSceneElapsedTime();
	DWORD startTime = GetCurrentSceneStartTime();

	// Camera movement logic based on elapsed time
	UpdateCameraScene3(elapsedTime);

	if (elapsedTime > 13000) {
		gbShowSceneEnd = TRUE;

		gbShowSceneThree += transitionSpeed;
		if (gbShowSceneThree > 1.0f)
			gbShowSceneThree = 1.0f;
	}
	else
	{
		gbShowSceneThree -= transitionSpeed;
		if (gbShowSceneThree < 0.0f)
			gbShowSceneThree = 0.0f;
	}

	float speed = 0.001f;

	if (increasingScene3) {
		emissionStrengthScene3 += speed;
		if (emissionStrengthScene3 >= 1.0f) increasingScene3 = FALSE;
	}
	else {
		emissionStrengthScene3 -= speed;
		if (emissionStrengthScene3 <= 0.0f) increasingScene3 = TRUE;
	}

	if (isPaused)
	{
		pauseCounter += 0.05f;
		if (pauseCounter >= 100.0f)
		{
			pauseCounter = 0.0f;
			rotationPauseFlag = 0;
			isPaused = 0;
		}
		return;
	}

	if (angleTelephone <= -10.0f)
	{
		rotationFlag = 1;
		rotationPauseFlag++;
	}
	else if (angleTelephone >= 10.0f)
	{
		rotationFlag = 0;
		rotationPauseFlag++;
	}

	if (rotationPauseFlag < 8)
	{
		if (rotationFlag)
			angleTelephone += 0.08f;
		else
			angleTelephone -= 0.08f;
	}
	else
	{
		angleTelephone = 0.0f;
		isPaused = 1;
	}
}

void CleanupScene3(void)
{
	// code
	//textures
	if (textureCandy2Scene3) {
		glDeleteTextures(1, &textureCandy2Scene3);
		textureCandy2Scene3 = 0;
	}
	if (textureCandy1Scene3) {
		glDeleteTextures(1, &textureCandy1Scene3);
		textureCandy1Scene3 = 0;
	}
	if (textureSprinkleScene3) {
		glDeleteTextures(1, &textureSprinkleScene3);
		textureSprinkleScene3 = 0;
	}
	if (textureCandyCaneScene3) {
		glDeleteTextures(1, &textureCandyCaneScene3);
		textureCandyCaneScene3 = 0;
	}
	if (textureBiscuitScene3) {
		glDeleteTextures(1, &textureBiscuitScene3);
		textureBiscuitScene3 = 0;
	}

}

