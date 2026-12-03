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
#include "Scene2.h"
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

typedef struct {
	float x, z;     // Position on road
	float r, g, b;  // Color
} Gem;

#define GEM_COUNT 13
Gem roadGems[GEM_COUNT];

// Global variable declarations
//opengl related variables
extern GLUquadric* quadric;

static float gbShowSceneTwo = 1.0f;
static float gbShowSceneThree = 0.0f;
static BOOL gbShowSceneEnd = FALSE;

//camera movements
float gbCameraX_Scene2 = 0.0f;        // X
float gbCameraY_Scene2 = 0.0f;        // Y   
float gbCameraZ_Scene2 = 2.1f;        // Z 
float gbLookAtX_Scene2 = 0.0f;        // Look-at X target
float gbLookAtY_Scene2 = 0.0f;        // Look-at Y target
float gbLookAtZ_Scene2 = 0.0f;        // Look-at Z target

// Camera animation states
typedef enum {
	CAMERA_IDLE = 0,           // 0-7s: Static view
	CAMERA_PAN_RIGHT,          // 7-10s: Move left to right
	CAMERA_MOVE,				// 10-20s: Move left to right
	CAMERA_PAN_LEFT,           // 20-23s: Move right back to center
	CAMERA_PAUSE_1,            // 23-26s: Pause at center
	CAMERA_ZOOM_IN,            // 26-34s: Move forward
	CAMERA_ZOOM_OUT,           // 34-42s: Move back to initial
	CAMERA_PAUSE_2,            // 42-45s: Pause at initial position
	CAMERA_FINAL_ZOOM          // 45-54s: Final zoom in until scene end
} CameraState_Scene2;

CameraState_Scene2 gCameraState_Scene2 = CAMERA_IDLE;

//texture related
GLubyte biscuitScene2[TEXTURE_HEIGHT][TEXTURE_WIDTH][4];
GLubyte chocolateScene2[TEXTURE_HEIGHT][TEXTURE_WIDTH][4];
GLubyte sprinkleTextureScene2[TEXTURE_HEIGHT][TEXTURE_WIDTH][4];
GLubyte candyTexture1Scene2[TEXTURE_HEIGHT][TEXTURE_WIDTH][4];
GLubyte candyTexture2Scene2[TEXTURE_HEIGHT][TEXTURE_WIDTH][4];
GLubyte grassScene2[TEXTURE_HEIGHT][TEXTURE_WIDTH][4];
GLubyte skyScene2[TEXTURE_HEIGHT][TEXTURE_WIDTH][4];
GLuint textureBiscuitScene2;
GLuint textureChocolateScene2;
GLuint textureSprinkleScene2;
GLuint textureCandy1Scene2;
GLuint textureCandy2Scene2;
GLuint textureGrassScene2;
GLuint textureSkyScene2;

//Variables for lights
GLfloat lightPositionScene2[] = { 0.0f, 1.0f, 1.0f, 0.0f };
GLfloat lightDiffusedScene2[] = { 0.9f, 0.9f, 0.9f, 1.0f };
GLfloat lightAmbientScene2[] = { 0.1f, 0.1f, 0.1f, 1.0f };
GLfloat lightSpecularScene2[] = { 0.6f, 0.6f, 0.6f, 1.0f };

// For smooth glowing
GLfloat emissionStrength = 0.0f;
BOOL increasing = TRUE;

//Variables for lights-christmas lights
GLfloat lightAmbientBulbs[] = { 0.05f, 0.05f, 0.03f, 1.0f };
GLfloat lightDiffusedBulbs[] = { 0.2f, 0.2f, 0.1f, 1.0f };
GLfloat lightSpecularBulbs[] = { 0.0f, 0.0f, 0.0f, 1.0f };
GLfloat lightPositionBulbs[] = { 0.0f, 2.0f, 1.0f, 1.0f };

GLfloat materialDiffused[] = { 0.8f, 0.5f, 0.3f, 1.0f };
GLfloat materialSpecular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
GLfloat materialShininess[] = { 50.0f };

//stub functions
int InitScene2(void)
{
	//function declaration
	void initGemsOnRoad(void);
	void makeBiscuitTexture(void);
	void makeChocolateTexture(void);
	void makeSprinkleTexture(void);
	void makeCandyTexture1(void);
	void makeCandyTexture2(void);
	void makeGrassTexture(void);
	void makeSkyTexture(void);
	void loadGeneratedTexture(
		void (*textureGenerator)(void),
		GLubyte * buffer,
		GLuint * textureID
	);

	//gems generation
	initGemsOnRoad();

	//texture loading
	//loadGLBiscuitTexture();
	loadGeneratedTexture(makeBiscuitTexture,
		&biscuitScene2[0][0][0],
		&textureBiscuitScene2);
	loadGeneratedTexture(makeChocolateTexture,
		&chocolateScene2[0][0][0],
		&textureChocolateScene2);
	loadGeneratedTexture(makeSprinkleTexture,
		&sprinkleTextureScene2[0][0][0],
		&textureSprinkleScene2);
	loadGeneratedTexture(makeCandyTexture1,
		&candyTexture1Scene2[0][0][0],
		&textureCandy1Scene2);
	loadGeneratedTexture(makeCandyTexture2,
		&candyTexture2Scene2[0][0][0],
		&textureCandy2Scene2);
	loadGeneratedTexture(makeGrassTexture,
		&grassScene2[0][0][0],
		&textureGrassScene2);
	loadGeneratedTexture(makeSkyTexture,
		&skyScene2[0][0][0],
		&textureSkyScene2);

	glEnable(GL_TEXTURE_2D);

	//light configuration
	glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
	glLightfv(GL_LIGHT0, GL_POSITION, lightPositionScene2);
	glLightfv(GL_LIGHT0, GL_DIFFUSE, lightDiffusedScene2);
	glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmbientScene2);
	glLightfv(GL_LIGHT0, GL_SPECULAR, lightSpecularScene2);

	//light configuration for christmas lights
	glLightfv(GL_LIGHT1, GL_AMBIENT, lightAmbientBulbs);
	glLightfv(GL_LIGHT1, GL_DIFFUSE, lightDiffusedBulbs);
	glLightfv(GL_LIGHT1, GL_SPECULAR, lightSpecularBulbs);
	glLightfv(GL_LIGHT1, GL_POSITION, lightPositionBulbs);
	glLightf(GL_LIGHT1, GL_CONSTANT_ATTENUATION, 1.0f);   // base brightness
	glLightf(GL_LIGHT1, GL_LINEAR_ATTENUATION, 0.2f);     // fades gently with distance
	glLightf(GL_LIGHT1, GL_QUADRATIC_ATTENUATION, 0.01f);

	glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffused);
	glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);
	glMaterialfv(GL_FRONT, GL_SHININESS, materialShininess);

	glEnable(GL_LIGHTING);
	glEnable(GL_LIGHT0);
	glEnable(GL_LIGHT1);
	glEnable(GL_COLOR_MATERIAL);
	glEnable(GL_NORMALIZE);

	//InitScene2 quadric
	quadric = gluNewQuadric();
	gluQuadricNormals(quadric, GLU_SMOOTH);
	gluQuadricTexture(quadric, GL_TRUE);

	//initialize camera positions
	gbCameraX_Scene2 = 0.0f;
	gbCameraY_Scene2 = 0.0f;
	gbCameraZ_Scene2 = 2.1f;
	gbLookAtX_Scene2 = 0.0f;
	gbLookAtY_Scene2 = 0.0f;
	gbLookAtZ_Scene2 = 0.0f;
	gCameraState_Scene2 = CAMERA_IDLE;

	return 0;
}

static void initGemsOnRoad(void) {
	float positions[][2] = {
		{-0.1f, 1.0f},
		{ 0.1f, 1.0f},
		{-0.15f, 0.4f},
		{ 0.15f, 0.4f},
		{-0.06f, 0.6f},
		{ 0.06f, 0.6f},
		{-0.03f, 0.9f},
		{ 0.03f, 0.9f},
		{-0.08f, 1.4f},
		{ 0.08f, 1.4f},
		{-0.05f, 0.2f}, 
		{ 0.05f, 0.2f},  
		{  0.0f, 1.2f}   
	};

	float colors[][3] = {
		{1.0f, 0.3f, 0.6f},   // pink
		{1.0f, 0.8f, 0.2f},   // yellow
		{0.5f, 0.6f, 1.0f},   // blue
		{0.3f, 1.0f, 0.5f},   // mint
		{0.9f, 0.4f, 0.2f}    // orange
	};

	for (int i = 0; i < GEM_COUNT; i++) {
		roadGems[i].x = positions[i][0];
		roadGems[i].z = positions[i][1];

		// Alternate through color palette
		int colorIdx = i % 5;
		roadGems[i].r = colors[colorIdx][0];
		roadGems[i].g = colors[colorIdx][1];
		roadGems[i].b = colors[colorIdx][2];
	}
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

			biscuitScene2[y][x][0] = r;
			biscuitScene2[y][x][1] = g;
			biscuitScene2[y][x][2] = b;
		}
	}
}

void makeChocolateTexture(void) {
	for (int y = 0; y < TEXTURE_HEIGHT; y++) {
		for (int x = 0; x < TEXTURE_WIDTH; x++) {
			float fx = (float)x / TEXTURE_WIDTH;
			float fy = (float)y / TEXTURE_HEIGHT;

			// Define heights of the drip curves between 3 layers
			float drip1 = 0.30f + 0.08f * sinf(fx * 10.0f + sinf(fx * 4.0f));
			float drip2 = 0.64f + 0.08f * sinf(fx * 10.0f + cosf(fx * 3.0f + 2.0f));

			GLubyte r, g, b;

			if (fy < drip1) {
				r = 255; g = 192; b = 217;
				//r = 75; g = 50; b = 105;
			}
			else if (fy < drip2) {
				r = 140; g = 90; b = 50;
			}
			else {
				r = 255; g = 192; b = 217;
			}

			chocolateScene2[y][x][0] = r;
			chocolateScene2[y][x][1] = g;
			chocolateScene2[y][x][2] = b;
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
			sprinkleTextureScene2[y][x][0] = r;
			sprinkleTextureScene2[y][x][1] = g;
			sprinkleTextureScene2[y][x][2] = b;
			sprinkleTextureScene2[y][x][3] = 255;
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
						sprinkleTextureScene2[dy][dx][0] = color[0];
						sprinkleTextureScene2[dy][dx][1] = color[1];
						sprinkleTextureScene2[dy][dx][2] = color[2];
						sprinkleTextureScene2[dy][dx][3] = 255;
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
			candyTexture1Scene2[y][x][0] = r;
			candyTexture1Scene2[y][x][1] = g;
			candyTexture1Scene2[y][x][2] = b;
			candyTexture1Scene2[y][x][3] = 255;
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

			candyTexture2Scene2[y][x][0] = r;
			candyTexture2Scene2[y][x][1] = g;
			candyTexture2Scene2[y][x][2] = b;
			candyTexture2Scene2[y][x][3] = 255;
		}
	}
}

static void makeGrassTexture(void) {
	for (int y = 0; y < TEXTURE_HEIGHT; y++) {
		for (int x = 0; x < TEXTURE_WIDTH; x++) {
			// Random base green tone
			GLubyte baseR = 25 + rand() % 10;
			GLubyte baseG = 110 + rand() % 60;
			GLubyte baseB = 25 + rand() % 10;

			// Blade-like streaks using sin noise
			float wave = sinf((float)x / 7.0f + (float)y / 15.0f);
			int brightness = (int)(wave * 40); // small variation

			GLubyte r = (GLubyte)fminf(255, fmaxf(0, baseR + brightness));
			GLubyte g = (GLubyte)fminf(255, fmaxf(0, baseG + brightness));
			GLubyte b = (GLubyte)fminf(255, fmaxf(0, baseB + brightness));

			// Optional transparency fade at top edge (like blade tips)
			GLubyte a = (GLubyte)(255 * ((float)y / TEXTURE_HEIGHT));  // opaque at bottom, fades to top

			grassScene2[y][x][0] = r;
			grassScene2[y][x][1] = g;
			grassScene2[y][x][2] = b;
			grassScene2[y][x][3] = a;
		}
	}
}

static void makeSkyTexture(void) {
	for (int y = 0; y < TEXTURE_HEIGHT; y++) {
		for (int x = 0; x < TEXTURE_WIDTH; x++) {
			// Background: soft gradient blue
			float v = (float)y / TEXTURE_HEIGHT;
			GLubyte baseR = (GLubyte)(180 + 40 * v);  // light blue gradient
			GLubyte baseG = (GLubyte)(200 + 30 * v);
			GLubyte baseB = (GLubyte)(255);

			// Swirly pastel clouds
			float swirl = sinf(x * 0.07f + y * 0.04f) + cosf(x * 0.03f - y * 0.06f);
			swirl = (swirl + 2.0f) / 4.0f; // Normalize to 0–1

			// Randomize pink/purple swirl overlays
			GLubyte cloudR = (GLubyte)(230 + rand() % 20); // pastel pink
			GLubyte cloudG = (GLubyte)(170 + rand() % 10);
			GLubyte cloudB = (GLubyte)(230 + rand() % 20);

			float blend = swirl * 0.6f; // intensity of swirl

			// Final color
			GLubyte r = (GLubyte)((1.0f - blend) * baseR + blend * cloudR);
			GLubyte g = (GLubyte)((1.0f - blend) * baseG + blend * cloudG);
			GLubyte b = (GLubyte)((1.0f - blend) * baseB + blend * cloudB);
			GLubyte a = 255;

			// ⭐ Add stars in upper part (v < 0.6)
			if (((float)rand() / RAND_MAX) < 0.002f) {
				// small white star with slight color variation
				GLubyte intensity = 220 + rand() % 36;
				r = g = b = intensity;
			}

			skyScene2[y][x][0] = r;
			skyScene2[y][x][1] = g;
			skyScene2[y][x][2] = b;
			skyScene2[y][x][3] = a;
		}
	}
}

void DisplayScene2(void)
{
	//function declaration
	void drawGate(void);
	void drawLeftPillar(void);
	void drawRightPillar(void);
	void drawCenterMount(void);
	void drawCandyRoad(void);
	void drawGround(void);
	void drawSky(void);

	//code
	gluLookAt(gbCameraX_Scene2, gbCameraY_Scene2, gbCameraZ_Scene2,  
		gbLookAtX_Scene2, gbLookAtY_Scene2, gbLookAtZ_Scene2,  
		0.0f, 1.0f, 0.0f);

	//draw castle
	drawGate();
	//left
	drawLeftPillar();
	//right
	drawRightPillar();
	//center
	drawCenterMount();

	//surrounding
	//road
	drawCandyRoad();
	//drawGrass
	drawGround();
	//skyScene2
	drawSky();

	if (gbShowSceneTwo >= 0.0f) {
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		glPushMatrix();
		glColor4f(1.0f, 1.0f, 1.0f, gbShowSceneTwo);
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

static void drawCandyRoad(void) {
	//functions
	void drawCandyGem(float, float, float, float, float, float);
	void drawFlowerPot(float, float, float, float);

	// Draw curved road base
	glBegin(GL_QUAD_STRIP);
	glNormal3f(0.0f, 1.0f, 0.0f);
	glColor3f(0.96f, 0.89f, 0.67f); // Soft yellow-beige
	for (float z = 0.0f; z <= 1.5f; z += 0.1f) {
		float offset = 0.1f * sinf(z * 5); // makes road curvy
		glVertex3f(-0.2f + offset, -0.4f, z);
		glVertex3f(0.2f + offset, -0.4f, z);
	}
	glEnd();

	// Draw flower pots on both sides at intervals
	for (float z = 0.2f; z <= 1.0f; z += 0.5f) {
		float offset = 0.1f * sinf(z * 5);
		float offsetRight = 0.1f * sinf((z + 0.1f) * 5);
		float leftX = -0.25f + offset;   // Left of road
		float rightX = 0.25f + offsetRight;   // Right of road
		float y = -0.355f;

		drawFlowerPot(leftX, y, z, -1.0f);
		drawFlowerPot(rightX, y, z, 1.0f);
	}

	// Draw candy gems on road
	for (int i = 0; i < GEM_COUNT; i++) {
		float z = roadGems[i].z;
		float offset = 0.1f * sinf(z * 5);
		float x = offset + roadGems[i].x;
		drawCandyGem(x, -0.39f, z,
			roadGems[i].r, roadGems[i].g, roadGems[i].b);
	}
}

void drawFlowerPot(float x, float y, float z, float direction) {
	glPushMatrix();
	//pot
	glTranslatef(x, y, z);
	glBegin(GL_QUADS);
	glColor3f(0.9f, 0.4f, 0.2f);
	glNormal3f(0.0f, 0.0f, 1.0f);
	glVertex3f(0.0f, 0.0f, 0.0f);
	glVertex3f(0.08f * direction, 0.0f, 0.0f);
	glVertex3f(0.06f * direction, -0.08f, 0.0f);
	glVertex3f(0.02f * direction, -0.08f, 0.0f);

	glNormal3f(1.0f, 0.0f, 0.0f);
	glVertex3f(0.0f * direction, 0.0f, 0.0f);
	glVertex3f(0.0f * direction, 0.0f, -0.06f);
	glVertex3f(0.02f * direction, -0.08f, -0.04f);
	glVertex3f(0.02f * direction, -0.08f, 0.0f);
	glEnd();

	//icecream
	glTranslatef(0.04f *direction, 0.01f, -0.04f);
	glRotatef(-125.0f, 1.0f, 0.0f, 0.0f);
	glColor3f(1.0f, 1.0f, 1.0f);
	glBindTexture(GL_TEXTURE_2D, textureChocolateScene2);
	gluSphere(quadric, 0.038f, 30, 30);
	glBindTexture(GL_TEXTURE_2D, 0);

	//cherry
	glTranslatef(0.0f, -0.028f, 0.04f);
	glColor3f(1.0f, 0.0f, 0.0f);
	gluSphere(quadric, 0.01f, 30, 30);
	glPopMatrix();
}

static void drawCandyGem(float x, float y, float z, float r, float g, float b) {
	glPushMatrix();
	glTranslatef(x, y, z);

	glScalef(0.05f, 0.03f, 0.05f); 
	glColor3f(r, g, b);

	// Add shine (optional)
	GLfloat mat_specular[] = { 1.0, 1.0, 1.0, 1.0 };
	GLfloat mat_shininess[] = { 80.0 };
	glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
	glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess);

	gluSphere(quadric, 0.5f, 24, 24); 
	glPopMatrix();
}

void drawGround(void) {
	//function declaration
	void drawTrees(void);

	//code
	glColor3f(1.0f, 1.0f, 1.0f);
	glBindTexture(GL_TEXTURE_2D, textureGrassScene2);
	glBegin(GL_QUADS);
	glNormal3f(0.0f, 1.0f, 0.0f);
	glTexCoord2f(0.0f, 0.0f);
	glVertex3f(-3.0f, -0.41f, -1.5f);
	glTexCoord2f(1.0f, 0.0f);
	glVertex3f(3.0f, -0.41f, -1.5f);
	glTexCoord2f(1.0f, 1.0f);
	glVertex3f(3.0f, -0.41f, 1.5f);
	glTexCoord2f(0.0f, 1.0f);
	glVertex3f(-3.0f, -0.41f, 1.5f);
	glEnd();
	glBindTexture(GL_TEXTURE_2D, 0);

	drawTrees();
}

void drawTrees(void)
{
	//draw trees
	float treePositions[][2] = {
		{-1.7f, -1.2f}, {-0.5f,  1.0f}, {1.2f, -0.9f},
		{ 0.85f,  0.45f}, { 1.4f,  0.0f}, {-1.2f, 0.4f},
		{0.5f, 1.0f}, { -0.85f,  0.0f}
	};

	for (int i = 0; i < 8; i++) {
		float x = treePositions[i][0];
		float z = treePositions[i][1];

		glColor3f(1.0f, 1.0f, 1.0f);
		glBindTexture(GL_TEXTURE_2D, textureCandy2Scene2);
		glPushMatrix();
		glTranslatef(x, -0.18f, z);
		glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
		glRotatef(180.0f, 0.0f, 0.0f, 1.0f);
		gluCylinder(quadric, 0.0f, 0.055f, 0.15f, 25, 8);
		glPopMatrix();
		glBindTexture(GL_TEXTURE_2D, 0);

		glColor3f(0.3529f, 0.2353f, 0.1373f); // brown
		glPushMatrix();
		glTranslatef(x, -0.33f, z);
		glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
		gluCylinder(quadric, 0.015f, 0.015f, 0.1f, 25, 8);
		glPopMatrix();
	}
}

static void drawSky(void) {
	glColor3f(1.0f, 1.0f, 1.0f);
	glBindTexture(GL_TEXTURE_2D, textureSkyScene2);
	glBegin(GL_QUADS);
	glNormal3f(0.0f, 0.0f, 1.0f);
	glTexCoord2f(0.0f, 1.0f);
	glVertex3f(-5.5f, 2.0f, -2.0f);
	glTexCoord2f(1.0f, 1.0f);
	glVertex3f(5.5f, 2.0f, -2.0f);
	glTexCoord2f(1.0f, 0.0f);
	glVertex3f(5.5f, -2.0f, -2.0f);
	glTexCoord2f(0.0f, 0.0f);
	glVertex3f(-5.5f, -2.0f, -2.0f);
	glEnd();
	glBindTexture(GL_TEXTURE_2D, 0);
}

void drawCenterMount(void) {
	//function declaration
	void commonCircle(float, float, float, float, float, BOOL);
	void drawCastleTopZigZag(float, float, float, float, float, int);
	void addChristmasLights(float, float, float, int);

	//wall
	glColor3f(1.0f, 1.0f, 1.0f);
	glBindTexture(GL_TEXTURE_2D, textureBiscuitScene2);
	glPushMatrix();
	glTranslatef(0.0f, 0.0f, -0.21f);
	glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
	glNormal3f(0.0f, 0.0f, 1.0f);
	gluCylinder(quadric, 0.2f, 0.2f, 0.35f, 32, 8);
	glPopMatrix();

	glColor3f(0.4f, 0.75f, 0.95f);
	drawCastleTopZigZag(-0.22f, 0.32f, 0.05f, 0.062f, 0.05f, 5);
	glBindTexture(GL_TEXTURE_2D, 0);

	//christmas lights
	addChristmasLights(-0.2f, 0.3f, 0.05f, 9);

	//circle
	glColor3f(1.0f, 1.0f, 1.0f);
	glBindTexture(GL_TEXTURE_2D, textureCandy2Scene2);
	commonCircle(0.0f, 0.18f, 0.08f, 360.0f, 0.01f, TRUE);
	glBindTexture(GL_TEXTURE_2D, 0);

	//triangle top
	glPushMatrix();
	glBindTexture(GL_TEXTURE_2D, textureCandy1Scene2);
	glTranslatef(0.0f, 0.7f, -0.2f);
	glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
	glRotatef(90.0f, 0.0f, 0.0f, 1.0f);
	gluCylinder(quadric, 0.0f, 0.2f, 0.35f, 32, 8);
	glBindTexture(GL_TEXTURE_2D, 0);
	glPopMatrix();

	glColor3f(1.0f, 1.0f, 1.0f);
	glPushMatrix();
	glTranslatef(0.0f, 0.75f, -0.2f);
	glBindTexture(GL_TEXTURE_2D, textureCandy2Scene2);
	gluSphere(quadric, 0.05f, 30, 30);
	glBindTexture(GL_TEXTURE_2D, 0);
	glPopMatrix();
}

void drawGate(void) {
	//function declaration 
	void chocolateGateWrapper(float);
	void drawCastleTopZigZag(float, float, float,float, float, int);
	void drawDecoratedSemiCircleWindow(float, float, float, float, float, float, float);
	void addChristmasLights(float, float, float, int);

	glColor3f(1.0f, 1.0f, 1.0f);

	//wall
	glBindTexture(GL_TEXTURE_2D, textureBiscuitScene2);
	glBegin(GL_QUADS);
	glNormal3f(0.0f, 0.0f, 1.0f);
	glTexCoord2f(0.0f, 1.0f);
	glVertex3f(-0.4f, 0.0f, 0.0f);
	glTexCoord2f(1.0f, 1.0f);
	glVertex3f(0.4f, 0.0f, 0.0f);
	glTexCoord2f(0.0f, 0.0f);
	glVertex3f(0.4f, -0.4f, 0.0f);
	glTexCoord2f(1.0f, 0.0f);
	glVertex3f(-0.4f, -0.4f, 0.0f);
	glEnd();
	glColor3f(0.4f, 0.75f, 0.95f);
	drawCastleTopZigZag(-0.4f, 0.0f, 0.0f, 0.11f, 0.05f, 6);
	glBindTexture(GL_TEXTURE_2D, 0);

	//christmas lights
	addChristmasLights(-0.35f, -0.02f, 0.05f, 15);

	//wrapper
	glPushMatrix();
	glTranslatef(0.1f, -0.2f, 0.01f);
	chocolateGateWrapper(1.0f);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(-0.1f, -0.2f, 0.01f);
	chocolateGateWrapper(-1.0f);
	glPopMatrix();

	drawDecoratedSemiCircleWindow(0.0f, -0.2f, 0.18f, 0.02f, 90.0f, 270.0f, 1.0f);
	drawDecoratedSemiCircleWindow(0.0f, -0.2f, -0.18f, 0.02f, 90.0f, 270.0f, 1.0f);

	//door
	glBegin(GL_LINES);
	glColor3f(0.6f, 0.3f, 0.0f);
	glVertex3f(0.0f, -0.02f, 0.03f);
	glVertex3f(0.0f, -0.38f, 0.03f);
	glEnd();
}

void addChristmasLights(float startX, float startY, float startZ, int numBulbs) {
	//function declaration
	void drawBulb(float, float, float, GLfloat, GLfloat, GLfloat, GLfloat);

	for (int i = 0; i < numBulbs; i++) {
		float x = startX + i * 0.05f;
		float y = startY + 0.01f * sin(i);

		if (i % 3 == 0)
			drawBulb(x, y, startZ, 1.0f, 1.0f, 0.0f, emissionStrength); // dim yellow
		else if (i % 3 == 1)
			drawBulb(x, y, startZ, 1.0f, 0.0f, 0.0f, emissionStrength); // dim red
		else
			drawBulb(x, y, startZ, 0.0f, 1.0f, 0.0f, emissionStrength); // dim green
	}
	glBegin(GL_LINE_STRIP);
	glLineWidth(3);
	glColor3f(0.25f, 0.25f, 0.25f);
	for (int i = 0; i < numBulbs; i++) {
		float x = startX + i * 0.05f;
		float y = startY + 0.01f * sin(i);
		glNormal3f(0.0f, 1.0f, 1.0f);
		glVertex3f(x, y, startZ);
	}
	glEnd();
}

void drawBulb(float x, float y, float z, GLfloat r, GLfloat g, GLfloat b, GLfloat brightness) {
	glPushMatrix();
	glTranslatef(x, y, z);

	GLfloat emission[] = { r * brightness, g * brightness, b * brightness, 1.0f };   // glowing bulb color
	glMaterialfv(GL_FRONT, GL_EMISSION, emission);

	gluQuadricNormals(quadric, GLU_SMOOTH);
	gluSphere(quadric, 0.02f, 16, 16);

	GLfloat noEmission[] = { 0.0f, 0.0f, 0.0f, 1.0f };
	glMaterialfv(GL_FRONT, GL_EMISSION, noEmission);

	glPopMatrix();
}

void chocolateGateWrapper(float direction) {
	glColor3f(1.0f, 1.0f, 1.0f);
	glBindTexture(GL_TEXTURE_2D, textureCandy2Scene2);
	glBegin(GL_TRIANGLES);
	glTexCoord2f(0.5, 0.5);
	glVertex3f(0.0f, 0.0f, 0.0f);
	glTexCoord2f(1.0, 1.0);
	glVertex3f(0.2f * direction, 0.15f, 0.0f);
	glTexCoord2f(1.0, 0.0);
	glVertex3f(0.2f * direction, -0.15f, 0.0f);
	glEnd();
	glBindTexture(GL_TEXTURE_2D, 0);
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

void drawLeftPillar(void) {
	//function declaration
	void drawDecoratedSemiCircleWindow(float, float, float, float, float, float, float);
	void drawCastleTopZigZag(float, float, float, float, float, int);

	glColor3f(1.0f, 1.0f, 1.0f);
	glPushMatrix();
	glTranslatef(-0.5f, 0.2f, -0.02f);
	glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
	glBindTexture(GL_TEXTURE_2D, textureSprinkleScene2);
	glNormal3f(0.0f, 0.0f, 1.0f);
	gluCylinder(quadric, 0.12f, 0.12f, 0.6f, 32, 8);
	glBindTexture(GL_TEXTURE_2D, 0);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(-0.57f, 0.2f, 0.11f);
	//window
	glBegin(GL_QUADS);
	glColor3f(0.3529f, 0.2353f, 0.1373f);
	glVertex3f(0.03f, -0.17f, 0.011f);
	glVertex3f(0.17f, -0.17f, 0.011f);
	glVertex3f(0.17f, -0.2f, 0.011f);
	glVertex3f(0.03f, -0.2f, 0.011f);
	glEnd();
	drawDecoratedSemiCircleWindow(0.1f, -0.17f, 0.07f, 0.011f, 0.0f, 180.0f, 0.6f);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(-0.57f, 0.2f, 0.11f);

	drawCastleTopZigZag(-0.043f, -0.02f, 0.01f, 0.052f, 0.05f, 4);

	//top triangle
	glPushMatrix();
	glColor3f(1.0f, 1.0f, 1.0f);
	glBindTexture(GL_TEXTURE_2D, textureCandy1Scene2);
	glTranslatef(0.072f, 0.25f, -0.12f);
	glRotatef(90.f, 1.0f, 0.0f, 0.0f);
	glRotatef(90.f, 0.0f, 0.0f, 1.0f);
	gluCylinder(quadric, 0.0f, 0.12f, 0.25f, 32, 8);
	glBindTexture(GL_TEXTURE_2D, 0);
	glBindTexture(GL_TEXTURE_2D, textureCandy2Scene2);
	glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
	glTranslatef(0.0f, -0.05f, 0.0f);
	gluSphere(quadric, 0.05f, 30, 30);
	glBindTexture(GL_TEXTURE_2D, 0);
	glPopMatrix();
	glPopMatrix();
}

void drawRightPillar(void)
{
	//function declaration
	void drawDecoratedSemiCircleWindow(float, float, float, float, float, float, float);
	void drawCastleTopZigZag(float, float, float, float, float, int);

	glColor3f(1.0f, 1.0f, 1.0f);
	glPushMatrix();
	glTranslatef(0.5f, 0.2f, -0.02f);
	glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
	glBindTexture(GL_TEXTURE_2D, textureSprinkleScene2);
	glNormal3f(0.0f, 0.0f, 1.0f);
	gluCylinder(quadric, 0.12f, 0.12f, 0.6f, 32, 8);
	glBindTexture(GL_TEXTURE_2D, 0);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(0.37f, 0.2f, 0.11f);
	//window
	glBegin(GL_QUADS);
	glColor3f(0.3529f, 0.2353f, 0.1373f);
	glVertex3f(0.03f, -0.17f, 0.011f);
	glVertex3f(0.17f, -0.17f, 0.011f);
	glVertex3f(0.17f, -0.2f, 0.011f);
	glVertex3f(0.03f, -0.2f, 0.011f);
	glEnd();
	drawDecoratedSemiCircleWindow(0.1f, -0.17f, 0.07f, 0.011f, 0.0f, 180.0f, 0.6f);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(0.37f, 0.2f, 0.11f);

	drawCastleTopZigZag(-0.043f, -0.02f, 0.01f, 0.052f, 0.05f, 4);

	//top triangle
	glPushMatrix();
	glColor3f(1.0f, 1.0f, 1.0f);
	glBindTexture(GL_TEXTURE_2D, textureCandy1Scene2);
	glTranslatef(0.13f, 0.25f, -0.12f);
	glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
	glRotatef(90.0f, 0.0f, 0.0f, 1.0f);
	gluCylinder(quadric, 0.0f, 0.12f, 0.25f, 32, 8);
	glBindTexture(GL_TEXTURE_2D, 0);
	glBindTexture(GL_TEXTURE_2D, textureCandy2Scene2);
	glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
	glTranslatef(0.0f, -0.05f, 0.0f);
	gluSphere(quadric, 0.05f, 30, 30);
	glBindTexture(GL_TEXTURE_2D, 0);
	glPopMatrix();
	glPopMatrix();
}

void drawCastleTopZigZag(float startX, float startY, float startZ, float blockWidth, float blockHeight, int blockCount) {
	float gap = 0.03f;

	for (int i = 0; i < blockCount; i++) {
		float x = startX + i * (blockWidth + gap);
		float smallx = x + blockWidth;
		glBegin(GL_QUADS);
		glColor3f(0.3529f, 0.2353f, 0.1373f); // castle sand color
		glVertex3f(x, startY, startZ);
		glVertex3f(x + blockWidth, startY, startZ);
		glVertex3f(x + blockWidth, startY + blockHeight, startZ);
		glVertex3f(x, startY + blockHeight, startZ);

		if (i < blockCount - 1) {
			glVertex3f(smallx, startY, startZ);
			glVertex3f(smallx + gap, startY, startZ);
			glVertex3f(smallx + gap, startY + blockHeight - 0.03f, startZ);
			glVertex3f(smallx, startY + blockHeight - 0.03f, startZ);
		}
		glEnd();
	}
}

void drawDecoratedSemiCircleWindow(float centerX, float centerY, float radius, float zIndex, float startAngle, float endAngle, float colorDepth)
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

void UpdateCameraScene2(DWORD elapsedTime) {
	//functions declare
	float Lerp(float, float, float);
	float SmoothStep(float);

	float t; // Interpolation factor (0.0 to 1.0)

	if (elapsedTime < 7000) {
		gCameraState_Scene2 = CAMERA_IDLE;
	}
	else if (elapsedTime < 10000) {
		gCameraState_Scene2 = CAMERA_PAN_RIGHT;
	}
	else if (elapsedTime < 20000) {
		gCameraState_Scene2 = CAMERA_MOVE;
	}
	else if (elapsedTime < 23000) {
		gCameraState_Scene2 = CAMERA_PAN_LEFT;
	}
	else if (elapsedTime < 26000) {
		gCameraState_Scene2 = CAMERA_PAUSE_1;
	}
	else if (elapsedTime < 34000) {
		gCameraState_Scene2 = CAMERA_ZOOM_IN;
	}
	else if (elapsedTime < 42000) {
		gCameraState_Scene2 = CAMERA_ZOOM_OUT;
	}
	else if (elapsedTime < 45000) {
		gCameraState_Scene2 = CAMERA_PAUSE_2;
	}
	else {
		gCameraState_Scene2 = CAMERA_FINAL_ZOOM;
	}

	// Execute camera movements based on state
	switch (gCameraState_Scene2) {
	case CAMERA_IDLE:
		// Static camera for first 7 seconds
		gbCameraX_Scene2 = 0.0f;
		gbCameraY_Scene2 = 0.0f;
		gbCameraZ_Scene2 = 2.1f;
		gbLookAtX_Scene2 = 0.0f;
		gbLookAtY_Scene2 = 0.0f;
		gbLookAtZ_Scene2 = 0.0f;
		break;

	case CAMERA_PAN_RIGHT:
		// Pan from left to right (7-10 seconds)
		t = (float)(elapsedTime - 7000) / 3000.0f; // 0.0 to -0.3 over 3 seconds
		t = SmoothStep(t); 
		gbCameraX_Scene2 = Lerp(0.0f, -0.3f, t); // Move from 0 to -0.3
		gbCameraY_Scene2 = 0.0f; 
		gbCameraZ_Scene2 = Lerp(2.1f, 2.0f, t);
		gbLookAtX_Scene2 = gbCameraX_Scene2 * 0.1f; // Look slightly in movement direction
		break;

	case CAMERA_MOVE:
		// Pan from left to right (10-20 seconds)
		t = (float)(elapsedTime - 10000) / 10000.0f; 
		t = SmoothStep(t); 
		gbCameraX_Scene2 = Lerp(-0.3f, 0.3f, t); // Move from -0.3 to +0.3
		gbCameraY_Scene2 = 0.0f; 
		gbCameraZ_Scene2 = 2.0f; 
		gbLookAtX_Scene2 = gbCameraX_Scene2 * 0.1f; // Look slightly in movement direction
		break;

	case CAMERA_PAN_LEFT:
		// Pan back to center (20-23 seconds)
		t = (float)(elapsedTime - 20000) / 3000.0f;
		t = SmoothStep(t);
		gbCameraX_Scene2 = Lerp(0.3f, 0.0f, t); // Move from +0.3 back to 0
		gbCameraY_Scene2 = 0.0f;
		gbCameraZ_Scene2 = 2.0f;
		gbLookAtX_Scene2 = gbCameraX_Scene2 * 0.1f;
		break;

	case CAMERA_PAUSE_1:
		// Pause at center (23-26 seconds)
		gbCameraX_Scene2 = 0.0f;
		gbCameraY_Scene2 = 0.0f;
		gbCameraZ_Scene2 = 2.0f;
		gbLookAtX_Scene2 = 0.0f;
		gbLookAtY_Scene2 = 0.0f;
		gbLookAtZ_Scene2 = 0.0f;
		break;

	case CAMERA_ZOOM_IN:
		// Zoom in / move forward (26-34 seconds)
		t = (float)(elapsedTime - 26000) / 8000.0f;
		t = SmoothStep(t);
		gbCameraX_Scene2 = 0.0f;
		gbCameraY_Scene2 = 0.0f;
		gbCameraZ_Scene2 = Lerp(2.0f, 1.0f, t); // Move forward from 2 to 1
		gbLookAtY_Scene2 = 0.0f;
		break;

	case CAMERA_ZOOM_OUT:
		// Zoom out / move back (34-42 seconds)
		t = (float)(elapsedTime - 34000) / 8000.0f;
		t = SmoothStep(t);
		gbCameraX_Scene2 = 0.0f;
		gbCameraY_Scene2 = 0.0f; 
		gbCameraZ_Scene2 = Lerp(1.0f, 2.1f, t); // Move back from 1 to 2.1
		gbLookAtY_Scene2 = 0.0f;
		break;

	case CAMERA_PAUSE_2:
		// Brief pause at initial position (42-45 seconds)
		gbCameraX_Scene2 = 0.0f;
		gbCameraY_Scene2 = 0.0f;
		gbCameraZ_Scene2 = 2.1f;
		gbLookAtX_Scene2 = 0.0f;
		gbLookAtY_Scene2 = 0.0f;
		gbLookAtZ_Scene2 = 0.0f;
		break;

	case CAMERA_FINAL_ZOOM:
		// Final dramatic zoom in (45-54 seconds)
		t = (float)(elapsedTime - 45000) / 9000.0f;
		t = SmoothStep(t);
		gbCameraX_Scene2 = 0.0f;
		gbCameraY_Scene2 = 0.0f; 
		gbCameraZ_Scene2 = Lerp(2.1f, 0.5f, t); // Close zoom
		gbLookAtY_Scene2 = 0.0f;
		break;
	}
}

void UpdateScene2(void)
{
	//code
	 // Animate strength from 0.0 to 1.0 and back
	float speed = 0.001f;
	if (increasing) {
		emissionStrength += speed;
		if (emissionStrength >= 1.0f) increasing = FALSE;
	}
	else {
		emissionStrength -= speed;
		if (emissionStrength <= 0.0f) increasing = TRUE;
	}

	float transitionSpeed = 0.0005f;
	DWORD elapsedTime = GetCurrentSceneElapsedTime();
	DWORD startTime = GetCurrentSceneStartTime();

	// Camera movement logic based on elapsed time
	UpdateCameraScene2(elapsedTime);

	if (gbShowSceneTwo > 0.0f) {
		gbShowSceneTwo -= transitionSpeed;
		if (gbShowSceneTwo < 0.0f)
			gbShowSceneTwo = 0.0f;
	}
	if (elapsedTime > 50000) {
		gbShowSceneEnd = TRUE;
	}
	if (gbShowSceneThree < 1.0f && elapsedTime > 50000) {
		gbShowSceneThree += transitionSpeed;
		if (gbShowSceneThree > 1.0f)
			gbShowSceneThree = 1.0f;
	}
}

void CleanupScene2(void)
{
	// code
	if (textureSkyScene2) {
		glDeleteTextures(1, &textureSkyScene2);
		textureSkyScene2 = 0;
	}
	if (textureBiscuitScene2) {
		glDeleteTextures(1, &textureBiscuitScene2);
		textureBiscuitScene2 = 0;
	}
	if (textureSprinkleScene2) {
		glDeleteTextures(1, &textureSprinkleScene2);
		textureSprinkleScene2 = 0;
	}
	if (textureCandy1Scene2) {
		glDeleteTextures(1, &textureCandy1Scene2);
		textureCandy1Scene2 = 0;
	}
	if (textureCandy2Scene2) {
		glDeleteTextures(1, &textureCandy2Scene2);
		textureCandy2Scene2 = 0;
	}
	if (textureChocolateScene2) {
		glDeleteTextures(1, &textureChocolateScene2);
		textureChocolateScene2 = 0;
	}
	if (textureGrassScene2) {
		glDeleteTextures(1, &textureGrassScene2);
		textureGrassScene2 = 0;
	}
}

