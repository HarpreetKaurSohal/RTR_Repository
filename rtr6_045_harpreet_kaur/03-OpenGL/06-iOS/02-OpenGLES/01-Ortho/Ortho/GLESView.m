#import <OpenGLES/ES3/gl.h>
#import <OpenGLES/ES3/glext.h>
#import <QuartzCore/QuartzCore.h>

#import "GLESView.h"

enum
{
    AMC_ATTRIBUTE_POSITION = 0
};

static void loadIdentityMatrix(GLfloat matrix[16])
{
    int index;

    for(index = 0; index < 16; index++)
    {
        matrix[index] = 0.0f;
    }

    matrix[0] = 1.0f;
    matrix[5] = 1.0f;
    matrix[10] = 1.0f;
    matrix[15] = 1.0f;
}

static void loadOrthographicMatrix(GLfloat matrix[16], GLfloat left, GLfloat right, GLfloat bottom, GLfloat top, GLfloat nearPlane, GLfloat farPlane)
{
    loadIdentityMatrix(matrix);

    matrix[0] = 2.0f / (right - left);
    matrix[5] = 2.0f / (top - bottom);
    matrix[10] = -2.0f / (farPlane - nearPlane);
    matrix[12] = -((right + left) / (right - left));
    matrix[13] = -((top + bottom) / (top - bottom));
    matrix[14] = -((farPlane + nearPlane) / (farPlane - nearPlane));
}

@implementation GLESView
{
    @private
    EAGLContext *eaglContext;
    GLuint defaultFramebuffer;
    GLuint colorRenderbuffer;
    GLuint depthRenderbuffer;
    CADisplayLink *displayLink;
    CAFrameRateRange frameRateRange;
    BOOL isDisplayLink;

    GLuint vertexShaderObject;
    GLuint fragmentShaderObject;
    GLuint shaderProgramObject;
    GLuint vao;
    GLuint vbo;
    GLuint mvpMatrixUniform;

    GLfloat orthographicProjectionMatrix[16];
}

+(Class)layerClass
{
    return [CAEAGLLayer class];
}

-(id)initWithFrame:(CGRect)frame
{
    self = [super initWithFrame:frame];

    if(self)
    {
        [self setupView];
    }

    return self;
}

-(id)initWithCoder:(NSCoder *)coder
{
    self = [super initWithCoder:coder];

    if(self)
    {
        [self setupView];
    }

    return self;
}

-(void)setupView
{
    CAEAGLLayer *eaglLayer = (CAEAGLLayer *)[self layer];
    NSDictionary *drawableProperties = [NSDictionary dictionaryWithObjectsAndKeys:
                                        [NSNumber numberWithBool:NO], kEAGLDrawablePropertyRetainedBacking,
                                        kEAGLColorFormatRGBA8, kEAGLDrawablePropertyColorFormat,
                                        nil];

    [self setBackgroundColor:[UIColor blackColor]];
    [eaglLayer setOpaque:YES];
    [eaglLayer setDrawableProperties:drawableProperties];

    eaglContext = [[EAGLContext alloc] initWithAPI:kEAGLRenderingAPIOpenGLES3];

    if(eaglContext == nil)
    {
        printf("Failed to create OpenGL ES context.\n");
        return;
    }

    [EAGLContext setCurrentContext:eaglContext];

    glGenFramebuffers(1, &defaultFramebuffer);
    glBindFramebuffer(GL_FRAMEBUFFER, defaultFramebuffer);

    glGenRenderbuffers(1, &colorRenderbuffer);
    glBindRenderbuffer(GL_RENDERBUFFER, colorRenderbuffer);
    [eaglContext renderbufferStorage:GL_RENDERBUFFER fromDrawable:eaglLayer];
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, colorRenderbuffer);

    GLint width = 0;
    GLint height = 0;

    glGetRenderbufferParameteriv(GL_RENDERBUFFER, GL_RENDERBUFFER_WIDTH, &width);
    glGetRenderbufferParameteriv(GL_RENDERBUFFER, GL_RENDERBUFFER_HEIGHT, &height);

    glGenRenderbuffers(1, &depthRenderbuffer);
    glBindRenderbuffer(GL_RENDERBUFFER, depthRenderbuffer);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT16, width, height);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, depthRenderbuffer);

    if(glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
    {
        printf("Framebuffer is not complete.\n");
        [self uninitialize];
        return;
    }

    frameRateRange.minimum = 30.0f;
    frameRateRange.maximum = 60.0f;
    frameRateRange.preferred = 60.0f;
    isDisplayLink = NO;

    if([self initialize] != 0)
    {
        printf("Failed to initialize OpenGL ES resources.\n");
        [self uninitialize];
        return;
    }

    [self resize:width :height];
}

-(int)compileShader:(GLuint *)shader withSource:(const GLchar *)shaderSource shaderType:(GLenum)shaderType shaderName:(const char *)shaderName
{
    GLint status = 0;
    GLint infoLogLength = 0;

    *shader = glCreateShader(shaderType);
    glShaderSource(*shader, 1, &shaderSource, NULL);
    glCompileShader(*shader);

    glGetShaderiv(*shader, GL_COMPILE_STATUS, &status);

    if(status == GL_FALSE)
    {
        glGetShaderiv(*shader, GL_INFO_LOG_LENGTH, &infoLogLength);

        if(infoLogLength > 0)
        {
            GLchar *infoLog = (GLchar *)malloc((size_t)infoLogLength);

            if(infoLog != NULL)
            {
                glGetShaderInfoLog(*shader, infoLogLength, NULL, infoLog);
                printf("%s compilation log: %s\n", shaderName, infoLog);
                free(infoLog);
            }
        }

        glDeleteShader(*shader);
        *shader = 0;
        return -1;
    }

    return 0;
}

-(int)initialize
{
    static const GLchar *vertexShaderSourceCode =
    "#version 300 es\n"
    "in vec4 a_position;\n"
    "uniform mat4 u_mvpMatrix;\n"
    "void main(void)\n"
    "{\n"
    "    gl_Position = u_mvpMatrix * a_position;\n"
    "}\n";

    static const GLchar *fragmentShaderSourceCode =
    "#version 300 es\n"
    "precision highp float;\n"
    "out vec4 fragColor;\n"
    "void main(void)\n"
    "{\n"
    "    fragColor = vec4(1.0, 1.0, 1.0, 1.0);\n"
    "}\n";

    const GLfloat triangleVertices[] =
    {
        0.0f, 0.75f, 0.0f,
        -0.75f, -0.75f, 0.0f,
        0.75f, -0.75f, 0.0f
    };

    GLint programLinkStatus = 0;
    GLint infoLogLength = 0;

    if([self compileShader:&vertexShaderObject withSource:vertexShaderSourceCode shaderType:GL_VERTEX_SHADER shaderName:"Vertex shader"] != 0)
    {
        return -1;
    }

    if([self compileShader:&fragmentShaderObject withSource:fragmentShaderSourceCode shaderType:GL_FRAGMENT_SHADER shaderName:"Fragment shader"] != 0)
    {
        return -1;
    }

    shaderProgramObject = glCreateProgram();
    glAttachShader(shaderProgramObject, vertexShaderObject);
    glAttachShader(shaderProgramObject, fragmentShaderObject);
    glBindAttribLocation(shaderProgramObject, AMC_ATTRIBUTE_POSITION, "a_position");
    glLinkProgram(shaderProgramObject);

    glGetProgramiv(shaderProgramObject, GL_LINK_STATUS, &programLinkStatus);

    if(programLinkStatus == GL_FALSE)
    {
        glGetProgramiv(shaderProgramObject, GL_INFO_LOG_LENGTH, &infoLogLength);

        if(infoLogLength > 0)
        {
            GLchar *infoLog = (GLchar *)malloc((size_t)infoLogLength);

            if(infoLog != NULL)
            {
                glGetProgramInfoLog(shaderProgramObject, infoLogLength, NULL, infoLog);
                printf("Shader program link log: %s\n", infoLog);
                free(infoLog);
            }
        }

        return -1;
    }

    mvpMatrixUniform = glGetUniformLocation(shaderProgramObject, "u_mvpMatrix");

    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(triangleVertices), triangleVertices, GL_STATIC_DRAW);
    glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    glClearDepthf(1.0f);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    loadIdentityMatrix(orthographicProjectionMatrix);

    return 0;
}

-(void)layoutSubviews
{
    GLint width = 0;
    GLint height = 0;

    [EAGLContext setCurrentContext:eaglContext];

    glBindFramebuffer(GL_FRAMEBUFFER, defaultFramebuffer);

    if(depthRenderbuffer != 0)
    {
        glDeleteRenderbuffers(1, &depthRenderbuffer);
        depthRenderbuffer = 0;
    }

    glBindRenderbuffer(GL_RENDERBUFFER, colorRenderbuffer);
    [eaglContext renderbufferStorage:GL_RENDERBUFFER fromDrawable:(CAEAGLLayer *)[self layer]];
    glGetRenderbufferParameteriv(GL_RENDERBUFFER, GL_RENDERBUFFER_WIDTH, &width);
    glGetRenderbufferParameteriv(GL_RENDERBUFFER, GL_RENDERBUFFER_HEIGHT, &height);

    glGenRenderbuffers(1, &depthRenderbuffer);
    glBindRenderbuffer(GL_RENDERBUFFER, depthRenderbuffer);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT16, width, height);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, depthRenderbuffer);

    if(glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
    {
        printf("Framebuffer is not complete after resize.\n");
        return;
    }

    [self resize:width :height];
    [self drawView:nil];
}

-(void)resize:(int)width :(int)height
{
    GLfloat aspectRatio = 1.0f;

    if(height <= 0)
    {
        height = 1;
    }

    glViewport(0, 0, (GLsizei)width, (GLsizei)height);

    aspectRatio = (GLfloat)width / (GLfloat)height;

    if(width <= height)
    {
        loadOrthographicMatrix(orthographicProjectionMatrix, -1.0f, 1.0f, -1.0f / aspectRatio, 1.0f / aspectRatio, -1.0f, 1.0f);
    }
    else
    {
        loadOrthographicMatrix(orthographicProjectionMatrix, -aspectRatio, aspectRatio, -1.0f, 1.0f, -1.0f, 1.0f);
    }
}

-(void)drawView:(id)sender
{
    [EAGLContext setCurrentContext:eaglContext];

    glBindFramebuffer(GL_FRAMEBUFFER, defaultFramebuffer);
    [self display];
    glBindRenderbuffer(GL_RENDERBUFFER, colorRenderbuffer);
    [eaglContext presentRenderbuffer:GL_RENDERBUFFER];
}

-(void)display
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glUseProgram(shaderProgramObject);
    glUniformMatrix4fv(mvpMatrixUniform, 1, GL_FALSE, orthographicProjectionMatrix);
    glBindVertexArray(vao);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glBindVertexArray(0);
    glUseProgram(0);
}

-(void)startDisplayLink
{
    if(isDisplayLink == NO)
    {
        displayLink = [CADisplayLink displayLinkWithTarget:self selector:@selector(drawView:)];
        [displayLink setPreferredFrameRateRange:frameRateRange];
        [displayLink addToRunLoop:[NSRunLoop mainRunLoop] forMode:NSRunLoopCommonModes];
        isDisplayLink = YES;
    }
}

-(void)stopDisplayLink
{
    if(isDisplayLink == YES)
    {
        [displayLink invalidate];
        displayLink = nil;
        isDisplayLink = NO;
    }
}

-(void)uninitialize
{
    if(vbo != 0)
    {
        glDeleteBuffers(1, &vbo);
        vbo = 0;
    }

    if(vao != 0)
    {
        glDeleteVertexArrays(1, &vao);
        vao = 0;
    }

    if(shaderProgramObject != 0)
    {
        if(vertexShaderObject != 0)
        {
            glDetachShader(shaderProgramObject, vertexShaderObject);
            glDeleteShader(vertexShaderObject);
            vertexShaderObject = 0;
        }

        if(fragmentShaderObject != 0)
        {
            glDetachShader(shaderProgramObject, fragmentShaderObject);
            glDeleteShader(fragmentShaderObject);
            fragmentShaderObject = 0;
        }

        glDeleteProgram(shaderProgramObject);
        shaderProgramObject = 0;
    }

    if(depthRenderbuffer != 0)
    {
        glDeleteRenderbuffers(1, &depthRenderbuffer);
        depthRenderbuffer = 0;
    }

    if(colorRenderbuffer != 0)
    {
        glDeleteRenderbuffers(1, &colorRenderbuffer);
        colorRenderbuffer = 0;
    }

    if(defaultFramebuffer != 0)
    {
        glDeleteFramebuffers(1, &defaultFramebuffer);
        defaultFramebuffer = 0;
    }

    if([EAGLContext currentContext] == eaglContext)
    {
        [EAGLContext setCurrentContext:nil];
    }

    if(eaglContext != nil)
    {
        [eaglContext release];
        eaglContext = nil;
    }
}

-(void)dealloc
{
    [self stopDisplayLink];
    [self uninitialize];
    [super dealloc];
}

@end
