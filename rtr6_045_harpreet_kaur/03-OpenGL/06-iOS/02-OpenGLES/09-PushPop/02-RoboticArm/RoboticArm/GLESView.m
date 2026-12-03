#import <OpenGLES/ES3/gl.h>
#import <OpenGLES/ES3/glext.h>
#import <QuartzCore/QuartzCore.h>

#import "GLESView.h"
#import "Sphere.h"

enum
{
    AMC_ATTRIBUTE_POSITION = 0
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
    GLfloat radians = fovDegrees * (GLfloat)M_PI / 180.0f;
    GLfloat f = 1.0f / tanf(radians * 0.5f);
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

static void mat4Scale(GLfloat matrix[16], GLfloat x, GLfloat y, GLfloat z)
{
    mat4Identity(matrix);
    matrix[0] = x;
    matrix[5] = y;
    matrix[10] = z;
}

static void mat4RotateZ(GLfloat matrix[16], GLfloat angleDegrees)
{
    GLfloat radians = angleDegrees * (GLfloat)M_PI / 180.0f;
    GLfloat c = cosf(radians);
    GLfloat s = sinf(radians);

    mat4Identity(matrix);
    matrix[0] = c;
    matrix[1] = s;
    matrix[4] = -s;
    matrix[5] = c;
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
    GLuint _vboPosition;
    GLuint _vboElement;

    GLint _mvpMatrixUniform;
    GLint _sphereColorUniform;

    GLfloat _projectionMatrix[16];
    GLsizei _numElements;

    NSInteger _shoulder;
    NSInteger _elbow;
    NSInteger _wrist;
    NSInteger _toggleSwitch;
    BOOL _rotate;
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

    _shoulder = 0;
    _elbow = 0;
    _wrist = 0;
    _toggleSwitch = 0;
    _rotate = NO;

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
    [self addGestureRecognizer:singleTap];

    UITapGestureRecognizer *doubleTap = [[UITapGestureRecognizer alloc] initWithTarget:self action:@selector(_handleDoubleTap:)];
    doubleTap.numberOfTapsRequired = 2;
    [self addGestureRecognizer:doubleTap];
    [singleTap requireGestureRecognizerToFail:doubleTap];

    UILongPressGestureRecognizer *longPress = [[UILongPressGestureRecognizer alloc] initWithTarget:self action:@selector(_handleLongPress:)];
    [self addGestureRecognizer:longPress];

    [singleTap release];
    [doubleTap release];
    [longPress release];
}

- (void)_handleSingleTap:(UITapGestureRecognizer *)gesture
{
    _toggleSwitch = (_toggleSwitch < 2) ? (_toggleSwitch + 1) : 0;
    [self _drawFrame:nil];
}

- (void)_handleDoubleTap:(UITapGestureRecognizer *)gesture
{
}

- (void)_handleLongPress:(UILongPressGestureRecognizer *)gesture
{
    if (gesture.state == UIGestureRecognizerStateBegan)
    {
        _rotate = !_rotate;
    }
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
        "in vec4 aPosition;\n"
        "uniform mat4 uMVPMatrix;\n"
        "void main(void)\n"
        "{\n"
        "    gl_Position = uMVPMatrix * aPosition;\n"
        "}\n";

    static const GLchar *fragmentShaderSource =
        "#version 300 es\n"
        "precision highp float;\n"
        "uniform vec3 uSphereColor;\n"
        "out vec4 FragColor;\n"
        "void main(void)\n"
        "{\n"
        "    FragColor = vec4(uSphereColor, 1.0);\n"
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
    _sphereColorUniform = glGetUniformLocation(_shaderProgram, "uSphereColor");

    GLfloat sphereVertices[2883];
    GLfloat sphereNormals[2883];
    GLfloat sphereTextures[1922];
    unsigned short sphereElements[5400];

    getSphereVertexData(sphereVertices, sphereNormals, sphereTextures, sphereElements);
    _numElements = (GLsizei)getNumberOfSphereElements();

    glGenVertexArrays(1, &_vao);
    glBindVertexArray(_vao);

    glGenBuffers(1, &_vboPosition);
    glBindBuffer(GL_ARRAY_BUFFER, _vboPosition);
    glBufferData(GL_ARRAY_BUFFER, sizeof(sphereVertices), sphereVertices, GL_STATIC_DRAW);
    glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);

    glGenBuffers(1, &_vboElement);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, _vboElement);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(sphereElements), sphereElements, GL_STATIC_DRAW);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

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

- (void)_drawSegmentWithModelMatrix:(const GLfloat *)modelMatrix
{
    GLfloat mvpMatrix[16];

    mat4Multiply(mvpMatrix, _projectionMatrix, modelMatrix);
    glUniformMatrix4fv(_mvpMatrixUniform, 1, GL_FALSE, mvpMatrix);
    glUniform3f(_sphereColorUniform, 0.5f, 0.35f, 0.05f);

    glBindVertexArray(_vao);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, _vboElement);
    glDrawElements(GL_TRIANGLES, _numElements, GL_UNSIGNED_SHORT, NULL);
    glBindVertexArray(0);
}

- (void)_display
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glUseProgram(_shaderProgram);

    GLfloat commonTranslation[16];
    mat4Translation(commonTranslation, 0.0f, 0.0f, -15.0f);

    GLfloat shoulderRotation[16];
    GLfloat translationMatrix[16];
    GLfloat shoulderStack[16];
    GLfloat scaleMatrix[16];
    GLfloat temp1[16];
    GLfloat shoulderModel[16];

    mat4RotateZ(shoulderRotation, (GLfloat)_shoulder);
    mat4Translation(translationMatrix, 0.5f, 0.0f, 0.0f);
    mat4Multiply(shoulderStack, shoulderRotation, translationMatrix);
    mat4Scale(scaleMatrix, 1.0f, 0.4f, 0.4f);
    mat4Multiply(temp1, commonTranslation, shoulderStack);
    mat4Multiply(shoulderModel, temp1, scaleMatrix);
    [self _drawSegmentWithModelMatrix:shoulderModel];

    GLfloat elbowRotation[16];
    GLfloat temp2[16];
    GLfloat temp3[16];
    GLfloat elbowStack[16];
    GLfloat elbowModel[16];

    mat4RotateZ(elbowRotation, (GLfloat)_elbow);
    mat4Translation(translationMatrix, 0.5f, 0.0f, 0.0f);
    mat4Multiply(temp1, shoulderStack, translationMatrix);
    mat4Multiply(temp2, temp1, elbowRotation);
    mat4Translation(translationMatrix, 0.4f, 0.0f, 0.0f);
    mat4Multiply(elbowStack, temp2, translationMatrix);
    mat4Scale(scaleMatrix, 0.8f, 0.3f, 0.3f);
    mat4Multiply(temp3, commonTranslation, elbowStack);
    mat4Multiply(elbowModel, temp3, scaleMatrix);
    [self _drawSegmentWithModelMatrix:elbowModel];

    GLfloat wristRotation[16];
    GLfloat wristStack[16];
    GLfloat wristModel[16];

    mat4RotateZ(wristRotation, (GLfloat)_wrist);
    mat4Translation(translationMatrix, 0.4f, 0.0f, 0.0f);
    mat4Multiply(temp1, elbowStack, translationMatrix);
    mat4Multiply(temp2, temp1, wristRotation);
    mat4Translation(translationMatrix, 0.3f, 0.0f, 0.0f);
    mat4Multiply(wristStack, temp2, translationMatrix);
    mat4Scale(scaleMatrix, 0.6f, 0.2f, 0.2f);
    mat4Multiply(temp3, commonTranslation, wristStack);
    mat4Multiply(wristModel, temp3, scaleMatrix);
    [self _drawSegmentWithModelMatrix:wristModel];

    glUseProgram(0);
}

- (void)_update
{
    if (_rotate)
    {
        if (_toggleSwitch == 0)
        {
            _shoulder = (_shoulder + 6) % 360;
        }
        else if (_toggleSwitch == 1)
        {
            _elbow = (_elbow + 6) % 360;
        }
        else
        {
            _wrist = (_wrist + 6) % 360;
        }
    }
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

    if (_vboElement) { glDeleteBuffers(1, &_vboElement); _vboElement = 0; }
    if (_vboPosition) { glDeleteBuffers(1, &_vboPosition); _vboPosition = 0; }
    if (_vao) { glDeleteVertexArrays(1, &_vao); _vao = 0; }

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
