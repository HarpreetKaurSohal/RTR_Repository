#import <OpenGLES/ES3/gl.h>
#import <OpenGLES/ES3/glext.h>
#import <QuartzCore/QuartzCore.h>

#import "GLESView.h"
#import "Sphere.h"

enum
{
    AMC_ATTRIBUTE_POSITION = 0,
    AMC_ATTRIBUTE_NORMAL
};

typedef struct
{
    GLfloat ambient[4];
    GLfloat diffused[4];
    GLfloat specular[4];
    GLfloat position[4];
} Light;


static void mat4Identity(GLfloat m[16])
{
    memset(m, 0, 16 * sizeof(GLfloat));
    m[0] = m[5] = m[10] = m[15] = 1.0f;
}

// Standard OpenGL perspective matrix (column-major)
static void mat4Perspective(GLfloat m[16], GLfloat fovDegrees, GLfloat aspect,
                            GLfloat nearZ, GLfloat farZ)
{
    GLfloat fovRad  = fovDegrees * (GLfloat)M_PI / 180.0f;
    GLfloat f       = cosf(fovRad * 0.5f) / sinf(fovRad * 0.5f);
    GLfloat nf      = 1.0f / (nearZ - farZ);

    memset(m, 0, 16 * sizeof(GLfloat));
    m[0]  =  f / aspect;
    m[5]  =  f;
    m[10] =  (farZ + nearZ) * nf;
    m[11] = -1.0f;
    m[14] =  2.0f * farZ * nearZ * nf;
    // m[15] stays 0
}

// Translation matrix (column-major)
static void mat4Translation(GLfloat m[16], GLfloat x, GLfloat y, GLfloat z)
{
    mat4Identity(m);
    m[12] = x;
    m[13] = y;
    m[14] = z;
}

static void mat4RotateX(GLfloat m[16], GLfloat angleInDegrees)
{
    GLfloat angleInRadians = angleInDegrees * (GLfloat)M_PI / 180.0f;
    GLfloat cosine = cosf(angleInRadians);
    GLfloat sine = sinf(angleInRadians);

    mat4Identity(m);
    m[5] = cosine;
    m[6] = sine;
    m[9] = -sine;
    m[10] = cosine;
}

static void mat4RotateY(GLfloat m[16], GLfloat angleInDegrees)
{
    GLfloat angleInRadians = angleInDegrees * (GLfloat)M_PI / 180.0f;
    GLfloat cosine = cosf(angleInRadians);
    GLfloat sine = sinf(angleInRadians);

    mat4Identity(m);
    m[0] = cosine;
    m[2] = -sine;
    m[8] = sine;
    m[10] = cosine;
}

// result = a * b  (column-major)
static void mat4Multiply(GLfloat result[16], const GLfloat a[16], const GLfloat b[16])
{
    GLfloat tmp[16];
    for (int col = 0; col < 4; col++)
    {
        for (int row = 0; row < 4; row++)
        {
            tmp[col * 4 + row] =
                a[0  * 4 + row] * b[col * 4 + 0] +
                a[1  * 4 + row] * b[col * 4 + 1] +
                a[2  * 4 + row] * b[col * 4 + 2] +
                a[3  * 4 + row] * b[col * 4 + 3];
        }
    }
    memcpy(result, tmp, 16 * sizeof(GLfloat));
}


@implementation GLESView
{
@private
    EAGLContext  *_eaglContext;
    GLuint        _defaultFramebuffer;
    GLuint        _colorRenderbuffer;
    GLuint        _depthRenderbuffer;

    CADisplayLink    *_displayLink;
    CAFrameRateRange  _frameRateRange;
    BOOL              _isAnimating;

    GLuint  _vertexShader;
    GLuint  _fragmentShader;
    GLuint  _program;

    GLuint  _vaoSphere;
    GLuint  _vboSpherePosition;
    GLuint  _vboSphereNormal;
    GLuint  _vboSphereElement;

    GLint   _mvpUniform;
    GLint   _modelViewUniform;
    GLint   _laUniform[3];
    GLint   _ldUniform[3];
    GLint   _lsUniform[3];
    GLint   _kaUniform;
    GLint   _kdUniform;
    GLint   _ksUniform;
    GLint   _materialShininessUniform;
    GLint   _lightPositionUniform[3];
    GLint   _lKeyPressedUniform;

    BOOL    _bLight;
    GLfloat _angle;
    GLfloat _lightAngle[3];

    Light   _lights[3];
    GLfloat _materialAmbient[3];
    GLfloat _materialDiffused[3];
    GLfloat _materialSpecular[3];
    GLfloat _materialShininess;

    GLfloat _projectionMatrix[16];
}


+ (Class)layerClass
{
    return [CAEAGLLayer class];
}


- (instancetype)initWithFrame:(CGRect)frame
{
    self = [super initWithFrame:frame];
    if (self) [self _setupLayer];
    return self;
}

- (instancetype)initWithCoder:(NSCoder *)coder
{
    self = [super initWithCoder:coder];
    if (self) [self _setupLayer];
    return self;
}

- (void)_setupLayer
{
    CAEAGLLayer *layer = (CAEAGLLayer *)self.layer;
    layer.opaque = YES;
    layer.drawableProperties = @{
        kEAGLDrawablePropertyRetainedBacking : @NO,
        kEAGLDrawablePropertyColorFormat     : kEAGLColorFormatRGBA8
    };

    self.backgroundColor = [UIColor blackColor];

    _eaglContext = [[EAGLContext alloc] initWithAPI:kEAGLRenderingAPIOpenGLES3];
    if (!_eaglContext)
    {
        NSLog(@"[GLESView] Failed to create OpenGL ES 3 context.");
        return;
    }

    [EAGLContext setCurrentContext:_eaglContext];

    // --- Framebuffer ---
    glGenFramebuffers(1, &_defaultFramebuffer);
    glBindFramebuffer(GL_FRAMEBUFFER, _defaultFramebuffer);

    // Color
    glGenRenderbuffers(1, &_colorRenderbuffer);
    glBindRenderbuffer(GL_RENDERBUFFER, _colorRenderbuffer);
    [_eaglContext renderbufferStorage:GL_RENDERBUFFER fromDrawable:layer];
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0,
                              GL_RENDERBUFFER, _colorRenderbuffer);

    GLint w = 0, h = 0;
    glGetRenderbufferParameteriv(GL_RENDERBUFFER, GL_RENDERBUFFER_WIDTH,  &w);
    glGetRenderbufferParameteriv(GL_RENDERBUFFER, GL_RENDERBUFFER_HEIGHT, &h);

    // Depth
    glGenRenderbuffers(1, &_depthRenderbuffer);
    glBindRenderbuffer(GL_RENDERBUFFER, _depthRenderbuffer);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT16, w, h);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT,
                              GL_RENDERBUFFER, _depthRenderbuffer);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
    {
        NSLog(@"[GLESView] Framebuffer incomplete.");
        [self _teardown];
        return;
    }

    _frameRateRange = (CAFrameRateRange){ .minimum = 30, .maximum = 60, .preferred = 60 };
    _isAnimating    = NO;
    _angle          = 0.0f;

    if ([self _initialize] != 0)
    {
        NSLog(@"[GLESView] GL initialisation failed.");
        [self _teardown];
        return;
    }

    [self _resizeWithWidth:w height:h];
    [self _setupGestures];
}

- (void)_setupGestures
{
    UITapGestureRecognizer *doubleTap = [[UITapGestureRecognizer alloc] initWithTarget:self action:@selector(_handleDoubleTap:)];
    doubleTap.numberOfTapsRequired = 2;
    [self addGestureRecognizer:doubleTap];
    [doubleTap release];
}

- (void)_handleDoubleTap:(UITapGestureRecognizer *)gesture
{
    _bLight = !_bLight;
}

- (int)_compileShader:(GLuint *)outShader
               source:(const GLchar *)src
                 type:(GLenum)type
                 name:(const char *)name
{
    *outShader = glCreateShader(type);
    glShaderSource(*outShader, 1, &src, NULL);
    glCompileShader(*outShader);

    GLint status = 0;
    glGetShaderiv(*outShader, GL_COMPILE_STATUS, &status);

    if (status == GL_FALSE)
    {
        GLint logLen = 0;
        glGetShaderiv(*outShader, GL_INFO_LOG_LENGTH, &logLen);
        if (logLen > 0)
        {
            GLchar *log = (GLchar *)malloc((size_t)logLen);
            if (log)
            {
                glGetShaderInfoLog(*outShader, logLen, NULL, log);
                NSLog(@"[GLESView] %s compile error:\n%s", name, log);
                free(log);
            }
        }
        glDeleteShader(*outShader);
        *outShader = 0;
        return -1;
    }
    return 0;
}

- (int)_initialize
{
    // --- Vertex shader ---
    static const GLchar *vsSource =
        "#version 300 es\n"
        "in vec4 aPosition;\n"
        "in vec3 aNormal;\n"
        "uniform mat4 uMVPMatrix;\n"
        "uniform mat4 uModelViewMatrix;\n"
        "uniform vec4 uLightPosition[3];\n"
        "uniform int uLKeyPress;\n"
        "out vec3 out_viewerVector;\n"
        "out vec3 out_transformedNormal;\n"
        "out vec3 out_lightDirection[3];\n"
        "void main(void) {\n"
        "    gl_Position = uMVPMatrix * aPosition;\n"
        "    if (uLKeyPress == 1) {\n"
        "        vec4 eyeCoords = uModelViewMatrix * aPosition;\n"
        "        mat3 normalMatrix = mat3(uModelViewMatrix);\n"
        "        out_transformedNormal = normalMatrix * aNormal;\n"
        "        out_viewerVector = -eyeCoords.xyz;\n"
        "        for (int i = 0; i < 3; i++) {\n"
        "            out_lightDirection[i] = vec3(uLightPosition[i] - eyeCoords);\n"
        "        }\n"
        "    } else {\n"
        "        for (int i = 0; i < 3; i++) {\n"
        "            out_lightDirection[i] = vec3(0.0);\n"
        "        }\n"
        "    }\n"
        "}\n";

    // --- Fragment shader ---
    static const GLchar *fsSource =
        "#version 300 es\n"
        "precision highp float;\n"
        "precision highp int;\n"
        "in vec3 out_viewerVector;\n"
        "in vec3 out_transformedNormal;\n"
        "in vec3 out_lightDirection[3];\n"
        "uniform vec3 uLa[3];\n"
        "uniform vec3 uLd[3];\n"
        "uniform vec3 uLs[3];\n"
        "uniform vec3 uKa;\n"
        "uniform vec3 uKd;\n"
        "uniform vec3 uKs;\n"
        "uniform float uMaterialShininess;\n"
        "uniform int uLKeyPress;\n"
        "out vec4 fragColor;\n"
        "void main(void) {\n"
        "    vec3 phong_ads_light;\n"
        "    if (uLKeyPress == 1) {\n"
        "        vec3 normalizedTransformedNormals = normalize(out_transformedNormal);\n"
        "        vec3 normalizedViewerVector = normalize(out_viewerVector);\n"
        "        phong_ads_light = vec3(0.0);\n"
        "        for (int i = 0; i < 3; i++) {\n"
        "            vec3 normalizedLightDirection = normalize(out_lightDirection[i]);\n"
        "            vec3 ambientLight = uLa[i] * uKa;\n"
        "            vec3 diffusedLight = uLd[i] * uKd * max(dot(normalizedLightDirection, normalizedTransformedNormals), 0.0);\n"
        "            vec3 reflectionVector = reflect(-normalizedLightDirection, normalizedTransformedNormals);\n"
        "            vec3 specularLight = uLs[i] * uKs * pow(max(dot(reflectionVector, normalizedViewerVector), 0.0), uMaterialShininess);\n"
        "            phong_ads_light += ambientLight + diffusedLight + specularLight;\n"
        "        }\n"
        "    } else {\n"
        "        phong_ads_light = uKd;\n"
        "    }\n"
        "    fragColor = vec4(phong_ads_light, 1.0);\n"
        "}\n";

    if ([self _compileShader:&_vertexShader   source:vsSource type:GL_VERTEX_SHADER   name:"Vertex"]   != 0) return -1;
    if ([self _compileShader:&_fragmentShader source:fsSource type:GL_FRAGMENT_SHADER name:"Fragment"] != 0) return -1;

    // --- Program ---
    _program = glCreateProgram();
    glAttachShader(_program, _vertexShader);
    glAttachShader(_program, _fragmentShader);
    glBindAttribLocation(_program, AMC_ATTRIBUTE_POSITION, "aPosition");
    glBindAttribLocation(_program, AMC_ATTRIBUTE_NORMAL, "aNormal");
    glLinkProgram(_program);

    GLint linkStatus = 0;
    glGetProgramiv(_program, GL_LINK_STATUS, &linkStatus);

    if (linkStatus == GL_FALSE)
    {
        GLint logLen = 0;
        glGetProgramiv(_program, GL_INFO_LOG_LENGTH, &logLen);
        if (logLen > 0)
        {
            GLchar *log = (GLchar *)malloc((size_t)logLen);
            if (log)
            {
                glGetProgramInfoLog(_program, logLen, NULL, log);
                NSLog(@"[GLESView] Program link error:\n%s", log);
                free(log);
            }
        }
        return -1;
    }

    _mvpUniform = glGetUniformLocation(_program, "uMVPMatrix");
    _modelViewUniform = glGetUniformLocation(_program, "uModelViewMatrix");
    _laUniform[0] = glGetUniformLocation(_program, "uLa[0]");
    _laUniform[1] = glGetUniformLocation(_program, "uLa[1]");
    _laUniform[2] = glGetUniformLocation(_program, "uLa[2]");
    _ldUniform[0] = glGetUniformLocation(_program, "uLd[0]");
    _ldUniform[1] = glGetUniformLocation(_program, "uLd[1]");
    _ldUniform[2] = glGetUniformLocation(_program, "uLd[2]");
    _lsUniform[0] = glGetUniformLocation(_program, "uLs[0]");
    _lsUniform[1] = glGetUniformLocation(_program, "uLs[1]");
    _lsUniform[2] = glGetUniformLocation(_program, "uLs[2]");
    _kaUniform = glGetUniformLocation(_program, "uKa");
    _kdUniform = glGetUniformLocation(_program, "uKd");
    _ksUniform = glGetUniformLocation(_program, "uKs");
    _materialShininessUniform = glGetUniformLocation(_program, "uMaterialShininess");
    _lightPositionUniform[0] = glGetUniformLocation(_program, "uLightPosition[0]");
    _lightPositionUniform[1] = glGetUniformLocation(_program, "uLightPosition[1]");
    _lightPositionUniform[2] = glGetUniformLocation(_program, "uLightPosition[2]");
    _lKeyPressedUniform = glGetUniformLocation(_program, "uLKeyPress");

    // =========================================================
    // SPHERE geometry
    // =========================================================
    float spherePos[2883];
    float sphereNorm[2883];
    float sphereTex[1922];
    unsigned short sphereEl[5400];

    getSphereVertexData(spherePos, sphereNorm, sphereTex, sphereEl);

    glGenVertexArrays(1, &_vaoSphere);
    glBindVertexArray(_vaoSphere);

    // Positions
    glGenBuffers(1, &_vboSpherePosition);
    glBindBuffer(GL_ARRAY_BUFFER, _vboSpherePosition);
    glBufferData(GL_ARRAY_BUFFER, sizeof(spherePos), spherePos, GL_STATIC_DRAW);
    glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);

    // Normals
    glGenBuffers(1, &_vboSphereNormal);
    glBindBuffer(GL_ARRAY_BUFFER, _vboSphereNormal);
    glBufferData(GL_ARRAY_BUFFER, sizeof(sphereNorm), sphereNorm, GL_STATIC_DRAW);
    glVertexAttribPointer(AMC_ATTRIBUTE_NORMAL, 3, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(AMC_ATTRIBUTE_NORMAL);

    // Element Buffer
    glGenBuffers(1, &_vboSphereElement);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, _vboSphereElement);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(sphereEl), sphereEl, GL_STATIC_DRAW);

    glBindVertexArray(0);

    _lights[0].ambient[0] = 0.0f; _lights[0].ambient[1] = 0.0f; _lights[0].ambient[2] = 0.0f; _lights[0].ambient[3] = 1.0f;
    _lights[0].diffused[0] = 1.0f; _lights[0].diffused[1] = 0.0f; _lights[0].diffused[2] = 0.0f; _lights[0].diffused[3] = 1.0f;
    _lights[0].specular[0] = 1.0f; _lights[0].specular[1] = 0.0f; _lights[0].specular[2] = 0.0f; _lights[0].specular[3] = 1.0f;

    _lights[1].ambient[0] = 0.0f; _lights[1].ambient[1] = 0.0f; _lights[1].ambient[2] = 0.0f; _lights[1].ambient[3] = 1.0f;
    _lights[1].diffused[0] = 0.0f; _lights[1].diffused[1] = 1.0f; _lights[1].diffused[2] = 0.0f; _lights[1].diffused[3] = 1.0f;
    _lights[1].specular[0] = 0.0f; _lights[1].specular[1] = 1.0f; _lights[1].specular[2] = 0.0f; _lights[1].specular[3] = 1.0f;

    _lights[2].ambient[0] = 0.0f; _lights[2].ambient[1] = 0.0f; _lights[2].ambient[2] = 0.0f; _lights[2].ambient[3] = 1.0f;
    _lights[2].diffused[0] = 0.0f; _lights[2].diffused[1] = 0.0f; _lights[2].diffused[2] = 1.0f; _lights[2].diffused[3] = 1.0f;
    _lights[2].specular[0] = 0.0f; _lights[2].specular[1] = 0.0f; _lights[2].specular[2] = 1.0f; _lights[2].specular[3] = 1.0f;

    _materialAmbient[0] = 0.0f; _materialAmbient[1] = 0.0f; _materialAmbient[2] = 0.0f;
    _materialDiffused[0] = 0.5f; _materialDiffused[1] = 0.2f; _materialDiffused[2] = 0.7f;
    _materialSpecular[0] = 0.7f; _materialSpecular[1] = 0.7f; _materialSpecular[2] = 0.7f;
    _materialShininess = 128.0f;
    _bLight = YES;
    _angle = 0.0f;
    _lightAngle[0] = 0.0f;
    _lightAngle[1] = 0.0f;
    _lightAngle[2] = 0.0f;

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClearDepthf(1.0f);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);

    mat4Identity(_projectionMatrix);
    return 0;
}

- (void)layoutSubviews
{
    [EAGLContext setCurrentContext:_eaglContext];

    glBindFramebuffer(GL_FRAMEBUFFER, _defaultFramebuffer);

    // Recreate depth buffer at new size
    if (_depthRenderbuffer)
    {
        glDeleteRenderbuffers(1, &_depthRenderbuffer);
        _depthRenderbuffer = 0;
    }

    glBindRenderbuffer(GL_RENDERBUFFER, _colorRenderbuffer);
    [_eaglContext renderbufferStorage:GL_RENDERBUFFER
                         fromDrawable:(CAEAGLLayer *)self.layer];

    GLint w = 0, h = 0;
    glGetRenderbufferParameteriv(GL_RENDERBUFFER, GL_RENDERBUFFER_WIDTH,  &w);
    glGetRenderbufferParameteriv(GL_RENDERBUFFER, GL_RENDERBUFFER_HEIGHT, &h);

    glGenRenderbuffers(1, &_depthRenderbuffer);
    glBindRenderbuffer(GL_RENDERBUFFER, _depthRenderbuffer);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT16, w, h);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT,
                              GL_RENDERBUFFER, _depthRenderbuffer);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
    {
        NSLog(@"[GLESView] Framebuffer incomplete after resize.");
        return;
    }

    [self _resizeWithWidth:w height:h];
    [self _drawFrame:nil];
}

- (void)_resizeWithWidth:(int)width height:(int)height
{
    if (height <= 0) height = 1;

    glViewport(0, 0, (GLsizei)width, (GLsizei)height);

    // Always use the real aspect ratio so the frustum covers the full screen
    GLfloat aspect = (GLfloat)width / (GLfloat)height;

    mat4Perspective(_projectionMatrix, 45.0f, aspect, 0.1f, 100.0f);
}

- (void)_drawFrame:(CADisplayLink *)sender
{
    [EAGLContext setCurrentContext:_eaglContext];
    glBindFramebuffer(GL_FRAMEBUFFER, _defaultFramebuffer);

    [self _display];
    [self _update];

    glBindRenderbuffer(GL_RENDERBUFFER, _colorRenderbuffer);
    [_eaglContext presentRenderbuffer:GL_RENDERBUFFER];
}

- (void)_display
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glUseProgram(_program);

    GLfloat modelMatrix[16];
    GLfloat rotX[16];
    GLfloat rotY[16];
    GLfloat mvp[16];

    // MV = translate * rotateX * rotateY
    mat4Translation(modelMatrix, 0.0f, 0.0f, -6.0f);
    mat4RotateX(rotX, _angle);
    mat4RotateY(rotY, _angle);
    mat4Multiply(modelMatrix, modelMatrix, rotX);
    mat4Multiply(modelMatrix, modelMatrix, rotY);

    mat4Multiply(mvp, _projectionMatrix, modelMatrix);

    glUniformMatrix4fv(_mvpUniform, 1, GL_FALSE, mvp);
    glUniformMatrix4fv(_modelViewUniform, 1, GL_FALSE, modelMatrix);

    if (_bLight == YES) {
        for (int i = 0; i < 3; i++)
        {
            glUniform3fv(_laUniform[i], 1, _lights[i].ambient);
            glUniform3fv(_ldUniform[i], 1, _lights[i].diffused);
            glUniform3fv(_lsUniform[i], 1, _lights[i].specular);
            glUniform4fv(_lightPositionUniform[i], 1, _lights[i].position);
        }
        glUniform3fv(_kaUniform, 1, _materialAmbient);
        glUniform3fv(_kdUniform, 1, _materialDiffused);
        glUniform3fv(_ksUniform, 1, _materialSpecular);
        glUniform1f(_materialShininessUniform, _materialShininess);
        glUniform1i(_lKeyPressedUniform, 1);
    } else {
        glUniform3fv(_kdUniform, 1, _materialDiffused);
        glUniform1i(_lKeyPressedUniform, 0);
    }

    glBindVertexArray(_vaoSphere);
    glDrawElements(GL_TRIANGLES, 5400, GL_UNSIGNED_SHORT, NULL);
    glBindVertexArray(0);

    glUseProgram(0);
}

- (void)_update
{
    _angle = _angle + 1.0f;

    if (_angle >= 360.0f)
    {
        _angle = _angle - 360.0f;
    }

    _lightAngle[0] += 1.0f;
    if (_lightAngle[0] >= 360.0f) _lightAngle[0] -= 360.0f;
    _lights[0].position[0] = 0.0f;
    _lights[0].position[1] = 2.0f * sinf(_lightAngle[0] * (GLfloat)M_PI / 180.0f);
    _lights[0].position[2] = 2.0f * cosf(_lightAngle[0] * (GLfloat)M_PI / 180.0f);
    _lights[0].position[3] = 1.0f;

    _lightAngle[1] += 1.0f;
    if (_lightAngle[1] >= 360.0f) _lightAngle[1] -= 360.0f;
    _lights[1].position[0] = 2.0f * cosf(_lightAngle[1] * (GLfloat)M_PI / 180.0f);
    _lights[1].position[1] = 0.0f;
    _lights[1].position[2] = 2.0f * sinf(_lightAngle[1] * (GLfloat)M_PI / 180.0f);
    _lights[1].position[3] = 1.0f;

    _lightAngle[2] += 1.0f;
    if (_lightAngle[2] >= 360.0f) _lightAngle[2] -= 360.0f;
    _lights[2].position[0] = 2.0f * cosf(_lightAngle[2] * (GLfloat)M_PI / 180.0f);
    _lights[2].position[1] = 2.0f * sinf(_lightAngle[2] * (GLfloat)M_PI / 180.0f);
    _lights[2].position[2] = 0.0f;
    _lights[2].position[3] = 1.0f;
}

- (void)startDisplayLink
{
    if (!_isAnimating)
    {
        _displayLink = [CADisplayLink displayLinkWithTarget:self
                                                   selector:@selector(_drawFrame:)];
        [_displayLink setPreferredFrameRateRange:_frameRateRange];
        [_displayLink addToRunLoop:[NSRunLoop mainRunLoop]
                           forMode:NSRunLoopCommonModes];
        _isAnimating = YES;
    }
}

- (void)stopDisplayLink
{
    if (_isAnimating)
    {
        [_displayLink invalidate];
        _displayLink = nil;
        _isAnimating = NO;
    }
}

- (void)_teardown
{
    [EAGLContext setCurrentContext:_eaglContext];

    if (_vboSphereElement)  { glDeleteBuffers(1, &_vboSphereElement);  _vboSphereElement = 0; }
    if (_vboSphereNormal)   { glDeleteBuffers(1, &_vboSphereNormal);   _vboSphereNormal = 0; }
    if (_vboSpherePosition) { glDeleteBuffers(1, &_vboSpherePosition); _vboSpherePosition = 0; }
    if (_vaoSphere)         { glDeleteVertexArrays(1, &_vaoSphere);    _vaoSphere = 0; }

    if (_program)
    {
        if (_vertexShader)   { glDetachShader(_program, _vertexShader);
                               glDeleteShader(_vertexShader);            _vertexShader = 0; }
        if (_fragmentShader) { glDetachShader(_program, _fragmentShader);
                               glDeleteShader(_fragmentShader);          _fragmentShader = 0; }
        glDeleteProgram(_program);
        _program = 0;
    }

    if (_depthRenderbuffer)  { glDeleteRenderbuffers(1, &_depthRenderbuffer);  _depthRenderbuffer = 0; }
    if (_colorRenderbuffer)  { glDeleteRenderbuffers(1, &_colorRenderbuffer);  _colorRenderbuffer = 0; }
    if (_defaultFramebuffer) { glDeleteFramebuffers(1, &_defaultFramebuffer);  _defaultFramebuffer = 0; }

    if ([EAGLContext currentContext] == _eaglContext)
        [EAGLContext setCurrentContext:nil];

    [_eaglContext release];
    _eaglContext = nil;
}

- (void)dealloc
{
    [self stopDisplayLink];
    [self _teardown];
    [super dealloc];
}

@end

