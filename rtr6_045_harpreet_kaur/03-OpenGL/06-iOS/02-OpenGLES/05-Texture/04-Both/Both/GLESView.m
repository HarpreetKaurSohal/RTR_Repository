#import <OpenGLES/ES3/gl.h>
#import <OpenGLES/ES3/glext.h>
#import <QuartzCore/QuartzCore.h>

#import "GLESView.h"

enum
{
    AMC_ATTRIBUTE_POSITION = 0,
    AMC_ATTRIBUTE_COLOR,
    AMC_ATTRIBUTE_TEXCOORD
};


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

    GLuint  _vaoCube;
    GLuint  _vboCubePosition;
    GLuint  _vboCubeTexcoord;
    GLuint  _eboCube;

    GLuint  _vaoPyramid;
    GLuint  _vboPyramidPosition;
    GLuint  _vboPyramidTexcoord;

    GLint   _mvpUniform;
    GLint   _textureSamplerUniform;

    GLuint  _textureKundali;
    GLuint  _textureStone;

    GLfloat _projectionMatrix[16];
    GLfloat _angle;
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

// Returns a 2x2 solid-colour fallback texture (magenta) so failures are visible.
- (GLuint)_makeFallbackTexture
{
    static const GLubyte fallback[16] = {
        255,   0, 255, 255,   255,   0, 255, 255,
        255,   0, 255, 255,   255,   0, 255, 255
    };
    GLuint tex = 0;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 2, 2, 0, GL_RGBA, GL_UNSIGNED_BYTE, fallback);
    glBindTexture(GL_TEXTURE_2D, 0);
    NSLog(@"[GLESView] Using MAGENTA fallback texture.");
    return tex;
}

- (GLuint)_loadTextureNamed:(NSString *)name
{
    // ── Print device texture limit ──────────────────────────────────────────
    GLint maxTexSize = 0;
    glGetIntegerv(GL_MAX_TEXTURE_SIZE, &maxTexSize);
    NSLog(@"[GLESView] GL_MAX_TEXTURE_SIZE = %d", maxTexSize);

    UIImage *image = [UIImage imageNamed:name];

    if (!image)
    {
        NSLog(@"[GLESView] UIImage imageNamed: returned nil for '%@'. "
              @"Check the asset name and that it exists in Assets.xcassets.", name);
        return [self _makeFallbackTexture];
    }

    CGImageRef cgImage = image.CGImage;

    if (!cgImage)
    {
        NSLog(@"[GLESView] CGImage is nil for '%@'.", name);
        return [self _makeFallbackTexture];
    }

    size_t width  = CGImageGetWidth(cgImage);
    size_t height = CGImageGetHeight(cgImage);

    // ── Guard against exceeding device limit ────────────────────────────────
    if ((GLint)width > maxTexSize || (GLint)height > maxTexSize)
    {
        NSLog(@"[GLESView] Texture '%@' (%zux%zu) exceeds GL_MAX_TEXTURE_SIZE (%d). "
              @"Using fallback.", name, width, height, maxTexSize);
        return [self _makeFallbackTexture];
    }

    size_t bytesPerRow = width * 4;
    GLubyte *imageData = (GLubyte *)calloc(height * bytesPerRow, sizeof(GLubyte));

    if (!imageData)
    {
        NSLog(@"[GLESView] Failed to allocate %zu bytes for texture '%@'.", height * bytesPerRow, name);
        return [self _makeFallbackTexture];
    }

    // Use a device RGB color space to avoid NULL color spaces from some PNG encodings.
    CGColorSpaceRef colorSpace = CGColorSpaceCreateDeviceRGB();

    CGContextRef context = CGBitmapContextCreate(imageData,
                                                 width,
                                                 height,
                                                 8,
                                                 bytesPerRow,
                                                 colorSpace,
                                                 kCGImageAlphaPremultipliedLast | kCGBitmapByteOrder32Big);

    CGColorSpaceRelease(colorSpace);

    if (!context)
    {
        free(imageData);
        NSLog(@"[GLESView] CGBitmapContextCreate failed for texture '%@'.", name);
        return [self _makeFallbackTexture];
    }

    // Flip vertically so UV origin matches OpenGL's bottom-left convention.
    CGContextTranslateCTM(context, 0.0f, (CGFloat)height);
    CGContextScaleCTM(context, 1.0f, -1.0f);
    CGContextDrawImage(context, CGRectMake(0.0f, 0.0f, (CGFloat)width, (CGFloat)height), cgImage);
    CGContextRelease(context);

    // Clear any pre-existing GL error before upload
    while (glGetError() != GL_NO_ERROR) {}

    GLuint texture = 0;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA,
                 (GLsizei)width, (GLsizei)height, 0,
                 GL_RGBA, GL_UNSIGNED_BYTE, imageData);

    GLenum uploadErr = glGetError();
    if (uploadErr != GL_NO_ERROR)
    {
        NSLog(@"[GLESView] glTexImage2D failed for '%@' (%zux%zu): GL error 0x%04X",
              name, width, height, uploadErr);
        free(imageData);
        glDeleteTextures(1, &texture);
        return [self _makeFallbackTexture];
    }

    glGenerateMipmap(GL_TEXTURE_2D);

    GLenum mipmapErr = glGetError();
    if (mipmapErr != GL_NO_ERROR)
    {
        NSLog(@"[GLESView] glGenerateMipmap failed for '%@': GL error 0x%04X",
              name, mipmapErr);
        // Mipmap failed – fall back to non-mipmap filtering so the texture is still usable.
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        NSLog(@"[GLESView] Falling back to GL_LINEAR (no mipmaps) for '%@'.", name);
    }

    glBindTexture(GL_TEXTURE_2D, 0);
    free(imageData);

    NSLog(@"[GLESView] Loaded texture '%@' (%zu x %zu) successfully.", name, width, height);
    return texture;
}

- (int)_initialize
{
    // --- Vertex shader ---
    static const GLchar *vsSource =
        "#version 300 es\n"
        "in vec4 a_position;\n"
        "in vec2 a_texCoord;\n"
        "uniform mat4 u_mvpMatrix;\n"
        "out vec2 out_texCoord;\n"
        "void main(void)\n"
        "{\n"
        "    gl_Position = u_mvpMatrix * a_position;\n"
        "    out_texCoord = a_texCoord;\n"
        "}\n";

    // --- Fragment shader ---
    static const GLchar *fsSource =
        "#version 300 es\n"
        "precision highp float;\n"
        "in vec2 out_texCoord;\n"
        "uniform sampler2D u_texture0;\n"
        "out vec4 fragColor;\n"
        "void main(void)\n"
        "{\n"
        "    fragColor = texture(u_texture0, out_texCoord);\n"
        "}\n";

    if ([self _compileShader:&_vertexShader   source:vsSource type:GL_VERTEX_SHADER   name:"Vertex"]   != 0) return -1;
    if ([self _compileShader:&_fragmentShader source:fsSource type:GL_FRAGMENT_SHADER name:"Fragment"] != 0) return -1;

    // --- Program ---
    _program = glCreateProgram();
    glAttachShader(_program, _vertexShader);
    glAttachShader(_program, _fragmentShader);
    glBindAttribLocation(_program, AMC_ATTRIBUTE_POSITION, "a_position");
    glBindAttribLocation(_program, AMC_ATTRIBUTE_TEXCOORD, "a_texCoord");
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

    _mvpUniform = glGetUniformLocation(_program, "u_mvpMatrix");
    _textureSamplerUniform = glGetUniformLocation(_program, "u_texture0");

    // =========================================================
    // PYRAMID geometry (4 triangular faces, 12 vertices total)
    // =========================================================
    static const GLfloat pyramidPositions[] =
    {
        // front face
         0.0f,  1.0f,  0.0f,   // apex
        -1.0f, -1.0f,  1.0f,   // front-left base
         1.0f, -1.0f,  1.0f,   // front-right base

        // right face
         0.0f,  1.0f,  0.0f,   // apex
         1.0f, -1.0f,  1.0f,   // right-left base
         1.0f, -1.0f, -1.0f,   // right-right base

        // back face
         0.0f,  1.0f,  0.0f,   // apex
         1.0f, -1.0f, -1.0f,   // back-left base
        -1.0f, -1.0f, -1.0f,   // back-right base

        // left face
         0.0f,  1.0f,  0.0f,   // apex
        -1.0f, -1.0f, -1.0f,   // left-left base
        -1.0f, -1.0f,  1.0f,   // left-right base
    };

    static const GLfloat pyramidTexcoords[] =
    {
        // front
        0.5f, 1.0f,
        0.0f, 0.0f,
        1.0f, 0.0f,

        // right
        0.5f, 1.0f,
        1.0f, 0.0f,
        0.0f, 0.0f,

        // back
        0.5f, 1.0f,
        0.0f, 0.0f,
        1.0f, 0.0f,

        // left
        0.5f, 1.0f,
        1.0f, 0.0f,
        0.0f, 0.0f,
    };

    glGenVertexArrays(1, &_vaoPyramid);
    glBindVertexArray(_vaoPyramid);

    glGenBuffers(1, &_vboPyramidPosition);
    glBindBuffer(GL_ARRAY_BUFFER, _vboPyramidPosition);
    glBufferData(GL_ARRAY_BUFFER, sizeof(pyramidPositions), pyramidPositions, GL_STATIC_DRAW);
    glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);

    glGenBuffers(1, &_vboPyramidTexcoord);
    glBindBuffer(GL_ARRAY_BUFFER, _vboPyramidTexcoord);
    glBufferData(GL_ARRAY_BUFFER, sizeof(pyramidTexcoords), pyramidTexcoords, GL_STATIC_DRAW);
    glVertexAttribPointer(AMC_ATTRIBUTE_TEXCOORD, 2, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(AMC_ATTRIBUTE_TEXCOORD);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    // =========================================================
    // CUBE geometry (6 faces × 4 verts, rendered with indices)
    // =========================================================
    static const GLfloat cubePositions[] =
    {
        // front
         1.0f,  1.0f,  1.0f,
        -1.0f,  1.0f,  1.0f,
        -1.0f, -1.0f,  1.0f,
         1.0f, -1.0f,  1.0f,
        // right
         1.0f,  1.0f, -1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f, -1.0f,  1.0f,
         1.0f, -1.0f, -1.0f,
        // back
         1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,
        -1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,
        // left
        -1.0f,  1.0f,  1.0f,
        -1.0f,  1.0f, -1.0f,
        -1.0f, -1.0f, -1.0f,
        -1.0f, -1.0f,  1.0f,
        // top
         1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
        // bottom
         1.0f, -1.0f,  1.0f,
        -1.0f, -1.0f,  1.0f,
        -1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f
    };

    static const GLfloat cubeTexcoords[] =
    {
        // front
        1.0f, 1.0f,  0.0f, 1.0f,  0.0f, 0.0f,  1.0f, 0.0f,
        // right
        1.0f, 1.0f,  0.0f, 1.0f,  0.0f, 0.0f,  1.0f, 0.0f,
        // back
        1.0f, 1.0f,  0.0f, 1.0f,  0.0f, 0.0f,  1.0f, 0.0f,
        // left
        1.0f, 1.0f,  0.0f, 1.0f,  0.0f, 0.0f,  1.0f, 0.0f,
        // top
        1.0f, 1.0f,  0.0f, 1.0f,  0.0f, 0.0f,  1.0f, 0.0f,
        // bottom
        1.0f, 1.0f,  0.0f, 1.0f,  0.0f, 0.0f,  1.0f, 0.0f
    };

    // 2 triangles per face × 6 faces = 36 indices
    static const GLushort cubeIndices[] =
    {
         0,  1,  2,  0,  2,  3,   // front
         4,  5,  6,  4,  6,  7,   // right
         8,  9, 10,  8, 10, 11,   // back
        12, 13, 14, 12, 14, 15,   // left
        16, 17, 18, 16, 18, 19,   // top
        20, 21, 22, 20, 22, 23    // bottom
    };

    glGenVertexArrays(1, &_vaoCube);
    glBindVertexArray(_vaoCube);

    glGenBuffers(1, &_vboCubePosition);
    glBindBuffer(GL_ARRAY_BUFFER, _vboCubePosition);
    glBufferData(GL_ARRAY_BUFFER, sizeof(cubePositions), cubePositions, GL_STATIC_DRAW);
    glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);

    glGenBuffers(1, &_vboCubeTexcoord);
    glBindBuffer(GL_ARRAY_BUFFER, _vboCubeTexcoord);
    glBufferData(GL_ARRAY_BUFFER, sizeof(cubeTexcoords), cubeTexcoords, GL_STATIC_DRAW);
    glVertexAttribPointer(AMC_ATTRIBUTE_TEXCOORD, 2, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(AMC_ATTRIBUTE_TEXCOORD);

    glGenBuffers(1, &_eboCube);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, _eboCube);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(cubeIndices), cubeIndices, GL_STATIC_DRAW);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    // --- Fixed GL state ---
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClearDepthf(1.0f);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);

    _textureKundali = [self _loadTextureNamed:@"kundali"];
    _textureStone   = [self _loadTextureNamed:@"stone"];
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

    GLfloat modelView[16];
    GLfloat rotY[16];
    GLfloat mvp[16];

    // ── Pyramid (left side) – textured with kundali ──
    mat4Translation(modelView, -2.0f, 0.0f, -6.0f);
    mat4RotateY(rotY, _angle);
    mat4Multiply(modelView, modelView, rotY);
    mat4Multiply(mvp, _projectionMatrix, modelView);

    glUniformMatrix4fv(_mvpUniform, 1, GL_FALSE, mvp);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, _textureKundali);
    glUniform1i(_textureSamplerUniform, 0);

    glBindVertexArray(_vaoPyramid);
    glDrawArrays(GL_TRIANGLES, 0, 12);   // 4 faces × 3 verts
    glBindVertexArray(0);
    glBindTexture(GL_TEXTURE_2D, 0);

    // ── Stone Cube (right side) – textured with stone ──
    mat4Translation(modelView, 2.0f, 0.0f, -6.0f);
    mat4RotateY(rotY, _angle);
    mat4Multiply(modelView, modelView, rotY);
    mat4Multiply(mvp, _projectionMatrix, modelView);

    glUniformMatrix4fv(_mvpUniform, 1, GL_FALSE, mvp);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, _textureStone);
    glUniform1i(_textureSamplerUniform, 0);

    glBindVertexArray(_vaoCube);
    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_SHORT, NULL);
    glBindVertexArray(0);
    glBindTexture(GL_TEXTURE_2D, 0);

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

    if (_eboCube)              { glDeleteBuffers(1, &_eboCube);              _eboCube = 0; }
    if (_vboCubeTexcoord)      { glDeleteBuffers(1, &_vboCubeTexcoord);      _vboCubeTexcoord = 0; }
    if (_vboCubePosition)      { glDeleteBuffers(1, &_vboCubePosition);      _vboCubePosition = 0; }
    if (_vaoCube)              { glDeleteVertexArrays(1, &_vaoCube);         _vaoCube = 0; }
    if (_vboPyramidTexcoord)   { glDeleteBuffers(1, &_vboPyramidTexcoord);   _vboPyramidTexcoord = 0; }
    if (_vboPyramidPosition)   { glDeleteBuffers(1, &_vboPyramidPosition);   _vboPyramidPosition = 0; }
    if (_vaoPyramid)           { glDeleteVertexArrays(1, &_vaoPyramid);      _vaoPyramid = 0; }
    if (_textureKundali)       { glDeleteTextures(1, &_textureKundali);      _textureKundali = 0; }
    if (_textureStone)         { glDeleteTextures(1, &_textureStone);        _textureStone = 0; }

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

