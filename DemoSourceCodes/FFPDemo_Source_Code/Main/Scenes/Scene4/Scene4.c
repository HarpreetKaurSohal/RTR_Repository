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
#include "Scene4.h"
#include "../../SceneManager.h"

//#define STB_IMAGE_IMPLEMENTATION 
#include "stb_image.h"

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

#define GEM_COUNT 40
Gem roadGems[GEM_COUNT];

// Global variable declarations
//opengl related variables
extern FILE* gpFile;
extern GLUquadric* quadric;

static float gbShowSceneFour = 1.0f;
static float gbShowSceneFive = 0.0f;
static BOOL gbShowSceneEnd = FALSE;
static float gbZoomInCameraSceneFour = 1.0f;
static float gbZoomInLookAtSceneFour = 0.0f;

//texture
GLubyte biscuitScene4[TEXTURE_HEIGHT][TEXTURE_WIDTH][4];
GLubyte grassScene4[TEXTURE_HEIGHT][TEXTURE_WIDTH][4];
GLubyte skyScene4[TEXTURE_HEIGHT][TEXTURE_WIDTH][4];
GLuint textureBiscuitScene4;
GLuint textureGrassScene4;
GLuint textureBushScene4;
GLuint textureSkyScene4;

//Variables for lights
GLfloat lightPositionScene4[] = { 0.0f, 1.0f, 1.0f, 0.0f };
GLfloat lightDiffusedScene4[] = { 0.9f, 0.9f, 0.9f, 1.0f };
GLfloat lightAmbientScene4[] = { 0.1f, 0.1f, 0.1f, 1.0f };
GLfloat lightSpecularScene4[] = { 0.6f, 0.6f, 0.6f, 1.0f };

//Rotation angles
GLfloat angleFeathers = 0.0f;
GLfloat angleHead = 0.0f;
int directionFlag = 0;

//stub functions
int InitScene4(void)
{
	//function declaration
	void initGemsOnRoad(void);
	void makeBiscuitTexture(void);
	void makeGrassTexture(void);
	void makeSkyTexture(void);
	BOOL loadPNGTexture(GLuint * texture, const char*);
	void loadGeneratedTexture(
		void (*textureGenerator)(void),
		GLubyte * buffer,
		GLuint * textureID
	);

	//variables
	BOOL bResult = FALSE;

	//gems generation
	initGemsOnRoad();

	//texture loading
	loadGeneratedTexture(makeBiscuitTexture,
		&biscuitScene4[0][0][0],
		&textureBiscuitScene4);
	loadGeneratedTexture(makeGrassTexture,
		&grassScene4[0][0][0],
		&textureGrassScene4);
	loadGeneratedTexture(makeSkyTexture,
		&skyScene4[0][0][0],
		&textureSkyScene4);

	stbi_set_flip_vertically_on_load(TRUE);
	bResult = loadPNGTexture(&textureBushScene4, "Scenes/Scene4/bushes.png");
	if (bResult == FALSE)
	{
		fprintf(gpFile, "Loading of bushes texture failed!\n");
		return(-7);
	}

	glEnable(GL_TEXTURE_2D);

	//light configuration
	glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
	glLightfv(GL_LIGHT0, GL_POSITION, lightPositionScene4);
	glLightfv(GL_LIGHT0, GL_DIFFUSE, lightDiffusedScene4);
	glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmbientScene4);
	glLightfv(GL_LIGHT0, GL_SPECULAR, lightSpecularScene4);

	glEnable(GL_LIGHTING);
	glEnable(GL_LIGHT0);
	glEnable(GL_COLOR_MATERIAL);
	glEnable(GL_NORMALIZE);

	//InitScene4 quadric
	quadric = gluNewQuadric();
	gluQuadricNormals(quadric, GLU_SMOOTH);
	gluQuadricTexture(quadric, GL_TRUE);

	return 0;
}

static void initGemsOnRoad(void) {
	float zStart = -1.0f;
	float zEnd = -18.0f;
	float zStep = (zEnd - zStart) / GEM_COUNT;

	float colors[][3] = {
		{1.0f, 0.3f, 0.6f},   // pink
		{1.0f, 0.8f, 0.2f},   // yellow
		{0.5f, 0.6f, 1.0f},   // blue
		{0.3f, 1.0f, 0.5f},   // mint
		{0.9f, 0.4f, 0.2f}    // orange
	};

	for (int i = 0; i < GEM_COUNT; ++i) {
		float baseZ = zStart + i * zStep;
		roadGems[i].z = baseZ + 0.1f * i;
		roadGems[i].x = (i % 2 == 0 ? -1 : 1) * (0.1f + 0.1f * (i % 3)); // switch x side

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

static BOOL loadPNGTexture(GLuint* texture, const char* path)
{
	// Local Variable Declarations
	int width = 0, height = 0, bitDepth = 0;

	// Code
	unsigned char* texData = stbi_load(path, &width, &height, &bitDepth, STBI_rgb_alpha);
	if (!texData)
	{
		fprintf(gpFile, "Failed to load image!\n");
		return FALSE;
	}

	glGenTextures(1, texture);

	glPixelStorei(GL_UNPACK_ALIGNMENT, 4);

	glBindTexture(GL_TEXTURE_2D, *texture);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

	if (bitDepth == 3)
	{
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, (void*)texData);
	}
	else if (bitDepth == 4)
	{
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, (void*)texData);
	}
	else
	{
		fprintf(gpFile, "Texture InitScene4 image invalid!\n");
		return FALSE;
	}

	glBindTexture(GL_TEXTURE_2D, 0);

	stbi_image_free(texData);
	texData = NULL;

	return TRUE;
}

static void makeBiscuitTexture(void) {
	for (int y = 0; y < TEXTURE_HEIGHT; y++) {
		for (int x = 0; x < TEXTURE_WIDTH; x++) {
			// Soft gradient for base biscuitScene4 color
			float fy = (float)y / TEXTURE_HEIGHT;
			float fx = (float)x / TEXTURE_WIDTH;

			float gradient = 0.85f + 0.1f * fy;  // top-bottom darker
			float noise = 0.92f + 0.05f * ((rand() % 100) / 100.0f); // small crumbs

			float r = 0.92f * gradient * noise;
			float g = 0.75f * gradient * noise;
			float b = 0.50f * gradient * noise;

			// Simulate small circular indents in grid
			float radius = 0.01f;
			for (int iy = 1; iy < 8; iy++) {
				for (int ix = 1; ix < 8; ix++) {
					float cx = ix / 8.0f;
					float cy = iy / 8.0f;
					float dx = fx - cx;
					float dy = fy - cy;
					float dist = sqrt(dx * dx + dy * dy);
					if (dist < radius) {
						r *= 0.6f;
						g *= 0.5f;
						b *= 0.4f;
					}
				}
			}

			// Convert to RGBA
			biscuitScene4[y][x][0] = (GLubyte)(r * 255);
			biscuitScene4[y][x][1] = (GLubyte)(g * 255);
			biscuitScene4[y][x][2] = (GLubyte)(b * 255);
			biscuitScene4[y][x][3] = 255;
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

			grassScene4[y][x][0] = r;
			grassScene4[y][x][1] = g;
			grassScene4[y][x][2] = b;
			grassScene4[y][x][3] = a;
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

			skyScene4[y][x][0] = r;
			skyScene4[y][x][1] = g;
			skyScene4[y][x][2] = b;
			skyScene4[y][x][3] = a;
		}
	}
}

void DisplayScene4(void)
{
	//function declaratyion
	void drawRoof(void);
	void drawCandyRoad(void);
	void drawGrass(void);
	void drawSky(void);
	void drawPeacock(void);

	//code
	gluLookAt(0.0f, 0.1f, gbZoomInCameraSceneFour, 0.0f, 0.0f, gbZoomInLookAtSceneFour, 0.0f, 1.0f, 0.0f);

	//drawRoof
	drawRoof();
	//road
	drawCandyRoad();
	//grassScene4
	drawGrass();
	//skyScene4
	drawSky();
	//peacock
	drawPeacock();

	if (gbShowSceneFour >= 0.0f) {
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		glPushMatrix();
		glColor4f(0.0f, 0.0f, 0.0f, gbShowSceneFour);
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

		glColor4f(1.0f, 1.0f, 1.0f, gbShowSceneFive);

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

void drawPeacock(void) {
	//function declaration
	void commonCircle(float, float, float, float, float, BOOL);

	//head
	glPushMatrix();
	glTranslatef(-0.1f, -0.25f, -0.2f);
	glRotatef(angleHead, 0.0f, 0.0f, 1.0f);
	glPushMatrix();
	glScalef(1.0f, 0.8f, 1.0f);
	glColor3f(0.0f, 0.0f, 0.3f);
	commonCircle(0.0f, 0.0f, 0.02f, 360.0f, 0.0f, FALSE);
	glPopMatrix();
	//eyes
	glColor3f(1.0f, 1.0f, 1.0f);
	glNormal3f(0.0f, 0.0f, 1.0f);
	commonCircle(-0.001f, 0.002f, 0.004f, 360.0f, 0.005f, FALSE);
	//beak
	glBegin(GL_TRIANGLES);
	glNormal3f(0.0f, 0.0f, 1.0f);
	glColor3f(0.0f, 0.0f, 0.3f);
	glVertex3f(-0.019f, 0.005f, 0.0f);
	glVertex3f(-0.045f, 0.0f, 0.0f);
	glVertex3f(-0.019f, -0.005f, 0.0f);
	//crown
	glColor3f(0.0f, 0.47f, 0.0f);
	glVertex3f(0.0f, 0.019f, 0.0f);
	glVertex3f(0.0f, 0.04f, 0.0f);
	glVertex3f(0.02f, 0.04f, 0.0f);
	glEnd();
	glPopMatrix();

	//neck
	glBegin(GL_QUADS);
	glColor3f(0.0f, 0.0f, 0.3f);
	glVertex3f(-0.1f, -0.269f, -0.2f);
	glVertex3f(-0.085f, -0.25f, -0.2f);
	glVertex3f(-0.05f, -0.36f, -0.2f);
	glVertex3f(-0.08f, -0.4f, -0.2f);
	glEnd();
	//body
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.05f, -0.36f, -0.2f);
	glVertex3f(-0.08f, -0.4f, -0.2f);
	glVertex3f(0.1f, -0.425f, -0.2f);

	glVertex3f(0.0f, -0.335f, -0.2f);
	glVertex3f(0.02f, -0.315f, -0.2f);
	glVertex3f(0.1f, -0.425f, -0.2f);

	glColor3f(0.0f, 0.47f, 0.0f);
	glVertex3f(-0.05f, -0.36f, -0.2f);
	glVertex3f(-0.01f, -0.32f, -0.2f);
	glVertex3f(0.1f, -0.425f, -0.2f);

	glColor3f(1.0f, 0.40f, 0.0f);
	glVertex3f(-0.045f, -0.37f, -0.19f);
	glVertex3f(-0.01f, -0.34f, -0.19f);
	glVertex3f(0.07f, -0.41f, -0.19f);

	//legs
	glColor3f(0.3529f, 0.2353f, 0.1373f);
	glVertex3f(-0.02f, -0.4f, -0.21f);
	glVertex3f(0.0f, -0.4f, -0.21f);
	glVertex3f(-0.01f, -0.5f, -0.21f);

	glVertex3f(0.01f, -0.4f, -0.21f);
	glVertex3f(0.03f, -0.4f, -0.21f);
	glVertex3f(0.04f, -0.5f, -0.21f);
	glEnd();

	//feathers
	glPushMatrix();
	glTranslatef(0.1f, -0.425f, -0.2f);
	glRotatef(angleFeathers, 0.0f, 0.0f, 1.0f);
	glBegin(GL_TRIANGLES);
	glColor3f(0.0f, 0.0f, 0.51f);
	glVertex3f(0.0f, 0.0f, 0.0f);
	glVertex3f(-0.06f, 0.12f, 0.0f);
	glVertex3f(-0.025f, 0.12f, 0.0f);

	glColor3f(0.0f, 0.0f, 0.71f);
	glVertex3f(0.0f, 0.0f, 0.0f);
	glVertex3f(-0.032f, 0.15f, 0.0f);
	glVertex3f(0.01f, 0.15f, 0.0f);

	glColor3f(0.0f, 0.0f, 0.51f);
	glVertex3f(0.0f, 0.0f, 0.0f);
	glVertex3f(0.0f, 0.2f, 0.0f);
	glVertex3f(0.05f, 0.2f, 0.0f);

	glColor3f(0.0f, 0.22f, 0.82f);
	glVertex3f(0.0f, 0.0f, 0.0f);
	glVertex3f(0.035f, 0.14f, 0.0f);
	glVertex3f(0.06f, 0.1f, 0.0f);

	glColor3f(0.0f, 0.0f, 0.51f);
	glVertex3f(0.0f, 0.0f, 0.0f);
	glVertex3f(0.04f, 0.07f, 0.0f);
	glVertex3f(0.07f, 0.04f, 0.0f);

	glEnd();
	glPopMatrix();
}

static void drawSky(void) {
	glColor3f(1.0f, 1.0f, 1.0f);
	glBindTexture(GL_TEXTURE_2D, textureSkyScene4);
	glBegin(GL_QUADS);
	glNormal3f(0.0f, 0.0f, 1.0f);
	glTexCoord2f(0.0f, 1.0f);
	glVertex3f(-30.0f, 15.0f, -31.0f);
	glTexCoord2f(1.0f, 1.0f);
	glVertex3f(30.0f, 15.0f, -31.0f);
	glTexCoord2f(1.0f, 0.0f);
	glVertex3f(30.0f, -5.0f, -31.0f);
	glTexCoord2f(0.0f, 0.0f);
	glVertex3f(-30.0f, -5.0f, -31.0f);
	glEnd();
	glBindTexture(GL_TEXTURE_2D, 0);
}

void drawGrass(void) {
	glColor3f(1.0f, 1.0f, 1.0f);
	glBindTexture(GL_TEXTURE_2D, textureGrassScene4);
	glBegin(GL_QUADS);
	glNormal3f(0.0f, 1.0f, 0.0f);
	glTexCoord2f(0.0f, 0.0f);
	glVertex3f(-10.0f, -0.75f, 0.2f);
	glTexCoord2f(1.0f, 0.0f);
	glVertex3f(10.0f, -0.75f, 0.2f);
	glTexCoord2f(1.0f, 1.0f);
	glVertex3f(10.0f, -0.75f, -30.0f);
	glTexCoord2f(0.0f, 1.0f);
	glVertex3f(-10.0f, -0.75f, -30.0f);
	glEnd();
	glBindTexture(GL_TEXTURE_2D, 0);
}

static void drawCandyRoad(void) {
	void drawCandyGem(float, float, float, float, float, float);
	void drawBushesWithFlowers(void);

	// Draw base straight road with wider range and length
	glBegin(GL_QUAD_STRIP);
	glNormal3f(0.0f, 1.0f, 0.0f);
	glColor3f(0.96f, 0.89f, 0.67f); // Soft yellow-beige

	for (float z = -0.7f; z >= -20.0f; z -= 0.2f) {
		float offset = 0.1f * sinf(z * 1.5f); // subtle curve
		glVertex3f(-0.5f + offset, -0.6f, z);
		glVertex3f(0.5f + offset, -0.6f, z);
	}
	glEnd();

	// Draw candy gems on the road
	for (int i = 0; i < GEM_COUNT; i++) {
		float z = roadGems[i].z;
		float offset = 0.1f * sinf(z * 2.5f); // match road curve
		float x = offset + roadGems[i].x;
		drawCandyGem(x, -0.59f, z, roadGems[i].r, roadGems[i].g, roadGems[i].b);
	}

	// Draw bushes along the road sides (left and right)
	drawBushesWithFlowers();
}

void drawBushesWithFlowers(void) {
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glBindTexture(GL_TEXTURE_2D, textureBushScene4);

	for (float z = -3.0f; z >= -18.0f; z -= 1.5f) {
		float offset = 0.1f * sinf(z * 1.5f);

		// ==== Green Bushes ====
		// Left
		glPushMatrix();
		glTranslatef(-0.65f, -0.5f, z);
		glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
		glRotatef(100.0f, 0.0f, 1.0f, 0.0f);
		glRotatef(25.0f, 0.0f, 0.0f, 1.0f);
		gluSphere(quadric, 0.15f, 30, 30);
		glPopMatrix();

		// Right
		glPushMatrix();
		glTranslatef(0.68f, -0.5f, z);
		glRotatef(100.0f, 0.0f, 1.0f, 0.0f);
		glRotatef(25.0f, 0.0f, 0.0f, 1.0f);
		gluSphere(quadric, 0.15f, 30, 30);
		glPopMatrix();
	}
	glBindTexture(GL_TEXTURE_2D, 0);
	glDisable(GL_BLEND);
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

void drawRoof(void) {
	glColor3f(1.0f, 1.0f, 1.0f);
	//floor
	glBindTexture(GL_TEXTURE_2D, textureBiscuitScene4);
	glBegin(GL_QUADS);
	glNormal3f(0.0f, 1.0f, 0.0f);
	glTexCoord2f(0.0f, 1.0f);
	glVertex3f(-0.5f, -0.5f, -0.8f);
	glTexCoord2f(1.0f, 1.0f);
	glVertex3f(0.5f, -0.5f, -0.8f);
	glTexCoord2f(1.0f, 0.0f);
	glVertex3f(0.5f, -0.5f, 0.2f);
	glTexCoord2f(0.0f, 0.0f);
	glVertex3f(-0.5f, -0.5f, 0.2f);

	//right
	glNormal3f(-1.0f, 0.0f, 0.0f);
	glTexCoord2f(0.0f, 0.0f);
	glVertex3f(0.5f, -0.5f, -0.8f);
	glTexCoord2f(1.0f, 0.0f);
	glVertex3f(0.5f, -0.5f, 0.2f);
	glTexCoord2f(1.0f, 1.0f);
	glVertex3f(0.5f, -0.3f, 0.2f);
	glTexCoord2f(0.0f, 1.0f);
	glVertex3f(0.5f, -0.3f, -0.8f);

	//left
	glNormal3f(1.0f, 0.0f, 0.0f);
	glTexCoord2f(1.0f, 0.0f);
	glVertex3f(-0.5f, -0.5f, -0.8f);
	glTexCoord2f(0.0f, 0.0f);
	glVertex3f(-0.5f, -0.5f, 0.2f);
	glTexCoord2f(0.0f, 1.0f);
	glVertex3f(-0.5f, -0.3f, 0.2f);
	glTexCoord2f(1.0f, 1.0f);
	glVertex3f(-0.5f, -0.3f, -0.8f);

	//front
	glNormal3f(0.0f, 0.0f, 1.0f);
	glTexCoord2f(0.0f, 0.0f);
	glVertex3f(-0.5f, -0.5f, -0.8f);
	glTexCoord2f(1.0f, 0.0f);
	glVertex3f(0.5f, -0.5f, -0.8f);
	glTexCoord2f(1.0f, 1.0f);
	glVertex3f(0.5f, -0.3f, -0.8f);
	glTexCoord2f(0.0f, 1.0f);
	glVertex3f(-0.5f, -0.3f, -0.8f);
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

void UpdateScene4(void)
{
	//code
	//transition
	float zoomingSpeed = 0.0005f;
	float transitionSpeed = 0.0005f;
	DWORD elapsedTime = GetCurrentSceneElapsedTime();

	if (elapsedTime > 9000 && elapsedTime < 17000) {
		gbZoomInCameraSceneFour -= zoomingSpeed;
		gbZoomInLookAtSceneFour -= zoomingSpeed;
	}

	if (gbShowSceneFour > 0.0f) {
		gbShowSceneFour -= transitionSpeed;
		if (gbShowSceneFour < 0.0f)
			gbShowSceneFour = 0.0f;
	}
	if (elapsedTime > 14000) {
		gbShowSceneEnd = TRUE;
	}
	if (gbShowSceneFive < 1.0f && elapsedTime > 14000) {
		gbShowSceneFive += transitionSpeed;
		if (gbShowSceneFive > 1.0f)
			gbShowSceneFive = 1.0f;
	}

	if (angleFeathers <= -20.0f)
	{
		directionFlag = 1; 
	}
	else if (angleFeathers >= 0.0f)
	{
		directionFlag = 0; 
	}

	if (directionFlag)
	{
		angleFeathers += 0.05f;
		angleHead -= 0.05f;
	}
	else
	{
		angleFeathers -= 0.05f;
		angleHead += 0.05f;
	}
}

void CleanupScene4(void)
{
	// code
	if (textureSkyScene4) {
		glDeleteTextures(1, &textureSkyScene4);
		textureSkyScene4 = 0;
	}
	if (textureBiscuitScene4) {
		glDeleteTextures(1, &textureBiscuitScene4);
		textureBiscuitScene4 = 0;
	}
	if (textureBushScene4) {
		glDeleteTextures(1, &textureBushScene4);
		textureBushScene4 = 0;
	}
	if (textureGrassScene4) {
		glDeleteTextures(1, &textureGrassScene4);
		textureGrassScene4 = 0;
	}
}

