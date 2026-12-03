#import <OpenGLES/ES3/gl.h>
#import <OpenGLES/ES3/glext.h>
#import <QuartzCore/QuartzCore.h>

#import "GLESView.h"
#import <UIKit/UIGestureRecognizer.h>

enum
{
    AMC_ATTRIBUTE_POSITION = 0,
    AMC_ATTRIBUTE_NORMAL
};

typedef struct
{
    GLfloat ambient[4];
    GLfloat diffuse[4];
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

    GLuint  _vaoPyramid;
    GLuint  _vboPyramidPosition;
    GLuint  _vboPyramidNormal;

    GLint   _modelMatrixUniform;
    GLint   _viewMatrixUniform;
    GLint   _projectionMatrixUniform;
    GLint   _laUniform[2];
    GLint   _ldUniform[2];
    GLint   _lsUniform[2];
    GLint   _kaUniform;
    GLint   _kdUniform;
    GLint   _ksUniform;
    GLint   _materialShininessUniform;
    GLint   _lightPositionUniform[2];
    GLint   _lKeyPressedUniform;

    GLfloat _angle;

    Light   _lights[2];
    GLfloat _materialAmbient[4];
    GLfloat _materialDiffused[4];
    GLfloat _materialSpecular[4];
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
    static const GLchar *vsSource =
        "#version 300 es\n"
        "in vec4 aPosition;\n"
        "in vec3 aNormal;\n"
        "uniform mat4 uModelMatrix;\n"
        "uniform mat4 uViewMatrix;\n"
        "uniform mat4 uProjectionMatrix;\n"
        "uniform vec3 uLa[2];\n"
        "uniform vec3 uLd[2];\n"
        "uniform vec3 uLs[2];\n"
        "uniform vec3 uKa;\n"
        "uniform vec3 uKd;\n"
        "uniform vec3 uKs;\n"
        "uniform float uMaterialShininess;\n"
        "uniform vec4 uLightPosition[2];\n"
        "uniform int uLKeyPress;\n"
        "out vec3 outPhongAdsLight;\n"
        "void main(void) {\n"
        "    gl_Position = uProjectionMatrix * uViewMatrix * uModelMatrix * aPosition;\n"
        "    if (uLKeyPress == 1) {\n"
        "        vec4 eyeCoords = uViewMatrix * uModelMatrix * aPosition;\n"
        "        mat3 normalMatrix = mat3(uViewMatrix * uModelMatrix);\n"
        "        vec3 transformedNormal = normalize(normalMatrix * aNormal);\n"
        "        vec3 viewerVector = normalize(-eyeCoords.xyz);\n"
        "        outPhongAdsLight = vec3(0.0);\n"
        "        for (int i = 0; i < 2; i++) {\n"
        "            vec3 lightDirection = normalize(vec3(uLightPosition[i] - eyeCoords));\n"
        "            vec3 ambientLight = uLa[i] * uKa;\n"
        "            vec3 diffusedLight = uLd[i] * uKd * max(dot(lightDirection, transformedNormal), 0.0);\n"
        "            vec3 reflectionVector = reflect(-lightDirection, transformedNormal);\n"
        "            vec3 specularLight = uLs[i] * uKs * pow(max(dot(reflectionVector, viewerVector), 0.0), uMaterialShininess);\n"
        "            outPhongAdsLight += ambientLight + diffusedLight + specularLight;\n"
        "        }\n"
        "    } else {\n"
        "        outPhongAdsLight = uKd;\n"
        "    }\n"
        "}\n";

    static const GLchar *fsSource =
        "#version 300 es\n"
        "precision highp float;\n"
        "in vec3 outPhongAdsLight;\n"
        "out vec4 fragColor;\n"
        "void main(void) {\n"
        "    fragColor = vec4(outPhongAdsLight, 1.0);\n"
        "}\n";

    if ([self _compileShader:&_vertexShader source:vsSource type:GL_VERTEX_SHADER name:"Vertex"] != 0) return -1;
    if ([self _compileShader:&_fragmentShader source:fsSource type:GL_FRAGMENT_SHADER name:"Fragment"] != 0)
    {
        glDeleteShader(_vertexShader);
        _vertexShader = 0;
        return -1;
    }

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

    _modelMatrixUniform = glGetUniformLocation(_program, "uModelMatrix");
    _viewMatrixUniform = glGetUniformLocation(_program, "uViewMatrix");
    _projectionMatrixUniform = glGetUniformLocation(_program, "uProjectionMatrix");
    _laUniform[0] = glGetUniformLocation(_program, "uLa[0]");
    _ldUniform[0] = glGetUniformLocation(_program, "uLd[0]");
    _lsUniform[0] = glGetUniformLocation(_program, "uLs[0]");
    _lightPositionUniform[0] = glGetUniformLocation(_program, "uLightPosition[0]");
    _laUniform[1] = glGetUniformLocation(_program, "uLa[1]");
    _ldUniform[1] = glGetUniformLocation(_program, "uLd[1]");
    _lsUniform[1] = glGetUniformLocation(_program, "uLs[1]");
    _lightPositionUniform[1] = glGetUniformLocation(_program, "uLightPosition[1]");
    _kaUniform = glGetUniformLocation(_program, "uKa");
    _kdUniform = glGetUniformLocation(_program, "uKd");
    _ksUniform = glGetUniformLocation(_program, "uKs");
    _materialShininessUniform = glGetUniformLocation(_program, "uMaterialShininess");
    _lKeyPressedUniform = glGetUniformLocation(_program, "uLKeyPress");

    static const GLfloat pyramidVertices[] =
    {
         0.0f,  1.0f,  0.0f,  -1.0f, -1.0f,  1.0f,   1.0f, -1.0f,  1.0f,
         0.0f,  1.0f,  0.0f,   1.0f, -1.0f,  1.0f,   1.0f, -1.0f, -1.0f,
         0.0f,  1.0f,  0.0f,   1.0f, -1.0f, -1.0f,  -1.0f, -1.0f, -1.0f,
         0.0f,  1.0f,  0.0f,  -1.0f, -1.0f, -1.0f,  -1.0f, -1.0f,  1.0f
    };

    static const GLfloat pyramidNormals[] =
    {
         0.0f,  0.4472f,  0.8944f,   0.0f,  0.4472f,  0.8944f,   0.0f,  0.4472f,  0.8944f,
         0.8944f,  0.4472f,  0.0f,   0.8944f,  0.4472f,  0.0f,   0.8944f,  0.4472f,  0.0f,
         0.0f,  0.4472f, -0.8944f,   0.0f,  0.4472f, -0.8944f,   0.0f,  0.4472f, -0.8944f,
        -0.8944f,  0.4472f,  0.0f,  -0.8944f,  0.4472f,  0.0f,  -0.8944f,  0.4472f,  0.0f
    };

    glGenVertexArrays(1, &_vaoPyramid);
    glBindVertexArray(_vaoPyramid);

    glGenBuffers(1, &_vboPyramidPosition);
    glBindBuffer(GL_ARRAY_BUFFER, _vboPyramidPosition);
    glBufferData(GL_ARRAY_BUFFER, sizeof(pyramidVertices), pyramidVertices, GL_STATIC_DRAW);
    glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);

    glGenBuffers(1, &_vboPyramidNormal);
    glBindBuffer(GL_ARRAY_BUFFER, _vboPyramidNormal);
    glBufferData(GL_ARRAY_BUFFER, sizeof(pyramidNormals), pyramidNormals, GL_STATIC_DRAW);
    glVertexAttribPointer(AMC_ATTRIBUTE_NORMAL, 3, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(AMC_ATTRIBUTE_NORMAL);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    _lights[0].ambient[0] = 0.0f; _lights[0].ambient[1] = 0.0f; _lights[0].ambient[2] = 0.0f; _lights[0].ambient[3] = 1.0f;
    _lights[0].diffuse[0] = 1.0f; _lights[0].diffuse[1] = 0.0f; _lights[0].diffuse[2] = 0.0f; _lights[0].diffuse[3] = 1.0f;
    _lights[0].specular[0] = 1.0f; _lights[0].specular[1] = 0.0f; _lights[0].specular[2] = 0.0f; _lights[0].specular[3] = 1.0f;
    _lights[0].position[0] = 2.0f; _lights[0].position[1] = 1.0f; _lights[0].position[2] = 1.0f; _lights[0].position[3] = 0.0f;

    _lights[1].ambient[0] = 0.0f; _lights[1].ambient[1] = 0.0f; _lights[1].ambient[2] = 0.0f; _lights[1].ambient[3] = 1.0f;
    _lights[1].diffuse[0] = 0.0f; _lights[1].diffuse[1] = 0.0f; _lights[1].diffuse[2] = 1.0f; _lights[1].diffuse[3] = 1.0f;
    _lights[1].specular[0] = 0.0f; _lights[1].specular[1] = 0.0f; _lights[1].specular[2] = 1.0f; _lights[1].specular[3] = 1.0f;
    _lights[1].position[0] = -2.0f; _lights[1].position[1] = 1.0f; _lights[1].position[2] = 1.0f; _lights[1].position[3] = 0.0f;

    _materialAmbient[0] = 0.0f; _materialAmbient[1] = 0.0f; _materialAmbient[2] = 0.0f; _materialAmbient[3] = 1.0f;
    _materialDiffused[0] = 1.0f; _materialDiffused[1] = 1.0f; _materialDiffused[2] = 1.0f; _materialDiffused[3] = 1.0f;
    _materialSpecular[0] = 1.0f; _materialSpecular[1] = 1.0f; _materialSpecular[2] = 1.0f; _materialSpecular[3] = 1.0f;
    _materialShininess = 50.0f;
    _angle = 0.0f;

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

    GLfloat modelMatrix[16];
    GLfloat viewMatrix[16];
    GLfloat rotationMatrix[16];

    glUseProgram(_program);

    mat4Translation(modelMatrix, 0.0f, 0.0f, -4.0f);
    mat4RotateY(rotationMatrix, _angle);
    mat4Multiply(modelMatrix, modelMatrix, rotationMatrix);
    mat4Identity(viewMatrix);

    glUniformMatrix4fv(_modelMatrixUniform, 1, GL_FALSE, modelMatrix);
    glUniformMatrix4fv(_viewMatrixUniform, 1, GL_FALSE, viewMatrix);
    glUniformMatrix4fv(_projectionMatrixUniform, 1, GL_FALSE, _projectionMatrix);

    glUniform3fv(_laUniform[0], 1, _lights[0].ambient);
    glUniform3fv(_ldUniform[0], 1, _lights[0].diffuse);
    glUniform3fv(_lsUniform[0], 1, _lights[0].specular);
    glUniform4fv(_lightPositionUniform[0], 1, _lights[0].position);

    glUniform3fv(_laUniform[1], 1, _lights[1].ambient);
    glUniform3fv(_ldUniform[1], 1, _lights[1].diffuse);
    glUniform3fv(_lsUniform[1], 1, _lights[1].specular);
    glUniform4fv(_lightPositionUniform[1], 1, _lights[1].position);

    glUniform3fv(_kaUniform, 1, _materialAmbient);
    glUniform3fv(_kdUniform, 1, _materialDiffused);
    glUniform3fv(_ksUniform, 1, _materialSpecular);
    glUniform1f(_materialShininessUniform, _materialShininess);
    glUniform1i(_lKeyPressedUniform, 1);

    glBindVertexArray(_vaoPyramid);
    glDrawArrays(GL_TRIANGLES, 0, 12);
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

    if (_vboPyramidNormal)   { glDeleteBuffers(1, &_vboPyramidNormal);   _vboPyramidNormal = 0; }
    if (_vboPyramidPosition) { glDeleteBuffers(1, &_vboPyramidPosition); _vboPyramidPosition = 0; }
    if (_vaoPyramid)         { glDeleteVertexArrays(1, &_vaoPyramid);    _vaoPyramid = 0; }

    if (_program)
    {
        if (_vertexShader)   { glDetachShader(_program, _vertexShader);   glDeleteShader(_vertexShader);   _vertexShader = 0; }
        if (_fragmentShader) { glDetachShader(_program, _fragmentShader); glDeleteShader(_fragmentShader); _fragmentShader = 0; }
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
