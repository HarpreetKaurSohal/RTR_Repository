
#include <stdio.h>
#include <stdlib.h>
#include <iostream>
#include <windows.h>
#include <windowsx.h>
#include <mmsystem.h>

#include <gl/glew.h>
#include <gl/GL.h>

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include <set>
#include <map>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include "vmath.h"
using namespace vmath;

#include "Sphere.h"

#include "OGL.h"


#pragma comment(lib, "Winmm.lib")
#pragma comment(lib, "glew32.lib")
#pragma comment(lib, "OpenGL32.lib")
#pragma comment(lib, "assimp-vc143-mt.lib")
#pragma comment(lib, "Sphere.lib")





// ─── Macros ───────────────────────────────────────────────────────────────────
#define WIN_WIDTH  800
#define WIN_HEIGHT 600

#define MAX_BONES  200

// ─── Attribute location enum (shared by the shader) ──────────────────────────
enum
{
    ATTRIBUTE_POSITION = 0,
    ATTRIBUTE_NORMAL = 1,
    ATTRIBUTE_TEXCOORD = 2,
    ATTRIBUTE_TANGENT = 3,
    ATTRIBUTE_BONE_IDS = 4,
    ATTRIBUTE_BONE_WEIGHTS = 5,
    ATTRIBUTE_COLOR = 6
};




// ─── Forward classes declarations ─────────────────────────────────────────────────────
class GenericBezier;

class Model;

class AtmosphericScattering;
class Terrain;

class SnowBlizzard;

// ─── Forward function declarations ─────────────────────────────────────────────────────
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);
void resize(void);
GLuint createFBO(FBOEffect* effect, GLint FBOTextureWidth, GLint FBOTextureHeight);
int loadSTBTexture(const char* path);



// ─── Win32 / OpenGL globals ───────────────────────────────────────────────────
FILE*           gFILE        = NULL;
HWND            ghwnd        = NULL;
HDC             ghdc         = NULL;
HGLRC           ghrc         = NULL;
BOOL            gbActive     = FALSE;
BOOL            gbFullscreen = FALSE;
DWORD           dwStyle      = 0;
WINDOWPLACEMENT wpPrev       = { sizeof(WINDOWPLACEMENT) };

int winWidth = WIN_WIDTH;
int winHeight = WIN_HEIGHT;

bool startDemo = false;
bool endDemo = false;



// ─── Projection / delta-time globals ─────────────────────────────────────────
mat4  globalPerspectiveProjectionMatrix;
float gDeltaTime = 0.0f;


MasterScreenClass* masterScreenClassObj;
RenderSceneClass* renderSceneClassObj;
TextureScreenClass* textureScreenClassObj;


// Penguin Animation
// Index: 0, Dok vr krun ordto
// Index: 1, Hath kamre vr theun ikde tikde bgto
// Index: 2, Swimming
// Index: 3, Pankh Khajvto chochine
// Index: 4, Pankh ani Sheput Fadkavto
// Index: 5, Bsto
// Index: 6, Zoplay
// Index: 7, Walking

Model* mainPenguinModel;
int noOfPenguinModels = 10;
Model** penguinModels;


Terrain* terrainObject;
AtmosphericScattering* atmosphericScatteringObject;


SnowBlizzard* snowBlizzardObj;





GenericBezier* cameraObj;
GenericBezier* cameraObj2;


// ─── Camera (lookat parameters – modify freely in update()/WndProc) ──────────
//vmath::vec3 gCameraEye    = vmath::vec3(-92.0f, 4.0f, 259.0f);
//vmath::vec3 gCameraTarget = vmath::vec3(-92.0f, 4.0f, -1000.0f);
//vmath::vec3 gCameraUp     = vmath::vec3(0.0f, 1.0f, 0.0f);

vmath::vec3 gCameraEye = vmath::vec3(-122.0f, 30.0f, 108.0f);
vmath::vec3 gCameraTarget = vmath::vec3(-110.0f, 30.0f, -10.0f);
vmath::vec3 gCameraUp = vmath::vec3(0.0f, 1.0f, 0.0f);




bool introSceneStartCameraCurve = false;
bool secondSceneStartCameraCurve = false;
bool showTitle = false;

int tempTimer = 0;








// ─── Camera related Classes ──────────

class GenericBezier
{
private:

    std::vector<float> controlPoints;
    long long int noOfControlPoints;

    std::vector<float> curvePoints;
    long long int noOfCurvepoints;

    std::vector<long long int> eq_numbers;

    float stepIncrement;
    long long int currentIndex;



    GLuint shaderProgramObject;
    GLuint vao;
    GLuint vbo;

    GLuint uModelMatrixUniform;
    GLuint uViewMatrixUniform;
    GLuint uProjectionMatrixUniform;
    GLuint uColorUniform;


    float power(float num, int deg)
    {
        float ret = 1.0f;

        while (deg)
        {
            ret *= num;
            --deg;
        }

        return ret;
    }

    std::vector<long long int> pascal_row(int num)
    {
        std::vector<long long int> ret;

        ret.push_back(1);

        for (int i = 1; i < num; ++i)
        {
            ret.push_back((ret.back() * (num - i)) / i);
        }

        return ret;
    }


public:

    std::vector<float> color = { 1.0f, 0.0f, 0.0f };

    GenericBezier()
    {
        stepIncrement = 0.0;
        noOfControlPoints = 0;
        noOfCurvepoints = 0;

        shaderProgramObject = 0;
        vao = 0;
        vbo = 0;

        uModelMatrixUniform = 0;
        uViewMatrixUniform = 0;
        uProjectionMatrixUniform = 0;
        uColorUniform = 0;
    }


    ~GenericBezier()
    {
        GLint numShaders = 0;
        GLuint* pShaders = NULL;
        GLint i = 0;

        if (shaderProgramObject)
        {
            glUseProgram(shaderProgramObject);
            glGetProgramiv(shaderProgramObject, GL_ATTACHED_SHADERS, &numShaders);
            if (numShaders > 0)
            {
                pShaders = (GLuint*)malloc(sizeof(GLuint) * numShaders);
                if (pShaders != NULL)
                {
                    glGetAttachedShaders(shaderProgramObject, numShaders, NULL, pShaders);
                    for (i = 0; i < numShaders; i++)
                    {
                        glDetachShader(shaderProgramObject, pShaders[i]);
                        glDeleteShader(pShaders[i]);
                        pShaders[i] = 0;
                    }
                    free(pShaders);
                    pShaders = NULL;
                }
            }
            glUseProgram(0);
            glDeleteProgram(shaderProgramObject);
            shaderProgramObject = 0;
        }

        if (vbo)
        {
            glDeleteBuffers(1, &vbo);
            vbo = 0;
        }

        if (vao)
        {
            glDeleteVertexArrays(1, &vao);
            vao = 0;
        }
    }


    void Init(std::vector<float>&& controlPoints, long long int noOfCurvePoints)
    {
        this->controlPoints = std::move(controlPoints);
        this->noOfControlPoints = this->controlPoints.size() / 3;
        this->noOfCurvepoints = noOfCurvePoints;
        this->stepIncrement = 1.0 / (this->noOfCurvepoints - 1);
        this->eq_numbers = pascal_row(this->noOfControlPoints);
        this->currentIndex = 0;

        GLint status = 0;
        GLint infoLogLength = 0;
        GLchar* szInfoLog = NULL;

        const GLchar* vertexShaderSourceCode =
            "#version 460 core" \
            "\n" \
            "in vec4 aPosition;" \
            "uniform mat4 uModelMatrix;" \
            "uniform mat4 uViewMatrix;" \
            "uniform mat4 uProjectionMatrix;" \
            "void main(void)" \
            "{" \
            "   gl_Position = uProjectionMatrix * uViewMatrix * uModelMatrix * aPosition;" \
            "}";

        GLuint vertexShaderObject = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vertexShaderObject, 1, (const GLchar**)&vertexShaderSourceCode, NULL);
        glCompileShader(vertexShaderObject);

        glGetShaderiv(vertexShaderObject, GL_COMPILE_STATUS, &status);
        if (status == GL_FALSE)
        {
            glGetShaderiv(vertexShaderObject, GL_INFO_LOG_LENGTH, &infoLogLength);
            if (infoLogLength > 0)
            {
                szInfoLog = (GLchar*)malloc(sizeof(GLchar) * (infoLogLength + 1));
                if (szInfoLog != NULL)
                {
                    glGetShaderInfoLog(vertexShaderObject, infoLogLength, NULL, szInfoLog);
                    fprintf(gFILE, "\n***************************************\n");
                    fprintf(gFILE, "Camera Vertex Shader Compilation Error Log : %s.\n", szInfoLog);
                    fprintf(gFILE, "\n***************************************\n");
                    free(szInfoLog);
                    szInfoLog = NULL;
                }
            }
        }

        const GLchar* fragmentShaderSourceCode =
            "#version 460 core" \
            "\n" \
            "uniform vec3 uColor;" \
            "out vec4 FragColor;" \
            "void main(void)" \
            "{" \
            "   FragColor = vec4(uColor, 1.0);" \
            "}";

        GLuint fragmentShaderObject = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fragmentShaderObject, 1, (const GLchar**)&fragmentShaderSourceCode, NULL);
        glCompileShader(fragmentShaderObject);

        glGetShaderiv(fragmentShaderObject, GL_COMPILE_STATUS, &status);
        if (status == GL_FALSE)
        {
            glGetShaderiv(fragmentShaderObject, GL_INFO_LOG_LENGTH, &infoLogLength);
            if (infoLogLength > 0)
            {
                szInfoLog = (GLchar*)malloc(sizeof(GLchar) * (infoLogLength + 1));
                if (szInfoLog != NULL)
                {
                    glGetShaderInfoLog(fragmentShaderObject, infoLogLength, NULL, szInfoLog);
                    fprintf(gFILE, "\n***************************************\n");
                    fprintf(gFILE, "Camera Fragment Shader Compilation Error Log : %s.\n", szInfoLog);
                    fprintf(gFILE, "\n***************************************\n");
                    free(szInfoLog);
                    szInfoLog = NULL;
                }
            }
        }


        this->shaderProgramObject = glCreateProgram();

        glAttachShader(this->shaderProgramObject, vertexShaderObject);
        glAttachShader(this->shaderProgramObject, fragmentShaderObject);

        glBindAttribLocation(this->shaderProgramObject, ATTRIBUTE_POSITION, "aPosition");

        glLinkProgram(this->shaderProgramObject);

        glGetProgramiv(this->shaderProgramObject, GL_LINK_STATUS, &status);
        if (status == GL_FALSE)
        {
            glGetProgramiv(this->shaderProgramObject, GL_INFO_LOG_LENGTH, &infoLogLength);
            if (infoLogLength > 0)
            {
                szInfoLog = (GLchar*)malloc(sizeof(GLchar) * (infoLogLength + 1));
                if (szInfoLog != NULL)
                {
                    glGetProgramInfoLog(this->shaderProgramObject, infoLogLength, NULL, szInfoLog);
                    fprintf(gFILE, "\n***************************************\n");
                    fprintf(gFILE, "Shader Program Link Error Log : %s.\n", szInfoLog);
                    fprintf(gFILE, "\n***************************************\n");
                    free(szInfoLog);
                    szInfoLog = NULL;
                }
            }
        }

        this->uModelMatrixUniform = glGetUniformLocation(this->shaderProgramObject, "uModelMatrix");
        this->uViewMatrixUniform = glGetUniformLocation(this->shaderProgramObject, "uViewMatrix");
        this->uProjectionMatrixUniform = glGetUniformLocation(this->shaderProgramObject, "uProjectionMatrix");
        this->uColorUniform = glGetUniformLocation(this->shaderProgramObject, "uColor");


        this->curvePoints = generateBezier();

        // printCurvePoints();

        glGenVertexArrays(1, &this->vao);
        glBindVertexArray(this->vao);

        glGenBuffers(1, &this->vbo);
        glBindBuffer(GL_ARRAY_BUFFER, this->vbo);

        glBufferData(GL_ARRAY_BUFFER, sizeof(float) * this->curvePoints.size(), this->curvePoints.data(), GL_STATIC_DRAW);
        glVertexAttribPointer(ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
        glEnableVertexAttribArray(ATTRIBUTE_POSITION);

        glBindBuffer(GL_ARRAY_BUFFER, 0);

        glBindVertexArray(0);

    }


    void draw(const mat4& projectionMatrix,
        const vmath::vec3& cameraEye,
        const vmath::vec3& cameraTarget,
        const vmath::vec3& cameraUp)
    {

        mat4 modelMatrix = vmath::mat4::identity();
        mat4 viewMatrix = vmath::lookat(cameraEye, cameraTarget, cameraUp);


        glUseProgram(this->shaderProgramObject);

        glUniformMatrix4fv(this->uModelMatrixUniform, 1, GL_FALSE, modelMatrix);
        glUniformMatrix4fv(this->uViewMatrixUniform, 1, GL_FALSE, viewMatrix);
        glUniformMatrix4fv(this->uProjectionMatrixUniform, 1, GL_FALSE, projectionMatrix);
        glUniform3fv(this->uColorUniform, 1, color.data());

        glBindVertexArray(this->vao);

        glDrawArrays(GL_LINE_STRIP, 0, this->noOfCurvepoints);

        glBindVertexArray(0);

        glUseProgram(0);
    }


    std::vector<float> generateBezier(void)
    {
        std::vector<float> ret(this->noOfCurvepoints * 3, 0.0f);

        float u = 0.0f;
        float diff = this->stepIncrement;

        for (int index = 0, i = 0; index < this->noOfCurvepoints; ++index)
        {
            for (i = 0; i < this->noOfControlPoints; ++i)
            {
                ret[index * 3 + 0] += this->controlPoints[i * 3 + 0] * this->eq_numbers[i] * power(u, i) * power((1.0f - u), this->noOfControlPoints - i - 1);
                ret[index * 3 + 1] += this->controlPoints[i * 3 + 1] * this->eq_numbers[i] * power(u, i) * power((1.0f - u), this->noOfControlPoints - i - 1);
                ret[index * 3 + 2] += this->controlPoints[i * 3 + 2] * this->eq_numbers[i] * power(u, i) * power((1.0f - u), this->noOfControlPoints - i - 1);
            }

            u += diff;
        }

        return ret;
    }


    void printCurvePoints(void)
    {
        fprintf(gFILE, "\nCamera\n");
        for (int i = 0; i < noOfCurvepoints; ++i)
        {
            fprintf(gFILE, "%f, %f, %f\n", this->curvePoints[i * 3 + 0], this->curvePoints[i * 3 + 1], this->curvePoints[i * 3 + 2]);
        }
    }

    void getCurrentPoint(float *x, float *y, float *z)
    {
        *x = this->curvePoints[this->currentIndex * 3 + 0];
        *y = this->curvePoints[this->currentIndex * 3 + 1];
        *z = this->curvePoints[this->currentIndex * 3 + 2];

        if (this->currentIndex < this->noOfCurvepoints - 1)
        {
            this->currentIndex += 1;
        }
    }

    bool isCurveEnd(void)
    {
        if (this->currentIndex >= this->noOfCurvepoints - 1)
        {
            return true;
        }
        return false;
    }

    void resetIndex(void)
    {
        this->currentIndex = 0;
    }
};




// ─── Model related Structures & Class ──────────


// =============================================================================
//  Data structures (plain POD / value types – unchanged)
// =============================================================================
struct MeshData
{
    GLuint vao = 0;
    GLuint vbo_position = 0;
    GLuint vbo_normal = 0;
    GLuint vbo_texcoord = 0;
    GLuint vbo_tangent = 0;
    GLuint vbo_boneIds = 0;
    GLuint vbo_boneWeights = 0;
    GLuint ebo = 0;
    int    indexCount = 0;
    int    materialIndex = 0;
};

struct BoneInfo
{
    std::string name;
    mat4        offsetMatrix;
    int         index = 0;
};

struct NodeData
{
    std::string           name;
    mat4                  transformation;
    std::vector<NodeData> children;
};

struct AnimationChannel
{
    std::string                         boneName;
    std::vector<std::pair<float, vec3>> positionKeys;
    std::vector<std::pair<float, vec4>> rotationKeys;
    std::vector<std::pair<float, vec3>> scalingKeys;
};

struct Animation
{
    std::string                   name;
    float                         duration = 0.0f;
    float                         ticksPerSecond = 25.0f;
    std::vector<AnimationChannel> channels;
};

// =============================================================================
//  Model class
//  ─ One instance = one loaded model in the scene.
//  ─ initialize()  : compile/link shaders, query uniform locations, set GL state
//  ─ loadModel()   : import file with Assimp, fill VAO/VBOs, upload textures
//  ─ update()      : advance animation time, rebuild bone palette
//  ─ draw()        : bind shader, upload uniforms, draw all meshes
//                    signature: draw(projMat, eye, target, up, animIndex=-1)
//  ─ uninitialize(): free every GPU resource and reset all members
//
//  Transform is controlled via the public members:
//      translation  (vec3, world-space position)
//      rotation     (vec3, Euler degrees: pitch/yaw/roll)
//      scale        (vec3, per-axis scale)
//  Camera is passed per draw() call as three vec3 (eye, target, up).
// =============================================================================
class Model
{
public:
    // ── Public animation controls (caller may tweak these) ────────────────────
    int   currentAnimationIndex = -1;
    float animationTime = 0.0f;
    bool  isAnimating = false;
    float animationSpeed = 1.0f;
    bool  autoPlayAnimation = true;

    // ── Model transform (set freely before every draw()) ─────────────────────
    // translation : world-space position of the model origin
    // rotation    : Euler angles in degrees (pitch=X, yaw=Y, roll=Z)
    // scale       : per-axis scale factors (1,1,1 = no scale)
    vmath::vec3 translation = vmath::vec3(0.0f, 0.0f, 0.0f);
    vmath::vec3 rotation = vmath::vec3(0.0f, 0.0f, 0.0f);
    vmath::vec3 scale = vmath::vec3(1.0f, 1.0f, 1.0f);

    // ── Lighting (set freely before every draw()) ────────────────────────────
    // lightEnabled  : toggle lighting on/off at runtime (key-driven from outside)
    // lightPosition : world-space position of the point light
    // lightAmbient  : ambient colour/intensity of the light  (e.g. 0.3,0.3,0.3)
    // lightDiffuse  : diffuse colour/intensity of the light  (e.g. 1.0,1.0,1.0)
    // lightSpecular : specular colour/intensity of the light (e.g. 1.0,1.0,1.0)
    //
    // Per-material response (how the surface reacts to each light component):
    // materialAmbient  : ambient  reflectance of the surface
    // materialDiffuse  : diffuse  reflectance of the surface
    // materialSpecular : specular reflectance of the surface
    // materialShininess: specular exponent (higher = sharper highlight)
    bool        lightEnabled = false;
    vmath::vec3 lightPosition = vmath::vec3(10.0f, 10.0f, 10.0f);
    vmath::vec3 lightAmbient = vmath::vec3(0.3f, 0.3f, 0.3f);
    vmath::vec3 lightDiffuse = vmath::vec3(1.0f, 1.0f, 1.0f);
    vmath::vec3 lightSpecular = vmath::vec3(1.0f, 1.0f, 1.0f);

    vmath::vec3 materialAmbient = vmath::vec3(1.0f, 1.0f, 1.0f);
    vmath::vec3 materialDiffuse = vmath::vec3(0.8f, 0.8f, 0.8f);
    vmath::vec3 materialSpecular = vmath::vec3(0.5f, 0.5f, 0.5f);
    float       materialShininess = 32.0f;

    // ─────────────────────────────────────────────────────────────────────────
    //  initialize
    //  Compiles vertex + fragment shaders, links the program, queries all
    //  uniform locations, and configures fixed GL state.
    //  Returns 0 on success, negative on failure.
    // ─────────────────────────────────────────────────────────────────────────
    int initialize()
    {
        // ── Vertex shader ─────────────────────────────────────────────────────
        const GLchar* vertexShaderSourceCode =
            "#version 460 core\n"
            "layout(location = 0) in vec3 aPosition;\n"
            "layout(location = 1) in vec3 aNormal;\n"
            "layout(location = 2) in vec2 aTexCoord;\n"
            "layout(location = 3) in vec3 aTangent;\n"
            "layout(location = 4) in ivec4 aBoneIds;\n"
            "layout(location = 5) in vec4 aBoneWeights;\n"
            "\n"
            "uniform mat4 uModelMatrix;\n"
            "uniform mat4 uViewMatrix;\n"
            "uniform mat4 uProjectionMatrix;\n"
            "uniform mat3 uNormalMatrix;\n"
            "uniform mat4 uBoneMatrices[200];\n"
            "\n"
            "out vec3 vFragPos;\n"
            "out vec3 vNormal;\n"
            "out vec2 vTexCoord;\n"
            "\n"
            "void main()\n"
            "{\n"
            "    vec4 totalPosition = vec4(0.0);\n"
            "    vec3 totalNormal   = vec3(0.0);\n"
            "    float totalWeight  = 0.0;\n"
            "\n"
            "    for(int i = 0; i < 4; i++)\n"
            "    {\n"
            "        if(aBoneIds[i] >= 0 && aBoneIds[i] < 200 && aBoneWeights[i] > 0.0)\n"
            "        {\n"
            "            mat4 boneTransform  = uBoneMatrices[aBoneIds[i]];\n"
            "            totalPosition      += boneTransform * vec4(aPosition, 1.0) * aBoneWeights[i];\n"
            "            totalNormal        += mat3(boneTransform) * aNormal * aBoneWeights[i];\n"
            "            totalWeight        += aBoneWeights[i];\n"
            "        }\n"
            "    }\n"
            "\n"
            "    vec4 finalPosition = (totalWeight > 0.01) ? totalPosition : vec4(aPosition, 1.0);\n"
            "    vec3 finalNormal   = (totalWeight > 0.01) ? totalNormal   : aNormal;\n"
            "\n"
            "    vec4 worldPos = uModelMatrix * finalPosition;\n"
            "    vFragPos  = worldPos.xyz;\n"
            "    vNormal   = normalize(uNormalMatrix * finalNormal);\n"
            "    vTexCoord = aTexCoord;\n"
            "\n"
            "    gl_Position = uProjectionMatrix * uViewMatrix * worldPos;\n"
            "}\n";

        // ── Fragment shader ───────────────────────────────────────────────────
        const GLchar* fragmentShaderSourceCode =
            "#version 460 core\n"
            "in vec3 vFragPos;\n"
            "in vec3 vNormal;\n"
            "in vec2 vTexCoord;\n"
            "\n"
            "uniform bool  uLightEnabled;\n"
            "\n"
            "uniform vec3  uLightPosition;\n"
            "uniform vec3  uLightAmbient;\n"
            "uniform vec3  uLightDiffuse;\n"
            "uniform vec3  uLightSpecular;\n"
            "\n"
            "uniform vec3  uMaterialAmbient;\n"
            "uniform vec3  uMaterialDiffuse;\n"
            "uniform vec3  uMaterialSpecular;\n"
            "uniform float uMaterialShininess;\n"
            "\n"
            "uniform vec3  uViewPos;\n"
            "uniform sampler2D uDiffuseMap;\n"
            "\n"
            "out vec4 FragColor;\n"
            "\n"
            "void main()\n"
            "{\n"
            "    vec3 diffuseColor = texture(uDiffuseMap, vTexCoord).rgb;\n"
            "\n"
            "    if (!uLightEnabled)\n"
            "    {\n"
            "        // Lighting off: output texture colour as-is\n"
            "        FragColor = vec4(diffuseColor, 1.0);\n"
            "        return;\n"
            "    }\n"
            "\n"
            "    vec3 normal   = normalize(vNormal);\n"
            "\n"
            "    // Ambient\n"
            "    vec3 ambient  = uLightAmbient * uMaterialAmbient * diffuseColor;\n"
            "\n"
            "    // Diffuse\n"
            "    vec3  lightDir = normalize(uLightPosition - vFragPos);\n"
            "    float diff     = max(dot(normal, lightDir), 0.0);\n"
            "    vec3  diffuse  = uLightDiffuse * (diff * uMaterialDiffuse * diffuseColor);\n"
            "\n"
            "    // Specular\n"
            "    vec3  viewDir    = normalize(uViewPos - vFragPos);\n"
            "    vec3  reflectDir = reflect(-lightDir, normal);\n"
            "    float spec       = pow(max(dot(viewDir, reflectDir), 0.0), uMaterialShininess);\n"
            "    vec3  specular   = uLightSpecular * (spec * uMaterialSpecular);\n"
            "\n"
            "    FragColor = vec4(ambient + diffuse + specular, 1.0);\n"
            "}\n";

        GLint   status = 0;
        GLint   infoLogLen = 0;
        GLchar* szInfoLog = NULL;

        // ── Compile vertex shader ─────────────────────────────────────────────
        GLuint vertexShaderObject = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vertexShaderObject, 1, &vertexShaderSourceCode, NULL);
        glCompileShader(vertexShaderObject);
        glGetShaderiv(vertexShaderObject, GL_COMPILE_STATUS, &status);
        if (status == GL_FALSE)
        {
            glGetShaderiv(vertexShaderObject, GL_INFO_LOG_LENGTH, &infoLogLen);
            if (infoLogLen > 0)
            {
                szInfoLog = (GLchar*)malloc(infoLogLen + 1);
                if (szInfoLog)
                {
                    glGetShaderInfoLog(vertexShaderObject, infoLogLen, NULL, szInfoLog);
                    fprintf(gFILE, "Vertex Shader Compile Error: %s\n", szInfoLog);
                    free(szInfoLog); szInfoLog = NULL;
                }
            }
            glDeleteShader(vertexShaderObject);
            return -1;
        }

        // ── Compile fragment shader ───────────────────────────────────────────
        GLuint fragmentShaderObject = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fragmentShaderObject, 1, &fragmentShaderSourceCode, NULL);
        glCompileShader(fragmentShaderObject);
        glGetShaderiv(fragmentShaderObject, GL_COMPILE_STATUS, &status);
        if (status == GL_FALSE)
        {
            glGetShaderiv(fragmentShaderObject, GL_INFO_LOG_LENGTH, &infoLogLen);
            if (infoLogLen > 0)
            {
                szInfoLog = (GLchar*)malloc(infoLogLen + 1);
                if (szInfoLog)
                {
                    glGetShaderInfoLog(fragmentShaderObject, infoLogLen, NULL, szInfoLog);
                    fprintf(gFILE, "Fragment Shader Compile Error: %s\n", szInfoLog);
                    free(szInfoLog); szInfoLog = NULL;
                }
            }
            glDeleteShader(vertexShaderObject);
            glDeleteShader(fragmentShaderObject);
            return -2;
        }

        // ── Link shader program ───────────────────────────────────────────────
        shaderProgramObject = glCreateProgram();
        glAttachShader(shaderProgramObject, vertexShaderObject);
        glAttachShader(shaderProgramObject, fragmentShaderObject);
        glBindAttribLocation(shaderProgramObject, ATTRIBUTE_POSITION, "aPosition");
        glBindAttribLocation(shaderProgramObject, ATTRIBUTE_NORMAL, "aNormal");
        glBindAttribLocation(shaderProgramObject, ATTRIBUTE_TEXCOORD, "aTexCoord");
        glBindAttribLocation(shaderProgramObject, ATTRIBUTE_TANGENT, "aTangent");
        glBindAttribLocation(shaderProgramObject, ATTRIBUTE_BONE_IDS, "aBoneIds");
        glBindAttribLocation(shaderProgramObject, ATTRIBUTE_BONE_WEIGHTS, "aBoneWeights");
        glLinkProgram(shaderProgramObject);
        glGetProgramiv(shaderProgramObject, GL_LINK_STATUS, &status);
        if (status == GL_FALSE)
        {
            glGetProgramiv(shaderProgramObject, GL_INFO_LOG_LENGTH, &infoLogLen);
            if (infoLogLen > 0)
            {
                szInfoLog = (GLchar*)malloc(infoLogLen + 1);
                if (szInfoLog)
                {
                    glGetProgramInfoLog(shaderProgramObject, infoLogLen, NULL, szInfoLog);
                    fprintf(gFILE, "Shader Program Link Error: %s\n", szInfoLog);
                    free(szInfoLog); szInfoLog = NULL;
                }
            }
            glDeleteShader(vertexShaderObject);
            glDeleteShader(fragmentShaderObject);
            glDeleteProgram(shaderProgramObject);
            shaderProgramObject = 0;
            return -3;
        }

        glDetachShader(shaderProgramObject, vertexShaderObject);
        glDetachShader(shaderProgramObject, fragmentShaderObject);
        glDeleteShader(vertexShaderObject);
        glDeleteShader(fragmentShaderObject);

        // ── Query uniform locations ───────────────────────────────────────────
        uModel = glGetUniformLocation(shaderProgramObject, "uModelMatrix");
        uView = glGetUniformLocation(shaderProgramObject, "uViewMatrix");
        uProj = glGetUniformLocation(shaderProgramObject, "uProjectionMatrix");
        uNorm = glGetUniformLocation(shaderProgramObject, "uNormalMatrix");
        boneMatricesUniform = glGetUniformLocation(shaderProgramObject, "uBoneMatrices");
        lightEnabledUniform = glGetUniformLocation(shaderProgramObject, "uLightEnabled");
        lightPositionUniform = glGetUniformLocation(shaderProgramObject, "uLightPosition");
        lightAmbientUniform = glGetUniformLocation(shaderProgramObject, "uLightAmbient");
        lightDiffuseUniform = glGetUniformLocation(shaderProgramObject, "uLightDiffuse");
        lightSpecularUniform = glGetUniformLocation(shaderProgramObject, "uLightSpecular");
        viewPosUniform = glGetUniformLocation(shaderProgramObject, "uViewPos");
        materialAmbientUniform = glGetUniformLocation(shaderProgramObject, "uMaterialAmbient");
        materialDiffuseUniform = glGetUniformLocation(shaderProgramObject, "uMaterialDiffuse");
        materialSpecularUniform = glGetUniformLocation(shaderProgramObject, "uMaterialSpecular");
        materialShininessUniform = glGetUniformLocation(shaderProgramObject, "uMaterialShininess");
        diffuseMapUniform = glGetUniformLocation(shaderProgramObject, "uDiffuseMap");

        // ── Initialise bone palette to identity ───────────────────────────────
        for (int i = 0; i < MAX_BONES; i++)
            boneMatrices[i] = mat4::identity();

        // ── Fixed GL state ────────────────────────────────────────────────────
        glClearDepth(1.0f);
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LEQUAL);
        glEnable(GL_TEXTURE_2D);
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

        fprintf(gFILE, "Model::initialize() succeeded.\n");
        return 0;
    }

    // ─────────────────────────────────────────────────────────────────────────
    //  loadModel
    //  Imports the file at `path` using Assimp, builds MeshData objects,
    //  uploads geometry to VAO/VBOs, loads textures, and starts the first
    //  animation automatically (if autoPlayAnimation == true).
    // ─────────────────────────────────────────────────────────────────────────
    void loadModel(const char* path)
    {
        // ── Release any previously loaded GPU data ────────────────────────────
        freeMeshGPUData();
        bones.clear();
        boneMapping.clear();
        animations.clear();
        currentAnimationIndex = -1;
        isAnimating = false;

        // ── Import with Assimp ────────────────────────────────────────────────
        Assimp::Importer importer;
        const aiScene* scene = importer.ReadFile(path,
            aiProcess_Triangulate |
            aiProcess_GenNormals |
            aiProcess_JoinIdenticalVertices |
            aiProcess_OptimizeMeshes |
            aiProcess_ImproveCacheLocality |
            aiProcess_GenUVCoords |
            aiProcess_CalcTangentSpace |
            aiProcess_TransformUVCoords |
            aiProcess_LimitBoneWeights);

        if (!scene || !scene->mRootNode || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE)
        {
            fprintf(gFILE, "Assimp Error: %s\n", importer.GetErrorString());
            return;
        }

        // ── Node hierarchy + global inverse ──────────────────────────────────
        rootNode = processNode(scene->mRootNode);
        // globalInverseTransform MUST be the inverse of the root node transform.
        // It cancels the root's contribution from every bone's global transform so
        // that: boneMatrix = globalInverse * globalBone * offsetMatrix
        // lands in the same mesh-local space as the bind-pose vertices.
        {
            aiMatrix4x4 m = scene->mRootNode->mTransformation;
            m.Inverse();
            globalInverseTransform = aiMatrix4x4ToMat4(m);
        }
        fprintf(gFILE, "Root node: %s\n", scene->mRootNode->mName.C_Str());

        // ── Process each mesh ─────────────────────────────────────────────────
        fprintf(gFILE, "\nLoading %d meshes...\n", scene->mNumMeshes);
        for (unsigned int m = 0; m < scene->mNumMeshes; m++)
        {
            aiMesh* mesh = scene->mMeshes[m];
            unsigned int numVertices = mesh->mNumVertices;

            std::vector<float>        positions, normals, texcoords, tangents;
            std::vector<int>          boneIds(numVertices * 4, -1);
            std::vector<float>        boneWeightsData(numVertices * 4, 0.0f);
            std::vector<unsigned int> indices;

            // ── Vertex attributes ─────────────────────────────────────────────
            for (unsigned int i = 0; i < numVertices; i++)
            {
                const aiVector3D& v = mesh->mVertices[i];
                positions.push_back(v.x);
                positions.push_back(v.y);
                positions.push_back(v.z);

                if (mesh->HasNormals())
                {
                    normals.push_back(mesh->mNormals[i].x);
                    normals.push_back(mesh->mNormals[i].y);
                    normals.push_back(mesh->mNormals[i].z);
                }
                else { normals.push_back(0.0f); normals.push_back(1.0f); normals.push_back(0.0f); }

                if (mesh->HasTextureCoords(0))
                {
                    texcoords.push_back(mesh->mTextureCoords[0][i].x);
                    texcoords.push_back(1.0f - mesh->mTextureCoords[0][i].y);
                }
                else { texcoords.push_back(0.0f); texcoords.push_back(0.0f); }

                if (mesh->HasTangentsAndBitangents())
                {
                    tangents.push_back(mesh->mTangents[i].x);
                    tangents.push_back(mesh->mTangents[i].y);
                    tangents.push_back(mesh->mTangents[i].z);
                }
                else { tangents.push_back(1.0f); tangents.push_back(0.0f); tangents.push_back(0.0f); }
            }

            // ── Bone skinning data ────────────────────────────────────────────
            if (mesh->mNumBones > 0)
            {
                fprintf(gFILE, "  Mesh %d has %d bones\n", m, mesh->mNumBones);
                std::vector<int> vertexBoneCounts(numVertices, 0);

                for (unsigned int b = 0; b < mesh->mNumBones; b++)
                {
                    const aiBone* bone = mesh->mBones[b];
                    std::string   boneName = bone->mName.C_Str();
                    int           boneIdx = getBoneIndex(boneName);

                    if (boneIdx == -1)
                    {
                        boneIdx = (int)bones.size();
                        BoneInfo bi;
                        bi.name = boneName;
                        bi.offsetMatrix = aiMatrix4x4ToMat4(bone->mOffsetMatrix);
                        bi.index = boneIdx;
                        bones.push_back(bi);
                        boneMapping[boneName] = boneIdx;
                    }

                    for (unsigned int w = 0; w < bone->mNumWeights; w++)
                    {
                        unsigned int vid = bone->mWeights[w].mVertexId;
                        float        weight = bone->mWeights[w].mWeight;
                        if (vid < numVertices && vertexBoneCounts[vid] < 4)
                        {
                            int slot = vertexBoneCounts[vid];
                            boneIds[vid * 4 + slot] = boneIdx;
                            boneWeightsData[vid * 4 + slot] = weight;
                            vertexBoneCounts[vid]++;
                        }
                    }
                }

                // Normalise bone weights so they sum to 1.0 per vertex
                for (unsigned int v = 0; v < numVertices; v++)
                {
                    float total = 0.0f;
                    for (int i = 0; i < 4; i++) total += boneWeightsData[v * 4 + i];
                    if (total > 0.0f)
                        for (int i = 0; i < 4; i++) boneWeightsData[v * 4 + i] /= total;
                }
            }

            // ── Triangle indices ──────────────────────────────────────────────
            for (unsigned int f = 0; f < mesh->mNumFaces; f++)
            {
                const aiFace& face = mesh->mFaces[f];
                for (unsigned int j = 0; j < face.mNumIndices; j++)
                    indices.push_back(face.mIndices[j]);
            }

            // ── Upload to GPU (VAO + VBOs + EBO) ──────────────────────────────
            MeshData meshData;
            meshData.materialIndex = mesh->mMaterialIndex;
            meshData.indexCount = (int)indices.size();

            glGenVertexArrays(1, &meshData.vao);
            glBindVertexArray(meshData.vao);

            auto uploadVBO = [](GLuint& vbo, GLuint attr, int comp,
                const std::vector<float>& data)
                {
                    glGenBuffers(1, &vbo);
                    glBindBuffer(GL_ARRAY_BUFFER, vbo);
                    glBufferData(GL_ARRAY_BUFFER, data.size() * sizeof(float),
                        data.data(), GL_STATIC_DRAW);
                    glVertexAttribPointer(attr, comp, GL_FLOAT, GL_FALSE, 0, 0);
                    glEnableVertexAttribArray(attr);
                };

            uploadVBO(meshData.vbo_position, ATTRIBUTE_POSITION, 3, positions);
            uploadVBO(meshData.vbo_normal, ATTRIBUTE_NORMAL, 3, normals);
            uploadVBO(meshData.vbo_texcoord, ATTRIBUTE_TEXCOORD, 2, texcoords);
            uploadVBO(meshData.vbo_tangent, ATTRIBUTE_TANGENT, 3, tangents);

            // Integer bone-id VBO
            glGenBuffers(1, &meshData.vbo_boneIds);
            glBindBuffer(GL_ARRAY_BUFFER, meshData.vbo_boneIds);
            glBufferData(GL_ARRAY_BUFFER, boneIds.size() * sizeof(int),
                boneIds.data(), GL_STATIC_DRAW);
            glVertexAttribIPointer(ATTRIBUTE_BONE_IDS, 4, GL_INT, 0, 0);
            glEnableVertexAttribArray(ATTRIBUTE_BONE_IDS);

            // Float bone-weight VBO
            glGenBuffers(1, &meshData.vbo_boneWeights);
            glBindBuffer(GL_ARRAY_BUFFER, meshData.vbo_boneWeights);
            glBufferData(GL_ARRAY_BUFFER, boneWeightsData.size() * sizeof(float),
                boneWeightsData.data(), GL_STATIC_DRAW);
            glVertexAttribPointer(ATTRIBUTE_BONE_WEIGHTS, 4, GL_FLOAT, GL_FALSE, 0, 0);
            glEnableVertexAttribArray(ATTRIBUTE_BONE_WEIGHTS);

            // EBO
            glGenBuffers(1, &meshData.ebo);
            glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, meshData.ebo);
            glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int),
                indices.data(), GL_STATIC_DRAW);

            glBindVertexArray(0);
            meshes.push_back(meshData);

            fprintf(gFILE, "  Mesh %d: %d vertices, %d indices, material %d\n",
                m, numVertices, meshData.indexCount, meshData.materialIndex);
        }

        fprintf(gFILE, "Total bones: %zu\n", bones.size());
        fprintf(gFILE, "Model loaded successfully.\n");

        // ── Textures ──────────────────────────────────────────────────────────
        loadTexturesFromMaterials(scene, path);

        // ── Animations ────────────────────────────────────────────────────────
        if (scene->HasAnimations())
        {
            processAnimations(scene);
            if (autoPlayAnimation && !animations.empty())
            {
                currentAnimationIndex = -1;
                isAnimating = false;
                animationTime = 0.0f;
            }
        }
    }

    // ─────────────────────────────────────────────────────────────────────────
    //  update
    //  Advances the animation clock and rebuilds the bone matrix palette.
    //  Call once per frame with the frame's delta time (seconds).
    // ─────────────────────────────────────────────────────────────────────────
    void update(float deltaTime)
    {
        // Reset bone palette to identity each frame
        for (int i = 0; i < MAX_BONES; i++)
            boneMatrices[i] = mat4::identity();

        // Advance the animation clock only when actively animating.
        if (isAnimating &&
            currentAnimationIndex >= 0 &&
            currentAnimationIndex < (int)animations.size())
        {
            const Animation& anim = animations[currentAnimationIndex];
            if (anim.duration > 0.0f)
            {
                float tps = (anim.ticksPerSecond > 0) ? anim.ticksPerSecond : 25.0f;
                animationTime += deltaTime * animationSpeed * tps;
                if (animationTime >= anim.duration)
                    animationTime = fmodf(animationTime, anim.duration);
            }
        }

        // ALWAYS rebuild the bone palette — whether animating or not.
        // When not animating, updateBoneTransforms finds no matching animation
        // channels and falls back to each node's stored bind-pose transformation,
        // producing the correct resting-pose bone matrices.
        // Using identity matrices instead (the old early-return path) placed
        // skinned vertices in the wrong space and caused the visible position /
        // rotation jump the moment animation was started.
        updateBoneTransforms(rootNode, mat4::identity());
    }

    // ─────────────────────────────────────────────────────────────────────────
    //  draw
    //  Renders all meshes.
    //
    //  projectionMatrix : perspective (or ortho) matrix from resize()
    //  cameraEye        : world-space position of the camera
    //  cameraTarget     : world-space point the camera looks at
    //  cameraUp         : camera up vector (usually 0,1,0)
    //  animationIndex   : -1 = use currentAnimationIndex; >= 0 to override
    //                     for this draw call only (useful for multi-instance)
    //
    //  Model matrix is built from the public members:
    //      translation, rotation (degrees, XYZ Euler), scale
    // ─────────────────────────────────────────────────────────────────────────
    void draw(const mat4& projectionMatrix,
        const vmath::vec3& cameraEye,
        const vmath::vec3& cameraTarget,
        const vmath::vec3& cameraUp)
    {
        if (meshes.empty()) return;

        // ── View matrix from external camera params ───────────────────────────
        mat4 viewMatrix = vmath::lookat(cameraEye, cameraTarget, cameraUp);

        // ── Build model matrix: Scale → RotateX → RotateY → RotateZ → Translate
        mat4 scaleMat = vmath::scale(scale[0], scale[1], scale[2]);
        mat4 rotX = vmath::rotate(rotation[0], 1.0f, 0.0f, 0.0f);
        mat4 rotY = vmath::rotate(rotation[1], 0.0f, 1.0f, 0.0f);
        mat4 rotZ = vmath::rotate(rotation[2], 0.0f, 0.0f, 1.0f);
        mat4 transMat = vmath::translate(translation[0], translation[1], translation[2]);
        mat4 modelMatrix = transMat * rotZ * rotY * rotX * scaleMat;

        // ── Normal matrix = transpose(inverse(mat3(modelMatrix))) ─────────────
        // For uniform scale / rotation-only transforms the 3×3 sub-matrix of
        // the model matrix is already correct; compute it explicitly so it
        // stays correct even when scale is non-uniform.
        float nm[9];
        {
            // Extract upper-left 3×3
            float m[9] = {
                modelMatrix[0][0], modelMatrix[0][1], modelMatrix[0][2],
                modelMatrix[1][0], modelMatrix[1][1], modelMatrix[1][2],
                modelMatrix[2][0], modelMatrix[2][1], modelMatrix[2][2]
            };
            // Cofactor (adjugate) for 3×3 inverse without full LU
            float det = m[0] * (m[4] * m[8] - m[5] * m[7])
                - m[1] * (m[3] * m[8] - m[5] * m[6])
                + m[2] * (m[3] * m[7] - m[4] * m[6]);
            float invDet = (det != 0.0f) ? 1.0f / det : 1.0f;
            // Transpose(Inverse) = Adjugate / det  (already transposed here)
            nm[0] = (m[4] * m[8] - m[5] * m[7]) * invDet;
            nm[1] = (m[2] * m[7] - m[1] * m[8]) * invDet;
            nm[2] = (m[1] * m[5] - m[2] * m[4]) * invDet;
            nm[3] = (m[5] * m[6] - m[3] * m[8]) * invDet;
            nm[4] = (m[0] * m[8] - m[2] * m[6]) * invDet;
            nm[5] = (m[2] * m[3] - m[0] * m[5]) * invDet;
            nm[6] = (m[3] * m[7] - m[4] * m[6]) * invDet;
            nm[7] = (m[1] * m[6] - m[0] * m[7]) * invDet;
            nm[8] = (m[0] * m[4] - m[1] * m[3]) * invDet;
        }

        glUseProgram(shaderProgramObject);

        glUniformMatrix4fv(uModel, 1, GL_FALSE, modelMatrix);
        glUniformMatrix4fv(uView, 1, GL_FALSE, viewMatrix);
        glUniformMatrix4fv(uProj, 1, GL_FALSE, projectionMatrix);
        glUniformMatrix3fv(uNorm, 1, GL_FALSE, nm);

        // boneMatrices[] are vmath mat4 — column-major, exactly what OpenGL
        // expects.  GL_FALSE = no transpose.  No manual flatten loop needed.
        glUniformMatrix4fv(boneMatricesUniform, MAX_BONES, GL_FALSE,
            (const float*)boneMatrices);

        glUniform3fv(viewPosUniform, 1, cameraEye);   // eye IS the view position

        glUniform1i(lightEnabledUniform, lightEnabled ? 1 : 0);
        glUniform3fv(lightPositionUniform, 1, lightPosition);
        glUniform3fv(lightAmbientUniform, 1, lightAmbient);
        glUniform3fv(lightDiffuseUniform, 1, lightDiffuse);
        glUniform3fv(lightSpecularUniform, 1, lightSpecular);

        glUniform3fv(materialAmbientUniform, 1, materialAmbient);
        glUniform3fv(materialDiffuseUniform, 1, materialDiffuse);
        glUniform3fv(materialSpecularUniform, 1, materialSpecular);
        glUniform1f(materialShininessUniform, materialShininess);

        // ── Draw each mesh ─────────────────────────────────────────────────────
        for (const auto& mesh : meshes)
        {
            GLuint texID = 0;
            if (mesh.materialIndex >= 0 &&
                mesh.materialIndex < (int)materialTextures.size())
                texID = materialTextures[mesh.materialIndex];
            else if (!materialTextures.empty())
                texID = materialTextures[0];

            if (texID != 0)
            {
                glActiveTexture(GL_TEXTURE0);
                glBindTexture(GL_TEXTURE_2D, texID);
                glUniform1i(diffuseMapUniform, 0);
            }

            glBindVertexArray(mesh.vao);
            glDrawElements(GL_TRIANGLES, mesh.indexCount, GL_UNSIGNED_INT, 0);
            glBindVertexArray(0);
        }

        glBindTexture(GL_TEXTURE_2D, 0);
        glUseProgram(0);

    }

    // ─────────────────────────────────────────────────────────────────────────
    //  uninitialize
    //  Frees all GPU resources (VAOs, VBOs, EBO, textures, shader program)
    //  and resets every member to its default state.
    // ─────────────────────────────────────────────────────────────────────────
    void uninitialize()
    {
        freeMeshGPUData();

        // Textures
        for (GLuint tex : materialTextures)
            if (tex) glDeleteTextures(1, &tex);
        materialTextures.clear();

        // Shader program
        if (shaderProgramObject)
        {
            glUseProgram(shaderProgramObject);
            GLint numShaders = 0;
            glGetProgramiv(shaderProgramObject, GL_ATTACHED_SHADERS, &numShaders);
            if (numShaders > 0)
            {
                GLuint* pShaders = (GLuint*)malloc(sizeof(GLuint) * numShaders);
                if (pShaders)
                {
                    glGetAttachedShaders(shaderProgramObject, numShaders, NULL, pShaders);
                    for (GLint i = 0; i < numShaders; i++)
                    {
                        glDetachShader(shaderProgramObject, pShaders[i]);
                        glDeleteShader(pShaders[i]);
                    }
                    free(pShaders);
                }
            }
            glUseProgram(0);
            glDeleteProgram(shaderProgramObject);
            shaderProgramObject = 0;
        }

        bones.clear();
        boneMapping.clear();
        animations.clear();
        currentAnimationIndex = -1;
        isAnimating = false;
        animationTime = 0.0f;

        fprintf(gFILE, "Model::uninitialize() complete.\n");
    }

    // ─────────────────────────────────────────────────────────────────────────
    //  Convenience helpers
    // ─────────────────────────────────────────────────────────────────────────
    int  getAnimationCount() const { return (int)animations.size(); }
    bool hasAnimations()     const { return !animations.empty(); }

    const std::string& getAnimationName(int index) const
    {
        static std::string empty;
        return (index >= 0 && index < (int)animations.size())
            ? animations[index].name : empty;
    }

    // Switch to a specific animation by index
    void playAnimation(int index)
    {
        if (index < 0 || index >= (int)animations.size()) return;
        currentAnimationIndex = index;
        animationTime = 0.0f;
        isAnimating = true;
    }

    void stopAnimation() { isAnimating = false; }
    void pauseAnimation() { isAnimating = false; }
    void resumeAnimation() { isAnimating = true; }

private:
    // ── Shader ────────────────────────────────────────────────────────────────
    GLuint shaderProgramObject = 0;

    // ── Uniform locations ─────────────────────────────────────────────────────
    GLuint uModel = 0;
    GLuint uView = 0;
    GLuint uProj = 0;
    GLuint uNorm = 0;
    GLuint boneMatricesUniform = 0;
    GLuint diffuseMapUniform = 0;
    GLuint lightEnabledUniform = 0;
    GLuint lightPositionUniform = 0;
    GLuint lightAmbientUniform = 0;
    GLuint lightDiffuseUniform = 0;
    GLuint lightSpecularUniform = 0;
    GLuint viewPosUniform = 0;
    GLuint materialAmbientUniform = 0;
    GLuint materialDiffuseUniform = 0;
    GLuint materialSpecularUniform = 0;
    GLuint materialShininessUniform = 0;

    // ── GPU mesh data ─────────────────────────────────────────────────────────
    std::vector<MeshData> meshes;
    std::vector<GLuint>   materialTextures;

    // ── Animation / skeleton ──────────────────────────────────────────────────
    std::vector<BoneInfo>      bones;
    std::map<std::string, int> boneMapping;
    mat4                       boneMatrices[MAX_BONES];
    NodeData                   rootNode;
    mat4                       globalInverseTransform;
    std::vector<Animation>     animations;

    // =========================================================================
    //  Private helpers
    // =========================================================================

    // ── Assimp → vmath conversions ────────────────────────────────────────────
    // Assimp: ROW-major.  from.aR_C = row R, col C.
    //   row0: a1 a2 a3 a4
    //   row1: b1 b2 b3 b4
    //   row2: c1 c2 c3 c4
    //   row3: d1 d2 d3 d4
    // vmath mat4: COLUMN-major. r[col][row].
    // Correct: r[col][row] = from.<row><col>
    static vmath::mat4 aiMatrix4x4ToMat4(const aiMatrix4x4& from)
    {
        vmath::mat4 r;
        r[0][0] = from.a1; r[0][1] = from.b1; r[0][2] = from.c1; r[0][3] = from.d1;
        r[1][0] = from.a2; r[1][1] = from.b2; r[1][2] = from.c2; r[1][3] = from.d2;
        r[2][0] = from.a3; r[2][1] = from.b3; r[2][2] = from.c3; r[2][3] = from.d3;
        r[3][0] = from.a4; r[3][1] = from.b4; r[3][2] = from.c4; r[3][3] = from.d4;
        return r;
    }

    static vec3 aiVector3DToVec3(const aiVector3D& v) { return vec3(v.x, v.y, v.z); }
    static vec4 aiQuaternionToVec4(const aiQuaternion& q) { return vec4(q.x, q.y, q.z, q.w); }

    // ── Bone index lookup ─────────────────────────────────────────────────────
    int getBoneIndex(const std::string& boneName) const
    {
        auto it = boneMapping.find(boneName);
        return (it != boneMapping.end()) ? it->second : -1;
    }

    // ── Recursively build NodeData tree ───────────────────────────────────────
    static NodeData processNode(const aiNode* node)
    {
        NodeData nd;
        nd.name = node->mName.C_Str();
        nd.transformation = aiMatrix4x4ToMat4(node->mTransformation);
        for (unsigned int i = 0; i < node->mNumChildren; i++)
            nd.children.push_back(processNode(node->mChildren[i]));
        return nd;
    }

    // ── Extract all animations from the imported scene ────────────────────────
    void processAnimations(const aiScene* scene)
    {
        animations.clear();
        for (unsigned int a = 0; a < scene->mNumAnimations; a++)
        {
            const aiAnimation* anim = scene->mAnimations[a];
            Animation animation;
            animation.name = anim->mName.C_Str();
            animation.duration = (float)anim->mDuration;
            animation.ticksPerSecond = (anim->mTicksPerSecond != 0)
                ? (float)anim->mTicksPerSecond : 25.0f;

            for (unsigned int c = 0; c < anim->mNumChannels; c++)
            {
                const aiNodeAnim* channel = anim->mChannels[c];
                AnimationChannel  animChannel;
                animChannel.boneName = channel->mNodeName.C_Str();

                for (unsigned int i = 0; i < channel->mNumPositionKeys; i++)
                    animChannel.positionKeys.push_back({
                        (float)channel->mPositionKeys[i].mTime,
                        aiVector3DToVec3(channel->mPositionKeys[i].mValue) });

                for (unsigned int i = 0; i < channel->mNumRotationKeys; i++)
                    animChannel.rotationKeys.push_back({
                        (float)channel->mRotationKeys[i].mTime,
                        aiQuaternionToVec4(channel->mRotationKeys[i].mValue) });

                for (unsigned int i = 0; i < channel->mNumScalingKeys; i++)
                    animChannel.scalingKeys.push_back({
                        (float)channel->mScalingKeys[i].mTime,
                        aiVector3DToVec3(channel->mScalingKeys[i].mValue) });

                animation.channels.push_back(animChannel);
            }

            animations.push_back(animation);
            fprintf(gFILE,
                "Animation %d: %s (duration:%.2f tps:%.2f channels:%zu)\n",
                a, animation.name.c_str(), animation.duration,
                animation.ticksPerSecond, animation.channels.size());
        }
    }

    // ── Linear interpolation for translation / scale keys ─────────────────────
    static vec3 interpolateVec3(const std::vector<std::pair<float, vec3>>& keys,
        float time, vec3 defaultValue)
    {
        if (keys.empty())     return defaultValue;
        if (keys.size() == 1) return keys[0].second;
        for (size_t i = 0; i < keys.size() - 1; i++)
        {
            if (time < keys[i + 1].first)
            {
                float t = (time - keys[i].first) / (keys[i + 1].first - keys[i].first);
                return keys[i].second * (1.0f - t) + keys[i + 1].second * t;
            }
        }
        return keys.back().second;
    }

    // ── Spherical linear interpolation (SLERP) for rotation quaternions ───────
    static vec4 interpolateQuat(const std::vector<std::pair<float, vec4>>& keys,
        float time)
    {
        if (keys.empty())     return vec4(0.0f, 0.0f, 0.0f, 1.0f);
        if (keys.size() == 1) return keys[0].second;
        for (size_t i = 0; i < keys.size() - 1; i++)
        {
            if (time < keys[i + 1].first)
            {
                float t = (time - keys[i].first) / (keys[i + 1].first - keys[i].first);
                vec4  q1 = keys[i].second;
                vec4  q2 = keys[i + 1].second;
                float dot = q1[0] * q2[0] + q1[1] * q2[1] + q1[2] * q2[2] + q1[3] * q2[3];
                if (dot < 0.0f) { q2 = q2 * -1.0f; dot = -dot; }
                if (dot > 0.9995f) return q1 * (1.0f - t) + q2 * t;
                float theta = acosf(dot);
                float sinTheta = sinf(theta);
                return q1 * (sinf((1.0f - t) * theta) / sinTheta)
                    + q2 * (sinf(t * theta) / sinTheta);
            }
        }
        return keys.back().second;
    }

    // ── Recursively compute global bone transforms for the current tick ────────
    void updateBoneTransforms(const NodeData& node, const mat4& parentTransform)
    {
        // Default: use the node's stored bind-pose transform.
        // (Already column-major after the aiMatrix4x4ToMat4 fix.)
        mat4 nodeTransform = node.transformation;

        if (currentAnimationIndex >= 0 &&
            currentAnimationIndex < (int)animations.size())
        {
            const Animation& anim = animations[currentAnimationIndex];
            for (const auto& channel : anim.channels)
            {
                if (channel.boneName != node.name) continue;

                vec3 t = interpolateVec3(channel.positionKeys, animationTime, vec3(0, 0, 0));
                vec4 q = interpolateQuat(channel.rotationKeys, animationTime);
                vec3 s = interpolateVec3(channel.scalingKeys, animationTime, vec3(1, 1, 1));

                // Translation and scale via vmath — identical convention to draw().
                mat4 T = vmath::translate(t[0], t[1], t[2]);
                mat4 S = vmath::scale(s[0], s[1], s[2]);

                // Quaternion → column-major rotation matrix.
                // vmath mat4 is r[col][row], so:
                //   col 0 holds the X-axis of the rotated frame
                //   col 1 holds the Y-axis
                //   col 2 holds the Z-axis
                float x = q[0], y = q[1], z = q[2], w = q[3];
                float xx = x * x, yy = y * y, zz = z * z;
                float xy = x * y, xz = x * z, yz = y * z;
                float wx = w * x, wy = w * y, wz = w * z;

                mat4 R;
                // col 0
                R[0][0] = 1.0f - 2.0f * (yy + zz);
                R[0][1] = 2.0f * (xy + wz);
                R[0][2] = 2.0f * (xz - wy);
                R[0][3] = 0.0f;
                // col 1
                R[1][0] = 2.0f * (xy - wz);
                R[1][1] = 1.0f - 2.0f * (xx + zz);
                R[1][2] = 2.0f * (yz + wx);
                R[1][3] = 0.0f;
                // col 2
                R[2][0] = 2.0f * (xz + wy);
                R[2][1] = 2.0f * (yz - wx);
                R[2][2] = 1.0f - 2.0f * (xx + yy);
                R[2][3] = 0.0f;
                // col 3
                R[3][0] = 0.0f;
                R[3][1] = 0.0f;
                R[3][2] = 0.0f;
                R[3][3] = 1.0f;

                nodeTransform = T * R * S;
                break;
            }
        }

        mat4 globalTransform = parentTransform * nodeTransform;

        int boneIndex = getBoneIndex(node.name);
        if (boneIndex >= 0 && boneIndex < MAX_BONES)
            boneMatrices[boneIndex] =
            globalInverseTransform * globalTransform * bones[boneIndex].offsetMatrix;

        for (const auto& child : node.children)
            updateBoneTransforms(child, globalTransform);
    }

    // ── Texture helpers ───────────────────────────────────────────────────────
    static std::string getDirectory(const std::string& filepath)
    {
        size_t pos = filepath.find_last_of("/\\");
        return (pos != std::string::npos) ? filepath.substr(0, pos + 1) : "";
    }

    static GLuint createDefaultTexture()
    {
        GLuint texID;
        unsigned char white[4] = { 255, 255, 255, 255 };
        glGenTextures(1, &texID);
        glBindTexture(GL_TEXTURE_2D, texID);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 1, 1, 0,
            GL_RGBA, GL_UNSIGNED_BYTE, white);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glBindTexture(GL_TEXTURE_2D, 0);
        fprintf(gFILE, "Created default white texture\n");
        return texID;
    }

    void loadTexturesFromMaterials(const aiScene* scene, const char* modelPath)
    {
        for (GLuint tex : materialTextures)
            if (tex) glDeleteTextures(1, &tex);
        materialTextures.clear();

        if (!scene || !scene->HasMaterials())
        {
            fprintf(gFILE, "No materials found, using default texture\n");
            materialTextures.push_back(createDefaultTexture());
            return;
        }

        std::string modelDir = getDirectory(std::string(modelPath));
        fprintf(gFILE, "\n=== Loading Textures ===\n");

        // ── Step 1: pre-load all embedded textures ────────────────────────────
        std::vector<GLuint> embeddedTextures;
        if (scene->HasTextures())
        {
            fprintf(gFILE, "Loading %d embedded textures...\n", scene->mNumTextures);
            for (unsigned int i = 0; i < scene->mNumTextures; i++)
            {
                aiTexture* tex = scene->mTextures[i];
                GLuint     texID = 0;

                if (tex->mHeight == 0) // compressed (PNG / JPG)
                {
                    int w, h, ch;
                    stbi_set_flip_vertically_on_load(FALSE);
                    unsigned char* data = stbi_load_from_memory(
                        reinterpret_cast<unsigned char*>(tex->pcData),
                        tex->mWidth, &w, &h, &ch, STBI_rgb_alpha);
                    if (data)
                    {
                        glGenTextures(1, &texID);
                        glBindTexture(GL_TEXTURE_2D, texID);
                        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0,
                            GL_RGBA, GL_UNSIGNED_BYTE, data);
                        glGenerateMipmap(GL_TEXTURE_2D);
                        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
                        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
                        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
                        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
                        glBindTexture(GL_TEXTURE_2D, 0);
                        stbi_image_free(data);
                        fprintf(gFILE, "Embedded texture %d (%dx%d)\n", i, w, h);
                    }
                    else fprintf(gFILE, "Failed to decode embedded texture %d\n", i);
                }
                else // uncompressed raw pixels
                {
                    glGenTextures(1, &texID);
                    glBindTexture(GL_TEXTURE_2D, texID);
                    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA,
                        tex->mWidth, tex->mHeight, 0,
                        GL_BGRA, GL_UNSIGNED_BYTE, tex->pcData);
                    glGenerateMipmap(GL_TEXTURE_2D);
                    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
                    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
                    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
                    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
                    glBindTexture(GL_TEXTURE_2D, 0);
                    fprintf(gFILE, "Embedded uncompressed texture %d\n", i);
                }
                embeddedTextures.push_back(texID);
            }
        }

        GLuint defaultTex = createDefaultTexture();

        // ── Step 2: one texture entry per material ────────────────────────────
        fprintf(gFILE, "\nProcessing materials...\n");
        for (unsigned int i = 0; i < scene->mNumMaterials; i++)
        {
            aiMaterial* material = scene->mMaterials[i];
            GLuint      texID = 0;
            bool        textureLoaded = false;

            aiString matName;
            if (material->Get(AI_MATKEY_NAME, matName) == AI_SUCCESS)
                fprintf(gFILE, "\n--- Material %d: %s ---\n", i, matName.C_Str());

            for (unsigned int p = 0; p < material->mNumProperties && !textureLoaded; p++)
            {
                aiMaterialProperty* prop = material->mProperties[p];
                std::string key(prop->mKey.C_Str());

                if (key.find("tex.file") == std::string::npos &&
                    key.find("texture") == std::string::npos &&
                    key != "$mat.texture.diffuse,0,0") continue;

                if (prop->mType != aiPTI_String || prop->mDataLength <= 4) continue;

                aiString texPath;
                memcpy(&texPath.length, prop->mData, 4);
                memcpy(texPath.data, prop->mData + 4, texPath.length);
                texPath.data[texPath.length] = '\0';
                std::string texPathStr(texPath.C_Str());
                fprintf(gFILE, "  Found: %s = %s\n", key.c_str(), texPathStr.c_str());

                if (!texPathStr.empty() && texPathStr[0] == '*')
                {
                    int embIdx = atoi(texPathStr.c_str() + 1);
                    if (embIdx >= 0 && embIdx < (int)embeddedTextures.size()
                        && embeddedTextures[embIdx] != 0)
                    {
                        texID = embeddedTextures[embIdx];
                        textureLoaded = true;
                        fprintf(gFILE, "  Using embedded texture %d\n", embIdx);
                    }
                }
                else
                {
                    size_t lastSlash = texPathStr.find_last_of("/\\");
                    std::string filename = (lastSlash != std::string::npos)
                        ? texPathStr.substr(lastSlash + 1)
                        : texPathStr;

                    std::vector<std::string> pathsToTry = {
                        modelDir + texPathStr,
                        modelDir + filename,
                        modelDir + "textures\\" + filename
                    };

                    for (const auto& tryPath : pathsToTry)
                    {
                        int w, h, ch;
                        stbi_set_flip_vertically_on_load(TRUE);
                        unsigned char* data = stbi_load(tryPath.c_str(), &w, &h, &ch, STBI_rgb_alpha);
                        if (!data) continue;

                        glGenTextures(1, &texID);
                        glBindTexture(GL_TEXTURE_2D, texID);
                        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0,
                            GL_RGBA, GL_UNSIGNED_BYTE, data);
                        glGenerateMipmap(GL_TEXTURE_2D);
                        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
                        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
                        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
                        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
                        glBindTexture(GL_TEXTURE_2D, 0);
                        stbi_image_free(data);
                        textureLoaded = true;
                        fprintf(gFILE, "  Loaded: %s\n", tryPath.c_str());
                        break;
                    }
                }
            }

            if (!textureLoaded)
            {
                if (i < embeddedTextures.size() && embeddedTextures[i] != 0)
                {
                    texID = embeddedTextures[i]; fprintf(gFILE, "  Fallback: embedded %d\n", i);
                }
                else if (!materialTextures.empty() && materialTextures[0] != 0)
                {
                    texID = materialTextures[0]; fprintf(gFILE, "  Fallback: material 0\n");
                }
                else
                {
                    texID = defaultTex; fprintf(gFILE, "  Using default texture\n");
                }
            }

            materialTextures.push_back(texID);
        }

        fprintf(gFILE, "\nTexture loading complete: %d materials\n",
            (int)materialTextures.size());
    }

    // ── Release VAO / VBO / EBO for all meshes ────────────────────────────────
    void freeMeshGPUData()
    {
        for (auto& mesh : meshes)
        {
            if (mesh.vao)            glDeleteVertexArrays(1, &mesh.vao);
            if (mesh.vbo_position)   glDeleteBuffers(1, &mesh.vbo_position);
            if (mesh.vbo_normal)     glDeleteBuffers(1, &mesh.vbo_normal);
            if (mesh.vbo_texcoord)   glDeleteBuffers(1, &mesh.vbo_texcoord);
            if (mesh.vbo_tangent)    glDeleteBuffers(1, &mesh.vbo_tangent);
            if (mesh.vbo_boneIds)    glDeleteBuffers(1, &mesh.vbo_boneIds);
            if (mesh.vbo_boneWeights)glDeleteBuffers(1, &mesh.vbo_boneWeights);
            if (mesh.ebo)            glDeleteBuffers(1, &mesh.ebo);
        }
        meshes.clear();
    }
};







// ─── Effects related Classes ──────────


class AtmosphericScattering
{
private:

    GLuint shaderProgramObject = 0;

    GLint uViewPos;
    GLint uSunPos;
    GLint uModelMatrix;
    GLint uViewMatrix;
    GLint uProjectionMatrix;
    GLint objectTypeUniform;

public:
    // Camera
    vec3 cameraPos = vec3(0.0f, 0.0f, 5.0f);
    mat4 viewMatrix;
    mat4 modelMatrix;
    mat4 projectionMatrix;

    // sun position 
    vec3 sunPos = vec3(0.0f, 0.0f, -100.0f);
    GLfloat sunAngle = 0.0f;
    GLfloat angleRotation = 0.0f;

    // sphere for atmospheric view
    GLuint vao_sphere = 0;
    GLuint vbo_position_sphere = 0;
    GLuint vbo_normal_sphere = 0;
    GLuint vbo_index_sphere = 0;
    GLuint vbo_element_sphere = 0;
    GLuint vbo_texture_sphere = 0;
    GLuint numIndices = 0;

    GLuint vao_plane = 0;
    GLuint vbo_position_plane = 0;
    GLuint vbo_color_plane = 0;
    GLuint numPlaneVertices = 0;

    unsigned int numSphereElements = 0;



    void initialize(void)
    {
        GLint status = 0;
        GLint infoLogLength = 0;
        GLchar* szInfoLog = NULL;

        const GLchar* vertexShaderSource = 
            "#version 460 core\n"\
            "in vec3 aPos;"\
            "in vec3 aNormal;"\
            "out vec3 fragPos;"\
            "out vec3 normal;"\
            "uniform mat4 uModel;"\
            "uniform mat4 uView;"\
            "uniform mat4 uProjection;"\
            "void main(void)"\
            "{"\
            "   fragPos = vec3(uModel * vec4(aPos, 1.0));"\
            "   normal = -normalize(mat3(transpose(inverse(uModel))) * aNormal);"\
            "   gl_Position = uProjection * uView * vec4(fragPos, 1.0);"\
            "}";

        GLuint vertexShaderObject = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vertexShaderObject, 1, (const GLchar**)&vertexShaderSource, NULL);
        glCompileShader(vertexShaderObject);

        glGetShaderiv(vertexShaderObject, GL_COMPILE_STATUS, &status);
        if (status == GL_FALSE)
        {
            glGetShaderiv(vertexShaderObject, GL_INFO_LOG_LENGTH, &infoLogLength);
            if (infoLogLength > 0)
            {
                szInfoLog = (GLchar*)malloc(sizeof(GLchar) * infoLogLength);
                if (szInfoLog != NULL)
                {
                    glGetShaderInfoLog(vertexShaderObject, infoLogLength, NULL, szInfoLog);
                    fprintf(gFILE, "\n***************************************\n");
                    fprintf(gFILE, "Atmospheric Scattering: Vertex Shader Compilation Error Log : %s.\n", szInfoLog);
                    fprintf(gFILE, "\n***************************************\n");
                    free(szInfoLog);
                    szInfoLog = NULL;
                }
            }
        }


        const GLchar* fragmentShaderSource =
            "#version 460 core\n"

            "in vec3 fragPos;\n"
            "in vec3 normal;\n"

            "out vec4 FragColor;\n"

            "uniform vec3  uViewPos;\n"
            "uniform vec3  uSunPos;\n"
            "uniform float uExposure;\n"

            "const float PI = 3.14159265359;\n"

            /* Antarctic ultra-clean atmosphere */
            "const vec3 betaR = vec3(5.8e-6, 13.5e-6, 33.1e-6);\n"
            "const vec3 betaM = vec3(1.6e-6);\n"

            "const float Hr = 8200.0;\n"
            "const float Hm = 1200.0;\n"

            "const float g = 0.74;\n"

            "float phaseRayleigh(float c)\n"
            "{\n"
            "    return (3.0 / (16.0 * PI)) * (1.0 + c * c);\n"
            "}\n"

            "float phaseMie(float c)\n"
            "{\n"
            "    float g2 = g * g;\n"

            "    float d = pow(\n"
            "        1.0 + g2 - 2.0 * g * c,\n"
            "        1.5\n"
            "    );\n"

            "    return\n"
            "        (3.0 / (8.0 * PI)) *\n"
            "        ((1.0 - g2) / (2.0 + g2)) *\n"
            "        (1.0 + c * c) / d;\n"
            "}\n"

            "vec3 computeAtmosphere(vec3 viewDir, vec3 sunDir, float h)\n"
            "{\n"
            "    float c = dot(viewDir, sunDir);\n"

            "    float rayleighDepth = exp(-h / Hr);\n"
            "    float mieDepth = exp(-h / Hm);\n"

            "    vec3 rayleigh =\n"
            "        betaR *\n"
            "        phaseRayleigh(c) *\n"
            "        rayleighDepth;\n"

            "    vec3 mie =\n"
            "        betaM *\n"
            "        phaseMie(c) *\n"
            "        mieDepth;\n"

            "    return (rayleigh + mie) * 7200.0;\n"
            "}\n"

            "void main(void)\n"
            "{\n"

            "    vec3 viewDir = normalize(fragPos - uViewPos);\n"

            "    vec3 sunDir = normalize(uSunPos - fragPos);\n"

            "    float height = max(fragPos.y, 0.0);\n"

            "    vec3 atmosphere =\n"
            "        computeAtmosphere(viewDir, sunDir, height);\n"

            "    float sunElevation = sunDir.y;\n"

            "    float polarT =\n"
            "        smoothstep(0.01, 0.28, sunElevation);\n"

            /* Antarctic sky tint */
            "    vec3 dawnTint =\n"
            "        vec3(0.84, 0.92, 1.18) * 3.6;\n"

            "    vec3 noonTint =\n"
            "        vec3(0.18, 0.45, 1.75) * 2.55;\n"

            "    atmosphere *=\n"
            "        mix(dawnTint, noonTint, polarT);\n"

            /* Horizon glow */
            "    float horizonMask =\n"
            "        pow(1.0 - abs(viewDir.y), 5.2);\n"

            "    vec3 horizonColor =\n"
            "        mix(\n"
            "            vec3(0.82, 0.90, 1.22),\n"
            "            vec3(0.45, 0.68, 1.58),\n"
            "            polarT\n"
            "        );\n"

            "    atmosphere +=\n"
            "        horizonColor *\n"
            "        horizonMask *\n"
            "        1.1;\n"

            /* Deep Antarctic zenith */
            "    float zenithMask =\n"
            "        pow(max(viewDir.y, 0.0), 7.0);\n"

            "    vec3 zenithBlue =\n"
            "        vec3(0.05, 0.22, 1.85);\n"

            "    atmosphere +=\n"
            "        zenithBlue *\n"
            "        zenithMask *\n"
            "        smoothstep(0.02, 0.25, sunElevation) *\n"
            "        1.0;\n"

            /* Ice shelf reflection */
            "    float iceBand =\n"
            "        exp(-abs(viewDir.y + 0.010) * 10.0);\n"

            "    atmosphere +=\n"
            "        vec3(0.72, 0.58, 0.5) *\n"
            "        iceBand *\n"
            "        0.55;\n"

            /* Polar whiteout */
            "    float whiteout =\n"
            "        pow(1.0 - clamp(viewDir.y, 0.0, 1.0), 8.0);\n"

            "    atmosphere +=\n"
            "        vec3(0.84, 0.92, 1.02) *\n"
            "        whiteout *\n"
            "        0.08;\n"

            /* SUN */
            "    float sunAmount =\n"
            "        clamp(dot(viewDir, sunDir), 0.0, 1.0);\n"

            "    vec3 sunLow =\n"
            "        vec3(4.5, 2.8, 0.40);\n"

            "    vec3 sunHigh =\n"
            "        vec3(4.8, 3.9, 0.8);\n"

            "    vec3 sunColor =\n"
            "        mix(sunLow, sunHigh, polarT);\n"

            /* Bigger Antarctic sun */
            "    float sunDisk =\n"
            "        smoothstep(0.9984, 1.0, sunAmount);\n"

            "    float sunCore =\n"
            "        smoothstep(0.99945, 1.0, sunAmount);\n"

            "    atmosphere +=\n"
            "        sunColor *\n"
            "        sunDisk *\n"
            "        sunCore *\n"
            "        28.0;\n"

            /* Antarctic ice halo */
            "    float haloRef = cos(radians(22.0));\n"

            "    float haloDist =\n"
            "        abs(dot(viewDir, sunDir) - haloRef);\n"

            "    float halo =\n"
            "        exp(-haloDist * 210.0) * 0.09;\n"

            "    float haloFade =\n"
            "        smoothstep(0.01, 0.20, sunElevation);\n"

            "    atmosphere +=\n"
            "        vec3(0.75, 0.88, 1.15) *\n"
            "        halo * haloFade;\n"

            /* Sun corona */
            "    float corona =\n"
            "        pow(sunAmount, 9.0) * 0.55;\n"

            "    atmosphere +=\n"
            "        sunColor * corona * vec3(1.6, 1.0, 0.3);\n"

            /* HDR tone mapping */
            "    vec3 mapped =\n"
            "        vec3(1.0) - exp(-atmosphere * uExposure * 0.46);\n"

            "    mapped = mapped / (mapped + vec3(1.0));\n"

            "    mapped = pow(mapped, vec3(1.0 / 2.2));\n"

            "    FragColor = vec4(mapped, 1.0);\n"
            "}\n";

        GLuint fragmentShaderObject = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fragmentShaderObject, 1, (const GLchar**)&fragmentShaderSource, NULL);
        glCompileShader(fragmentShaderObject);

        glGetShaderiv(fragmentShaderObject, GL_COMPILE_STATUS, &status);
        if (status == GL_FALSE) {

            glGetShaderiv(fragmentShaderObject, GL_INFO_LOG_LENGTH, &infoLogLength);
            if (infoLogLength > 0) {

                szInfoLog = (GLchar*)malloc(sizeof(GLchar) * (infoLogLength + 1));
                if (szInfoLog != NULL) {

                    glGetShaderInfoLog(fragmentShaderObject, infoLogLength, NULL, szInfoLog);
                    fprintf(gFILE, "\n***************************************\n");
                    fprintf(gFILE, "Fragment Shader Compilation Error Log : %s.\n", szInfoLog);
                    fprintf(gFILE, "\n***************************************\n");
                    free(szInfoLog);
                    szInfoLog = NULL;
                }
            }
        }


        shaderProgramObject = glCreateProgram();

        glAttachShader(shaderProgramObject, vertexShaderObject);
        glAttachShader(shaderProgramObject, fragmentShaderObject);

        glBindAttribLocation(shaderProgramObject, 0, "aPos");
        glBindAttribLocation(shaderProgramObject, 1, "aNormal");

        glLinkProgram(shaderProgramObject);

        glGetProgramiv(shaderProgramObject, GL_LINK_STATUS, &status);
        if (status == GL_FALSE)
        {
            glGetProgramiv(shaderProgramObject, GL_INFO_LOG_LENGTH, &infoLogLength);
            if (infoLogLength > 0)
            {
                szInfoLog = (GLchar*)malloc(sizeof(GLchar) * infoLogLength);
                if (szInfoLog != NULL)
                {
                    glGetProgramInfoLog(shaderProgramObject, infoLogLength, NULL, szInfoLog);
                    fprintf(gFILE, "\n***************************************\n");
                    fprintf(gFILE, "Shader Program Link Error Log : %s.\n", szInfoLog);
                    fprintf(gFILE, "\n***************************************\n");
                    free(szInfoLog);
                    szInfoLog = NULL;
                }
            }
        }

        uViewPos = glGetUniformLocation(shaderProgramObject, "uViewPos");
        uSunPos = glGetUniformLocation(shaderProgramObject, "uSunPos");
        uModelMatrix = glGetUniformLocation(shaderProgramObject, "uModel");
        uViewMatrix = glGetUniformLocation(shaderProgramObject, "uView");
        uProjectionMatrix = glGetUniformLocation(shaderProgramObject, "uProjection");
        GLint uExposureLoc = glGetUniformLocation(shaderProgramObject, "uExposure");
        objectTypeUniform = glGetUniformLocation(shaderProgramObject, "uObjectType"); // sky=0, sea=1

        float sphere_positions[1146];
        float sphere_normals[1146];
        float sphere_texcoords[764];
        unsigned short sphere_elements[2280];

        getSphereVertexData(sphere_positions, sphere_normals, sphere_texcoords, sphere_elements);
        numSphereElements = getNumberOfSphereElements();




        glGenVertexArrays(1, &vao_sphere);
        glBindVertexArray(vao_sphere);

        glGenBuffers(1, &vbo_position_sphere);
        glBindBuffer(GL_ARRAY_BUFFER, vbo_position_sphere);

        getSphereVertexData(sphere_positions, sphere_normals, sphere_texcoords, sphere_elements);
        numSphereElements = getNumberOfSphereElements();

        for (int i = 0; i < 1146; i += 3) 
        {
            float nx = sphere_normals[i];
            float ny = sphere_normals[i + 1];
            float nz = sphere_normals[i + 2];

            float len = sqrtf(nx * nx + ny * ny + nz * nz);

            if (len < 0.01f || len > 10.0f || isnan(len) || isinf(len)) 
            {
                fprintf(gFILE, "WARNING: Fixed corrupted normal at index %d (was: %f, %f, %f)\n", i / 3, nx, ny, nz);
                float px = sphere_positions[i];
                float py = sphere_positions[i + 1];
                float pz = sphere_positions[i + 2];
                float plen = sqrtf(px * px + py * py + pz * pz);
                sphere_normals[i] = px / plen;
                sphere_normals[i + 1] = py / plen;
                sphere_normals[i + 2] = pz / plen;
            }
            else 
            {
                sphere_normals[i] = nx / len;
                sphere_normals[i + 1] = ny / len;
                sphere_normals[i + 2] = nz / len;
            }
        }

        glBufferData(GL_ARRAY_BUFFER, sizeof(sphere_positions), sphere_positions, GL_STATIC_DRAW);
        glVertexAttribPointer(ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
        glEnableVertexAttribArray(ATTRIBUTE_POSITION);

        glBindBuffer(GL_ARRAY_BUFFER, 0);

        glGenBuffers(1, &vbo_texture_sphere);
        glBindBuffer(GL_ARRAY_BUFFER, vbo_texture_sphere);

        glBufferData(GL_ARRAY_BUFFER, sizeof(sphere_texcoords), sphere_texcoords, GL_STATIC_DRAW);
        glVertexAttribPointer(ATTRIBUTE_TEXCOORD, 2, GL_FLOAT, GL_FALSE, 0, NULL);
        glEnableVertexAttribArray(ATTRIBUTE_TEXCOORD);

        glBindBuffer(GL_ARRAY_BUFFER, 0);


        glGenBuffers(1, &vbo_normal_sphere);
        glBindBuffer(GL_ARRAY_BUFFER, vbo_normal_sphere);

        glBufferData(GL_ARRAY_BUFFER, sizeof(sphere_normals), sphere_normals, GL_STATIC_DRAW);
        glVertexAttribPointer(ATTRIBUTE_NORMAL, 3, GL_FLOAT, GL_FALSE, 0, NULL);
        glEnableVertexAttribArray(ATTRIBUTE_NORMAL);

        glBindBuffer(GL_ARRAY_BUFFER, 0);

        glGenBuffers(1, &vbo_element_sphere);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, vbo_element_sphere);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(sphere_elements), sphere_elements, GL_STATIC_DRAW);

        fprintf(gFILE, "Sphere data loaded:\n");
        fprintf(gFILE, "Number of elements: %d\n", numSphereElements);
        fprintf(gFILE, "First position: (%f, %f, %f)\n", sphere_positions[0], sphere_positions[1], sphere_positions[2]);
        fprintf(gFILE, "First normal: (%f, %f, %f)\n", sphere_normals[0], sphere_normals[1], sphere_normals[2]);

        // After uniform locations:
        fprintf(gFILE, "\nUniform Locations:\n");
        fprintf(gFILE, "uViewPos = %d\n", uViewPos);
        fprintf(gFILE, "uSunPos = %d\n", uSunPos);
        fprintf(gFILE, "uModelMatrix = %d\n", uModelMatrix);
        fprintf(gFILE, "uViewMatrix = %d\n", uViewMatrix);
        fprintf(gFILE, "uProjectionMatrix = %d\n", uProjectionMatrix);

    }

    void draw(const mat4& projectionMatrix,
        const vmath::vec3& cameraEye,
        const vmath::vec3& cameraTarget,
        const vmath::vec3& cameraUp)
    {
        glUseProgram(shaderProgramObject);

        vmath::mat4 viewMatrix = lookat(cameraEye, cameraTarget, cameraUp);

        glUniformMatrix4fv(uViewMatrix, 1, GL_FALSE, viewMatrix);
        glUniformMatrix4fv(uProjectionMatrix, 1, GL_FALSE, projectionMatrix);

        glUniform3fv(uViewPos, 1, cameraEye);
        glUniform3fv(uSunPos, 1, sunPos);

        GLint uExposureLoc = glGetUniformLocation(shaderProgramObject, "uExposure");
        if (uExposureLoc >= 0)
        {
            glUniform1f(uExposureLoc, 2.5f);
        }

        vmath::mat4 skyModelMatrix = vmath::translate(0.0f, 0.0f, 0.0f);
        skyModelMatrix *= vmath::scale(700.0f, 700.0f, 700.0f);
        
        glUniformMatrix4fv(uModelMatrix, 1, GL_FALSE, &skyModelMatrix[0][0]);
        glUniform1i(objectTypeUniform, 0);

        glBindVertexArray(vao_sphere);
        glDrawElements(GL_TRIANGLES, numSphereElements, GL_UNSIGNED_SHORT, 0);
        glBindVertexArray(0);

        glUseProgram(0);

        this->update();
    }

    void update(void)
    {
        // code
        sunAngle += 0.01f;
        if (sunAngle > 360.0f)
        {
            sunAngle = sunAngle - 360.0f;
        }

        float radius = 1000.0f;
        float rad = vmath::radians(sunAngle);

        float x = 0.5f;
        float y = radius * sinf(rad) * 1.0f;
        float z = -radius * cosf(rad);

        sunPos = vmath::vec3(x, y, z);

    }

    void uninitialize(void)
    {

        // variable declarations
        GLint numShaders = 0;
        GLuint* pShaders = NULL;
        GLint i = 0;

        // code

        // uninitialize shaders
        if (shaderProgramObject)
        {
            glUseProgram(shaderProgramObject);

            glGetProgramiv(shaderProgramObject, GL_ATTACHED_SHADERS, &numShaders);
            if (numShaders > 0)
            {
                pShaders = (GLuint*)malloc(sizeof(GLuint) * numShaders);
                if (pShaders != NULL)
                {
                    glGetAttachedShaders(shaderProgramObject, numShaders, NULL, pShaders);
                    for (i = 0; i < numShaders; i++)
                    {
                        glDetachShader(shaderProgramObject, pShaders[i]);
                        glDeleteShader(pShaders[i]);
                        pShaders[i] = 0;
                    }

                    free(pShaders);
                    pShaders = NULL;
                }
            }

            glUseProgram(0);
            glDeleteProgram(shaderProgramObject);
            shaderProgramObject = 0;

        }

        if (vbo_normal_sphere)
        {
            glDeleteBuffers(1, &vbo_normal_sphere);
            vbo_normal_sphere = 0;
        }

        if (vbo_position_sphere)
        {
            glDeleteBuffers(1, &vbo_position_sphere);
            vbo_position_sphere = 0;
        }

        if (vao_sphere)
        {
            glDeleteVertexArrays(1, &vao_sphere);
            vao_sphere = 0;
        }
    }


};


class Terrain
{
private:
    // shader program object
    GLuint shaderProgramObject = 0;

    // uniforms
    GLuint mvpMatrixUniform = 0;
    GLuint timeUniform = 0;
    GLuint modelMatrixUniform = 0;
    GLuint viewMatrixUniform = 0;
    GLuint lightDirectionUniform = 0;
    GLuint heightMapUniform = 0;
    GLuint cameraPositionUniform = 0;
    GLuint tessMaxLevelUniform = 0;

    // terrain vao/vbo
    GLuint vao_terrain = 0;
    GLuint vbo_terrain_position = 0;

    // terrain data
    GLuint terrainVertexCount = 0;

    // animation
    GLfloat terrainTime = 0.0f;

    GLuint texture_heightmap = 0;

    unsigned char g_perm[512] = {};
    float         g_vals[256] = {};

    float sm(float t)
    {
        return t * t * t * (t * (t * 6.f - 15.f) + 10.f);
    }

    void NoiseInit()
    {
        srand(42);
        for (int i = 0; i < 256; i++) { g_perm[i] = (unsigned char)i; g_vals[i] = (float)rand() / RAND_MAX; }
        for (int i = 255; i > 0; i--) { int j = rand() % (i + 1); unsigned char t = g_perm[i]; g_perm[i] = g_perm[j]; g_perm[j] = t; }
        for (int i = 0; i < 256; i++) g_perm[256 + i] = g_perm[i];
    }

    float VN(float x, float y)
    {
        int   xi = (int)floorf(x) & 255, yi = (int)floorf(y) & 255;
        float xf = x - floorf(x), yf = y - floorf(y);
        float u = sm(xf), v = sm(yf);
        float aa = g_vals[g_perm[g_perm[xi] + yi]];
        float ba = g_vals[g_perm[g_perm[xi + 1] + yi]];
        float ab = g_vals[g_perm[g_perm[xi] + yi + 1]];
        float bb = g_vals[g_perm[g_perm[xi + 1] + yi + 1]];
        return aa + u * (ba - aa) + v * (ab - aa) + u * v * (aa - ba - ab + bb);
    }

    float fBm(float x, float y, int oct)
    {
        float v = 0, a = 0.5f, f = 1, s = 0;
        for (int i = 0; i < oct; i++) { v += a * VN(x * f, y * f); s += a; a *= 0.5f; f *= 2.f; }
        return v / s;
    }

    /* domain-warped fBm — makes terrain look organically twisted */
    float warpedFBm(float x, float y, int oct)
    {
        float qx = fBm(x + 0.0f, y + 0.0f, oct);
        float qy = fBm(x + 5.2f, y + 1.3f, oct);
        return fBm(x + 4.0f * qx, y + 4.0f * qy, oct);
    }

    float clampf(float v, float lo, float hi)
    {
        return v < lo ? lo : (v > hi ? hi : v);
    }

    float stp(float e0, float e1, float t)
    {
        t = clampf((t - e0) / (e1 - e0), 0.f, 1.f);
        return t * t * (3.f - 2.f * t);
    }

    void GenerateAntarcticHeightmap(unsigned char* out, int sz)
    {
        NoiseInit();

        /* ── pass 1: raw height ─────────────────────────────────── */
        std::vector<float> raw(sz * sz);
        float mn = 1e9f, mx = -1e9f;

        for (int y = 0; y < sz; y++)
            for (int x = 0; x < sz; x++)
            {
                float nx = (float)x / sz, ny = (float)y / sz;

                /* 1. broad continental base — large gently rolling ice sheet */
                float base = warpedFBm(nx * 1.2f, ny * 1.2f, 5);

                /* 2. mountain ridges — domain warped for organic shapes */
                float ridge = fBm(nx * 3.5f + 8.1f, ny * 3.5f + 3.7f, 6);
                ridge = 1.f - fabsf(ridge * 2.f - 1.f);    /* tent → ridge   */
                ridge = ridge * ridge * ridge;              /* sharpen spine  */

                /* 3. coastal lowland mask — edges should be flat ice shelves */
                float cx = nx - 0.5f, cy = ny - 0.5f;
                float r = sqrtf(cx * cx + cy * cy) * 2.f;
                float shelf = stp(0.35f, 0.85f, r);    /* 1=edge(flat), 0=inland */

                /* 4. fine sastrugi detail */
                float detail = fBm(nx * 14.f + 22.f, ny * 14.f + 9.f, 2) * 0.05f;

                /* combine: inland = base+ridges, coastal = flat shelf */
                float h = base * 0.45f
                    + ridge * (1.f - shelf) * 0.50f
                    + shelf * 0.04f              /* thin ice shelf */
                    + detail;

                raw[y * sz + x] = h;
                if (h < mn) mn = h;
                if (h > mx) mx = h;
            }

        /* ── pass 2: normalize → [0,1], apply shaping curve ────── */
        for (int i = 0; i < sz * sz; i++)
        {
            float h = (raw[i] - mn) / (mx - mn);        /* full 0→1 range  */
            h = stp(0.0f, 1.0f, h);              /* smooth remap    */
            h = powf(h, 0.75f);                  /* lift midtones   */

            out[i] = (unsigned char)(clampf(h, 0.f, 1.f) * 255.f);
        }

        /* save PNG to disk so you can inspect it */

    }

public:

    float yaw = -90.0f;
    float pitch = -15.0f;

    vmath::vec3 translation = vmath::vec3(0.0f, 0.0f, 0.0f);
    vmath::vec3 rotation = vmath::vec3(0.0f, 0.0f, 0.0f);
    vmath::vec3 scale = vmath::vec3(0.1f, 0.1f, 0.1f);


    int initialize(void)
    {
        // shader related local variables
        GLint status = 0;
        GLint infoLogLength = 0;
        GLchar* szInfoLog = NULL;

        ////////////////////////////////// vertex shader start
        const GLchar* vertexShaderSource =
            "#version 460 core\n"
            "layout(location = 0) in vec3 aPosition;"
            "out vec3 tcPosition;"
            "void main(void)"
            "{"
            "    tcPosition = aPosition;"
            "}";

        GLuint vertexShaderObject = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vertexShaderObject, 1, (const GLchar**)&vertexShaderSource, NULL);
        glCompileShader(vertexShaderObject);

        glGetShaderiv(vertexShaderObject, GL_COMPILE_STATUS, &status);
        if (status == GL_FALSE)
        {
            glGetShaderiv(vertexShaderObject, GL_INFO_LOG_LENGTH, &infoLogLength);
            if (infoLogLength > 0)
            {
                szInfoLog = (GLchar*)malloc(sizeof(GLchar) * infoLogLength);
                if (szInfoLog != NULL)
                {
                    glGetShaderInfoLog(vertexShaderObject, infoLogLength, NULL, szInfoLog);
                    fprintf(gFILE, "\n***************************************\n");
                    fprintf(gFILE, "Vertex Shader Compilation Error Log : %s.\n", szInfoLog);
                    fprintf(gFILE, "\n***************************************\n");
                    free(szInfoLog);
                    szInfoLog = NULL;
                }
            }

            uninitialize();
        }

        /////////////////////////////////// vertex shader end

        /////////////////////////////////// tessellation shader start
        const GLchar* tcsSource =
            "#version 460 core\n"
            "layout(vertices = 4) out;"

            "in  vec3 tcPosition[];"
            "out vec3 tePosition[];"

            "uniform vec3  uCameraPosition;"
            "uniform float uTessMaxLevel;"

            "float tessFromDist(float d)"
            "{"
            "    float t = clamp((d - 40.0) / 560.0, 0.0, 1.0);"
            "    return mix(uTessMaxLevel, 2.0, t);"
            "}"

            "void main(void)"
            "{"
            "    tePosition[gl_InvocationID] = tcPosition[gl_InvocationID];"

            "    if (gl_InvocationID == 0)"
            "    {"
            /* edge midpoints for crack-free LOD */
            "        vec3 mL = (tcPosition[0] + tcPosition[3]) * 0.5;"
            "        vec3 mB = (tcPosition[0] + tcPosition[1]) * 0.5;"
            "        vec3 mR = (tcPosition[1] + tcPosition[2]) * 0.5;"
            "        vec3 mT = (tcPosition[2] + tcPosition[3]) * 0.5;"

            "        gl_TessLevelOuter[0] = tessFromDist(distance(uCameraPosition, mL));"
            "        gl_TessLevelOuter[1] = tessFromDist(distance(uCameraPosition, mB));"
            "        gl_TessLevelOuter[2] = tessFromDist(distance(uCameraPosition, mR));"
            "        gl_TessLevelOuter[3] = tessFromDist(distance(uCameraPosition, mT));"

            "        float inner = max("
            "            max(gl_TessLevelOuter[0], gl_TessLevelOuter[1]),"
            "            max(gl_TessLevelOuter[2], gl_TessLevelOuter[3])"
            "        );"
            "        gl_TessLevelInner[0] = inner;"
            "        gl_TessLevelInner[1] = inner;"
            "    }"
            "}";

        GLuint tcsObject = glCreateShader(GL_TESS_CONTROL_SHADER);
        glShaderSource(tcsObject, 1, (const GLchar**)&tcsSource, NULL);
        glCompileShader(tcsObject);

        glGetShaderiv(tcsObject, GL_COMPILE_STATUS, &status);
        if (status == GL_FALSE)
        {
            glGetShaderiv(tcsObject, GL_INFO_LOG_LENGTH, &infoLogLength);
            if (infoLogLength > 0)
            {
                szInfoLog = (GLchar*)malloc(sizeof(GLchar) * infoLogLength);
                if (szInfoLog != NULL)
                {
                    glGetShaderInfoLog(tcsObject, infoLogLength, NULL, szInfoLog);
                    fprintf(gFILE, "\n***************************************\n");
                    fprintf(gFILE, "TCS Compile Error : %s.\n", szInfoLog);
                    fprintf(gFILE, "\n***************************************\n");
                    free(szInfoLog);
                    szInfoLog = NULL;
                }
            }
            uninitialize();
        }
        /////////////////////////////////// TCS end

        /////////////////////////////////// TES start
        const GLchar* tesSource =
            "#version 460 core\n"
            "layout(quads, fractional_even_spacing, ccw) in;"

            "in  vec3 tePosition[];"
            "out vec3  transformedNormal;"
            "out vec3  fragPosition;"
            "out vec3  worldPos;"
            "out vec3  lightDir;"
            "out float terrainHeight;"
            "out float fogFactor;"
            "out float heightFog;"
            "out float slope;"

            "uniform mat4      uMVPMatrix;"
            "uniform mat4      uModelMatrix;"
            "uniform mat4      uViewMatrix;"
            "uniform sampler2D uHeightMap;"

            "float getH(vec2 uv){ return texture(uHeightMap, uv).r; }"

            "void main(void)"
            "{"
            "    float u = gl_TessCoord.x;"
            "    float v = gl_TessCoord.y;"

            "    vec3 p0  = mix(tePosition[0], tePosition[1], u);"
            "    vec3 p1  = mix(tePosition[3], tePosition[2], u);"
            "    vec3 pos = mix(p0, p1, v);"

            /* SIZE=128, SCALE=20 → world = -2560 to +2560 = 5120 wide */
            "    vec2 uv;"
            "    uv.x = pos.x / 5120.0 + 0.5;"
            "    uv.y = pos.z / 5120.0 + 0.5;"

            /* 9-tap gaussian blur — smooth the heightmap */
            "    float b  = 0.0025;"
            "    float h  = getH(uv)               * 0.36"
            "             + getH(uv+vec2( b, 0.0)) * 0.12"
            "             + getH(uv+vec2(-b, 0.0)) * 0.12"
            "             + getH(uv+vec2(0.0, b))  * 0.12"
            "             + getH(uv+vec2(0.0,-b))  * 0.12"
            "             + getH(uv+vec2( b, b))   * 0.04"
            "             + getH(uv+vec2(-b, b))   * 0.04"
            "             + getH(uv+vec2( b,-b))   * 0.04"
            "             + getH(uv+vec2(-b,-b))   * 0.04;"

            /* height: camera=25, shelves=0-40, peaks=300 → mountains dominate */
            "    h = smoothstep(0.0, 1.0, h);"
            "    h = pow(h, 0.75);"
            "    float height = h * 300.0;"

            "    pos.y         = height;"
            "    terrainHeight = height;"
            "    worldPos      = pos;"

            /* normals: off=0.0025 UV = 0.0025*5120=12.8 world units apart   */
            /* normal.y = 2*12.8 = 25.6 → geometrically correct slope angles */
            "    float off = 0.0025;"
            "    float hL  = pow(getH(uv+vec2(-off,0.0)), 0.75)*300.0;"
            "    float hR  = pow(getH(uv+vec2( off,0.0)), 0.75)*300.0;"
            "    float hD  = pow(getH(uv+vec2(0.0,-off)), 0.75)*300.0;"
            "    float hU  = pow(getH(uv+vec2(0.0, off)), 0.75)*300.0;"

            "    vec3 normal;"
            "    normal.x = hL - hR;"
            "    normal.y = 25.0;"
            "    normal.z = hD - hU;"
            "    normal   = normalize(normal);"

            "    transformedNormal = normal;"
            "    slope = 1.0 - normal.y;"

            /* Antarctic summer sun — high, slightly warm */
            "    lightDir = normalize(vec3(0.4, 0.8, 0.25));"

            "    vec4 eye      = uViewMatrix * uModelMatrix * vec4(pos, 1.0);"
            "    fragPosition  = eye.xyz;"
            "    float dist    = length(eye.xyz);"

            /* fog: gentle start ~500u, thick at ~3500u */
            "    fogFactor = clamp(exp(-dist * 0.00025), 0.0, 1.0);"
            /* height fog: near-zero valleys foggy, above ~60u clear */
            "    heightFog = clamp(exp(-max(0.0, 30.0 - pos.y) * 0.04), 0.0, 1.0);"

            "    gl_Position = uMVPMatrix * vec4(pos, 1.0);"
            "}";

        GLuint tesObject = glCreateShader(GL_TESS_EVALUATION_SHADER);
        glShaderSource(tesObject, 1, (const GLchar**)&tesSource, NULL);
        glCompileShader(tesObject);

        glGetShaderiv(tesObject, GL_COMPILE_STATUS, &status);
        if (status == GL_FALSE)
        {
            glGetShaderiv(tesObject, GL_INFO_LOG_LENGTH, &infoLogLength);
            if (infoLogLength > 0)
            {
                szInfoLog = (GLchar*)malloc(sizeof(GLchar) * infoLogLength);
                if (szInfoLog != NULL)
                {
                    glGetShaderInfoLog(tesObject, infoLogLength, NULL, szInfoLog);
                    fprintf(gFILE, "\n***************************************\n");
                    fprintf(gFILE, "TES Compile Error : %s.\n", szInfoLog);
                    fprintf(gFILE, "\n***************************************\n");
                    free(szInfoLog);
                    szInfoLog = NULL;
                }
            }
            uninitialize();
        }
        /////////////////////////////////// TES end

        /////////////////////////////////// fragment shader start
        const GLchar* fragmentShaderSource =
            "#version 460 core\n"

            "in vec3  transformedNormal;"
            "in vec3  fragPosition;"
            "in vec3  worldPos;"
            "in vec3  lightDir;"
            "in float terrainHeight;"
            "in float fogFactor;"
            "in float heightFog;"
            "in float slope;"

            "out vec4 FragColor;"

            "float hash(vec2 p)"
            "{"
            "    return fract(sin(dot(p,vec2(127.1,311.7)))*43758.5453);"
            "}"

            "void main(void)"
            "{"
            "    vec3  N     = normalize(transformedNormal);"
            "    vec3  V     = normalize(-fragPosition);"
            "    vec3  L     = normalize(lightDir);"
            "    vec3  H     = normalize(L + V);"
            "    float NdotL = max(dot(N, L), 0.0);"
            "    float NdotH = max(dot(N, H), 0.0);"

            /* ── Antarctic surface palette ───────────────────────────── */
            "    vec3 deepIce    = vec3(0.10, 0.30, 0.65);"  /* glacial crevice     */
            "    vec3 shelfIce   = vec3(0.65, 0.82, 0.95);"  /* flat shelf surface  */
            "    vec3 packedSnow = vec3(0.91, 0.95, 1.00);"  /* high-altitude snow  */
            "    vec3 driftSnow  = vec3(0.96, 0.98, 1.00);"  /* wind-blown flat     */
            "    vec3 darkRock   = vec3(0.18, 0.16, 0.14);"  /* exposed cliff       */
            "    vec3 brownRock  = vec3(0.30, 0.26, 0.22);"  /* mid-slope rock      */

            /* ── masks calibrated to height 0-300 ────────────────────── */
            /* rock: steep slopes */
            "    float rockMask  = smoothstep(0.28, 0.55, slope);"
            /* ice shelf: very flat AND low elevation */
            "    float iceMask   = smoothstep(0.0,  0.08, slope)"
            "                    * smoothstep(80.0, 10.0, terrainHeight);"
            /* deep crevice: very low depressions */
            "    float crevice   = smoothstep(30.0, 0.0, terrainHeight)"
            "                    * smoothstep(0.0,  0.12, slope);"
            /* high snow caps */
            "    float snowCap   = smoothstep(180.0, 240.0, terrainHeight);"
            "    float snowMask  = 1.0 - rockMask;"

            /* ── surface blend ───────────────────────────────────────── */
            "    vec3 rock    = mix(brownRock, darkRock, rockMask);"
            "    vec3 surface = driftSnow;"
            "    surface = mix(surface, shelfIce,   iceMask);"
            "    surface = mix(surface, packedSnow, snowCap);"
            "    surface = mix(surface, deepIce,    crevice * (1.0-rockMask));"
            "    surface = mix(surface, rock,       rockMask);"

            /* ── Blinn-Phong specular — blinding on flat ice/snow ────── */
            "    float flatness  = clamp(1.0 - slope * 3.0, 0.0, 1.0);"
            "    float shininess = mix(6.0, 280.0, flatness * snowMask);"
            "    float spec      = pow(NdotH, shininess);"
            "    float specAmt   = snowMask * flatness * 1.4;"
            "    vec3 specColor  = vec3(1.0, 0.98, 0.95) * spec * specAmt;"

            /* ── hemisphere ambient ───────────────────────────────────── */
            "    float hemi   = N.y * 0.5 + 0.5;"
            "    vec3 skyAmb  = vec3(0.28, 0.44, 0.74);"
            "    vec3 gndAmb  = vec3(0.14, 0.18, 0.28);"
            "    vec3 ambient = surface * mix(gndAmb, skyAmb, hemi) * 0.25;"

            /* ── diffuse + blue Rayleigh shadow ──────────────────────── */
            "    vec3 sun        = vec3(1.00, 0.97, 0.92);"
            "    vec3 shadow     = vec3(0.38, 0.55, 0.92);"
            "    vec3 diffuse    = surface * mix(shadow * 0.15, sun, NdotL) * 0.85;"

            /* ── Fresnel edge shimmer on ice ─────────────────────────── */
            "    float fr   = pow(1.0 - clamp(dot(V,N), 0.0, 1.0), 5.0);"
            "    vec3 frCol = shelfIce * fr * snowMask * 0.20;"

            /* ── sastrugi sparkle (wind-carved snow crystals) ─────────── */
            "    float sp = hash(floor(worldPos.xz * 10.0));"
            "    sp = step(0.99958, sp) * NdotL * snowMask * flatness;"

            /* ── combine ──────────────────────────────────────────────── */
            "    vec3 color = ambient + diffuse + specColor + frCol + vec3(sp);"

            /* ── polar fog — blue-white freezing air ─────────────────── */
            "    vec3 fogColor = vec3(0.70, 0.83, 0.96);"
            "    float vol     = clamp(fogFactor * heightFog, 0.0, 1.0);"
            "    color         = mix(fogColor, color, vol);"

            "    color = pow(clamp(color, 0.0, 1.0), vec3(1.0));"
            "    FragColor = vec4(color, 1.0);"
            "}";

        GLuint fragmentShaderObject = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fragmentShaderObject, 1, (const GLchar**)&fragmentShaderSource, NULL);
        glCompileShader(fragmentShaderObject);

        glGetShaderiv(fragmentShaderObject, GL_COMPILE_STATUS, &status);
        if (status == GL_FALSE) {

            glGetShaderiv(fragmentShaderObject, GL_INFO_LOG_LENGTH, &infoLogLength);
            if (infoLogLength > 0) {

                szInfoLog = (GLchar*)malloc(sizeof(GLchar) * (infoLogLength + 1));
                if (szInfoLog != NULL) {

                    glGetShaderInfoLog(fragmentShaderObject, infoLogLength, NULL, szInfoLog);
                    fprintf(gFILE, "\n***************************************\n");
                    fprintf(gFILE, "Fragment Shader Compilation Error Log : %s.\n", szInfoLog);
                    fprintf(gFILE, "\n***************************************\n");
                    free(szInfoLog);
                    szInfoLog = NULL;
                }
            }

            uninitialize();
        }

        /////////////////////////////////////// fragment shader end

        shaderProgramObject = glCreateProgram();

        glAttachShader(shaderProgramObject, vertexShaderObject);
        glAttachShader(shaderProgramObject, tcsObject);
        glAttachShader(shaderProgramObject, tesObject);
        glAttachShader(shaderProgramObject, fragmentShaderObject);

        glBindAttribLocation(shaderProgramObject, 0, "aPosition");

        glLinkProgram(shaderProgramObject);

        glGetProgramiv(shaderProgramObject, GL_LINK_STATUS, &status);
        if (status == GL_FALSE)
        {
            glGetProgramiv(shaderProgramObject, GL_INFO_LOG_LENGTH, &infoLogLength);
            if (infoLogLength > 0)
            {
                szInfoLog = (GLchar*)malloc(sizeof(GLchar) * infoLogLength);
                if (szInfoLog != NULL)
                {
                    glGetProgramInfoLog(shaderProgramObject, infoLogLength, NULL, szInfoLog);
                    fprintf(gFILE, "\n***************************************\n");
                    fprintf(gFILE, "Shader Program Link Error Log : %s.\n", szInfoLog);
                    fprintf(gFILE, "\n***************************************\n");
                    free(szInfoLog);
                    szInfoLog = NULL;
                }
            }

            uninitialize();

        }

        mvpMatrixUniform = glGetUniformLocation(shaderProgramObject, "uMVPMatrix");
        modelMatrixUniform = glGetUniformLocation(shaderProgramObject, "uModelMatrix");
        viewMatrixUniform = glGetUniformLocation(shaderProgramObject, "uViewMatrix");
        heightMapUniform = glGetUniformLocation(shaderProgramObject, "uHeightMap");
        cameraPositionUniform = glGetUniformLocation(shaderProgramObject, "uCameraPosition"); // ADD
        tessMaxLevelUniform = glGetUniformLocation(shaderProgramObject, "uTessMaxLevel");   // ADD

        std::vector<GLfloat> terrainVertices;

        // Quad-patch grid — same world extent as before (256*10 = 2560)
        // Each patch = 4 corners: BL, BR, TR, TL
        const int   SIZE = 128;
        const float SCALE = 20.0f;

        for (int z = -SIZE; z < SIZE; z++)
        {
            for (int x = -SIZE; x < SIZE; x++)
            {
                // BL
                terrainVertices.push_back(x * SCALE);
                terrainVertices.push_back(0.0f);
                terrainVertices.push_back(z * SCALE);

                // BR
                terrainVertices.push_back((x + 1) * SCALE);
                terrainVertices.push_back(0.0f);
                terrainVertices.push_back(z * SCALE);

                // TR
                terrainVertices.push_back((x + 1) * SCALE);
                terrainVertices.push_back(0.0f);
                terrainVertices.push_back((z + 1) * SCALE);

                // TL
                terrainVertices.push_back(x * SCALE);
                terrainVertices.push_back(0.0f);
                terrainVertices.push_back((z + 1) * SCALE);
            }
        }

        terrainVertexCount = (GLuint)(terrainVertices.size() / 3);

        glGenVertexArrays(1, &vao_terrain);
        glBindVertexArray(vao_terrain);

        glGenBuffers(1, &vbo_terrain_position);
        glBindBuffer(GL_ARRAY_BUFFER, vbo_terrain_position);
        glBufferData(GL_ARRAY_BUFFER,
            terrainVertices.size() * sizeof(GLfloat),
            terrainVertices.data(),
            GL_STATIC_DRAW);

        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, NULL);
        glEnableVertexAttribArray(0);

        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);

        int width;
        int height;
        int channels;

        const int HM_SIZE = 1024;                  /* 1024 = more detail */
        std::vector<unsigned char> hmData(HM_SIZE * HM_SIZE);
        GenerateAntarcticHeightmap(hmData.data(), HM_SIZE);

        /* ── upload ──────────────────────────────────────── */
        glGenTextures(1, &texture_heightmap);
        glBindTexture(GL_TEXTURE_2D, texture_heightmap);

        glTexImage2D(GL_TEXTURE_2D, 0, GL_R8,
            HM_SIZE, HM_SIZE, 0,
            GL_RED, GL_UNSIGNED_BYTE, hmData.data());

        glGenerateMipmap(GL_TEXTURE_2D);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);


        /*stbi_set_flip_vertically_on_load(true);

        unsigned char* data =
        stbi_load(
            "height_map.png",
            &width,
            &height,
            &channels,
            0
        );

        if (!data)
        {
            fprintf(gpFile, "Failed to load height_map.png\n");
            return -7;
        }

        glGenTextures(1, &texture_heightmap);

        glBindTexture(GL_TEXTURE_2D, texture_heightmap);

        glTexImage2D(
            GL_TEXTURE_2D,
            0,
            GL_R8,
            width,
            height,
            0,
            GL_RED,
            GL_UNSIGNED_BYTE,
            data
        );

        glGenerateMipmap(GL_TEXTURE_2D);

        glTexParameteri(
            GL_TEXTURE_2D,
            GL_TEXTURE_BASE_LEVEL,
            0);

        glTexParameteri(
            GL_TEXTURE_2D,
            GL_TEXTURE_MAX_LEVEL,
            4);

        glTexParameteri(
            GL_TEXTURE_2D,
            GL_TEXTURE_MIN_FILTER,
            GL_LINEAR_MIPMAP_LINEAR
        );

        glTexParameteri(
            GL_TEXTURE_2D,
            GL_TEXTURE_MAG_FILTER,
            GL_LINEAR
        );

        glTexParameteri(
            GL_TEXTURE_2D,
            GL_TEXTURE_WRAP_S,
            GL_REPEAT
        );

        glTexParameteri(
            GL_TEXTURE_2D,
            GL_TEXTURE_WRAP_T,
            GL_REPEAT
        );

        stbi_image_free(data);*/

        // enabling depth
        glClearDepth(1.0f);
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LEQUAL);

        //	glEnable(GL_CULL_FACE);
        //	glCullFace(GL_BACK);

        //	glClearDepth(1.0f);

        glClearColor(0.48f, 0.68f, 0.92f, 1.0f);


        return 0;
    }

    void draw(const mat4& projectionMatrix,
        const vmath::vec3& cameraEye,
        const vmath::vec3& cameraTarget,
        const vmath::vec3& cameraUp)
    {
        glUseProgram(shaderProgramObject);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture_heightmap);
        glUniform1i(heightMapUniform, 0);

        mat4 scaleMat = vmath::scale(scale[0], scale[1], scale[2]);
        mat4 rotX = vmath::rotate(rotation[0], 1.0f, 0.0f, 0.0f);
        mat4 rotY = vmath::rotate(rotation[1], 0.0f, 1.0f, 0.0f);
        mat4 rotZ = vmath::rotate(rotation[2], 0.0f, 0.0f, 1.0f);
        mat4 transMat = vmath::translate(translation[0], translation[1], translation[2]);
        mat4 modelMatrix = transMat * rotZ * rotY * rotX * scaleMat;

        mat4 viewMatrix = vmath::lookat(cameraEye, cameraTarget, cameraUp);

        mat4 mvpMatrix = projectionMatrix * viewMatrix * modelMatrix;

        glUniformMatrix4fv(mvpMatrixUniform, 1, GL_FALSE, mvpMatrix);
        //glUniformMatrix4fv(modelMatrixUniform, 1, GL_FALSE, modelMatrix);
        //glUniformMatrix4fv(viewMatrixUniform, 1, GL_FALSE, viewMatrix);

        // camera world position — used by TCS for distance-based LOD
        glUniform3f(cameraPositionUniform, cameraEye[0], cameraEye[1], cameraEye[2]);

        // max tessellation level (tune between 8-16 depending on GPU)
        glUniform1f(tessMaxLevelUniform, 16.0f);

        glBindVertexArray(vao_terrain);

        // tell OpenGL each patch has 4 verts (one quad)
        glPatchParameteri(GL_PATCH_VERTICES, 4);

        glDrawArrays(GL_PATCHES, 0, terrainVertexCount);

        glBindVertexArray(0);

        glUseProgram(0);

    }

    void update(void)
    {
        terrainTime += 0.5f;

        if (terrainTime >= 360.0f)
        {
            terrainTime = 0.0f;
        }

    }

    void uninitialize(void)
    {
        GLint numShaders = 0;
        GLuint* pShaders = NULL;
        GLint i = 0;

        if (shaderProgramObject)
        {
            glUseProgram(shaderProgramObject);

            glGetProgramiv(shaderProgramObject, GL_ATTACHED_SHADERS, &numShaders);
            if (numShaders > 0)
            {
                pShaders = (GLuint*)malloc(sizeof(GLuint) * numShaders);
                if (pShaders != NULL)
                {
                    glGetAttachedShaders(shaderProgramObject, numShaders, NULL, pShaders);
                    for (i = 0; i < numShaders; i++)
                    {
                        glDetachShader(shaderProgramObject, pShaders[i]);
                        glDeleteShader(pShaders[i]);
                        pShaders[i] = 0;
                    }

                    free(pShaders);
                    pShaders = NULL;
                }
            }

            glUseProgram(0);
            glDeleteProgram(shaderProgramObject);
            shaderProgramObject = 0;
        }

        if (texture_heightmap)
        {
            glDeleteTextures(1, &texture_heightmap);
            texture_heightmap = 0;
        }

        if (vbo_terrain_position)
        {
            glDeleteBuffers(1, &vbo_terrain_position);
            vbo_terrain_position = 0;
        }

        if (vao_terrain)
        {
            glDeleteVertexArrays(1, &vao_terrain);
            vao_terrain = 0;
        }

        terrainVertexCount = 0;
        terrainTime = 0.0f;
    }
};


class SnowBlizzard
{
public:

    GLuint shaderProgramObject = 0;

    GLint mvpMatrixUniform = -1;
    GLint timeUniform = -1;
    GLint cameraPositionUniform = -1;
    GLint windDirUniform = -1;
    GLint blizzardIntensityUniform = -1;

    GLuint vao_snow = 0;
    GLuint vbo_snow = 0;

    int   numParticles = 0;
    float snowTime = 0.0f;
    float windDirX = 1.0f;
    float windDirZ = 0.0f;
    float blizzardIntensity = 1.0f;

    // ramp state
    bool  snowStarted = false;
    float currentSpeed = 0.0f;
    float rampTimer = 0.0f;

    static constexpr int NUM_PARTICLES = 50000;
    static float randf() { return (float)rand() / (float)RAND_MAX; }

    float rampDuration = 4.0f;   // seconds to reach full speed — tune freely

    // ── start / stop ─────────────────────────────────────────────────────────
    void startSnow(float rampSeconds = 4.0f)
    {
        snowStarted = true;
        currentSpeed = 0.0f;
        rampTimer = 0.0f;
        rampDuration = rampSeconds;
        snowTime = 0.0f;
    }

    void stopSnow()
    {
        snowStarted = false;
        currentSpeed = 0.0f;
        rampTimer = 0.0f;
        snowTime = 0.0f;
    }

    // ════════════════════════════════════════════════════════════════════════
    int initialize(void)
    {
        GLint   status = 0;
        GLint   infoLogLength = 0;
        GLchar* szInfoLog = NULL;

        const GLchar* vertexShaderSource =
            "#version 460 core\n"

            "layout(location = 0) in vec3 aSeed;"

            "uniform float uTime;"
            "uniform mat4  uMVPMatrix;"
            "uniform vec3  uCameraPosition;"
            "uniform vec2  uWindDir;"
            "uniform float uBlizzardIntensity;"

            "out float vAlpha;"
            "out float vSize;"

            "float hash(float n)"
            "{"
            "    return fract(sin(n) * 43758.5453123);"
            "}"

            "void main(void)"
            "{"
            "    const float boxWidth  = 300.0;"
            "    const float boxHeight = 200.0;"
            "    const float boxDepth  = 300.0;"
            "    const float PI        = 3.141592653589793;"

            "    float phaseX = hash(aSeed.x * 317.0 + aSeed.z * 91.0);"
            "    float phaseY = hash(aSeed.y * 197.0 + aSeed.x * 43.0);"
            "    float phaseZ = hash(aSeed.z * 113.0 + aSeed.y * 79.0);"

            // X and Z still random so flakes spread across the sky
            // Y is fixed at TOP (+100) — all particles begin at maximum height
            "    vec3 startPos = vec3("
            "        aSeed.x * (boxWidth  * 0.5),"
            "        100.0,"                             // <-- always start at top
            "        aSeed.z * (boxDepth  * 0.5)"
            "    );"

            "    float fallSpeed   = mix(15.0, 35.0, phaseY) * (0.5 + 0.5 * uBlizzardIntensity);"
            "    float angleDeg    = phaseX * 45.0;"
            "    float angleRad    = angleDeg * PI / 180.0;"
            "    float driftFactor = tan(angleRad);"

            // stagger each particle's start time using phaseX so they don't all
            // fall in one solid sheet — spread launch over first 4 seconds
            "    float launchDelay = phaseX * 4.0;"
            "    float t           = max(uTime - launchDelay, 0.0);"

            "    float elapsedDistance = fallSpeed * t;"

            "    vec3 localPos = startPos;"
            "    localPos.y -= elapsedDistance;"
            "    localPos.x -= elapsedDistance * driftFactor;"

            // once a particle exits the bottom it wraps back to top naturally
            "    localPos.y = mod(localPos.y + 100.0, boxHeight) - 100.0;"
            "    localPos.x = mod(localPos.x + boxWidth  * 0.5, boxWidth)  - boxWidth  * 0.5;"
            "    localPos.z = mod(localPos.z + boxDepth  * 0.5, boxDepth)  - boxDepth  * 0.5;"

            "    vec3  worldPos = uCameraPosition + localPos;"
            "    float d        = distance(worldPos, uCameraPosition);"

            "    float nearFade = clamp((d - 5.0)   / 20.0, 0.0, 1.0);"
            "    float farFade  = clamp((200.0 - d) / 40.0, 0.0, 1.0);"
            "    float distBias = clamp(d / 80.0, 0.0, 1.0);"
            "    vAlpha = nearFade * farFade * mix(0.3, 1.0, distBias) * mix(0.6, 1.0, phaseY);"

            "    float baseSize  = mix(6.0, 16.0, phaseZ);"
            "    float sizeScale = 60.0 / max(d, 1.0);"
            "    vSize        = clamp(baseSize * sizeScale, 1.5, 20.0);"
            "    gl_PointSize = vSize;"

            "    gl_Position = uMVPMatrix * vec4(worldPos, 1.0);"
            "}";

        GLuint vertexShaderObject = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vertexShaderObject, 1, (const GLchar**)&vertexShaderSource, NULL);
        glCompileShader(vertexShaderObject);

        glGetShaderiv(vertexShaderObject, GL_COMPILE_STATUS, &status);
        if (status == GL_FALSE)
        {
            glGetShaderiv(vertexShaderObject, GL_INFO_LOG_LENGTH, &infoLogLength);
            if (infoLogLength > 0)
            {
                szInfoLog = (GLchar*)malloc(sizeof(GLchar) * infoLogLength);
                if (szInfoLog != NULL)
                {
                    glGetShaderInfoLog(vertexShaderObject, infoLogLength, NULL, szInfoLog);
                    fprintf(gFILE, "\n***************************************\n");
                    fprintf(gFILE, "SnowBlizzard VS Compile Error : %s.\n", szInfoLog);
                    fprintf(gFILE, "\n***************************************\n");
                    free(szInfoLog);
                    szInfoLog = NULL;
                }
            }
            uninitialize();
            return -1;
        }

        const GLchar* fragmentShaderSource =
            "#version 460 core\n"

            "in  float vAlpha;"
            "out vec4  FragColor;"

            "void main(void)"
            "{"
            "    vec2  uv   = gl_PointCoord * 2.0 - 1.0;"
            "    float dist = dot(uv, uv);"
            "    if (dist > 1.0) discard;"

            "    float core  = exp(-dist * 12.0);"
            "    vec3  color = mix(vec3(0.85, 0.93, 1.0), vec3(1.0, 1.0, 1.0), core);"
            "    FragColor   = vec4(color, vAlpha);"
            "}";

        GLuint fragmentShaderObject = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fragmentShaderObject, 1, (const GLchar**)&fragmentShaderSource, NULL);
        glCompileShader(fragmentShaderObject);

        glGetShaderiv(fragmentShaderObject, GL_COMPILE_STATUS, &status);
        if (status == GL_FALSE)
        {
            glGetShaderiv(fragmentShaderObject, GL_INFO_LOG_LENGTH, &infoLogLength);
            if (infoLogLength > 0)
            {
                szInfoLog = (GLchar*)malloc(sizeof(GLchar) * (infoLogLength + 1));
                if (szInfoLog != NULL)
                {
                    glGetShaderInfoLog(fragmentShaderObject, infoLogLength, NULL, szInfoLog);
                    fprintf(gFILE, "\n***************************************\n");
                    fprintf(gFILE, "SnowBlizzard FS Compile Error : %s.\n", szInfoLog);
                    fprintf(gFILE, "\n***************************************\n");
                    free(szInfoLog);
                    szInfoLog = NULL;
                }
            }
            uninitialize();
            return -2;
        }

        shaderProgramObject = glCreateProgram();
        glAttachShader(shaderProgramObject, vertexShaderObject);
        glAttachShader(shaderProgramObject, fragmentShaderObject);
        glBindAttribLocation(shaderProgramObject, 0, "aSeed");
        glLinkProgram(shaderProgramObject);

        glGetProgramiv(shaderProgramObject, GL_LINK_STATUS, &status);
        if (status == GL_FALSE)
        {
            glGetProgramiv(shaderProgramObject, GL_INFO_LOG_LENGTH, &infoLogLength);
            if (infoLogLength > 0)
            {
                szInfoLog = (GLchar*)malloc(sizeof(GLchar) * infoLogLength);
                if (szInfoLog != NULL)
                {
                    glGetProgramInfoLog(shaderProgramObject, infoLogLength, NULL, szInfoLog);
                    fprintf(gFILE, "\n***************************************\n");
                    fprintf(gFILE, "SnowBlizzard Link Error : %s.\n", szInfoLog);
                    fprintf(gFILE, "\n***************************************\n");
                    free(szInfoLog);
                    szInfoLog = NULL;
                }
            }
            uninitialize();
            return -3;
        }

        glDetachShader(shaderProgramObject, vertexShaderObject);
        glDetachShader(shaderProgramObject, fragmentShaderObject);
        glDeleteShader(vertexShaderObject);
        glDeleteShader(fragmentShaderObject);

        mvpMatrixUniform = glGetUniformLocation(shaderProgramObject, "uMVPMatrix");
        timeUniform = glGetUniformLocation(shaderProgramObject, "uTime");
        cameraPositionUniform = glGetUniformLocation(shaderProgramObject, "uCameraPosition");
        windDirUniform = glGetUniformLocation(shaderProgramObject, "uWindDir");
        blizzardIntensityUniform = glGetUniformLocation(shaderProgramObject, "uBlizzardIntensity");

        srand(12345);
        std::vector<GLfloat> seeds;
        seeds.reserve(NUM_PARTICLES * 3);
        for (int i = 0; i < NUM_PARTICLES; i++)
        {
            seeds.push_back(randf() * 2.0f - 1.0f);
            seeds.push_back(randf() * 2.0f - 1.0f);
            seeds.push_back(randf() * 2.0f - 1.0f);
        }
        numParticles = NUM_PARTICLES;

        glGenVertexArrays(1, &vao_snow);
        glBindVertexArray(vao_snow);

        glGenBuffers(1, &vbo_snow);
        glBindBuffer(GL_ARRAY_BUFFER, vbo_snow);
        glBufferData(GL_ARRAY_BUFFER,
            seeds.size() * sizeof(GLfloat),
            seeds.data(), GL_STATIC_DRAW);

        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, NULL);
        glEnableVertexAttribArray(0);

        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);

        return 0;
    }

    // ════════════════════════════════════════════════════════════════════════
    void draw(const mat4& projectionMatrix,
        const vmath::vec3& cameraEye,
        const vmath::vec3& cameraTarget,
        const vmath::vec3& cameraUp)
    {
        // nothing to render until snow is started
        if (!snowStarted)
            return;

        glUseProgram(shaderProgramObject);

        mat4 viewMatrix = vmath::lookat(cameraEye, cameraTarget, cameraUp);
        mat4 mvpMatrix = projectionMatrix * viewMatrix * mat4::identity();

        if (mvpMatrixUniform != -1)
            glUniformMatrix4fv(mvpMatrixUniform, 1, GL_FALSE, mvpMatrix);

        if (timeUniform != -1)
            glUniform1f(timeUniform, snowTime);

        if (cameraPositionUniform != -1)
            glUniform3f(cameraPositionUniform,
                cameraEye[0], cameraEye[1], cameraEye[2]);

        if (windDirUniform != -1)
            glUniform2f(windDirUniform, windDirX, windDirZ);

        // multiply intensity by ramp so fall speed also starts from zero
        if (blizzardIntensityUniform != -1)
            glUniform1f(blizzardIntensityUniform,
                blizzardIntensity * currentSpeed);


        glEnable(GL_PROGRAM_POINT_SIZE);
        glEnable(GL_POINT_SPRITE);
        glDepthMask(GL_FALSE);

        glBindVertexArray(vao_snow);
        glDrawArrays(GL_POINTS, 0, (GLsizei)numParticles);
        glBindVertexArray(0);

        glDepthMask(GL_TRUE);
        glDisable(GL_POINT_SPRITE);
        glDisable(GL_PROGRAM_POINT_SIZE);

        glUseProgram(0);

        this->update();
    }

    // ════════════════════════════════════════════════════════════════════════
    void update(void)
    {
        if (!snowStarted)
            return;

        // smooth ease-in ramp  (t² × (3 − 2t)  =  smoothstep)
        if (rampTimer < rampDuration)
        {
            rampTimer += 0.006f;
            float t = rampTimer / rampDuration;   // 0 → 1
            t = t * t * (3.0f - 2.0f * t); // smoothstep curve
            currentSpeed = t;
        }
        else
        {
            currentSpeed = 1.0f;   // fully ramped, stay at max
        }

        // advance particle time proportional to current ramp speed
        snowTime += 0.016f * currentSpeed;
    }

    // ════════════════════════════════════════════════════════════════════════
    void uninitialize(void)
    {
        GLint   numShaders = 0;
        GLuint* pShaders = NULL;

        if (shaderProgramObject)
        {
            glUseProgram(shaderProgramObject);

            glGetProgramiv(shaderProgramObject, GL_ATTACHED_SHADERS, &numShaders);
            if (numShaders > 0)
            {
                pShaders = (GLuint*)malloc(sizeof(GLuint) * numShaders);
                if (pShaders != NULL)
                {
                    glGetAttachedShaders(shaderProgramObject, numShaders, NULL, pShaders);
                    for (GLint i = 0; i < numShaders; i++)
                    {
                        glDetachShader(shaderProgramObject, pShaders[i]);
                        glDeleteShader(pShaders[i]);
                        pShaders[i] = 0;
                    }
                    free(pShaders);
                    pShaders = NULL;
                }
            }

            glUseProgram(0);
            glDeleteProgram(shaderProgramObject);
            shaderProgramObject = 0;
        }

        if (vbo_snow)
        {
            glDeleteBuffers(1, &vbo_snow);
            vbo_snow = 0;
        }

        if (vao_snow)
        {
            glDeleteVertexArrays(1, &vao_snow);
            vao_snow = 0;
        }

        numParticles = 0;
        snowTime = 0.0f;
    }
};



// ─── Architecture related Classes ──────────


FBOEffect::FBOEffect()
{
    width = 0;
    height = 0;
    fbo = 0;
    rbo = 0;
}

FBOEffect::~FBOEffect()
{
    width = 0;
    height = 0;
    fbo = 0;
    rbo = 0;
}






RenderSceneClass::RenderSceneClass()
{
    this->perspectiveProjectionMatrix = vmath::mat4::identity();
    this->timer = 0;

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    this->resize();
}

RenderSceneClass::~RenderSceneClass()
{
    width = 0;
    height = 0;
    fbo = 0;
    rbo = 0;

    if (this->rbo) 
    {
        glDeleteRenderbuffers(1, &this->rbo);
        this->rbo = 0;
    }

    if (this->fbo) 
    {
        glDeleteFramebuffers(1, &this->fbo);
        this->fbo = 0;
    }
}

void RenderSceneClass::resize(void)
{
    glViewport(0, 0, (GLsizei)this->width, (GLsizei)this->height);
    this->perspectiveProjectionMatrix = vmath::perspective(45.0f, (GLfloat)this->width / (GLfloat)this->height, 0.1f, 1000.0f);
}

void RenderSceneClass::draw(void)
{
    glBindFramebuffer(GL_FRAMEBUFFER, this->fbo);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    this->resize();
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);


    // Scenewise Draw Models & Effects with perspective projection matrix & camera

    mainPenguinModel->draw(this->perspectiveProjectionMatrix, gCameraEye, gCameraTarget, gCameraUp);

    atmosphericScatteringObject->draw(this->perspectiveProjectionMatrix, gCameraEye, gCameraTarget, gCameraUp);

    terrainObject->draw(this->perspectiveProjectionMatrix, gCameraEye, gCameraTarget, gCameraUp);

    if (masterScreenClassObj->sceneNumber >= 1)
    {
        for (int i = 0; i < noOfPenguinModels; ++i)
        {
            penguinModels[i]->draw(this->perspectiveProjectionMatrix, gCameraEye, gCameraTarget, gCameraUp);
        }
    }

    snowBlizzardObj->draw(this->perspectiveProjectionMatrix, gCameraEye, gCameraTarget, gCameraUp);

    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    this->update();
}

void RenderSceneClass::update(void)
{
    // Scene 1
    if (masterScreenClassObj->sceneNumber == 0)
    {
        if (textureScreenClassObj->textureIndex == 1)
        {
            if (textureScreenClassObj->fadeFlag == 0)
            {
                if (introSceneStartCameraCurve == false)
                {
                    if (gCameraEye[2] < 309.0f)
                    {
                        gCameraEye[2] += 0.4f;
                        if (gCameraEye[2] >= 309.0f)
                        {
                            introSceneStartCameraCurve = true;
                        }
                    }
                }
                else
                {
                    cameraObj->getCurrentPoint(&gCameraEye[0], &gCameraEye[1], &gCameraEye[2]);
                    if (cameraObj->isCurveEnd() == true)
                    {
                        showTitle = true;
                    }
                }
            }
            else
            {

            }
        }
    }
    else if (masterScreenClassObj->sceneNumber == 1)
    {
        if (secondSceneStartCameraCurve == true)
        {
            this->timer += 1;
            if (this->timer >= 100)
            {
                if (snowBlizzardObj->snowStarted == false)
                {
                    snowBlizzardObj->snowStarted = true;
                }
                cameraObj2->getCurrentPoint(&gCameraEye[0], &gCameraEye[1], &gCameraEye[2]);
            }
        }
    }
}








MasterScreenClass::MasterScreenClass()
{
    this->shaderProgramObject = 0;

    this->vao = 0;
    this->vbo_position = 0;
    this->vbo_texcoord = 0;

    this->uModelMatrixUniform = 0;
    this->uViewMatrixUniform = 0;
    this->uProjectionMatrixUniform = 0;
    this->uTextureSamplerUniform = 0;
    this->uRadiusUniform = 0;
    this->uSoftnessUniform = 0;

    this->FBOTexture = 0;
    this->vignetteRadius = 0.0f;
    this->vignetteSoftness = 1.0f;

    this->fadeFlag = 0;
    this->sceneNumber = 0;
    this->timer = 0;

    this->initialize();
}

MasterScreenClass::~MasterScreenClass()
{
    GLint numShaders = 0;
    GLuint* pShaders = NULL;
    GLint i = 0;

    if (shaderProgramObject)
    {
        glUseProgram(shaderProgramObject);

        glGetProgramiv(shaderProgramObject, GL_ATTACHED_SHADERS, &numShaders);
        if (numShaders > 0)
        {
            pShaders = (GLuint*)malloc(sizeof(GLuint) * numShaders);
            if (pShaders != NULL)
            {
                glGetAttachedShaders(shaderProgramObject, numShaders, NULL, pShaders);
                for (i = 0; i < numShaders; i++)
                {
                    glDetachShader(shaderProgramObject, pShaders[i]);
                    glDeleteShader(pShaders[i]);
                    pShaders[i] = 0;
                }

                free(pShaders);
                pShaders = NULL;
            }
        }

        glUseProgram(0);
        glDeleteProgram(shaderProgramObject);
        shaderProgramObject = 0;
    }

    if (FBOTexture)
    {
        glDeleteTextures(1, &FBOTexture);
        FBOTexture = 0;
    }

    if (vbo_texcoord)
    {
        glDeleteBuffers(1, &vbo_texcoord);
        vbo_texcoord = 0;
    }

    if (vbo_position)
    {
        glDeleteBuffers(1, &vbo_position);
        vbo_position = 0;
    }

    if (vao)
    {
        glDeleteVertexArrays(1, &vao);
        vao = 0;
    }
}

void MasterScreenClass::initialize(void)
{
    GLint status = 0;
    GLint infoLogLength = 0;
    GLchar* szInfoLog = NULL;

    const GLchar* vertexShaderSourceCode =
        "#version 460 core" \
        "\n" \
        "in vec4 aPosition;" \
        "in vec2 aTexCoord;" \
        "out vec2 oTexCoord;" \
        "uniform mat4 uModelMatrix;" \
        "uniform mat4 uViewMatrix;" \
        "uniform mat4 uProjectionMatrix;" \
        "void main(void)" \
        "{" \
        "   gl_Position = uProjectionMatrix * uViewMatrix * uModelMatrix * aPosition;" \
        "   oTexCoord = aTexCoord;" \
        "}";

    GLuint vertexShaderObject = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShaderObject, 1, (const GLchar**)&vertexShaderSourceCode, NULL);
    glCompileShader(vertexShaderObject);

    glGetShaderiv(vertexShaderObject, GL_COMPILE_STATUS, &status);
    if (status == GL_FALSE)
    {
        glGetShaderiv(vertexShaderObject, GL_INFO_LOG_LENGTH, &infoLogLength);
        if (infoLogLength > 0)
        {
            szInfoLog = (GLchar*)malloc(sizeof(GLchar) * (infoLogLength + 1));
            if (szInfoLog != NULL)
            {
                glGetShaderInfoLog(vertexShaderObject, infoLogLength, NULL, szInfoLog);
                fprintf(gFILE, "\n***************************************\n");
                fprintf(gFILE, "MasterScreen : Vertex Shader Compilation Error Log : %s.\n", szInfoLog);
                fprintf(gFILE, "\n***************************************\n");
                free(szInfoLog);
                szInfoLog = NULL;
            }
        }
    }


    const GLchar* fragmentShaderSourceCode =
        "#version 460 core" \
        "\n" \
        "in vec2 oTexCoord;" \
        "uniform sampler2D uTextureSampler;" \
        "uniform float Radius;" \
        "uniform float Softness;" \
        "out vec4 FragColor;" \
        "void main(void)" \
        "{" \
        "   vec4 Color = texture2D(uTextureSampler, oTexCoord);" \
        "   vec2 screenpos = oTexCoord * vec2(1.0, 1.0);" \
        "   float dist = length(screenpos - 0.5);" \
        "   float vignette = smoothstep(Radius, Radius - Softness, dist);" \
        "   Color.rgb = mix(Color.rgb, Color.rgb * vignette, 1.0);" \
        "   FragColor = Color;" \
        "}";

    GLuint fragmentShaderObject = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShaderObject, 1, (const GLchar**)&fragmentShaderSourceCode, NULL);
    glCompileShader(fragmentShaderObject);

    glGetShaderiv(fragmentShaderObject, GL_COMPILE_STATUS, &status);
    if (status == GL_FALSE)
    {
        glGetShaderiv(fragmentShaderObject, GL_INFO_LOG_LENGTH, &infoLogLength);
        if (infoLogLength > 0)
        {
            szInfoLog = (GLchar*)malloc(sizeof(GLchar) * (infoLogLength + 1));
            if (szInfoLog != NULL) {

                glGetShaderInfoLog(fragmentShaderObject, infoLogLength, NULL, szInfoLog);
                fprintf(gFILE, "\n***************************************\n");
                fprintf(gFILE, "MasterScreen : Fragment Shader Compilation Error Log : %s.\n", szInfoLog);
                fprintf(gFILE, "\n***************************************\n");
                free(szInfoLog);
                szInfoLog = NULL;
            }
        }
    }


    shaderProgramObject = glCreateProgram();

    glAttachShader(shaderProgramObject, vertexShaderObject);
    glAttachShader(shaderProgramObject, fragmentShaderObject);

    glBindAttribLocation(shaderProgramObject, ATTRIBUTE_POSITION, "aPosition");
    glBindAttribLocation(shaderProgramObject, ATTRIBUTE_TEXCOORD, "aTexCoord");

    glLinkProgram(shaderProgramObject);

    glGetProgramiv(shaderProgramObject, GL_LINK_STATUS, &status);
    if (status == GL_FALSE)
    {
        glGetProgramiv(shaderProgramObject, GL_INFO_LOG_LENGTH, &infoLogLength);
        if (infoLogLength > 0)
        {
            szInfoLog = (GLchar*)malloc(sizeof(GLchar) * (infoLogLength + 1));
            if (szInfoLog != NULL)
            {
                glGetProgramInfoLog(shaderProgramObject, infoLogLength, NULL, szInfoLog);
                fprintf(gFILE, "\n***************************************\n");
                fprintf(gFILE, "Shader Program Link Error Log : %s.\n", szInfoLog);
                fprintf(gFILE, "\n***************************************\n");
                free(szInfoLog);
                szInfoLog = NULL;
            }
        }
    }


    uModelMatrixUniform = glGetUniformLocation(shaderProgramObject, "uModelMatrix");
    uViewMatrixUniform = glGetUniformLocation(shaderProgramObject, "uViewMatrix");
    uProjectionMatrixUniform = glGetUniformLocation(shaderProgramObject, "uProjectionMatrix");
    uTextureSamplerUniform = glGetUniformLocation(shaderProgramObject, "uTextureSampler");
    uRadiusUniform = glGetUniformLocation(shaderProgramObject, "Radius");
    uSoftnessUniform = glGetUniformLocation(shaderProgramObject, "Softness");



    const GLfloat square_position[] = {
        1.0f, 1.0f, 0.0f,
        -1.0f, 1.0f, 0.0f,
        -1.0f, -1.0f, 0.0f,
        1.0f, -1.0f, 0.0f
    };

    const GLfloat square_texcoord[] = {
        1.0f, 1.0f,
        0.0f, 1.0f,
        0.0f, 0.0f,
        1.0f, 0.0f
    };


    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    glGenBuffers(1, &vbo_position);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_position);

    glBufferData(GL_ARRAY_BUFFER, sizeof(square_position), square_position, GL_STATIC_DRAW);
    glVertexAttribPointer(ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(ATTRIBUTE_POSITION);

    glBindBuffer(GL_ARRAY_BUFFER, 0);

    glGenBuffers(1, &vbo_texcoord);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_texcoord);

    glBufferData(GL_ARRAY_BUFFER, sizeof(square_texcoord), square_texcoord, GL_STATIC_DRAW);
    glVertexAttribPointer(ATTRIBUTE_TEXCOORD, 2, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(ATTRIBUTE_TEXCOORD);

    glBindBuffer(GL_ARRAY_BUFFER, 0);

    glBindVertexArray(0);


    renderSceneClassObj = new RenderSceneClass();
    this->FBOTexture = createFBO(renderSceneClassObj, 2560, 1440);

}

void MasterScreenClass::update(void)
{
    if (startDemo == true)
    {
        // First Scene : Start camera from mountain looking at sun 
        if (this->sceneNumber == 0)
        {
            // Showing Screen for first time
            if (this->fadeFlag == 0)
            {
                if (this->vignetteRadius < 1.0f)
                {
                    this->vignetteRadius += 0.01f;
                    if (this->vignetteRadius >= 1.0f)
                    {
                        this->fadeFlag = 1;
                    }
                }
            }
            // Start the first scene
            else if (this->fadeFlag == 1)
            {
                // Change scene after scene first done
                if (cameraObj->isCurveEnd() == true)
                {
                    if (mainPenguinModel->currentAnimationIndex != 0)
                    {
                        mainPenguinModel->playAnimation(0);
                    }
                }

                if (textureScreenClassObj->textureIndex == 2)
                {
                    if (this->vignetteRadius > 0.0f)
                    {
                        this->vignetteRadius -= 0.01f;
                        if (this->vignetteRadius <= 0.0f)
                        {
                            this->sceneNumber = 1;
                            this->fadeFlag = 0;

                            gCameraEye[0] = -233.0f;
                            gCameraEye[1] = 2.5f;
                            gCameraEye[2] = 250.5f;

                            gCameraTarget[0] = -200.0f;
                            gCameraTarget[1] = 2.0f;
                            gCameraTarget[2] = 200.0f;

                            penguinModels[0]->playAnimation(1);
                            penguinModels[1]->playAnimation(4);
                            penguinModels[2]->playAnimation(3);
                            penguinModels[3]->playAnimation(4);
                            penguinModels[4]->playAnimation(0);
                            penguinModels[5]->playAnimation(1);
                            penguinModels[6]->playAnimation(3);
                            penguinModels[7]->playAnimation(1);
                            penguinModels[8]->playAnimation(3);
                            penguinModels[9]->playAnimation(0);

                            mainPenguinModel->translation = vmath::vec3(-224.0f, 1.0f, 237.0f);
                            mainPenguinModel->rotation = vmath::vec3(-90.0f, 150.0f, 0.0f);
                            mainPenguinModel->scale = vmath::vec3(0.1f, 0.1f, 0.1f);
                            mainPenguinModel->playAnimation(5);

                            this->timer = 0;
                        }
                    }
                }
            }
        }
        else if (this->sceneNumber == 1)
        {
            // Showing Screen for second time
            if (this->fadeFlag == 0)
            {
                if (this->vignetteRadius < 1.0f)
                {
                    this->vignetteRadius += 0.01f;
                    if (this->vignetteRadius >= 1.0f)
                    {
                        this->fadeFlag = 1;
                        secondSceneStartCameraCurve = true;
                        this->timer = 0;
                    }
                }
            }
            else
            {
                this->timer++;
                if (this->timer >= 300)
                {
                    if (cameraObj2->isCurveEnd() == true)
                    {
                        tempTimer++;
                        if (tempTimer >= 400)
                        {
                            if (this->vignetteRadius > 0.0f)
                            {
                                this->vignetteRadius -= 0.01f;
                                if (this->vignetteRadius <= 0.0f)
                                {
                                    this->sceneNumber = 2;
                                    this->fadeFlag = 0;

                                    gCameraEye[0] = -122.0f;
                                    gCameraEye[1] = 2.0f;
                                    gCameraEye[2] = 250.5f;

                                    gCameraTarget[0] = -110.0f;
                                    gCameraTarget[1] = 30.0f;
                                    gCameraTarget[2] = -10.0f;

                                    penguinModels[0]->translation = vmath::vec3(-133.0f, 1.5f, 245.8f);
                                    penguinModels[0]->rotation = vmath::vec3(-90.0f, 90.0f, 0.0f);
                                    penguinModels[0]->playAnimation(7);

                                    penguinModels[1]->translation = vmath::vec3(-132.0f, 1.4f, 245.0f);
                                    penguinModels[1]->rotation = vmath::vec3(-90.0f, 90.0f, 0.0f);
                                    penguinModels[1]->playAnimation(7);

                                    penguinModels[2]->translation = vmath::vec3(-131.0f, 1.5f, 245.5f);
                                    penguinModels[2]->rotation = vmath::vec3(-90.0f, 90.0f, 0.0f);
                                    penguinModels[2]->playAnimation(7);

                                    penguinModels[3]->translation = vmath::vec3(-130.0f, 1.3f, 244.2f);
                                    penguinModels[3]->rotation = vmath::vec3(-90.0f, 90.0f, 0.0f);
                                    penguinModels[3]->playAnimation(7);

                                    penguinModels[4]->translation = vmath::vec3(-129.0f, 1.4f, 245.0f);
                                    penguinModels[4]->rotation = vmath::vec3(-90.0f, 90.0f, 0.0f);
                                    penguinModels[4]->playAnimation(7);

                                    penguinModels[5]->translation = vmath::vec3(-128.0f, 1.5f, 245.8f);
                                    penguinModels[5]->rotation = vmath::vec3(-90.0f, 90.0f, 0.0f);
                                    penguinModels[5]->playAnimation(7);

                                    penguinModels[6]->translation = vmath::vec3(-127.0f, 1.4f, 245.0f);
                                    penguinModels[6]->rotation = vmath::vec3(-90.0f, 90.0f, 0.0f);
                                    penguinModels[6]->playAnimation(7);

                                    penguinModels[7]->translation = vmath::vec3(-126.0f, 1.5f, 245.5f);
                                    penguinModels[7]->rotation = vmath::vec3(-90.0f, 90.0f, 0.0f);
                                    penguinModels[7]->playAnimation(7);

                                    penguinModels[8]->translation = vmath::vec3(-125.0f, 1.3f, 244.2f);
                                    penguinModels[8]->rotation = vmath::vec3(-90.0f, 90.0f, 0.0f);
                                    penguinModels[8]->playAnimation(7);

                                    penguinModels[9]->translation = vmath::vec3(-124.0f, 1.4f, 245.0f);
                                    penguinModels[9]->rotation = vmath::vec3(-90.0f, 90.0f, 0.0f);
                                    penguinModels[9]->playAnimation(7);




                                    mainPenguinModel->translation = vmath::vec3(-122.0f, 1.5f, 246.0f);
                                    mainPenguinModel->rotation = vmath::vec3(-90.0f, 180.0f, 0.0f);
                                    mainPenguinModel->playAnimation(5);

                                    this->timer = 0;
                                }
                            }
                        }
                    }
                }
            }
        }
        else if (this->sceneNumber == 2)
        {
            if (this->fadeFlag == 0)
            {
                if (this->vignetteRadius < 1.0f)
                {
                    this->vignetteRadius += 0.01f;
                    if (this->vignetteRadius >= 1.0f)
                    {
                        this->fadeFlag = 1;
                    }
                }
            }
            else
            {
                penguinModels[0]->translation[0] += 0.004f;
                penguinModels[1]->translation[0] += 0.004f;
                penguinModels[2]->translation[0] += 0.004f;
                penguinModels[3]->translation[0] += 0.004f;
                penguinModels[4]->translation[0] += 0.004f;
                penguinModels[5]->translation[0] += 0.004f;
                penguinModels[6]->translation[0] += 0.004f;
                penguinModels[7]->translation[0] += 0.004f;
                penguinModels[8]->translation[0] += 0.004f;
                penguinModels[9]->translation[0] += 0.004f;

                if (penguinModels[9]->translation[0] >= -110.0f)
                {
                    if (mainPenguinModel->currentAnimationIndex == 5)
                    {
                        mainPenguinModel->playAnimation(0);
                    }
                    else if (mainPenguinModel->currentAnimationIndex == 0)
                    {
                        this->timer++;
                        if (this->timer >= 300)
                        {
                            mainPenguinModel->playAnimation(7);
                            this->timer = 0;
                        }
                    }
                    else if (mainPenguinModel->currentAnimationIndex == 7)
                    {
                        // mainPenguinModel->translation[1] += 0.00f;
                        mainPenguinModel->translation[2] -= 0.004f;
                        if (endDemo == true)
                        {
                            if (this->vignetteRadius > 0.0f)
                            {
                                this->vignetteRadius -= 0.005f;
                                if (this->vignetteRadius <= 0.0f)
                                {
                                    this->sceneNumber = 3;
                                    this->fadeFlag = 0;

                                    this->timer = 0;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void MasterScreenClass::draw(void)
{
    renderSceneClassObj->draw();
    ::resize();
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glUseProgram(this->shaderProgramObject);

    mat4 modelMatrix = vmath::mat4::identity();
    mat4 viewMatrix = vmath::mat4::identity();

    modelMatrix = vmath::scale(1.475f, 0.828f, 1.0f);
    viewMatrix = vmath::translate(0.0f, 0.0f, -2.0f);

    glUniformMatrix4fv(this->uModelMatrixUniform, 1, GL_FALSE, modelMatrix);
    glUniformMatrix4fv(this->uViewMatrixUniform, 1, GL_FALSE, viewMatrix);
    glUniformMatrix4fv(this->uProjectionMatrixUniform, 1, GL_FALSE, globalPerspectiveProjectionMatrix);

    glUniform1f(this->uRadiusUniform, vignetteRadius);
    glUniform1f(this->uSoftnessUniform, vignetteSoftness);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, this->FBOTexture);
    glUniform1i(this->uTextureSamplerUniform, 0);

    glBindVertexArray(this->vao);

    glDrawArrays(GL_TRIANGLE_FAN, 0, 4);

    glBindVertexArray(0);

    glBindTexture(GL_TEXTURE_2D, 0);

    glUseProgram(0);

    this->update();
}









TextureScreenClass::TextureScreenClass()
{
    this->shaderProgramObject = 0;

    this->vao = 0;
    this->vbo_position = 0;
    this->vbo_texcoord = 0;

    this->uModelMatrixUniform = 0;
    this->uViewMatrixUniform = 0;
    this->uProjectionMatrixUniform = 0;
    this->uTextureSamplerUniform = 0;
    this->uRadiusUniform = 0;
    this->uSoftnessUniform = 0;

    this->vignetteRadius = 0.0f;
    this->vignetteSoftness = 1.0f;

    this->fadeFlag = 0;
    this->textureIndex = 0;
    this->timer = 0;

    // Textures
    this->logoTexture = 0;
    this->titleTexture = 0;
    this->member_1_Texture = 0;
    this->member_2_Texture = 0;
    this->glTexture = 0;
    this->musicTexture = 0;
    this->referenceTexture = 0;
    this->specialThanksTexture = 0;
    this->valuableGuidanceTexture = 0;
    this->ignitedByTexture = 0;
    this->thankYouTexture = 0;

    this->initialize();
}

TextureScreenClass::~TextureScreenClass()
{
    GLint numShaders = 0;
    GLuint* pShaders = NULL;
    GLint i = 0;

    if (shaderProgramObject)
    {
        glUseProgram(shaderProgramObject);

        glGetProgramiv(shaderProgramObject, GL_ATTACHED_SHADERS, &numShaders);
        if (numShaders > 0)
        {
            pShaders = (GLuint*)malloc(sizeof(GLuint) * numShaders);
            if (pShaders != NULL)
            {
                glGetAttachedShaders(shaderProgramObject, numShaders, NULL, pShaders);
                for (i = 0; i < numShaders; i++)
                {
                    glDetachShader(shaderProgramObject, pShaders[i]);
                    glDeleteShader(pShaders[i]);
                    pShaders[i] = 0;
                }

                free(pShaders);
                pShaders = NULL;
            }
        }

        glUseProgram(0);
        glDeleteProgram(shaderProgramObject);
        shaderProgramObject = 0;
    }

    // Textures
    if (logoTexture)
    {
        glDeleteTextures(1, &logoTexture);
        logoTexture = 0;
    }

    if (titleTexture)
    {
        glDeleteTextures(1, &titleTexture);
        titleTexture = 0;
    }

    if (member_1_Texture)
    {
        glDeleteTextures(1, &member_1_Texture);
        member_1_Texture = 0;
    }

    if (member_2_Texture)
    {
        glDeleteTextures(1, &member_2_Texture);
        member_2_Texture = 0;
    }

    if (glTexture)
    {
        glDeleteTextures(1, &glTexture);
        glTexture = 0;
    }

    if (musicTexture)
    {
        glDeleteTextures(1, &musicTexture);
        musicTexture = 0;
    }

    if (referenceTexture)
    {
        glDeleteTextures(1, &referenceTexture);
        referenceTexture = 0;
    }

    if (specialThanksTexture)
    {
        glDeleteTextures(1, &specialThanksTexture);
        specialThanksTexture = 0;
    }

    if (valuableGuidanceTexture)
    {
        glDeleteTextures(1, &valuableGuidanceTexture);
        valuableGuidanceTexture = 0;
    }

    if (ignitedByTexture)
    {
        glDeleteTextures(1, &ignitedByTexture);
        ignitedByTexture = 0;
    }

    if (thankYouTexture)
    {
        glDeleteTextures(1, &thankYouTexture);
        thankYouTexture = 0;
    }




    if (vbo_texcoord)
    {
        glDeleteBuffers(1, &vbo_texcoord);
        vbo_texcoord = 0;
    }

    if (vbo_position)
    {
        glDeleteBuffers(1, &vbo_position);
        vbo_position = 0;
    }

    if (vao)
    {
        glDeleteVertexArrays(1, &vao);
        vao = 0;
    }
}

void TextureScreenClass::initialize(void)
{
    GLint status = 0;
    GLint infoLogLength = 0;
    GLchar* szInfoLog = NULL;

    const GLchar* vertexShaderSourceCode =
        "#version 460 core" \
        "\n" \
        "in vec4 aPosition;" \
        "in vec2 aTexCoord;" \
        "out vec2 oTexCoord;" \
        "uniform mat4 uModelMatrix;" \
        "uniform mat4 uViewMatrix;" \
        "uniform mat4 uProjectionMatrix;" \
        "void main(void)" \
        "{" \
        "   gl_Position = uProjectionMatrix * uViewMatrix * uModelMatrix * aPosition;" \
        "   oTexCoord = aTexCoord;" \
        "}";

    GLuint vertexShaderObject = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShaderObject, 1, (const GLchar**)&vertexShaderSourceCode, NULL);
    glCompileShader(vertexShaderObject);

    glGetShaderiv(vertexShaderObject, GL_COMPILE_STATUS, &status);
    if (status == GL_FALSE)
    {
        glGetShaderiv(vertexShaderObject, GL_INFO_LOG_LENGTH, &infoLogLength);
        if (infoLogLength > 0)
        {
            szInfoLog = (GLchar*)malloc(sizeof(GLchar) * (infoLogLength + 1));
            if (szInfoLog != NULL)
            {
                glGetShaderInfoLog(vertexShaderObject, infoLogLength, NULL, szInfoLog);
                fprintf(gFILE, "\n***************************************\n");
                fprintf(gFILE, "MasterScreen : Vertex Shader Compilation Error Log : %s.\n", szInfoLog);
                fprintf(gFILE, "\n***************************************\n");
                free(szInfoLog);
                szInfoLog = NULL;
            }
        }
    }


    const GLchar* fragmentShaderSourceCode =
        "#version 460 core" \
        "\n" \
        "in vec2 oTexCoord;" \
        "uniform sampler2D uTextureSampler;" \
        "uniform float Radius;" \
        "uniform float Softness;" \
        "out vec4 FragColor;" \
        "void main(void)" \
        "{" \
        "   vec4 Color = texture2D(uTextureSampler, oTexCoord);" \
        "   vec2 screenpos = oTexCoord * vec2(1.0, 1.0);" \
        "   float dist = length(screenpos - 0.5);" \
        "   float vignette = smoothstep(Radius, Radius - Softness, dist);" \
        "   Color.rgba = mix(Color.rgba, Color.rgba * vignette, 1.0);" \
        "   FragColor = Color;" \
        "}";

    GLuint fragmentShaderObject = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShaderObject, 1, (const GLchar**)&fragmentShaderSourceCode, NULL);
    glCompileShader(fragmentShaderObject);

    glGetShaderiv(fragmentShaderObject, GL_COMPILE_STATUS, &status);
    if (status == GL_FALSE)
    {
        glGetShaderiv(fragmentShaderObject, GL_INFO_LOG_LENGTH, &infoLogLength);
        if (infoLogLength > 0)
        {
            szInfoLog = (GLchar*)malloc(sizeof(GLchar) * (infoLogLength + 1));
            if (szInfoLog != NULL) {

                glGetShaderInfoLog(fragmentShaderObject, infoLogLength, NULL, szInfoLog);
                fprintf(gFILE, "\n***************************************\n");
                fprintf(gFILE, "MasterScreen : Fragment Shader Compilation Error Log : %s.\n", szInfoLog);
                fprintf(gFILE, "\n***************************************\n");
                free(szInfoLog);
                szInfoLog = NULL;
            }
        }
    }


    shaderProgramObject = glCreateProgram();

    glAttachShader(shaderProgramObject, vertexShaderObject);
    glAttachShader(shaderProgramObject, fragmentShaderObject);

    glBindAttribLocation(shaderProgramObject, ATTRIBUTE_POSITION, "aPosition");
    glBindAttribLocation(shaderProgramObject, ATTRIBUTE_TEXCOORD, "aTexCoord");

    glLinkProgram(shaderProgramObject);

    glGetProgramiv(shaderProgramObject, GL_LINK_STATUS, &status);
    if (status == GL_FALSE)
    {
        glGetProgramiv(shaderProgramObject, GL_INFO_LOG_LENGTH, &infoLogLength);
        if (infoLogLength > 0)
        {
            szInfoLog = (GLchar*)malloc(sizeof(GLchar) * (infoLogLength + 1));
            if (szInfoLog != NULL)
            {
                glGetProgramInfoLog(shaderProgramObject, infoLogLength, NULL, szInfoLog);
                fprintf(gFILE, "\n***************************************\n");
                fprintf(gFILE, "Shader Program Link Error Log : %s.\n", szInfoLog);
                fprintf(gFILE, "\n***************************************\n");
                free(szInfoLog);
                szInfoLog = NULL;
            }
        }
    }


    uModelMatrixUniform = glGetUniformLocation(shaderProgramObject, "uModelMatrix");
    uViewMatrixUniform = glGetUniformLocation(shaderProgramObject, "uViewMatrix");
    uProjectionMatrixUniform = glGetUniformLocation(shaderProgramObject, "uProjectionMatrix");
    uTextureSamplerUniform = glGetUniformLocation(shaderProgramObject, "uTextureSampler");
    uRadiusUniform = glGetUniformLocation(shaderProgramObject, "Radius");
    uSoftnessUniform = glGetUniformLocation(shaderProgramObject, "Softness");



    const GLfloat square_position[] = {
        1.0f, 1.0f, 0.0f,
        -1.0f, 1.0f, 0.0f,
        -1.0f, -1.0f, 0.0f,
        1.0f, -1.0f, 0.0f
    };

    const GLfloat square_texcoord[] = {
        1.0f, 1.0f,
        0.0f, 1.0f,
        0.0f, 0.0f,
        1.0f, 0.0f
    };


    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    glGenBuffers(1, &vbo_position);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_position);

    glBufferData(GL_ARRAY_BUFFER, sizeof(square_position), square_position, GL_STATIC_DRAW);
    glVertexAttribPointer(ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(ATTRIBUTE_POSITION);

    glBindBuffer(GL_ARRAY_BUFFER, 0);

    glGenBuffers(1, &vbo_texcoord);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_texcoord);

    glBufferData(GL_ARRAY_BUFFER, sizeof(square_texcoord), square_texcoord, GL_STATIC_DRAW);
    glVertexAttribPointer(ATTRIBUTE_TEXCOORD, 2, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(ATTRIBUTE_TEXCOORD);

    glBindBuffer(GL_ARRAY_BUFFER, 0);

    glBindVertexArray(0);


    // Texture Loading
    stbi_set_flip_vertically_on_load(TRUE);
    logoTexture = loadSTBTexture("./Logo.png");
    titleTexture = loadSTBTexture("./Title.png");
    member_1_Texture = loadSTBTexture("./Members1.png");
    member_2_Texture = loadSTBTexture("./Members2.png");
    glTexture = loadSTBTexture("./GL.png");
    musicTexture = loadSTBTexture("./Music.png");
    referenceTexture = loadSTBTexture("./References.png");
    specialThanksTexture = loadSTBTexture("./SpecialThanks.png");
    valuableGuidanceTexture = loadSTBTexture("./ValuableGuidance.png");
    ignitedByTexture = loadSTBTexture("./IgnitedBy.png");
    thankYouTexture = loadSTBTexture("./ThankYou.png");


}

void TextureScreenClass::update(void)
{
    if (startDemo == true)
    {
        // Logo Texture
        if (this->textureIndex == 0)
        {
            if (this->fadeFlag == 0)
            {
                // First scene Screen is shown, Now show the logo
                if (masterScreenClassObj->sceneNumber == 0 && masterScreenClassObj->fadeFlag == 1)
                {
                    if (this->vignetteRadius < 1.0f)
                    {
                        this->vignetteRadius += 0.005f;
                        if (this->vignetteRadius >= 1.0f)
                        {
                            this->fadeFlag = 1;
                        }
                    }
                }
            }
            // Logo Shown, now disappear the logo
            else if (this->fadeFlag == 1)
            {
                // Timer to pause logo for some time
                this->timer += 1;
                if (this->timer > 100)
                {
                    // No furthur condition to be checked other than this.fade_flag 
                    if (this->vignetteRadius > 0.0f)
                    {
                        this->vignetteRadius -= 0.005f;
                        if (this->vignetteRadius <= 0.0f)
                        {
                            this->timer = 0;
                            this->textureIndex = 1;
                            this->fadeFlag = 0;
                        }
                    }
                }
            }
        }
        // Title Texture
        else if (this->textureIndex == 1)
        {
            if (fadeFlag == 0)
            {
                if (showTitle == true)
                {
                    if (this->vignetteRadius < 1.0f)
                    {
                        this->vignetteRadius += 0.005f;
                        if (this->vignetteRadius >= 1.0f)
                        {
                            this->fadeFlag = 1;
                        }
                    }
                }
            }
            else
            {
                // Timer to pause logo for some time
                this->timer += 1;
                if (this->timer > 450)
                {
                    if (this->vignetteRadius > 0.0f)
                    {
                        this->vignetteRadius -= 0.005f;
                        if (this->vignetteRadius <= 0.0f)
                        {
                            this->timer = 0;
                            this->textureIndex = 2;
                            this->fadeFlag = 0;
                        }
                    }
                }
            }
        }
        // Members 1
        else if (this->textureIndex == 2)
        {
            if (masterScreenClassObj->sceneNumber == 2 && mainPenguinModel->translation[2] < 235.0f)
            {
                if (fadeFlag == 0)
                {
                    if (this->vignetteRadius < 1.0f)
                    {
                        this->vignetteRadius += 0.005f;
                        if (this->vignetteRadius >= 1.0f)
                        {
                            this->fadeFlag = 1;
                            this->timer = 0;
                        }
                    }
                }
                else
                {
                    this->timer += 1;
                    if (this->timer > 100)
                    {
                        if (this->vignetteRadius > 0.0f)
                        {
                            this->vignetteRadius -= 0.005f;
                            if (this->vignetteRadius <= 0.0f)
                            {
                                this->timer = 0;
                                this->textureIndex = 3;
                                this->fadeFlag = 0;
                            }
                        }
                    }
                }
            }
        }
        // Members 2
        else if (this->textureIndex == 3)
        {
            if (fadeFlag == 0)
            {
                if (this->vignetteRadius < 1.0f)
                {
                    this->vignetteRadius += 0.005f;
                    if (this->vignetteRadius >= 1.0f)
                    {
                        this->fadeFlag = 1;
                        this->timer = 0;
                    }
                }
            }
            else
            {
                this->timer += 1;
                if (this->timer > 100)
                {
                    if (this->vignetteRadius > 0.0f)
                    {
                        this->vignetteRadius -= 0.005f;
                        if (this->vignetteRadius <= 0.0f)
                        {
                            this->timer = 0;
                            this->textureIndex = 4;
                            this->fadeFlag = 0;
                        }
                    }
                }
            }
        }
        // GL
        else if (this->textureIndex == 4)
        {
            if (fadeFlag == 0)
            {
                if (this->vignetteRadius < 1.0f)
                {
                    this->vignetteRadius += 0.005f;
                    if (this->vignetteRadius >= 1.0f)
                    {
                        this->fadeFlag = 1;
                        this->timer = 0;
                    }
                }
            }
            else
            {
                this->timer += 1;
                if (this->timer > 100)
                {
                    if (this->vignetteRadius > 0.0f)
                    {
                        this->vignetteRadius -= 0.005f;
                        if (this->vignetteRadius <= 0.0f)
                        {
                            this->timer = 0;
                            this->textureIndex = 5;
                            this->fadeFlag = 0;
                        }
                    }
                }
            }
        }
        // Music
        else if (this->textureIndex == 5)
        {
            if (fadeFlag == 0)
            {
                if (this->vignetteRadius < 1.0f)
                {
                    this->vignetteRadius += 0.005f;
                    if (this->vignetteRadius >= 1.0f)
                    {
                        this->fadeFlag = 1;
                        this->timer = 0;
                    }
                }
            }
            else
            {
                this->timer += 1;
                if (this->timer > 100)
                {
                    if (this->vignetteRadius > 0.0f)
                    {
                        this->vignetteRadius -= 0.005f;
                        if (this->vignetteRadius <= 0.0f)
                        {
                            this->timer = 0;
                            this->textureIndex = 6;
                            this->fadeFlag = 0;
                        }
                    }
                }
            }
        }
        // Reference
        else if (this->textureIndex == 6)
        {
            if (fadeFlag == 0)
            {
                if (this->vignetteRadius < 1.0f)
                {
                    this->vignetteRadius += 0.005f;
                    if (this->vignetteRadius >= 1.0f)
                    {
                        this->fadeFlag = 1;
                        this->timer = 0;
                    }
                }
            }
            else
            {
                this->timer += 1;
                if (this->timer > 100)
                {
                    if (this->vignetteRadius > 0.0f)
                    {
                        this->vignetteRadius -= 0.005f;
                        if (this->vignetteRadius <= 0.0f)
                        {
                            this->timer = 0;
                            this->textureIndex = 7;
                            this->fadeFlag = 0;
                        }
                    }
                }
            }
        }
        // Special Thanks
        else if (this->textureIndex == 7)
        {
            if (fadeFlag == 0)
            {
                if (this->vignetteRadius < 1.0f)
                {
                    this->vignetteRadius += 0.005f;
                    if (this->vignetteRadius >= 1.0f)
                    {
                        this->fadeFlag = 1;
                        this->timer = 0;
                    }
                }
            }
            else
            {
                this->timer += 1;
                if (this->timer > 100)
                {
                    if (this->vignetteRadius > 0.0f)
                    {
                        this->vignetteRadius -= 0.005f;
                        if (this->vignetteRadius <= 0.0f)
                        {
                            this->timer = 0;
                            this->textureIndex = 8;
                            this->fadeFlag = 0;
                        }
                    }
                }
            }
        }
        // Valuable Guidance
        else if (this->textureIndex == 8)
        {
            if (fadeFlag == 0)
            {
                if (this->vignetteRadius < 1.0f)
                {
                    this->vignetteRadius += 0.005f;
                    if (this->vignetteRadius >= 1.0f)
                    {
                        this->fadeFlag = 1;
                        this->timer = 0;
                    }
                }
            }
            else
            {
                this->timer += 1;
                if (this->timer > 100)
                {
                    if (this->vignetteRadius > 0.0f)
                    {
                        this->vignetteRadius -= 0.005f;
                        if (this->vignetteRadius <= 0.0f)
                        {
                            this->timer = 0;
                            this->textureIndex = 9;
                            this->fadeFlag = 0;
                        }
                    }
                }
            }
        }
        // Ignited By
        else if (this->textureIndex == 9)
        {
            if (fadeFlag == 0)
            {
                if (this->vignetteRadius < 1.0f)
                {
                    this->vignetteRadius += 0.005f;
                    if (this->vignetteRadius >= 1.0f)
                    {
                        this->fadeFlag = 1;
                        this->timer = 0;
                    }
                }
            }
            else
            {
                this->timer += 1;
                if (this->timer > 100)
                {
                    if (this->vignetteRadius > 0.0f)
                    {
                        this->vignetteRadius -= 0.005f;
                        if (this->vignetteRadius <= 0.0f)
                        {
                            this->timer = 0;
                            this->textureIndex = 10;
                            this->fadeFlag = 0;
                        }
                    }
                }
            }
        }
        // Thank You
        else if (this->textureIndex == 10)
        {
            if (fadeFlag == 0)
            {
                if (this->vignetteRadius < 1.0f)
                {
                    this->vignetteRadius += 0.005f;
                    if (this->vignetteRadius >= 1.0f)
                    {
                        this->fadeFlag = 1;
                        this->timer = 0;
                    }
                }
            }
            else
            {
                this->timer += 1;
                if (this->timer > 100)
                {
                    endDemo = true;
                    if (this->vignetteRadius > 0.0f)
                    {
                        this->vignetteRadius -= 0.005f;
                        if (this->vignetteRadius <= 0.0f)
                        {
                            this->timer = 0;
                            this->textureIndex = 10;
                            this->fadeFlag = 0;
                        }
                    }
                }
            }
        }
    }
}

void TextureScreenClass::draw(void)
{
    glUseProgram(this->shaderProgramObject);

    mat4 modelMatrix = vmath::mat4::identity();
    mat4 viewMatrix = vmath::mat4::identity();

    modelMatrix = vmath::scale(1.475f, 0.828f, 1.0f);
    viewMatrix = vmath::translate(0.0f, 0.0f, -1.999f);

    glUniformMatrix4fv(this->uModelMatrixUniform, 1, GL_FALSE, modelMatrix);
    glUniformMatrix4fv(this->uViewMatrixUniform, 1, GL_FALSE, viewMatrix);
    glUniformMatrix4fv(this->uProjectionMatrixUniform, 1, GL_FALSE, globalPerspectiveProjectionMatrix);

    glUniform1f(this->uRadiusUniform, vignetteRadius);
    glUniform1f(this->uSoftnessUniform, vignetteSoftness);

    glActiveTexture(GL_TEXTURE0);

    if (this->textureIndex == 0)
    {
        glBindTexture(GL_TEXTURE_2D, this->logoTexture);
    }
    else if (this->textureIndex == 1)
    {
        glBindTexture(GL_TEXTURE_2D, this->titleTexture);
    }
    else if (this->textureIndex == 2)
    {
        glBindTexture(GL_TEXTURE_2D, this->member_1_Texture);
    }
    else if (this->textureIndex == 3)
    {
        glBindTexture(GL_TEXTURE_2D, this->member_2_Texture);
    }
    else if (this->textureIndex == 4)
    {
        glBindTexture(GL_TEXTURE_2D, this->glTexture);
    }
    else if (this->textureIndex == 5)
    {
        glBindTexture(GL_TEXTURE_2D, this->musicTexture);
    }
    else if (this->textureIndex == 6)
    {
        glBindTexture(GL_TEXTURE_2D, this->referenceTexture);
    }
    else if (this->textureIndex == 7)
    {
        glBindTexture(GL_TEXTURE_2D, this->specialThanksTexture);
    }
    else if (this->textureIndex == 8)
    {
        glBindTexture(GL_TEXTURE_2D, this->valuableGuidanceTexture);
    }
    else if (this->textureIndex == 9)
    {
        glBindTexture(GL_TEXTURE_2D, this->ignitedByTexture);
    }
    else if (this->textureIndex == 10)
    {
        glBindTexture(GL_TEXTURE_2D, this->thankYouTexture);
    }

    glUniform1i(this->uTextureSamplerUniform, 0);

    glBindVertexArray(this->vao);

    glDrawArrays(GL_TRIANGLE_FAN, 0, 4);

    glBindVertexArray(0);

    glBindTexture(GL_TEXTURE_2D, 0);

    glUseProgram(0);

    this->update();
}











































// =============================================================================
//  WinMain
// =============================================================================
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
                   LPSTR lpszCmdLine, int iCmdShow)
{
    int  initialize(void);
    void uninitialize(void);
    void display(void);
    void update(void);
    void ToggleFullscreen(void);

    WNDCLASSEX wndclass;
    HWND       hwnd;
    MSG        msg;
    TCHAR      szAppName[] = TEXT("Framebuffer Group");
    BOOL       bDone       = FALSE;

    if (fopen_s(&gFILE, "log.txt", "w") != 0)
    {
        MessageBox(NULL, TEXT("Cannot open log file!"), TEXT("Error"), MB_OK | MB_ICONERROR);
        exit(0);
    }
    fprintf(gFILE, "Program started successfully.\n");

    int SW = GetSystemMetrics(SM_CXSCREEN);
    int SH = GetSystemMetrics(SM_CYSCREEN);

    ZeroMemory(&wndclass, sizeof(WNDCLASSEX));
    wndclass.cbSize        = sizeof(WNDCLASSEX);
    wndclass.style         = CS_HREDRAW | CS_VREDRAW;
    wndclass.lpfnWndProc   = WndProc;
    wndclass.hInstance     = hInstance;
    wndclass.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    wndclass.hIcon         = LoadIcon(hInstance, MAKEINTRESOURCE(MYICON));
    wndclass.hCursor       = LoadCursor(NULL, IDC_ARROW);
    wndclass.lpszClassName = szAppName;
    wndclass.hIconSm       = LoadIcon(hInstance, MAKEINTRESOURCE(MYICON));
    RegisterClassEx(&wndclass);

    hwnd = CreateWindowEx(
        WS_EX_APPWINDOW, szAppName, TEXT("Framebuffer Group : Final Demo"),
        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN | WS_CLIPSIBLINGS | WS_VISIBLE,
        (SW - WIN_WIDTH) / 2, (SH - WIN_HEIGHT) / 2,
        WIN_WIDTH, WIN_HEIGHT,
        NULL, NULL, hInstance, NULL);

    ghwnd = hwnd;

    if (initialize() != 0)
    {
        MessageBox(hwnd, TEXT("initialize() failed!"), TEXT("Error"), MB_OK | MB_ICONERROR);
        DestroyWindow(hwnd);
    }

    ShowWindow(hwnd, iCmdShow);
    SetForegroundWindow(hwnd);
    SetFocus(hwnd);


    LARGE_INTEGER frequency, currentTime, lastTime;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&lastTime);

    while (bDone == FALSE)
    {
        if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
        {
            if (msg.message == WM_QUIT)
                bDone = TRUE;
            else
            {
                TranslateMessage(&msg);
                DispatchMessage(&msg);
            }
        }
        else if (gbActive == TRUE)
        {
            QueryPerformanceCounter(&currentTime);
            gDeltaTime = (float)(currentTime.QuadPart - lastTime.QuadPart) /
                         (float)frequency.QuadPart;
            if (gDeltaTime > 0.1f) gDeltaTime = 0.1f;
            lastTime = currentTime;

            update();
            display();
        }
    }

    uninitialize();
    return (int)msg.wParam;
}



// =============================================================================
//  WndProc
// =============================================================================
LRESULT CALLBACK WndProc(HWND hwnd, UINT iMsg, WPARAM wParam, LPARAM lParam)
{
    void ToggleFullscreen(void);

    switch (iMsg)
    {
    case WM_SETFOCUS:
        gbActive = TRUE;
        break;

    case WM_KILLFOCUS:
        gbActive = FALSE;
        break;

    case WM_SIZE:
        winWidth = LOWORD(lParam);
        winHeight = HIWORD(lParam);
        resize();
        break;

    case WM_ERASEBKGND:
        return 0;

    case WM_LBUTTONDOWN:
        fprintf(gFILE, "%lf - %lf - %lf\n", gCameraEye[0], gCameraEye[1], gCameraEye[2]);
        fprintf(gFILE, "%lf - %lf - %lf\n", mainPenguinModel->translation[0], mainPenguinModel->translation[1], mainPenguinModel->translation[2]);
        break;

    case WM_KEYDOWN:
        switch (LOWORD(wParam))
        {
        case VK_ESCAPE:
            fprintf(gFILE, "Program ended by user.\n");
            fclose(gFILE);
            gFILE = NULL;
            DestroyWindow(hwnd);
            break;

        case VK_UP:
            mainPenguinModel->translation[2] -= 0.1f;
            break;

        case VK_DOWN:
            mainPenguinModel->translation[2] += 0.1f;
            break;

        case VK_LEFT:
            mainPenguinModel->translation[0] -= 0.1f;
            break;

        case VK_RIGHT:
            mainPenguinModel->translation[0] += 0.1f;
            break;
        }
        break;

    case WM_CHAR:
        switch (LOWORD(wParam))
        {
        case 'f': 
        case 'F':
            if (gbFullscreen == FALSE)
            { ToggleFullscreen(); gbFullscreen = TRUE; }
            else
            { ToggleFullscreen(); gbFullscreen = FALSE; }
            break;

        case 'n': 
        case 'N':
            {
                if (mainPenguinModel->hasAnimations())
                {
                    int next = (mainPenguinModel->currentAnimationIndex + 1) % mainPenguinModel->getAnimationCount();
                    mainPenguinModel->playAnimation(next);
                }
            }
            break;

        case 'l': 
        case 'L':
            mainPenguinModel->lightEnabled = !mainPenguinModel->lightEnabled;
            break;

        case 'W':
        case 'w':
            gCameraEye[2] -= 0.5f;
            gCameraTarget[2] -= 0.5f;
            break;

        case 'S':
        case 's':
            gCameraEye[2] += 0.5f;
            gCameraTarget[2] += 0.5f;
            break;

        case 'A':
        case 'a':
            gCameraEye[0] -= 0.5f;
            gCameraTarget[0] -= 0.5f;
            break;

        case 'D':
        case 'd':
            gCameraEye[0] += 0.5f;
            gCameraTarget[0] += 0.5f;
            break;

        case 'I':
        case 'i':
            gCameraEye[1] += 0.5f;
            gCameraTarget[1] += 0.5f;
            break;

        case 'K':
        case 'k':
            gCameraEye[1] -= 0.5f;
            gCameraTarget[1] -= 0.5f;
            break;
        }
        break;

    case WM_CLOSE:
        DestroyWindow(hwnd);
        break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;

    default:
        break;
    }

    return DefWindowProc(hwnd, iMsg, wParam, lParam);
}



// =============================================================================
//  ToggleFullscreen
// =============================================================================
void ToggleFullscreen(void)
{
    MONITORINFO mi = { sizeof(MONITORINFO) };

    if (gbFullscreen == FALSE)
    {
        dwStyle = GetWindowLong(ghwnd, GWL_STYLE);
        if (dwStyle & WS_OVERLAPPEDWINDOW)
        {
            if (GetWindowPlacement(ghwnd, &wpPrev) &&
                GetMonitorInfo(MonitorFromWindow(ghwnd, MONITORINFOF_PRIMARY), &mi))
            {
                SetWindowLong(ghwnd, GWL_STYLE, dwStyle & ~WS_OVERLAPPEDWINDOW);
                SetWindowPos(ghwnd, HWND_TOP,
                    mi.rcMonitor.left, mi.rcMonitor.top,
                    mi.rcMonitor.right  - mi.rcMonitor.left,
                    mi.rcMonitor.bottom - mi.rcMonitor.top,
                    SWP_NOZORDER | SWP_FRAMECHANGED);
            }
        }
        ShowCursor(FALSE);
    }
    else
    {
        SetWindowPlacement(ghwnd, &wpPrev);
        SetWindowLong(ghwnd, GWL_STYLE, dwStyle | WS_OVERLAPPEDWINDOW);
        SetWindowPos(ghwnd, HWND_TOP, 0, 0, 0, 0,
            SWP_NOMOVE | SWP_NOSIZE | SWP_NOOWNERZORDER |
            SWP_NOZORDER | SWP_FRAMECHANGED);
        ShowCursor(TRUE);
    }
}



// =============================================================================
//  initialize  (application-level: OpenGL context + model)
// =============================================================================
int initialize(void)
{
    // ── OpenGL context setup ──────────────────────────────────────────────────
    PIXELFORMATDESCRIPTOR pfd;
    ZeroMemory(&pfd, sizeof(PIXELFORMATDESCRIPTOR));
    pfd.nSize      = sizeof(PIXELFORMATDESCRIPTOR);
    pfd.nVersion   = 1;
    pfd.dwFlags    = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
    pfd.iPixelType = PFD_TYPE_RGBA;
    pfd.cColorBits = 32;
    pfd.cRedBits   = 8;
    pfd.cGreenBits = 8;
    pfd.cBlueBits  = 8;
    pfd.cAlphaBits = 8;
    pfd.cDepthBits = 32;

    ghdc = GetDC(ghwnd);
    if (!ghdc) { fprintf(gFILE, "GetDC Failed!\n"); return -1; }

    int iPixelFormatIndex = ChoosePixelFormat(ghdc, &pfd);
    if (!iPixelFormatIndex) { fprintf(gFILE, "ChoosePixelFormat Failed!\n"); return -2; }

    if (!SetPixelFormat(ghdc, iPixelFormatIndex, &pfd))
    { fprintf(gFILE, "SetPixelFormat Failed!\n"); return -3; }

    ghrc = wglCreateContext(ghdc);
    if (!ghrc) { fprintf(gFILE, "wglCreateContext Failed!\n"); return -4; }

    if (!wglMakeCurrent(ghdc, ghrc))
    { fprintf(gFILE, "wglMakeCurrent Failed!\n"); return -5; }

    if (glewInit() != GLEW_OK)
    { fprintf(gFILE, "glewInit Failed!\n"); return -6; }




    // Initialize Models

    mainPenguinModel = new Model();
    if (mainPenguinModel->initialize() != 0)
    {
        fprintf(gFILE, "Model::initialize() failed!\n");
    }
    mainPenguinModel->loadModel("Penguin.glb");
    mainPenguinModel->translation = vmath::vec3(-122.0f, 1.5f, 246.0f);
    mainPenguinModel->rotation    = vmath::vec3(-90.0f, 180.0f,  0.0f);
    mainPenguinModel->scale       = vmath::vec3(0.1f, 0.1f,  0.1f);


    penguinModels = new Model * [noOfPenguinModels];

    for (int i = 0; i < noOfPenguinModels; ++i)
    {
        penguinModels[i] = new Model();
        if (penguinModels[i]->initialize() != 0)
        {
            fprintf(gFILE, "Model::initialize() failed!\n");
        }
        penguinModels[i]->loadModel("Penguin.glb");
        penguinModels[i]->scale = vmath::vec3(0.1f, 0.1f, 0.1f);
    }

    penguinModels[0]->translation = vmath::vec3(-226.0f, 1.0f, 246.0f);
    penguinModels[0]->rotation = vmath::vec3(-90.0f, 230.0f, 0.0f);

    penguinModels[1]->translation = vmath::vec3(-228.0f, 1.0f, 246.0f);
    penguinModels[1]->rotation = vmath::vec3(-90.0f, 180.0f, 0.0f);
                
    penguinModels[2]->translation = vmath::vec3(-230.0f, 1.0f, 246.0f);
    penguinModels[2]->rotation = vmath::vec3(-90.0f, 130.0f, 0.0f);
                
    penguinModels[3]->translation = vmath::vec3(-226.0f, 1.0f, 244.0f);
    penguinModels[3]->rotation = vmath::vec3(-90.0f, 310.0f, 0.0f);
    
    penguinModels[4]->translation = vmath::vec3(-228.0f, 1.0f, 244.0f);
    penguinModels[4]->rotation = vmath::vec3(-90.0f, 0.0f, 0.0f);

    penguinModels[5]->translation = vmath::vec3(-230.0f, 1.0f, 244.0f);
    penguinModels[5]->rotation = vmath::vec3(-90.0f, 90.0f, 0.0f);
                
    penguinModels[6]->translation = vmath::vec3(-226.0f, 1.0f, 245.0f);
    penguinModels[6]->rotation = vmath::vec3(-90.0f, 50.0f, 0.0f);

    penguinModels[7]->translation = vmath::vec3(-228.0f, 1.0f, 245.0f);
    penguinModels[7]->rotation = vmath::vec3(-90.0f, 90.0f, 0.0f);

    penguinModels[8]->translation = vmath::vec3(-230.0f, 1.0f, 245.0f);
    penguinModels[8]->rotation = vmath::vec3(-90.0f, 120.0f, 0.0f);

    penguinModels[9]->translation = vmath::vec3(-225.5f, 1.0f, 241.5f);
    penguinModels[9]->rotation = vmath::vec3(-90.0f, 300.0f, 0.0f);



    // Initialize Cameras

    std::vector<float> controlPoints1 = {
        -122.0f, 30.0f, 309.0f,
        -122.0f, 25.5f, 305.5f,
        -122.0f, 20.5f, 294.5f,
        -122.0f, 15.0f, 275.0f,
        -122.0f, 8.5f, 262.0f,
        -122.0f, 4.5f, 257.0f,
        -122.0f, 2.0f, 250.5f
    };

    cameraObj = new GenericBezier();
    cameraObj->Init(std::move(controlPoints1), 800);


    std::vector<float> controlPoints2 = {
        -233.0f, 2.5f, 250.5f,
        -231.0f, 2.5f, 248.0f,
        -231.0f, 2.5f, 245.5f,
        -227.5f, 2.5f, 245.5f,
        -227.0f, 2.0f, 241.5f
    };

    cameraObj2 = new GenericBezier();
    cameraObj2->Init(std::move(controlPoints2), 1200);


    // Initialize Effects

    terrainObject = new Terrain();
    if (terrainObject->initialize() != 0)
    {
        fprintf(gFILE, "Terrain::initialize() failed\n");
    }


    atmosphericScatteringObject = new AtmosphericScattering();
    atmosphericScatteringObject->initialize();

    snowBlizzardObj = new SnowBlizzard();
    snowBlizzardObj->initialize();


    // Initialize Architecture
    masterScreenClassObj = new MasterScreenClass();
    textureScreenClassObj = new TextureScreenClass();


    glClearDepth(1.0f);			
    glEnable(GL_DEPTH_TEST);	
    glDepthFunc(GL_LEQUAL);	

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    globalPerspectiveProjectionMatrix = vmath::mat4::identity();
    resize();


    return 0;
}



GLuint createFBO(FBOEffect* effect, GLint FBOTextureWidth, GLint FBOTextureHeight)
{
    effect->width = FBOTextureWidth;
    effect->height = FBOTextureHeight;

    GLint PNV_maxRenderBufferSize = 0;

    glGetIntegerv(GL_MAX_RENDERBUFFER_SIZE, &PNV_maxRenderBufferSize);

    if (PNV_maxRenderBufferSize < FBOTextureWidth || PNV_maxRenderBufferSize < FBOTextureHeight) {

        fprintf(gFILE, "Texture size overflow.\n");
        return(FALSE);
    }

    glGenFramebuffers(1, &(effect->fbo));
    glBindFramebuffer(GL_FRAMEBUFFER, effect->fbo);

    GLuint FBOTexture = 0;

    glGenTextures(1, &FBOTexture);
    glBindTexture(GL_TEXTURE_2D, FBOTexture);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, FBOTextureWidth, FBOTextureHeight, 0, GL_RGB, GL_UNSIGNED_SHORT_5_6_5, NULL);


    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, FBOTexture, 0);


    glGenRenderbuffers(1, &(effect->rbo));
    glBindRenderbuffer(GL_RENDERBUFFER, effect->fbo);

    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT16, FBOTextureWidth, FBOTextureHeight);

    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, effect->fbo);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
    {
        fprintf(gFILE, "Framebuffer status is not complete.\n");
    }

    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    return FBOTexture;
}



int loadSTBTexture(const char* path) 
{
    int width = 0, height = 0, bitDepth = 0;

    unsigned char* texData = stbi_load(path, &width, &height, &bitDepth, STBI_rgb_alpha);
    if (!texData) {

        fprintf(gFILE, "Failed to load image: %s!\n", path);
    }

    GLuint texture = 0;

    glGenTextures(1, &texture);

    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);

    glBindTexture(GL_TEXTURE_2D, texture);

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
        fprintf(gFILE, "Texture initialize image invalid: %s!\n", path);
    }

    glBindTexture(GL_TEXTURE_2D, 0);

    stbi_image_free(texData);

    texData = NULL;

    return texture;
}


// =============================================================================
//  resize
// =============================================================================
void resize(void)
{
    int width = winWidth;
    int height = winHeight;

    if (gbFullscreen == TRUE)
    {
        width = GetSystemMetrics(SM_CXSCREEN);
        height = GetSystemMetrics(SM_CYSCREEN);
    }

    if (height <= 0) height = 1;
    glViewport(0, 0, (GLsizei)width, (GLsizei)height);
    globalPerspectiveProjectionMatrix = vmath::perspective(45.0f, (GLfloat)width / (GLfloat)height, 0.1f, 1000.0f);
}


// =============================================================================
//  update  (called every frame)
// =============================================================================
void update(void)
{
    mainPenguinModel->update(gDeltaTime);
    penguinModels[0]->update(gDeltaTime);
    penguinModels[1]->update(gDeltaTime);
    penguinModels[2]->update(gDeltaTime);
    penguinModels[3]->update(gDeltaTime);
    penguinModels[4]->update(gDeltaTime);
    penguinModels[5]->update(gDeltaTime);
    penguinModels[6]->update(gDeltaTime);
    penguinModels[7]->update(gDeltaTime);
    penguinModels[8]->update(gDeltaTime);
    penguinModels[9]->update(gDeltaTime);
}



// =============================================================================
//  display  (called every frame)
// =============================================================================
void display(void)
{
    if (startDemo == false)
    {
        ToggleFullscreen();
        PlaySoundA("Destiny_Music.wav", NULL, SND_ASYNC | SND_FILENAME);
        startDemo = true;
    }

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    
    masterScreenClassObj->draw();
    textureScreenClassObj->draw();

    SwapBuffers(ghdc);
}



// =============================================================================
//  uninitialize  (application-level cleanup)
// =============================================================================
void uninitialize(void)
{
    mainPenguinModel->uninitialize();
    delete mainPenguinModel;



    delete terrainObject;

    delete cameraObj;

    delete renderSceneClassObj;
    delete textureScreenClassObj;
    delete masterScreenClassObj;


    if (gbFullscreen == TRUE)
    {
        ToggleFullscreen();
        gbFullscreen = FALSE;
    }

    if (wglGetCurrentContext() == ghrc) wglMakeCurrent(NULL, NULL);
    if (ghrc) { wglDeleteContext(ghrc); ghrc = NULL; }
    if (ghdc) { ReleaseDC(ghwnd, ghdc); ghdc = NULL; }
    if (ghwnd){ DestroyWindow(ghwnd);   ghwnd = NULL; }

    if (gFILE)
    {
        fprintf(gFILE, "Program ended successfully.\n");
        fclose(gFILE);
        gFILE = NULL;
    }
}





































