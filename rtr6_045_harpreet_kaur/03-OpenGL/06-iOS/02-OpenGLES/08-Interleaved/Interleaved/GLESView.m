#import <OpenGLES/ES3/gl.h>
#import <OpenGLES/ES3/glext.h>
#import <QuartzCore/QuartzCore.h>

#import "GLESView.h"

enum
{
    AMC_ATTRIBUTE_POSITION = 0,
    AMC_ATTRIBUTE_COLOR,
    AMC_ATTRIBUTE_NORMAL,
    AMC_ATTRIBUTE_TEXCOORD
};

static void mat4Identity(GLfloat matrix[16])
{
    memset(matrix, 0, 16 * sizeof(GLfloat));
    matrix[0] = 1.0f;
    matrix[5] = 1.0f;
    matrix[10] = 1.0f;
    matrix[15] = 1.0f;
}

static void mat4Perspective(GLfloat matrix[16], GLfloat fovDegrees, GLfloat aspect, GLfloat nearZ, GLfloat farZ)
{
    GLfloat fovRadians = fovDegrees * (GLfloat)M_PI / 180.0f;
    GLfloat f = 1.0f / tanf(fovRadians * 0.5f);
    GLfloat nf = 1.0f / (nearZ - farZ);

    memset(matrix, 0, 16 * sizeof(GLfloat));
    matrix[0] = f / aspect;
    matrix[5] = f;
    matrix[10] = (farZ + nearZ) * nf;
    matrix[11] = -1.0f;
    matrix[14] = (2.0f * farZ * nearZ) * nf;
}

static void mat4Translation(GLfloat matrix[16], GLfloat x, GLfloat y, GLfloat z)
{
    mat4Identity(matrix);
    matrix[12] = x;
    matrix[13] = y;
    matrix[14] = z;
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

    CADisplayLink *_displayLink;
    CAFrameRateRange _frameRateRange;
    BOOL _isAnimating;

    GLuint _vertexShader;
    GLuint _fragmentShader;
    GLuint _shaderProgram;

    GLuint _vao;
    GLuint _vbo;

    GLint _mvpUniform;

    GLfloat _projectionMatrix[16];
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
        NSLog(@"[GLESView] Framebuffer incomplete.");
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

- (int)_initialize
{
    static const GLchar *vertexShaderSource =
        "#version 300 es\n"
        "in vec4 vPosition;\n"
        "in vec4 vColor;\n"
        "in vec3 vNormal;\n"
        "in vec2 vTexCoord;\n"
        "uniform mat4 u_mvp_matrix;\n"
        "out vec4 out_color;\n"
        "void main(void)\n"
        "{\n"
        "    gl_Position = u_mvp_matrix * vPosition;\n"
        "    out_color = vColor;\n"
        "}\n";

    static const GLchar *fragmentShaderSource =
        "#version 300 es\n"
        "precision highp float;\n"
        "in vec4 out_color;\n"
        "out vec4 fragColor;\n"
        "void main(void)\n"
        "{\n"
        "    fragColor = out_color;\n"
        "}\n";

    if ([self _compileShader:&_vertexShader source:vertexShaderSource type:GL_VERTEX_SHADER name:"Vertex"] != 0) return -1;
    if ([self _compileShader:&_fragmentShader source:fragmentShaderSource type:GL_FRAGMENT_SHADER name:"Fragment"] != 0) return -1;

    _shaderProgram = glCreateProgram();
    glAttachShader(_shaderProgram, _vertexShader);
    glAttachShader(_shaderProgram, _fragmentShader);
    glBindAttribLocation(_shaderProgram, AMC_ATTRIBUTE_POSITION, "vPosition");
    glBindAttribLocation(_shaderProgram, AMC_ATTRIBUTE_COLOR, "vColor");
    glBindAttribLocation(_shaderProgram, AMC_ATTRIBUTE_NORMAL, "vNormal");
    glBindAttribLocation(_shaderProgram, AMC_ATTRIBUTE_TEXCOORD, "vTexCoord");
    glLinkProgram(_shaderProgram);

    GLint status = 0;
    glGetProgramiv(_shaderProgram, GL_LINK_STATUS, &status);
    if (status == GL_FALSE)
    {
        GLint logLength = 0;
        glGetProgramiv(_shaderProgram, GL_INFO_LOG_LENGTH, &logLength);
        if (logLength > 0)
        {
            GLchar *log = (GLchar *)malloc((size_t)logLength);
            if (log)
            {
                glGetProgramInfoLog(_shaderProgram, logLength, NULL, log);
                NSLog(@"[GLESView] Program link error:\n%s", log);
                free(log);
            }
        }
        return -1;
    }

    _mvpUniform = glGetUniformLocation(_shaderProgram, "u_mvp_matrix");

    const GLfloat trianglePCNT[] =
    {
         0.0f,  1.0f, 0.0f,   1.0f, 0.0f, 0.0f,   0.0f, 0.0f, 1.0f,   0.5f, 1.0f,
        -1.0f, -1.0f, 0.0f,   0.0f, 1.0f, 0.0f,   0.0f, 0.0f, 1.0f,   0.0f, 0.0f,
         1.0f, -1.0f, 0.0f,   0.0f, 0.0f, 1.0f,   0.0f, 0.0f, 1.0f,   1.0f, 0.0f
    };

    glGenVertexArrays(1, &_vao);
    glBindVertexArray(_vao);

    glGenBuffers(1, &_vbo);
    glBindBuffer(GL_ARRAY_BUFFER, _vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(trianglePCNT), trianglePCNT, GL_STATIC_DRAW);

    GLsizei stride = 11 * sizeof(GLfloat);
    glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, stride, (const void *)(0 * sizeof(GLfloat)));
    glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);

    glVertexAttribPointer(AMC_ATTRIBUTE_COLOR, 3, GL_FLOAT, GL_FALSE, stride, (const void *)(3 * sizeof(GLfloat)));
    glEnableVertexAttribArray(AMC_ATTRIBUTE_COLOR);

    glVertexAttribPointer(AMC_ATTRIBUTE_NORMAL, 3, GL_FLOAT, GL_FALSE, stride, (const void *)(6 * sizeof(GLfloat)));
    glEnableVertexAttribArray(AMC_ATTRIBUTE_NORMAL);

    glVertexAttribPointer(AMC_ATTRIBUTE_TEXCOORD, 2, GL_FLOAT, GL_FALSE, stride, (const void *)(9 * sizeof(GLfloat)));
    glEnableVertexAttribArray(AMC_ATTRIBUTE_TEXCOORD);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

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
    if (height <= 0)
    {
        height = 1;
    }

    glViewport(0, 0, (GLsizei)width, (GLsizei)height);
    mat4Perspective(_projectionMatrix, 45.0f, (GLfloat)width / (GLfloat)height, 0.1f, 100.0f);
}

- (void)_drawFrame:(CADisplayLink *)sender
{
    [EAGLContext setCurrentContext:_eaglContext];
    glBindFramebuffer(GL_FRAMEBUFFER, _defaultFramebuffer);

    [self _display];

    glBindRenderbuffer(GL_RENDERBUFFER, _colorRenderbuffer);
    [_eaglContext presentRenderbuffer:GL_RENDERBUFFER];
}

- (void)_display
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glUseProgram(_shaderProgram);

    GLfloat modelViewMatrix[16];
    GLfloat modelViewProjectionMatrix[16];

    mat4Translation(modelViewMatrix, 0.0f, 0.0f, -6.0f);
    mat4Multiply(modelViewProjectionMatrix, _projectionMatrix, modelViewMatrix);

    glUniformMatrix4fv(_mvpUniform, 1, GL_FALSE, modelViewProjectionMatrix);

    glBindVertexArray(_vao);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glBindVertexArray(0);

    glUseProgram(0);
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

    if (_vbo)
    {
        glDeleteBuffers(1, &_vbo);
        _vbo = 0;
    }

    if (_vao)
    {
        glDeleteVertexArrays(1, &_vao);
        _vao = 0;
    }

    if (_shaderProgram)
    {
        if (_vertexShader)
        {
            glDetachShader(_shaderProgram, _vertexShader);
            glDeleteShader(_vertexShader);
            _vertexShader = 0;
        }

        if (_fragmentShader)
        {
            glDetachShader(_shaderProgram, _fragmentShader);
            glDeleteShader(_fragmentShader);
            _fragmentShader = 0;
        }

        glDeleteProgram(_shaderProgram);
        _shaderProgram = 0;
    }

    if (_depthRenderbuffer)
    {
        glDeleteRenderbuffers(1, &_depthRenderbuffer);
        _depthRenderbuffer = 0;
    }

    if (_colorRenderbuffer)
    {
        glDeleteRenderbuffers(1, &_colorRenderbuffer);
        _colorRenderbuffer = 0;
    }

    if (_defaultFramebuffer)
    {
        glDeleteFramebuffers(1, &_defaultFramebuffer);
        _defaultFramebuffer = 0;
    }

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
