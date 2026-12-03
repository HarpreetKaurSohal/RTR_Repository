#import <OpenGLES/ES3/gl.h>
#import <OpenGLES/ES3/glext.h>
#import <QuartzCore/QuartzCore.h>

#import "GLESView.h"
#import "Sphere.h"

enum
{
    AMC_ATTRIBUTE_POSITION = 0,
    AMC_ATTRIBUTE_TEXCOORD,
    AMC_ATTRIBUTE_NORMAL
};

static void mat4Identity(GLfloat m[16])
{
    memset(m, 0, 16 * sizeof(GLfloat));
    m[0] = m[5] = m[10] = m[15] = 1.0f;
}

static void mat4Perspective(GLfloat m[16], GLfloat fovDegrees, GLfloat aspect, GLfloat nearZ, GLfloat farZ)
{
    GLfloat fovRadians = fovDegrees * (GLfloat)M_PI / 180.0f;
    GLfloat f = 1.0f / tanf(fovRadians * 0.5f);
    GLfloat nf = 1.0f / (nearZ - farZ);

    memset(m, 0, 16 * sizeof(GLfloat));
    m[0] = f / aspect;
    m[5] = f;
    m[10] = (farZ + nearZ) * nf;
    m[11] = -1.0f;
    m[14] = (2.0f * farZ * nearZ) * nf;
}

static void mat4Translation(GLfloat m[16], GLfloat x, GLfloat y, GLfloat z)
{
    mat4Identity(m);
    m[12] = x;
    m[13] = y;
    m[14] = z;
}

static void mat4RotateX(GLfloat m[16], GLfloat angleDegrees)
{
    GLfloat radians = angleDegrees * (GLfloat)M_PI / 180.0f;
    GLfloat c = cosf(radians);
    GLfloat s = sinf(radians);

    mat4Identity(m);
    m[5] = c;
    m[6] = s;
    m[9] = -s;
    m[10] = c;
}

static void mat4RotateY(GLfloat m[16], GLfloat angleDegrees)
{
    GLfloat radians = angleDegrees * (GLfloat)M_PI / 180.0f;
    GLfloat c = cosf(radians);
    GLfloat s = sinf(radians);

    mat4Identity(m);
    m[0] = c;
    m[2] = -s;
    m[8] = s;
    m[10] = c;
}

static void mat4RotateZ(GLfloat m[16], GLfloat angleDegrees)
{
    GLfloat radians = angleDegrees * (GLfloat)M_PI / 180.0f;
    GLfloat c = cosf(radians);
    GLfloat s = sinf(radians);

    mat4Identity(m);
    m[0] = c;
    m[1] = s;
    m[4] = -s;
    m[5] = c;
}

static void mat4Multiply(GLfloat result[16], const GLfloat a[16], const GLfloat b[16])
{
    GLfloat temp[16];

    for (int col = 0; col < 4; col++)
    {
        for (int row = 0; row < 4; row++)
        {
            temp[col * 4 + row] =
                a[0 * 4 + row] * b[col * 4 + 0] +
                a[1 * 4 + row] * b[col * 4 + 1] +
                a[2 * 4 + row] * b[col * 4 + 2] +
                a[3 * 4 + row] * b[col * 4 + 3];
        }
    }

    memcpy(result, temp, 16 * sizeof(GLfloat));
}

@implementation GLESView
{
@private
    EAGLContext *_eaglContext;

    GLuint _defaultFramebuffer;
    GLuint _colorRenderbuffer;
    GLuint _depthRenderbuffer;

    GLuint _fbo;
    GLuint _fboColorTexture;
    GLuint _fboDepthRenderbuffer;
    GLint _fboWidth;
    GLint _fboHeight;

    CADisplayLink *_displayLink;
    CAFrameRateRange _frameRateRange;
    BOOL _isAnimating;

    GLuint _cubeProgram;
    GLuint _cubeVertexShader;
    GLuint _cubeFragmentShader;
    GLuint _vaoCube;
    GLuint _vboCubePosition;
    GLuint _vboCubeTexcoord;
    GLint _cubeMVPUniform;
    GLint _cubeTextureSamplerUniform;

    GLuint _sphereProgram;
    GLuint _sphereVertexShader;
    GLuint _sphereFragmentShader;
    GLuint _vaoSphere;
    GLuint _vboSpherePosition;
    GLuint _vboSphereNormal;
    GLuint _vboSphereElement;
    GLint _sphereModelUniform;
    GLint _sphereViewUniform;
    GLint _sphereProjectionUniform;
    GLint _sphereLaUniform;
    GLint _sphereLdUniform;
    GLint _sphereLsUniform;
    GLint _sphereKaUniform;
    GLint _sphereKdUniform;
    GLint _sphereKsUniform;
    GLint _sphereMaterialShininessUniform;
    GLint _sphereLightPositionUniform;
    GLint _sphereLKeyPressedUniform;

    GLfloat _screenProjectionMatrix[16];
    GLfloat _fboProjectionMatrix[16];
    GLfloat _cubeAngle;

    BOOL _bLight;
    GLfloat _lightAmbient[4];
    GLfloat _lightDiffused[4];
    GLfloat _lightSpecular[4];
    GLfloat _lightPosition[4];
    GLfloat _materialAmbient[4];
    GLfloat _materialDiffused[4];
    GLfloat _materialSpecular[4];
    GLfloat _materialShininess;

    GLsizei _sphereElementCount;
}

+ (Class)layerClass
{
    return [CAEAGLLayer class];
}

- (instancetype)initWithFrame:(CGRect)frame
{
    self = [super initWithFrame:frame];
    if (self)
    {
        [self _setupLayer];
    }
    return self;
}

- (instancetype)initWithCoder:(NSCoder *)coder
{
    self = [super initWithCoder:coder];
    if (self)
    {
        [self _setupLayer];
    }
    return self;
}

- (void)_setupLayer
{
    CAEAGLLayer *layer = (CAEAGLLayer *)self.layer;
    layer.opaque = YES;
    layer.drawableProperties = @{
        kEAGLDrawablePropertyRetainedBacking : @NO,
        kEAGLDrawablePropertyColorFormat : kEAGLColorFormatRGBA8
    };

    self.backgroundColor = [UIColor blackColor];

    _eaglContext = [[EAGLContext alloc] initWithAPI:kEAGLRenderingAPIOpenGLES3];
    if (!_eaglContext)
    {
        NSLog(@"[GLESView] Failed to create OpenGL ES 3 context.");
        return;
    }

    [EAGLContext setCurrentContext:_eaglContext];

    glGenFramebuffers(1, &_defaultFramebuffer);
    glBindFramebuffer(GL_FRAMEBUFFER, _defaultFramebuffer);

    glGenRenderbuffers(1, &_colorRenderbuffer);
    glBindRenderbuffer(GL_RENDERBUFFER, _colorRenderbuffer);
    [_eaglContext renderbufferStorage:GL_RENDERBUFFER fromDrawable:layer];
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, _colorRenderbuffer);

    GLint width = 0;
    GLint height = 0;
    glGetRenderbufferParameteriv(GL_RENDERBUFFER, GL_RENDERBUFFER_WIDTH, &width);
    glGetRenderbufferParameteriv(GL_RENDERBUFFER, GL_RENDERBUFFER_HEIGHT, &height);

    glGenRenderbuffers(1, &_depthRenderbuffer);
    glBindRenderbuffer(GL_RENDERBUFFER, _depthRenderbuffer);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT16, width, height);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, _depthRenderbuffer);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
    {
        NSLog(@"[GLESView] Default framebuffer incomplete.");
        [self _teardown];
        return;
    }

    _frameRateRange = (CAFrameRateRange){ .minimum = 30, .maximum = 60, .preferred = 60 };
    _isAnimating = NO;

    if ([self _initialize] != 0)
    {
        NSLog(@"[GLESView] GL initialisation failed.");
        [self _teardown];
        return;
    }

    [self _resizeWithWidth:width height:height];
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

- (int)_compileShader:(GLuint *)shader source:(const GLchar *)source type:(GLenum)type name:(const char *)name
{
    *shader = glCreateShader(type);
    glShaderSource(*shader, 1, &source, NULL);
    glCompileShader(*shader);

    GLint status = 0;
    glGetShaderiv(*shader, GL_COMPILE_STATUS, &status);
    if (status == GL_FALSE)
    {
        GLint logLength = 0;
        glGetShaderiv(*shader, GL_INFO_LOG_LENGTH, &logLength);
        if (logLength > 0)
        {
            GLchar *log = (GLchar *)malloc((size_t)logLength);
            if (log)
            {
                glGetShaderInfoLog(*shader, logLength, NULL, log);
                NSLog(@"[GLESView] %s shader compile error:\n%s", name, log);
                free(log);
            }
        }
        glDeleteShader(*shader);
        *shader = 0;
        return -1;
    }

    return 0;
}

- (int)_linkProgram:(GLuint)program name:(const char *)name
{
    glLinkProgram(program);

    GLint status = 0;
    glGetProgramiv(program, GL_LINK_STATUS, &status);
    if (status == GL_FALSE)
    {
        GLint logLength = 0;
        glGetProgramiv(program, GL_INFO_LOG_LENGTH, &logLength);
        if (logLength > 0)
        {
            GLchar *log = (GLchar *)malloc((size_t)logLength);
            if (log)
            {
                glGetProgramInfoLog(program, logLength, NULL, log);
                NSLog(@"[GLESView] %s program link error:\n%s", name, log);
                free(log);
            }
        }
        return -1;
    }

    return 0;
}

- (int)_initializeCubeResources
{
    static const GLchar *cubeVS =
        "#version 300 es\n"
        "in vec4 aPosition;\n"
        "in vec2 aTexCoord;\n"
        "uniform mat4 uMVPMatrix;\n"
        "out vec2 out_texcoord;\n"
        "void main(void)\n"
        "{\n"
        "    gl_Position = uMVPMatrix * aPosition;\n"
        "    out_texcoord = aTexCoord;\n"
        "}\n";

    static const GLchar *cubeFS =
        "#version 300 es\n"
        "precision highp float;\n"
        "in vec2 out_texcoord;\n"
        "uniform sampler2D uTexture0;\n"
        "out vec4 fragColor;\n"
        "void main(void)\n"
        "{\n"
        "    fragColor = texture(uTexture0, out_texcoord);\n"
        "}\n";

    if ([self _compileShader:&_cubeVertexShader source:cubeVS type:GL_VERTEX_SHADER name:"Cube vertex"] != 0) return -1;
    if ([self _compileShader:&_cubeFragmentShader source:cubeFS type:GL_FRAGMENT_SHADER name:"Cube fragment"] != 0) return -1;

    _cubeProgram = glCreateProgram();
    glAttachShader(_cubeProgram, _cubeVertexShader);
    glAttachShader(_cubeProgram, _cubeFragmentShader);
    glBindAttribLocation(_cubeProgram, AMC_ATTRIBUTE_POSITION, "aPosition");
    glBindAttribLocation(_cubeProgram, AMC_ATTRIBUTE_TEXCOORD, "aTexCoord");

    if ([self _linkProgram:_cubeProgram name:"Cube"] != 0) return -1;

    _cubeMVPUniform = glGetUniformLocation(_cubeProgram, "uMVPMatrix");
    _cubeTextureSamplerUniform = glGetUniformLocation(_cubeProgram, "uTexture0");

    const GLfloat cubePosition[] =
    {
         1.0f,  1.0f,  1.0f,  -1.0f,  1.0f,  1.0f,  -1.0f, -1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,  -1.0f, -1.0f,  1.0f,   1.0f, -1.0f,  1.0f,

         1.0f,  1.0f, -1.0f,   1.0f,  1.0f,  1.0f,   1.0f, -1.0f,  1.0f,
         1.0f,  1.0f, -1.0f,   1.0f, -1.0f,  1.0f,   1.0f, -1.0f, -1.0f,

        -1.0f,  1.0f, -1.0f,   1.0f,  1.0f, -1.0f,   1.0f, -1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,   1.0f, -1.0f, -1.0f,  -1.0f, -1.0f, -1.0f,

        -1.0f,  1.0f,  1.0f,  -1.0f,  1.0f, -1.0f,  -1.0f, -1.0f, -1.0f,
        -1.0f,  1.0f,  1.0f,  -1.0f, -1.0f, -1.0f,  -1.0f, -1.0f,  1.0f,

         1.0f,  1.0f, -1.0f,  -1.0f,  1.0f, -1.0f,  -1.0f,  1.0f,  1.0f,
         1.0f,  1.0f, -1.0f,  -1.0f,  1.0f,  1.0f,   1.0f,  1.0f,  1.0f,

         1.0f, -1.0f,  1.0f,  -1.0f, -1.0f,  1.0f,  -1.0f, -1.0f, -1.0f,
         1.0f, -1.0f,  1.0f,  -1.0f, -1.0f, -1.0f,   1.0f, -1.0f, -1.0f
    };

    const GLfloat cubeTexcoord[] =
    {
        1.0f, 1.0f,  0.0f, 1.0f,  0.0f, 0.0f,  1.0f, 1.0f,  0.0f, 0.0f,  1.0f, 0.0f,
        1.0f, 1.0f,  0.0f, 1.0f,  0.0f, 0.0f,  1.0f, 1.0f,  0.0f, 0.0f,  1.0f, 0.0f,
        1.0f, 1.0f,  0.0f, 1.0f,  0.0f, 0.0f,  1.0f, 1.0f,  0.0f, 0.0f,  1.0f, 0.0f,
        1.0f, 1.0f,  0.0f, 1.0f,  0.0f, 0.0f,  1.0f, 1.0f,  0.0f, 0.0f,  1.0f, 0.0f,
        1.0f, 1.0f,  0.0f, 1.0f,  0.0f, 0.0f,  1.0f, 1.0f,  0.0f, 0.0f,  1.0f, 0.0f,
        1.0f, 1.0f,  0.0f, 1.0f,  0.0f, 0.0f,  1.0f, 1.0f,  0.0f, 0.0f,  1.0f, 0.0f
    };

    glGenVertexArrays(1, &_vaoCube);
    glBindVertexArray(_vaoCube);

    glGenBuffers(1, &_vboCubePosition);
    glBindBuffer(GL_ARRAY_BUFFER, _vboCubePosition);
    glBufferData(GL_ARRAY_BUFFER, sizeof(cubePosition), cubePosition, GL_STATIC_DRAW);
    glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);

    glGenBuffers(1, &_vboCubeTexcoord);
    glBindBuffer(GL_ARRAY_BUFFER, _vboCubeTexcoord);
    glBufferData(GL_ARRAY_BUFFER, sizeof(cubeTexcoord), cubeTexcoord, GL_STATIC_DRAW);
    glVertexAttribPointer(AMC_ATTRIBUTE_TEXCOORD, 2, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(AMC_ATTRIBUTE_TEXCOORD);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    return 0;
}

- (int)_initializeSphereResources
{
    static const GLchar *sphereVS =
        "#version 300 es\n"
        "in vec4 aPosition;\n"
        "in vec3 aNormal;\n"
        "uniform mat4 uModelMatrix;\n"
        "uniform mat4 uViewMatrix;\n"
        "uniform mat4 uProjectionMatrix;\n"
        "uniform vec4 uLightPosition;\n"
        "uniform int uLKeyPress;\n"
        "out vec3 out_transformedNormals;\n"
        "out vec3 out_lightDirection;\n"
        "out vec3 out_viewerVector;\n"
        "void main(void)\n"
        "{\n"
        "    if (uLKeyPress == 1)\n"
        "    {\n"
        "        vec4 eyeCoordinates = uViewMatrix * uModelMatrix * aPosition;\n"
        "        mat3 normalMatrix = mat3(uViewMatrix * uModelMatrix);\n"
        "        out_transformedNormals = normalMatrix * aNormal;\n"
        "        out_lightDirection = vec3(uLightPosition - eyeCoordinates);\n"
        "        out_viewerVector = -eyeCoordinates.xyz;\n"
        "    }\n"
        "    gl_Position = uProjectionMatrix * uViewMatrix * uModelMatrix * aPosition;\n"
        "}\n";

    static const GLchar *sphereFS =
        "#version 300 es\n"
        "precision highp float;\n"
        "precision highp int;\n"
        "in vec3 out_transformedNormals;\n"
        "in vec3 out_lightDirection;\n"
        "in vec3 out_viewerVector;\n"
        "uniform vec3 uLa;\n"
        "uniform vec3 uLd;\n"
        "uniform vec3 uLs;\n"
        "uniform vec3 uKa;\n"
        "uniform vec3 uKd;\n"
        "uniform vec3 uKs;\n"
        "uniform float uMaterialShininess;\n"
        "uniform int uLKeyPress;\n"
        "out vec4 fragColor;\n"
        "void main(void)\n"
        "{\n"
        "    vec3 phongLight;\n"
        "    if (uLKeyPress == 1)\n"
        "    {\n"
        "        vec3 n = normalize(out_transformedNormals);\n"
        "        vec3 l = normalize(out_lightDirection);\n"
        "        vec3 v = normalize(out_viewerVector);\n"
        "        vec3 ambient = uLa * uKa;\n"
        "        vec3 diffuse = uLd * uKd * max(dot(l, n), 0.0);\n"
        "        vec3 reflectionVector = reflect(-l, n);\n"
        "        vec3 specular = uLs * uKs * pow(max(dot(reflectionVector, v), 0.0), uMaterialShininess);\n"
        "        phongLight = ambient + diffuse + specular;\n"
        "    }\n"
        "    else\n"
        "    {\n"
        "        phongLight = uKd;\n"
        "    }\n"
        "    fragColor = vec4(phongLight, 1.0);\n"
        "}\n";

    if ([self _compileShader:&_sphereVertexShader source:sphereVS type:GL_VERTEX_SHADER name:"Sphere vertex"] != 0) return -1;
    if ([self _compileShader:&_sphereFragmentShader source:sphereFS type:GL_FRAGMENT_SHADER name:"Sphere fragment"] != 0) return -1;

    _sphereProgram = glCreateProgram();
    glAttachShader(_sphereProgram, _sphereVertexShader);
    glAttachShader(_sphereProgram, _sphereFragmentShader);
    glBindAttribLocation(_sphereProgram, AMC_ATTRIBUTE_POSITION, "aPosition");
    glBindAttribLocation(_sphereProgram, AMC_ATTRIBUTE_NORMAL, "aNormal");

    if ([self _linkProgram:_sphereProgram name:"Sphere"] != 0) return -1;

    _sphereModelUniform = glGetUniformLocation(_sphereProgram, "uModelMatrix");
    _sphereViewUniform = glGetUniformLocation(_sphereProgram, "uViewMatrix");
    _sphereProjectionUniform = glGetUniformLocation(_sphereProgram, "uProjectionMatrix");
    _sphereLaUniform = glGetUniformLocation(_sphereProgram, "uLa");
    _sphereLdUniform = glGetUniformLocation(_sphereProgram, "uLd");
    _sphereLsUniform = glGetUniformLocation(_sphereProgram, "uLs");
    _sphereKaUniform = glGetUniformLocation(_sphereProgram, "uKa");
    _sphereKdUniform = glGetUniformLocation(_sphereProgram, "uKd");
    _sphereKsUniform = glGetUniformLocation(_sphereProgram, "uKs");
    _sphereMaterialShininessUniform = glGetUniformLocation(_sphereProgram, "uMaterialShininess");
    _sphereLightPositionUniform = glGetUniformLocation(_sphereProgram, "uLightPosition");
    _sphereLKeyPressedUniform = glGetUniformLocation(_sphereProgram, "uLKeyPress");

    GLfloat spherePosition[2883];
    GLfloat sphereNormal[2883];
    GLfloat sphereTexcoord[1922];
    unsigned short sphereElement[5400];

    getSphereVertexData(spherePosition, sphereNormal, sphereTexcoord, sphereElement);
    _sphereElementCount = (GLsizei)getNumberOfSphereElements();

    glGenVertexArrays(1, &_vaoSphere);
    glBindVertexArray(_vaoSphere);

    glGenBuffers(1, &_vboSpherePosition);
    glBindBuffer(GL_ARRAY_BUFFER, _vboSpherePosition);
    glBufferData(GL_ARRAY_BUFFER, sizeof(spherePosition), spherePosition, GL_STATIC_DRAW);
    glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);

    glGenBuffers(1, &_vboSphereNormal);
    glBindBuffer(GL_ARRAY_BUFFER, _vboSphereNormal);
    glBufferData(GL_ARRAY_BUFFER, sizeof(sphereNormal), sphereNormal, GL_STATIC_DRAW);
    glVertexAttribPointer(AMC_ATTRIBUTE_NORMAL, 3, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(AMC_ATTRIBUTE_NORMAL);

    glGenBuffers(1, &_vboSphereElement);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, _vboSphereElement);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(sphereElement), sphereElement, GL_STATIC_DRAW);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    return 0;
}

- (int)_createFBOWithWidth:(GLint)width height:(GLint)height
{
    GLint maxRenderbufferSize = 0;
    glGetIntegerv(GL_MAX_RENDERBUFFER_SIZE, &maxRenderbufferSize);
    if (width > maxRenderbufferSize || height > maxRenderbufferSize)
    {
        NSLog(@"[GLESView] FBO size exceeds GL_MAX_RENDERBUFFER_SIZE.");
        return -1;
    }

    _fboWidth = width;
    _fboHeight = height;

    glGenFramebuffers(1, &_fbo);
    glBindFramebuffer(GL_FRAMEBUFFER, _fbo);

    glGenTextures(1, &_fboColorTexture);
    glBindTexture(GL_TEXTURE_2D, _fboColorTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, _fboColorTexture, 0);

    glGenRenderbuffers(1, &_fboDepthRenderbuffer);
    glBindRenderbuffer(GL_RENDERBUFFER, _fboDepthRenderbuffer);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT16, width, height);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, _fboDepthRenderbuffer);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
    {
        NSLog(@"[GLESView] Offscreen framebuffer incomplete.");
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        return -1;
    }

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    mat4Perspective(_fboProjectionMatrix, 45.0f, (GLfloat)width / (GLfloat)height, 0.1f, 100.0f);
    return 0;
}

- (int)_initialize
{
    _cubeAngle = 0.0f;
    _bLight = YES;

    _lightAmbient[0] = 0.1f; _lightAmbient[1] = 0.1f; _lightAmbient[2] = 0.1f; _lightAmbient[3] = 1.0f;
    _lightDiffused[0] = 1.0f; _lightDiffused[1] = 1.0f; _lightDiffused[2] = 1.0f; _lightDiffused[3] = 1.0f;
    _lightSpecular[0] = 1.0f; _lightSpecular[1] = 1.0f; _lightSpecular[2] = 1.0f; _lightSpecular[3] = 1.0f;
    _lightPosition[0] = 100.0f; _lightPosition[1] = 100.0f; _lightPosition[2] = 100.0f; _lightPosition[3] = 1.0f;

    _materialAmbient[0] = 0.0f; _materialAmbient[1] = 0.0f; _materialAmbient[2] = 0.0f; _materialAmbient[3] = 1.0f;
    _materialDiffused[0] = 0.5f; _materialDiffused[1] = 0.2f; _materialDiffused[2] = 0.7f; _materialDiffused[3] = 1.0f;
    _materialSpecular[0] = 0.7f; _materialSpecular[1] = 0.7f; _materialSpecular[2] = 0.7f; _materialSpecular[3] = 1.0f;
    _materialShininess = 128.0f;

    if ([self _initializeCubeResources] != 0) return -1;
    if ([self _initializeSphereResources] != 0) return -1;
    if ([self _createFBOWithWidth:512 height:512] != 0) return -1;

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glClearDepthf(1.0f);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    mat4Identity(_screenProjectionMatrix);
    return 0;
}

- (void)layoutSubviews
{
    [EAGLContext setCurrentContext:_eaglContext];

    glBindFramebuffer(GL_FRAMEBUFFER, _defaultFramebuffer);

    if (_depthRenderbuffer)
    {
        glDeleteRenderbuffers(1, &_depthRenderbuffer);
        _depthRenderbuffer = 0;
    }

    glBindRenderbuffer(GL_RENDERBUFFER, _colorRenderbuffer);
    [_eaglContext renderbufferStorage:GL_RENDERBUFFER fromDrawable:(CAEAGLLayer *)self.layer];

    GLint width = 0;
    GLint height = 0;
    glGetRenderbufferParameteriv(GL_RENDERBUFFER, GL_RENDERBUFFER_WIDTH, &width);
    glGetRenderbufferParameteriv(GL_RENDERBUFFER, GL_RENDERBUFFER_HEIGHT, &height);

    glGenRenderbuffers(1, &_depthRenderbuffer);
    glBindRenderbuffer(GL_RENDERBUFFER, _depthRenderbuffer);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT16, width, height);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, _depthRenderbuffer);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
    {
        NSLog(@"[GLESView] Framebuffer incomplete after resize.");
        return;
    }

    [self _resizeWithWidth:width height:height];
    [self _drawFrame:nil];
}

- (void)_resizeWithWidth:(int)width height:(int)height
{
    if (height <= 0) height = 1;
    glViewport(0, 0, (GLsizei)width, (GLsizei)height);
    mat4Perspective(_screenProjectionMatrix, 45.0f, (GLfloat)width / (GLfloat)height, 0.1f, 100.0f);
}

- (void)_renderSphereIntoFBO
{
    glBindFramebuffer(GL_FRAMEBUFFER, _fbo);
    glViewport(0, 0, _fboWidth, _fboHeight);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glUseProgram(_sphereProgram);

    GLfloat modelMatrix[16];
    GLfloat viewMatrix[16];

    mat4Translation(modelMatrix, 0.0f, 0.0f, -3.0f);
    mat4Identity(viewMatrix);

    glUniformMatrix4fv(_sphereModelUniform, 1, GL_FALSE, modelMatrix);
    glUniformMatrix4fv(_sphereViewUniform, 1, GL_FALSE, viewMatrix);
    glUniformMatrix4fv(_sphereProjectionUniform, 1, GL_FALSE, _fboProjectionMatrix);

    if (_bLight)
    {
        glUniform3fv(_sphereLaUniform, 1, _lightAmbient);
        glUniform3fv(_sphereLdUniform, 1, _lightDiffused);
        glUniform3fv(_sphereLsUniform, 1, _lightSpecular);
        glUniform3fv(_sphereKaUniform, 1, _materialAmbient);
        glUniform3fv(_sphereKdUniform, 1, _materialDiffused);
        glUniform3fv(_sphereKsUniform, 1, _materialSpecular);
        glUniform1f(_sphereMaterialShininessUniform, _materialShininess);
        glUniform4fv(_sphereLightPositionUniform, 1, _lightPosition);
        glUniform1i(_sphereLKeyPressedUniform, 1);
    }
    else
    {
        glUniform3fv(_sphereKdUniform, 1, _materialDiffused);
        glUniform1i(_sphereLKeyPressedUniform, 0);
    }

    glBindVertexArray(_vaoSphere);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, _vboSphereElement);
    glDrawElements(GL_TRIANGLES, _sphereElementCount, GL_UNSIGNED_SHORT, NULL);
    glBindVertexArray(0);

    glUseProgram(0);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

- (void)_renderCubeToScreen
{
    glBindFramebuffer(GL_FRAMEBUFFER, _defaultFramebuffer);

    CGFloat scale = self.contentScaleFactor;
    GLsizei width = (GLsizei)lrintf(self.bounds.size.width * scale);
    GLsizei height = (GLsizei)lrintf(self.bounds.size.height * scale);
    glViewport(0, 0, width, height);
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glUseProgram(_cubeProgram);

    GLfloat translationMatrix[16];
    GLfloat rotationX[16];
    GLfloat rotationY[16];
    GLfloat rotationZ[16];
    GLfloat rotationXY[16];
    GLfloat rotationXYZ[16];
    GLfloat modelMatrix[16];
    GLfloat mvpMatrix[16];

    mat4Translation(translationMatrix, 0.0f, 0.0f, -6.0f);
    mat4RotateX(rotationX, _cubeAngle);
    mat4RotateY(rotationY, _cubeAngle);
    mat4RotateZ(rotationZ, _cubeAngle);
    mat4Multiply(rotationXY, rotationX, rotationY);
    mat4Multiply(rotationXYZ, rotationXY, rotationZ);
    mat4Multiply(modelMatrix, translationMatrix, rotationXYZ);
    mat4Multiply(mvpMatrix, _screenProjectionMatrix, modelMatrix);

    glUniformMatrix4fv(_cubeMVPUniform, 1, GL_FALSE, mvpMatrix);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, _fboColorTexture);
    glUniform1i(_cubeTextureSamplerUniform, 0);

    glBindVertexArray(_vaoCube);
    glDrawArrays(GL_TRIANGLES, 0, 36);
    glBindVertexArray(0);

    glBindTexture(GL_TEXTURE_2D, 0);
    glUseProgram(0);
}

- (void)_drawFrame:(CADisplayLink *)sender
{
    [EAGLContext setCurrentContext:_eaglContext];

    [self _renderSphereIntoFBO];
    [self _renderCubeToScreen];
    [self _update];

    glBindRenderbuffer(GL_RENDERBUFFER, _colorRenderbuffer);
    [_eaglContext presentRenderbuffer:GL_RENDERBUFFER];
}

- (void)_update
{
    _cubeAngle += 1.0f;
    if (_cubeAngle >= 360.0f)
    {
        _cubeAngle -= 360.0f;
    }
}

- (void)startDisplayLink
{
    if (!_isAnimating)
    {
        _displayLink = [CADisplayLink displayLinkWithTarget:self selector:@selector(_drawFrame:)];
        [_displayLink setPreferredFrameRateRange:_frameRateRange];
        [_displayLink addToRunLoop:[NSRunLoop mainRunLoop] forMode:NSRunLoopCommonModes];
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

    if (_vboSphereElement) { glDeleteBuffers(1, &_vboSphereElement); _vboSphereElement = 0; }
    if (_vboSphereNormal) { glDeleteBuffers(1, &_vboSphereNormal); _vboSphereNormal = 0; }
    if (_vboSpherePosition) { glDeleteBuffers(1, &_vboSpherePosition); _vboSpherePosition = 0; }
    if (_vaoSphere) { glDeleteVertexArrays(1, &_vaoSphere); _vaoSphere = 0; }

    if (_vboCubeTexcoord) { glDeleteBuffers(1, &_vboCubeTexcoord); _vboCubeTexcoord = 0; }
    if (_vboCubePosition) { glDeleteBuffers(1, &_vboCubePosition); _vboCubePosition = 0; }
    if (_vaoCube) { glDeleteVertexArrays(1, &_vaoCube); _vaoCube = 0; }

    if (_fboDepthRenderbuffer) { glDeleteRenderbuffers(1, &_fboDepthRenderbuffer); _fboDepthRenderbuffer = 0; }
    if (_fboColorTexture) { glDeleteTextures(1, &_fboColorTexture); _fboColorTexture = 0; }
    if (_fbo) { glDeleteFramebuffers(1, &_fbo); _fbo = 0; }

    if (_sphereProgram)
    {
        if (_sphereVertexShader) { glDetachShader(_sphereProgram, _sphereVertexShader); glDeleteShader(_sphereVertexShader); _sphereVertexShader = 0; }
        if (_sphereFragmentShader) { glDetachShader(_sphereProgram, _sphereFragmentShader); glDeleteShader(_sphereFragmentShader); _sphereFragmentShader = 0; }
        glDeleteProgram(_sphereProgram);
        _sphereProgram = 0;
    }

    if (_cubeProgram)
    {
        if (_cubeVertexShader) { glDetachShader(_cubeProgram, _cubeVertexShader); glDeleteShader(_cubeVertexShader); _cubeVertexShader = 0; }
        if (_cubeFragmentShader) { glDetachShader(_cubeProgram, _cubeFragmentShader); glDeleteShader(_cubeFragmentShader); _cubeFragmentShader = 0; }
        glDeleteProgram(_cubeProgram);
        _cubeProgram = 0;
    }

    if (_depthRenderbuffer) { glDeleteRenderbuffers(1, &_depthRenderbuffer); _depthRenderbuffer = 0; }
    if (_colorRenderbuffer) { glDeleteRenderbuffers(1, &_colorRenderbuffer); _colorRenderbuffer = 0; }
    if (_defaultFramebuffer) { glDeleteFramebuffers(1, &_defaultFramebuffer); _defaultFramebuffer = 0; }

    if ([EAGLContext currentContext] == _eaglContext)
    {
        [EAGLContext setCurrentContext:nil];
    }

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
