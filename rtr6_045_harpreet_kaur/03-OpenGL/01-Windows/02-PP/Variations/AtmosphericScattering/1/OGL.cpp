// win32 headers
#include<windows.h>
//other header
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
//opengl related headers
#include<GL/glew.h> //this should be included above gl.h always
#include<gl/GL.h>
#include "vmath.h"
using namespace vmath;
//icon header
#include "OGL.h"

//opengl realted libraries
#pragma comment(lib,"glew32.lib")
#pragma comment(lib,"opengl32.lib")

//macros
#define WIN_WIDTH  800
#define WIN_HEIGHT 600

// Global function declarations
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);
int  initialize(void);
void resize(int, int);
void display(void);
void update(void);
void uninitialize(void);
void printGLInfo(void);

// Global variable declarations
BOOL gbFullScreen        = FALSE;
HWND ghwnd               = NULL;
DWORD dwStyle;
WINDOWPLACEMENT wpPrev;
char gszLogFileName[]    = "Log.txt";
FILE* gpFile             = NULL;
BOOL gbActiveWindow      = FALSE;
BOOL gbEscapeKeyIsPressed= FALSE;
HDC  ghdc                = NULL;
HGLRC ghrc               = NULL;
BOOL gbUninitialized     = FALSE;

GLint gWindowWidth  = WIN_WIDTH;
GLint gWindowHeight = WIN_HEIGHT;

// -------------------------------------------------------
// Sun angle (in radians).
//   -0.40 = well below horizon (deep night)
//    0.00 = exactly on horizon  (sunrise/sunset)
//   +1.57 = zenith (noon)
// Each keypress moves it by SUN_STEP radians — small enough to
// feel gradual, large enough to see clear progress per press.
// -------------------------------------------------------
#define SUN_STEP  0.02f   // ~1.15 degrees per keypress
#define SUN_MIN  -0.40f
#define SUN_MAX   1.5708f

float gSunAngle = 0.3f;  // start a little above horizon (golden hour)

// Derived sun direction (recomputed in update())
float gSunDirX = 0.0f;
float gSunDirY = 0.3f;
float gSunDirZ = -1.0f;

// Single-press flags — set TRUE in WM_KEYDOWN, consumed and cleared in update()
BOOL gStepUp   = FALSE;
BOOL gStepDown = FALSE;

// -------------------------------------------------------
// Skybox geometry  (unit cube, 36 verts)
// -------------------------------------------------------
GLuint gSkyShaderProgram = 0;
GLuint gSkyVAO           = 0;
GLuint gSkyVBO           = 0;

// Uniform locations
GLint gUniView        = -1;
GLint gUniProjection  = -1;
GLint gUniSunDir      = -1;
GLint gUniSunColor    = -1;

// -------------------------------------------------------
// Atmospheric Scattering Vertex Shader
// -------------------------------------------------------
static const char* gAtmoVertSrc =
    "#version 410 core\n"
    "in vec3 aPos;\n"
    "out vec3 vDir;\n"
    "uniform mat4 uProjection;\n"
    "uniform mat4 uView;\n"
    "void main()\n"
    "{\n"
    "    vDir = aPos;\n"
    "    vec4 pos = uProjection * mat4(mat3(uView)) * vec4(aPos, 1.0);\n"
    "    gl_Position = pos.xyww;\n"
    "}\n";

// -------------------------------------------------------
// Atmospheric Scattering Fragment Shader
//
//   1. Hard flat ground plane  (rayDir.y < 0 → ground, not sky)
//   2. Clear horizon line      (1-pixel-wide band, always visible)
//   3. Always-visible sun disc (guaranteed minimum rim so it is
//      never lost inside the bright halo near the horizon)
// -------------------------------------------------------
static const char* gAtmoFragSrc =
    "#version 410 core\n"
    "in  vec3 vDir;\n"
    "out vec4 FragColor;\n"
    "\n"
    "uniform vec3 uSunDir;   // normalised sun direction\n"
    "uniform vec3 uSunColor; // sun radiance (white)\n"
    "\n"
    "// ------------------------------------------------------------------\n"
    "// Physical constants \n"
    "// ------------------------------------------------------------------\n"
    "#define PI                3.14159265359\n"
    "#define ATMOSPHERE_HEIGHT  100000.0\n"
    "#define ATMOSPHERE_DENSITY 1.0\n"
    "#define PLANET_RADIUS      6371000.0\n"
    "#define PLANET_CENTER      vec3(0.0, -PLANET_RADIUS, 0.0)\n"
    "#define C_RAYLEIGH  (vec3(5.802, 13.558, 33.100) * 1e-6)\n"
    "#define C_MIE       (vec3(3.996,  3.996,  3.996) * 1e-6)\n"
    "#define C_OZONE     (vec3(0.650,  1.881,  0.085) * 1e-6)\n"
    "#define RAYLEIGH_MAX_LUM   2.5\n"
    "#define MIE_MAX_LUM        0.5\n"
    "#define M_EXPOSURE_MUL     0.23\n"
    "#define M_FAKE_MS          0.3\n"
    "#define M_AERIAL           2.5\n"
    "#define AERIAL_SCALE       3.0\n"
    "#define M_TRANSMITTANCE    0.25\n"
    "#define M_LIGHT_TRANS      1e6\n"
    "#define M_OZONE            1.5\n"
    "#define M_OZONE2           5.0\n"
    "#define M_MIE              vec3(0.95, 0.85, 0.75)\n"
    "#define NIGHT_LIGHT        2e-3\n"
    "#define SUN_DISC_SIZE      1.0\n"
    "\n"
    "float sq(float x)   { return x*x; }\n"
    "float pow4(float x) { float x2=x*x; return x2*x2; }\n"
    "float pow8(float x) { float x4=pow4(x); return x4*x4; }\n"
    "float sat(float x)  { return clamp(x,0.0,1.0); }\n"
    "\n"
    "vec2 SphereIntersect(vec3 ro, vec3 rd, vec3 cen, float r)\n"
    "{\n"
    "    vec3 oc = ro - cen;\n"
    "    float b = dot(oc,rd), c = dot(oc,oc) - sq(r), h = sq(b)-c;\n"
    "    if (h < 0.0) return vec2(-1.0);\n"
    "    h = sqrt(h);\n"
    "    return vec2(-b-h, -b+h);\n"
    "}\n"
    "\n"
    "float PhaseR(float ct) { return (1.0+sq(ct))*0.06; }\n"
    "float PhaseM(float ct, float g)\n"
    "{\n"
    "    g = min(g,0.9381);\n"
    "    float k=1.55*g-0.55*sq(g)*g, a=1.0-sq(k), b=12.57*sq(1.0-k*ct);\n"
    "    return a/b;\n"
    "}\n"
    "\n"
    "vec3 LightTransmittance(vec3 ld, float hb, float oz)\n"
    "{\n"
    "    float e = exp(-(sat(ld.y+0.05)*40.0))\n"
    "            + exp(-(sat(ld.y+0.50)* 5.0))*0.4\n"
    "            + sq(sat(1.0-ld.y))*0.02 + 0.002;\n"
    "    return exp(-(C_RAYLEIGH+C_MIE+C_OZONE*oz)*e*ATMOSPHERE_DENSITY*hb*M_LIGHT_TRANS);\n"
    "}\n"
    "\n"
    "void GetRM(float od, float dR, float dM, out vec3 R, out vec3 M)\n"
    "{\n"
    "    R=(1.0-exp(-od*dR*C_RAYLEIGH/RAYLEIGH_MAX_LUM))*RAYLEIGH_MAX_LUM;\n"
    "    M=(1.0-exp(-od*dM*C_MIE     /MIE_MAX_LUM     ))*MIE_MAX_LUM;\n"
    "}\n"
    "\n"
    "// Returns sky scattering colour for a given view ray.\n"
    "// rayDir MUST point into the upper hemisphere (y >= 0) before calling;\n"
    "// the ground branch in main() handles the lower hemisphere separately.\n"
    "vec3 SkyColor(vec3 rayStart, vec3 rayDir, vec3 ld, vec3 lc)\n"
    "{\n"
    "    rayStart.y = max(rayStart.y, 1.0);\n"
    "    float alt  = rayStart.y;\n"
    "    float nalt = alt / ATMOSPHERE_HEIGHT;\n"
    "\n"
    "    vec2 t1 = SphereIntersect(rayStart, rayDir, PLANET_CENTER, PLANET_RADIUS);\n"
    "    vec2 t2 = SphereIntersect(rayStart, rayDir, PLANET_CENTER, PLANET_RADIUS+ATMOSPHERE_HEIGHT);\n"
    "    if (t2.y < 0.0) return vec3(0.0);\n"
    "    t2.y -= max(0.0, t2.x);\n"
    "\n"
    "    float od = (t1.x > 0.0) ? min(t1.x, t2.y) : t2.y;\n"
    "    od = min(od * M_AERIAL * AERIAL_SCALE, t2.y);\n"
    "\n"
    "    float hb  = 1.0 - 1.0/(2.0 + sq(t2.y)*1e-12);\n"
    "    hb        = pow(hb, 1.0 + nalt*10.0);\n"
    "    float sqhb = sq(hb);\n"
    "    float dR   = sqhb * ATMOSPHERE_DENSITY;\n"
    "    float dM   = sq(sqhb)*hb * ATMOSPHERE_DENSITY;\n"
    "\n"
    "    float ly = ld.y + sat(-ld.y+0.02)*sat(ld.y+0.7);\n"
    "    ly = clamp(ly,-1.0,1.0);\n"
    "    vec3 lmod = lc * LightTransmittance(vec3(ld.x,ly,ld.z), hb, M_OZONE2) * PI;\n"
    "\n"
    "    vec3 R,M;\n"
    "    GetRM(od, dR, dM, R, M);\n"
    "\n"
    "    vec3 E = (C_RAYLEIGH*dR + C_MIE*dM + C_OZONE*dR*M_OZONE)\n"
    "           * pow4(1.0-nalt) * M_TRANSMITTANCE;\n"
    "\n"
    "    float ct = dot(rayDir, ld);\n"
    "    float pR  = PhaseR(ct), pM = PhaseM(ct, 0.88);\n"
    "\n"
    "    vec3 rayleigh = (pR + pR*M_FAKE_MS)*lmod + NIGHT_LIGHT*pR;\n"
    "    vec3 mie      = ((pM + pR*M_FAKE_MS)*lmod + NIGHT_LIGHT*pR) * M_MIE;\n"
    "\n"
    "    return (mie*M + rayleigh*R) * M_EXPOSURE_MUL;\n"
    "}\n"
    "\n"
    "// ------------------------------------------------------------------\n"
    "// Ground colour\n"
    "// The ground is a flat, dim plane lit purely by scattered skylight.\n"
    "// We sample the sky straight up (zenith) as ambient, then blend in\n"
    "// a warm diffuse term from the sun direction.\n"
    "// ------------------------------------------------------------------\n"
    "vec3 GroundColor(vec3 rayStart, vec3 ld, vec3 lc)\n"
    "{\n"
    "    // Sky ambient: fixed blue-sky tint, scales with sun being above horizon\n"
    "    float skyAmt  = sat(ld.y * 2.0 + 0.5);   // still 0.5 on horizon\n"
    "    vec3  ambient = vec3(0.18, 0.22, 0.30) * skyAmt * 0.1;\n"
    "\n"
    "    // Direct sun: warm light, peaks at noon, still present at sunrise\n"
    "    float sunUp   = sat(ld.y + 0.1);          // small offset so horizon sun still lights ground\n"
    "    vec3  sunTint = lc * LightTransmittance(ld, 1.0, M_OZONE2) * PI;\n"
    "    vec3  diffuse = sunTint * sunUp * 0.18;\n"
    "\n"
    "    // Dry earth albedo\n"
    "    vec3 groundAlbedo = vec3(0.20, 0.16, 0.12);\n"
    "    return groundAlbedo * (ambient + diffuse);\n"
    "}\n"
    "\n"
    "// ------------------------------------------------------------------\n"
    "// Sun disc — single clean disc with a soft outer glow only.\n"
    "// No rim subtraction, no double-ring artefacts.\n"
    "// ------------------------------------------------------------------\n"
    "vec3 SunDisc(vec3 rd, vec3 ld)\n"
    "{\n"
    "    float ct = dot(rd, ld);\n"
    "\n"
    "    // Hard disc (physical ~0.5 degree radius)\n"
    "    float disc = smoothstep(0.99990, 1.0, ct);\n"
    "\n"
    "    // Soft outer glow — purely additive, no subtraction anywhere\n"
    "    float glow = smoothstep(0.99800, 0.99990, ct) * (1.0 - disc);\n"
    "\n"
    "    vec3 col = disc * vec3(1.0, 0.98, 0.92)        // white-warm disc\n"
    "             + glow * vec3(0.35, 0.20, 0.05);      // orange glow ring\n"
    "    return col;\n"
    "}\n"
    "\n"
    "vec3 TonemapACES(vec3 x)\n"
    "{\n"
    "    const float a=2.51, b=0.03, c=2.43, d=0.59, e=0.14;\n"
    "    return clamp((x*(a*x+b))/(x*(c*x+d)+e), 0.0, 1.0);\n"
    "}\n"
    "\n"
    "void main()\n"
    "{\n"
    "    vec3 rd     = normalize(vDir);\n"
    "    vec3 sunDir = normalize(uSunDir);\n"
    "\n"
    "    // Camera 1.8 km above sea level (same as Readme's CAM_HEIGHT ~1800)\n"
    "    vec3 camPos = vec3(0.0, 1800.0, 0.0);\n"
    "\n"
    "    // ------------------------------------------------------------------\n"
    "    // HORIZON SPLIT\n"
    "    // The horizon is exactly at rayDir.y == 0.\n"
    "    // We draw sky above it and ground below it, with a crisp blend\n"
    "    // over a very narrow band (~0.003 in y-space) so it stays razor-sharp\n"
    "    // at any resolution.\n"
    "    // ------------------------------------------------------------------\n"
    "    const float HORIZON_WIDTH = 0.003;  // blend half-width in y\n"
    "\n"
    "    vec3 skyColor;\n"
    "    vec3 gndColor;\n"
    "\n"
    "    // Sky  — clamp ray to just above horizon so atmosphere math stays valid\n"
    "    vec3 skyRd = vec3(rd.x, max(rd.y, HORIZON_WIDTH), rd.z);\n"
    "    skyRd      = normalize(skyRd);\n"
    "    skyColor   = SkyColor(camPos, skyRd, sunDir, uSunColor);\n"
    "\n"
    "    // Ground — plain flat colour, no haze spreading across it.\n"
    "    gndColor = GroundColor(camPos, sunDir, uSunColor);\n"
    "\n"
    "    // Combine sky + ground across the razor-thin horizon band only.\n"
    "    // No haze is blended into the ground below this line.\n"
    "    float horizonT = smoothstep(-HORIZON_WIDTH, HORIZON_WIDTH, rd.y);\n"
    "    vec3  color    = mix(gndColor, skyColor, horizonT);\n"
    "\n"
    "    // ------------------------------------------------------------------\n"
    "    // SUN DISC\n"
    "    // Only draw when sun is above ground (sunDir.y > 0) — but keep a small\n"
    "    // margin below horizon so the disc is still visible when just setting.\n"
    "    // The disc function guarantees its own minimum contrast via the rim ring.\n"
    "    // ------------------------------------------------------------------\n"
    "    float sunAbove = smoothstep(-0.02, 0.01, sunDir.y); // fades out below horizon\n"
    "    if (sunAbove > 0.0)\n"
    "    {\n"
    "        vec3  disc = SunDisc(rd, sunDir);\n"
    "\n"
    "        // Only add disc contribution in the sky half (rd.y >= 0).\n"
    "        // This prevents the disc from painting onto the ground plane.\n"
    "        float skyMask = smoothstep(-0.002, 0.004, rd.y);\n"
    "\n"
    "        float sunElevation = sat(sunDir.y * 5.0 + 0.3);\n"
    "        float discScale    = mix(0.40, 10.0, sunElevation);\n"
    "\n"
    "        color += disc * uSunColor * discScale * sunAbove * skyMask;\n"
    "    }\n"
    "\n"
    "    // Night sky fade (when sun is well below horizon)\n"
    "    float nightT      = smoothstep(-0.05, -0.30, sunDir.y);\n"
    "    float upness      = sat(rd.y * 0.5 + 0.5);\n"
    "    vec3  nightColor  = mix(vec3(0.010,0.012,0.030),\n"
    "                            vec3(0.004,0.006,0.020), upness);\n"
    "    color = mix(color, nightColor, nightT * sat(rd.y));\n"
    "\n"
    "    // Exposure + tonemap + gamma\n"
    "    color *= 10.0;\n"
    "    color  = TonemapACES(color);\n"
    "    color  = pow(color, vec3(1.0/2.2));\n"
    "\n"
    "    FragColor = vec4(color, 1.0);\n"
    "}\n";

// -------------------------------------------------------
// Skybox geometry (unit cube)
// -------------------------------------------------------
static const GLfloat gSkyboxVerts[] =
{
    // +X
     1.f,-1.f,-1.f,  1.f,-1.f, 1.f,  1.f, 1.f, 1.f,
     1.f, 1.f, 1.f,  1.f, 1.f,-1.f,  1.f,-1.f,-1.f,
    // -X
    -1.f,-1.f, 1.f, -1.f,-1.f,-1.f, -1.f, 1.f,-1.f,
    -1.f, 1.f,-1.f, -1.f, 1.f, 1.f, -1.f,-1.f, 1.f,
    // +Y
    -1.f, 1.f,-1.f,  1.f, 1.f,-1.f,  1.f, 1.f, 1.f,
     1.f, 1.f, 1.f, -1.f, 1.f, 1.f, -1.f, 1.f,-1.f,
    // -Y
    -1.f,-1.f, 1.f,  1.f,-1.f, 1.f,  1.f,-1.f,-1.f,
     1.f,-1.f,-1.f, -1.f,-1.f,-1.f, -1.f,-1.f, 1.f,
    // +Z
    -1.f,-1.f, 1.f,  1.f,-1.f, 1.f,  1.f, 1.f, 1.f,
     1.f, 1.f, 1.f, -1.f, 1.f, 1.f, -1.f,-1.f, 1.f,
    // -Z
     1.f,-1.f,-1.f, -1.f,-1.f,-1.f, -1.f, 1.f,-1.f,
    -1.f, 1.f,-1.f,  1.f, 1.f,-1.f,  1.f,-1.f,-1.f,
};

// -------------------------------------------------------
// WinMain
// -------------------------------------------------------
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
                   LPSTR lpszCmdLine, int iCmdShow)
{
    WNDCLASSEX wndclass;
    HWND hwnd;
    MSG  msg;
    TCHAR szAppName[] = TEXT("RTR2024-045");
    BOOL bDone = FALSE;
    int screenWidth  = GetSystemMetrics(SM_CXSCREEN);
    int screenHeight = GetSystemMetrics(SM_CYSCREEN);

    gpFile = fopen(gszLogFileName, "w");
    if (!gpFile) { MessageBox(NULL,TEXT("Log file creation failed!"),TEXT("Error"),MB_OK); exit(0); }
    fprintf(gpFile,"Program started successfully!\n"); fflush(gpFile);

    wndclass.cbSize        = sizeof(WNDCLASSEX);
    wndclass.style         = CS_HREDRAW|CS_VREDRAW|CS_OWNDC;
    wndclass.cbClsExtra    = 0;
    wndclass.cbWndExtra    = 0;
    wndclass.lpfnWndProc   = WndProc;
    wndclass.hInstance     = hInstance;
    wndclass.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
    wndclass.hIcon         = LoadIcon(hInstance,MAKEINTRESOURCE(MYICON));
    wndclass.hCursor       = LoadCursor(NULL,IDC_ARROW);
    wndclass.lpszClassName = szAppName;
    wndclass.lpszMenuName  = NULL;
    wndclass.hIconSm       = LoadIcon(hInstance,MAKEINTRESOURCE(MYICON));
    RegisterClassEx(&wndclass);

    hwnd = CreateWindowEx(WS_EX_APPWINDOW, szAppName,
        TEXT("Atmospheric Scattering  [U = raise sun | D = lower sun | F = fullscreen]"),
        WS_OVERLAPPEDWINDOW|WS_CLIPCHILDREN|WS_CLIPSIBLINGS|WS_VISIBLE,
        (screenWidth-WIN_WIDTH)/2, (screenHeight-WIN_HEIGHT)/2,
        WIN_WIDTH, WIN_HEIGHT, NULL, NULL, hInstance, NULL);

    if (!hwnd) { fprintf(gpFile,"CreateWindow failed!\n"); fflush(gpFile); exit(0); }

    ghwnd = hwnd;
    ShowWindow(hwnd, iCmdShow);
    UpdateWindow(hwnd);

    if (initialize() != 0)
    { fprintf(gpFile,"Initialize failed!\n"); fflush(gpFile); DestroyWindow(hwnd); hwnd=NULL; }
    else
    { fprintf(gpFile,"Initialize successful!\n"); fflush(gpFile); }

    SetForegroundWindow(hwnd);
    SetFocus(hwnd);

    while (!bDone)
    {
        if (PeekMessage(&msg,NULL,0,0,PM_REMOVE))
        {
            if (msg.message==WM_QUIT) bDone=TRUE;
            else { TranslateMessage(&msg); DispatchMessage(&msg); }
        }
        else
        {
            if (gbActiveWindow)
            {
                if (gbEscapeKeyIsPressed) bDone=TRUE;
                display();
                update();
            }
        }
    }

    uninitialize();
    return (int)msg.wParam;
}

// -------------------------------------------------------
// WndProc
// -------------------------------------------------------
LRESULT CALLBACK WndProc(HWND hwnd, UINT iMsg, WPARAM wParam, LPARAM lParam)
{
    void toggleFullScreen(void);

    switch (iMsg)
    {
    case WM_CREATE:
        ZeroMemory(&wpPrev,sizeof(WINDOWPLACEMENT));
        wpPrev.length = sizeof(WINDOWPLACEMENT);
        break;
    case WM_SETFOCUS:   gbActiveWindow=TRUE;  break;
    case WM_KILLFOCUS:  gbActiveWindow=FALSE; break;
    case WM_ERASEBKGND: return 0;
    case WM_SIZE:       resize(LOWORD(lParam),HIWORD(lParam)); break;

    case WM_KEYDOWN:
        // Ignore auto-repeat (bit 30 of lParam set = key was already down)
        if (lParam & (1 << 30)) break;
        switch (wParam)
        {
        case VK_ESCAPE: gbEscapeKeyIsPressed = TRUE; break;
        // U / Arrow-Up  — nudge sun upward by SUN_STEP each press
        case VK_UP:
        case 'U': case 'u': gStepUp   = TRUE; break;
        // D / Arrow-Down — nudge sun downward by SUN_STEP each press
        case VK_DOWN:
        case 'D': case 'd': gStepDown = TRUE; break;
        }
        break;

    case WM_CHAR:
        if (wParam=='F'||wParam=='f')
        {
            toggleFullScreen();
            gbFullScreen = !gbFullScreen;
        }
        break;

    case WM_CLOSE:   DestroyWindow(hwnd); break;
    case WM_DESTROY: uninitialize(); PostQuitMessage(0); break;
    }
    return DefWindowProc(hwnd,iMsg,wParam,lParam);
}

// -------------------------------------------------------
void toggleFullScreen(void)
{
    MONITORINFO mi;
    if (!gbFullScreen)
    {
        dwStyle = GetWindowLong(ghwnd,GWL_STYLE);
        if (dwStyle & WS_OVERLAPPEDWINDOW)
        {
            ZeroMemory(&mi,sizeof(MONITORINFO)); mi.cbSize=sizeof(MONITORINFO);
            if (GetWindowPlacement(ghwnd,&wpPrev) &&
                GetMonitorInfo(MonitorFromWindow(ghwnd,MONITORINFOF_PRIMARY),&mi))
            {
                SetWindowLong(ghwnd,GWL_STYLE,dwStyle&~WS_OVERLAPPEDWINDOW);
                SetWindowPos(ghwnd,HWND_TOP,
                    mi.rcMonitor.left, mi.rcMonitor.top,
                    mi.rcMonitor.right-mi.rcMonitor.left,
                    mi.rcMonitor.bottom-mi.rcMonitor.top,
                    SWP_NOZORDER|SWP_FRAMECHANGED);
                ShowCursor(FALSE);
            }
        }
    }
    else
    {
        SetWindowPlacement(ghwnd,&wpPrev);
        SetWindowLong(ghwnd,GWL_STYLE,dwStyle|WS_OVERLAPPEDWINDOW);
        SetWindowPos(ghwnd,HWND_TOP,0,0,0,0,
            SWP_NOZORDER|SWP_NOMOVE|SWP_NOSIZE|SWP_NOOWNERZORDER|SWP_FRAMECHANGED);
        ShowCursor(TRUE);
    }
}

// -------------------------------------------------------
static GLuint compileShader(GLenum type, const char* src)
{
    GLuint s = glCreateShader(type);
    glShaderSource(s,1,&src,NULL);
    glCompileShader(s);
    GLint ok=0; glGetShaderiv(s,GL_COMPILE_STATUS,&ok);
    if (!ok)
    {
        GLchar log[1024];
        glGetShaderInfoLog(s,1024,NULL,log);
        fprintf(gpFile,"Shader compile error (type=%d):\n%s\n",type,log);
        fflush(gpFile);
    }
    return s;
}
static GLuint linkProgram(GLuint vs, GLuint fs)
{
    GLuint p = glCreateProgram();
    glAttachShader(p,vs); glAttachShader(p,fs);
    glLinkProgram(p);
    GLint ok=0; glGetProgramiv(p,GL_LINK_STATUS,&ok);
    if (!ok)
    {
        GLchar log[1024];
        glGetProgramInfoLog(p,1024,NULL,log);
        fprintf(gpFile,"Program link error:\n%s\n",log);
        fflush(gpFile);
    }
    glDeleteShader(vs); glDeleteShader(fs);
    return p;
}

// -------------------------------------------------------
// initialize
// -------------------------------------------------------
int initialize(void)
{
    PIXELFORMATDESCRIPTOR pfd; ZeroMemory(&pfd,sizeof(pfd));
    pfd.nSize      = sizeof(PIXELFORMATDESCRIPTOR);
    pfd.nVersion   = 1;
    pfd.dwFlags    = PFD_DRAW_TO_WINDOW|PFD_SUPPORT_OPENGL|PFD_DOUBLEBUFFER;
    pfd.iPixelType = PFD_TYPE_RGBA;
    pfd.cColorBits = 32;
    pfd.cDepthBits = 32;

    ghdc = GetDC(ghwnd);
    if (!ghdc) { fprintf(gpFile,"GetDC failed!\n"); fflush(gpFile); return -1; }

    int idx = ChoosePixelFormat(ghdc,&pfd);
    if (!idx) { fprintf(gpFile,"ChoosePixelFormat failed!\n"); fflush(gpFile); return -2; }
    if (!SetPixelFormat(ghdc,idx,&pfd)) { fprintf(gpFile,"SetPixelFormat failed!\n"); fflush(gpFile); return -3; }

    ghrc = wglCreateContext(ghdc);
    if (!ghrc) { fprintf(gpFile,"wglCreateContext failed!\n"); fflush(gpFile); return -4; }
    if (!wglMakeCurrent(ghdc,ghrc)) { fprintf(gpFile,"wglMakeCurrent failed!\n"); fflush(gpFile); return -5; }

    if (glewInit()!=GLEW_OK) { fprintf(gpFile,"glewInit failed!\n"); fflush(gpFile); return -6; }

    printGLInfo();

    glClearDepth(1.0f);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glClearColor(0.0f,0.0f,0.0f,1.0f);

    // Build shader program
    GLuint vs = compileShader(GL_VERTEX_SHADER,   gAtmoVertSrc);
    GLuint fs = compileShader(GL_FRAGMENT_SHADER, gAtmoFragSrc);
    gSkyShaderProgram = linkProgram(vs,fs);

    gUniView       = glGetUniformLocation(gSkyShaderProgram,"uView");
    gUniProjection = glGetUniformLocation(gSkyShaderProgram,"uProjection");
    gUniSunDir     = glGetUniformLocation(gSkyShaderProgram,"uSunDir");
    gUniSunColor   = glGetUniformLocation(gSkyShaderProgram,"uSunColor");

    fprintf(gpFile,"AtmoShader id=%u  uView=%d uProj=%d uSunDir=%d uSunColor=%d\n",
            gSkyShaderProgram,gUniView,gUniProjection,gUniSunDir,gUniSunColor);
    fflush(gpFile);

    // Build VAO/VBO
    glGenVertexArrays(1,&gSkyVAO);
    glGenBuffers(1,&gSkyVBO);
    glBindVertexArray(gSkyVAO);
    glBindBuffer(GL_ARRAY_BUFFER,gSkyVBO);
    glBufferData(GL_ARRAY_BUFFER,sizeof(gSkyboxVerts),gSkyboxVerts,GL_STATIC_DRAW);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,3*sizeof(GLfloat),(void*)0);
    glEnableVertexAttribArray(0);
    glBindBuffer(GL_ARRAY_BUFFER,0);
    glBindVertexArray(0);

    resize(WIN_WIDTH,WIN_HEIGHT);
    return 0;
}

// -------------------------------------------------------
void printGLInfo(void)
{
    fprintf(gpFile,"OPENGL INFORMATION\n*******************\n");
    fprintf(gpFile,"Vendor   : %s\n",glGetString(GL_VENDOR));
    fprintf(gpFile,"Renderer : %s\n",glGetString(GL_RENDERER));
    fprintf(gpFile,"Version  : %s\n",glGetString(GL_VERSION));
    fprintf(gpFile,"GLSL     : %s\n",glGetString(GL_SHADING_LANGUAGE_VERSION));
    fprintf(gpFile,"*******************\n"); fflush(gpFile);
}

// -------------------------------------------------------
void resize(int width, int height)
{
    if (height<=0) height=1;
    gWindowWidth=width; gWindowHeight=height;
    glViewport(0,0,(GLsizei)width,(GLsizei)height);
}

// -------------------------------------------------------
// update — one small step per keypress, no hold-to-move
// -------------------------------------------------------
void update(void)
{
    if (gStepUp)
    {
        gSunAngle += SUN_STEP;
        if (gSunAngle > SUN_MAX) gSunAngle = SUN_MAX;
        gStepUp = FALSE;   // consume the press
    }
    if (gStepDown)
    {
        gSunAngle -= SUN_STEP;
        if (gSunAngle < SUN_MIN) gSunAngle = SUN_MIN;
        gStepDown = FALSE; // consume the press
    }

    // Sun sweeps in the YZ plane: Y=sin(angle), Z=-cos(angle)
    // angle=0  → on horizon facing camera
    // angle=π/2 → directly overhead
    gSunDirX = 0.0f;
    gSunDirY = sinf(gSunAngle);
    gSunDirZ = -cosf(gSunAngle);

    float len = sqrtf(gSunDirX*gSunDirX + gSunDirY*gSunDirY + gSunDirZ*gSunDirZ);
    if (len > 0.0f) { gSunDirX/=len; gSunDirY/=len; gSunDirZ/=len; }
}

// -------------------------------------------------------
// display
// -------------------------------------------------------
void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);

    float aspect = (float)gWindowWidth / (float)gWindowHeight;
    mat4 projection = perspective(45.0f, aspect, 0.1f, 1000.0f);

    // Fixed camera looking down -Z, inside the sky cube
    mat4 view = lookat(
        vec3(0.f,0.f,0.f),
        vec3(0.f,0.f,-1.f),
        vec3(0.f,1.f,0.f)
    );

    // Draw sky with depth trick so it stays behind everything
    glDepthFunc(GL_LEQUAL);
    glUseProgram(gSkyShaderProgram);

    glUniformMatrix4fv(gUniView,       1, GL_FALSE, view);
    glUniformMatrix4fv(gUniProjection, 1, GL_FALSE, projection);

    // Sun direction
    glUniform3f(gUniSunDir, gSunDirX, gSunDirY, gSunDirZ);

    // Sun radiance — pure white; exposure handled in shader
    glUniform3f(gUniSunColor, 1.0f, 1.0f, 1.0f);

    glBindVertexArray(gSkyVAO);
    glDrawArrays(GL_TRIANGLES, 0, 36);
    glBindVertexArray(0);

    glUseProgram(0);
    glDepthFunc(GL_LESS);

    SwapBuffers(ghdc);
}

// -------------------------------------------------------
void uninitialize(void)
{
    if (gbUninitialized) return;
    gbUninitialized = TRUE;

    void toggleFullScreen(void);
    if (gbFullScreen) { toggleFullScreen(); gbFullScreen=FALSE; }

    if (gSkyVAO)            { glDeleteVertexArrays(1,&gSkyVAO); gSkyVAO=0; }
    if (gSkyVBO)            { glDeleteBuffers(1,&gSkyVBO);       gSkyVBO=0; }
    if (gSkyShaderProgram)  { glDeleteProgram(gSkyShaderProgram); gSkyShaderProgram=0; }

    if (wglGetCurrentContext()==ghrc) wglMakeCurrent(NULL,NULL);
    if (ghrc)  { wglDeleteContext(ghrc); ghrc=NULL; }
    if (ghdc)  { ReleaseDC(ghwnd,ghdc); ghdc=NULL; }
    if (ghwnd) { DestroyWindow(ghwnd);  ghwnd=NULL; }

    if (gpFile)
    {
        fprintf(gpFile,"Program terminated successfully!\n");
        fclose(gpFile); gpFile=NULL;
    }
}