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

    GLuint _vaoGraph;
    GLuint _vboGraph;
    GLuint _vaoAxis;
    GLuint _vboAxis;
    GLuint _vaoTriangle;
    GLuint _vboTriangle;
    GLuint _vaoSquare;
    GLuint _vboSquare;
    GLuint _vaoCircle;
    GLuint _vboCircle;

    GLint _mvpMatrixUniform;
    GLint _colorUniform;

    GLfloat _projectionMatrix[16];
    NSInteger _toggleSwitch;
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
    _toggleSwitch = 0;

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
    [self _setupGestures];
}

- (void)_setupGestures
{
    UITapGestureRecognizer *singleTap = [[UITapGestureRecognizer alloc] initWithTarget:self action:@selector(_handleSingleTap:)];
    singleTap.numberOfTapsRequired = 1;
    [self addGestureRecognizer:singleTap];

    UITapGestureRecognizer *doubleTap = [[UITapGestureRecognizer alloc] initWithTarget:self action:@selector(_handleDoubleTap:)];
    doubleTap.numberOfTapsRequired = 2;
    [self addGestureRecognizer:doubleTap];

    [singleTap requireGestureRecognizerToFail:doubleTap];

    [singleTap release];
    [doubleTap release];
}

- (void)_handleSingleTap:(UITapGestureRecognizer *)gesture
{
    _toggleSwitch = (_toggleSwitch < 4) ? (_toggleSwitch + 1) : 0;
    [self _drawFrame:nil];
}

- (void)_handleDoubleTap:(UITapGestureRecognizer *)gesture
{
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

- (void)_createVAO:(GLuint *)vao vbo:(GLuint *)vbo vertices:(const GLfloat *)vertices size:(size_t)size
{
    glGenVertexArrays(1, vao);
    glBindVertexArray(*vao);

    glGenBuffers(1, vbo);
    glBindBuffer(GL_ARRAY_BUFFER, *vbo);
    glBufferData(GL_ARRAY_BUFFER, size, vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

- (int)_initialize
{
    static const GLchar *vertexShaderSource =
        "#version 300 es\n"
        "in vec4 aPosition;\n"
        "uniform mat4 uMVPMatrix;\n"
        "void main(void)\n"
        "{\n"
        "    gl_Position = uMVPMatrix * aPosition;\n"
        "}\n";

    static const GLchar *fragmentShaderSource =
        "#version 300 es\n"
        "precision highp float;\n"
        "uniform vec3 lineColor;\n"
        "out vec4 FragColor;\n"
        "void main(void)\n"
        "{\n"
        "    FragColor = vec4(lineColor, 1.0);\n"
        "}\n";

    if ([self _compileShader:&_vertexShader source:vertexShaderSource type:GL_VERTEX_SHADER name:"Vertex"] != 0) return -1;
    if ([self _compileShader:&_fragmentShader source:fragmentShaderSource type:GL_FRAGMENT_SHADER name:"Fragment"] != 0) return -1;

    _shaderProgram = glCreateProgram();
    glAttachShader(_shaderProgram, _vertexShader);
    glAttachShader(_shaderProgram, _fragmentShader);
    glBindAttribLocation(_shaderProgram, AMC_ATTRIBUTE_POSITION, "aPosition");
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

    _mvpMatrixUniform = glGetUniformLocation(_shaderProgram, "uMVPMatrix");
    _colorUniform = glGetUniformLocation(_shaderProgram, "lineColor");

    GLfloat gridVertices[480];
    int index = 0;
    GLfloat spacing = 2.0f / 40.0f;

    for (int i = -20; i <= 20; i++)
    {
        if (i == 0) continue;

        GLfloat pos = i * spacing;

        gridVertices[index++] = pos;
        gridVertices[index++] = -1.0f;
        gridVertices[index++] = 0.0f;
        gridVertices[index++] = pos;
        gridVertices[index++] = 1.0f;
        gridVertices[index++] = 0.0f;

        gridVertices[index++] = -1.0f;
        gridVertices[index++] = pos;
        gridVertices[index++] = 0.0f;
        gridVertices[index++] = 1.0f;
        gridVertices[index++] = pos;
        gridVertices[index++] = 0.0f;
    }

    const GLfloat axisVertices[] =
    {
         0.0f, -1.0f, 0.0f,
         0.0f,  1.0f, 0.0f,
        -1.0f,  0.0f, 0.0f,
         1.0f,  0.0f, 0.0f
    };

    const GLfloat triangleVertices[] =
    {
        -0.3f, 0.0f, 0.0f,
         0.0f, 0.3f, 0.0f,
         0.3f, 0.0f, 0.0f
    };

    const GLfloat squareVertices[] =
    {
        -0.15f, -0.15f, 0.0f,
        -0.15f,  0.15f, 0.0f,
         0.15f,  0.15f, 0.0f,
         0.15f, -0.15f, 0.0f
    };

    GLfloat circleVertices[360 * 3];
    for (int i = 0; i < 360; i++)
    {
        GLfloat angle = (GLfloat)i * (GLfloat)M_PI / 180.0f;
        circleVertices[(i * 3) + 0] = 0.15f * cosf(angle);
        circleVertices[(i * 3) + 1] = 0.15f * sinf(angle);
        circleVertices[(i * 3) + 2] = 0.0f;
    }

    [self _createVAO:&_vaoGraph vbo:&_vboGraph vertices:gridVertices size:sizeof(gridVertices)];
    [self _createVAO:&_vaoAxis vbo:&_vboAxis vertices:axisVertices size:sizeof(axisVertices)];
    [self _createVAO:&_vaoTriangle vbo:&_vboTriangle vertices:triangleVertices size:sizeof(triangleVertices)];
    [self _createVAO:&_vaoSquare vbo:&_vboSquare vertices:squareVertices size:sizeof(squareVertices)];
    [self _createVAO:&_vaoCircle vbo:&_vboCircle vertices:circleVertices size:sizeof(circleVertices)];

    glClearDepthf(1.0f);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glEnable(GL_CULL_FACE);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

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
    if (height <= 0) height = 1;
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
    GLfloat mvpMatrix[16];

    mat4Translation(modelViewMatrix, 0.0f, 0.0f, -3.0f);
    mat4Multiply(mvpMatrix, _projectionMatrix, modelViewMatrix);
    glUniformMatrix4fv(_mvpMatrixUniform, 1, GL_FALSE, mvpMatrix);

    if (_toggleSwitch > 0)
    {
        glUniform3f(_colorUniform, 0.0f, 0.0f, 0.7f);
        glBindVertexArray(_vaoGraph);
        glDrawArrays(GL_LINES, 0, 160);
        glBindVertexArray(0);

        glBindVertexArray(_vaoAxis);
        glUniform3f(_colorUniform, 0.0f, 1.0f, 0.0f);
        glDrawArrays(GL_LINES, 0, 2);
        glUniform3f(_colorUniform, 1.0f, 0.0f, 0.0f);
        glDrawArrays(GL_LINES, 2, 2);
        glBindVertexArray(0);
    }

    if (_toggleSwitch > 1)
    {
        glUniform3f(_colorUniform, 1.0f, 1.0f, 0.0f);
        glBindVertexArray(_vaoCircle);
        glDrawArrays(GL_LINE_LOOP, 0, 360);
        glBindVertexArray(0);
    }

    if (_toggleSwitch > 2)
    {
        glUniform3f(_colorUniform, 1.0f, 1.0f, 0.0f);
        glBindVertexArray(_vaoTriangle);
        glDrawArrays(GL_LINE_LOOP, 0, 3);
        glBindVertexArray(0);
    }

    if (_toggleSwitch > 3)
    {
        glUniform3f(_colorUniform, 1.0f, 1.0f, 0.0f);
        glBindVertexArray(_vaoSquare);
        glDrawArrays(GL_LINE_LOOP, 0, 4);
        glBindVertexArray(0);
    }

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

    if (_vboCircle) { glDeleteBuffers(1, &_vboCircle); _vboCircle = 0; }
    if (_vaoCircle) { glDeleteVertexArrays(1, &_vaoCircle); _vaoCircle = 0; }
    if (_vboSquare) { glDeleteBuffers(1, &_vboSquare); _vboSquare = 0; }
    if (_vaoSquare) { glDeleteVertexArrays(1, &_vaoSquare); _vaoSquare = 0; }
    if (_vboTriangle) { glDeleteBuffers(1, &_vboTriangle); _vboTriangle = 0; }
    if (_vaoTriangle) { glDeleteVertexArrays(1, &_vaoTriangle); _vaoTriangle = 0; }
    if (_vboAxis) { glDeleteBuffers(1, &_vboAxis); _vboAxis = 0; }
    if (_vaoAxis) { glDeleteVertexArrays(1, &_vaoAxis); _vaoAxis = 0; }
    if (_vboGraph) { glDeleteBuffers(1, &_vboGraph); _vboGraph = 0; }
    if (_vaoGraph) { glDeleteVertexArrays(1, &_vaoGraph); _vaoGraph = 0; }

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
