

var canvas = null;

var gl = null;

var bFullscreen = false;

var canvas_original_width;
var canvas_original_height;

var requestAnimationFrame = 
window.requestAnimationFrame ||
window.webkitRequestAnimationFrame ||
window.mozRequestAnimationFrame ||
window.oRequestAnimationFrame ||
window.msRequestAnimationFrame ;

// WebGL related Variables
const VertexAttributeEnum = 
{
    AMC_ATTRIBUTE_POSITION : 0,
    AMC_ATTRIBUTE_COLOR : 1,
    AMC_ATTRIBUTE_TEXCOORD : 2,
    AMC_ATTRIBUTE_NORMAL : 3
};

const FBO_FLAGS =
{
    FBO_DISABLE : 0,
    FBO_DISPLAY : 1,
    FBO_TEXTURE : 2
};

class Light
{
    ambient;
    diffuse;
    specular;
    position;
};


var globalPerspectiveProjectionMatrix = null;



// Main Function
function main()
{
    // Get Canvas
    canvas = document.getElementById("Framebuffer");

    if(canvas == null)
    {
        console.log("Getting canvas failed!\n");
    }
    else
    {
        console.log("Getting canvas succeded!\n");
    }

    // Set canvas width & height for future use
    canvas_original_width = canvas.width;
    canvas_original_height = canvas.height;

    // Events
    // Register for keyboard events
    window.addEventListener("keydown", keyDown, false);

    // Register for mouse events
    window.addEventListener("click", mouseDown, false);

    window.addEventListener("resize", resize, false);


    initialize();

    resize();

    display();

}


function keyDown(event)
{
    // Code
    switch(event.keyCode)
    {
        case 81:
        case 113:
            uninitialize();
            window.close();
            break;

        case 70:
        case 102:
            toggleFullscreen();
            break;
    }
}


function mouseDown()
{

}


function  toggleFullscreen()
{
    var fullscreen_element = 
    document.fullscreenElement ||
    document.webkitFullscreenElement ||
    document.mozFullScreenElement ||
    document.msFullscreenElement ||
    null;

    if(fullscreen_element == null)
    {
        if(canvas.requestFullscreen)
            canvas.requestFullscreen();
        else if(canvas.webkitRequestFullscreen)
            canvas.webkitRequestFullscreen();
        else if(canvas.mozRequestFullScreen)
            canvas.mozRequestFullScreen();
        else if(canvas.msRequestFullscreen)
            canvas.msRequestFullscreen();

        bFullscreen = true;
    }
    else
    {
        if(document.exitFullscreen)
            document.exitFullscreen();
        else if(document.webkitExitFullscreen)
            document.webkitExitFullscreen();
        else if(document.mozCancelFullScreen)
            document.mozCancelFullScreen();
        else if(document.msExitFullscreen)
            document.msExitFullscreen();
    
        bFullscreen = false;
    }
}


function initialize()
{
    // Code
    gl = canvas.getContext("webgl2");

    if(gl == null){

        console.log("Getting WebGL2 context failed!\n");
    }else{

        console.log("Getting WebGL2 Context Succeded!\n");
    }

    // Set WebGL2 Context's view width and view height properties
    gl.viewportWidth = canvas.width;
    gl.viewportHeight = canvas.height;

    // Effect related object's initializations
    textureTestObject = new TextureTest();
    textureTestObject.initialize("marble.bmp");

    cubeObject = new Cube();
    cubeObject.FBO_FLAG = FBO_FLAGS.FBO_DISPLAY;  
    cubeObject.initialize();

    // Depth related code
    gl.clearDepth(1.0);
    gl.enable(gl.DEPTH_TEST);
    gl.depthFunc(gl.LEQUAL);

    gl.clearColor(0.0, 0.0, 0.0, 1.0);

    globalPerspectiveProjectionMatrix = mat4.create();

    resize(); 
}


function loadGLTexture(filename)
{
    var texture = gl.createTexture();
    texture.image = new Image();
    texture.image.src = filename;
    texture.loaded = false;
    texture.image.onload = function()
    {
        gl.bindTexture(gl.TEXTURE_2D, texture);
        gl.pixelStorei(gl.UNPACK_FLIP_Y_WEBGL, true);
        gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MAG_FILTER, gl.NEAREST);
        gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MIN_FILTER, gl.NEAREST);
        gl.texImage2D(gl.TEXTURE_2D, 0, gl.RGBA, gl.RGBA, gl.UNSIGNED_BYTE, texture.image);
        gl.generateMipmap(gl.TEXTURE_2D);
        gl.bindTexture(gl.TEXTURE_2D, null);
        texture.loaded = true;
    }

    return(texture);
}


function create_fbo(effect, FBO_WIDTH, FBO_HEIGHT)
{
    /*
    var maxRenderBufferSize = gl.getIntegerv(gl.MAX_RENDERBUFFER_SIZE);
    
    if(maxRenderBufferSize < FBO_WIDTH || maxRenderBufferSize < FBO_HEIGHT)
    {
        console.log("Texture size overflow.");
        return(-1);
    }
    */    

    effect.height = FBO_HEIGHT;
    effect.width = FBO_WIDTH;

    effect.fbo = gl.createFramebuffer();
    gl.bindFramebuffer(gl.FRAMEBUFFER, effect.fbo);

    texture_fbo = gl.createTexture();
    gl.bindTexture(gl.TEXTURE_2D, texture_fbo);

    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_S, gl.CLAMP_TO_EDGE);
    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_T, gl.CLAMP_TO_EDGE);
    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MAG_FILTER, gl.LINEAR);
    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MIN_FILTER, gl.LINEAR);

    gl.texImage2D(gl.TEXTURE_2D, 0, gl.RGBA8, FBO_WIDTH, FBO_HEIGHT, 0, gl.RGBA, gl.UNSIGNED_BYTE, null);
    //gl.texImage2D(gl.TEXTURE_2D, 0, gl.RGBA, gl.RGBA, gl.UNSIGNED_BYTE, null);

    gl.framebufferTexture2D(gl.FRAMEBUFFER, gl.COLOR_ATTACHMENT0, gl.TEXTURE_2D, texture_fbo, 0);

    effect.rbo = gl.createRenderbuffer();
    gl.bindRenderbuffer(gl.RENDERBUFFER, effect.rbo);

    gl.renderbufferStorage(gl.RENDERBUFFER, gl.DEPTH_COMPONENT16, FBO_WIDTH, FBO_HEIGHT);

    gl.framebufferRenderbuffer(gl.FRAMEBUFFER, gl.DEPTH_ATTACHMENT, gl.RENDERBUFFER, effect.rbo);

    if(gl.checkFramebufferStatus(gl.FRAMEBUFFER) != gl.FRAMEBUFFER_COMPLETE)
    {
        console.log("Framebuffer status is not complete.");
        return(-1);
    }

    gl.bindFramebuffer(gl.FRAMEBUFFER, null);

    return(texture_fbo);
}


function resize()
{
    // Code
    if(bFullscreen == true)
    {
        canvas.width = window.innerWidth;
        canvas.height = window.innerHeight;
    }
    else
    {
        canvas.width = canvas_original_width;
        canvas.height = canvas_original_height;
    }

    if(canvas.height <= 0)
    {
        canvas.height = 1;
    }

    gl.viewport(0.0, 0.0, canvas.width, canvas.height);

    mat4.perspective(globalPerspectiveProjectionMatrix, 45.0, parseFloat(canvas.width)/parseFloat(canvas.height), 0.1, 100.0);

}


function display()
{
    gl.clear(gl.COLOR_BUFFER_BIT | gl.DEPTH_BUFFER_BIT);

    cubeObject.draw();
    // threeMovingLightsObject.draw();

    requestAnimationFrame(display, canvas);
}


function update()
{

}


function uninitialize()
{
    textureTestObject.uninitialize();
    threeMovingLightsObject.uninitialize();
}





var textureTestObject = null; 
var cubeObject = null;
var threeMovingLightsObject = null;


// Sample Effect without FBO adjustments
class TextureTest
{
    // Pipeline related variables
    shaderProgramObject = null;

    vao = null;
    vbo = null;

    // Uniforms 
    modelMatrixUniform = null;
    viewMatrixUniform = null;
    projectionMatrixUniform = null;

    textureSamplerUniform = null;

    // Resources
    texture = null;


    // Methods
    initialize(textureFilename)
    {
        // Vertex Shader
        var vertexShaderSourceCode = 
        "#version 300 es" +
        "\n" +
        "precision highp float;" +
        "precision highp int;" +
        "\n" +
        "uniform mat4 uModelMatrix;" +
        "uniform mat4 uViewMatrix;" +
        "uniform mat4 uProjectionMatrix;" +
        "\n" +
        "in vec4 aPosition;" +
        "in vec2 aTexCoord;" +
        "out vec2 oTexCoord;" +
        "\n" +
        "void main(void)" +
        "{" +
        "   oTexCoord = aTexCoord;" +
        "   gl_Position = uProjectionMatrix * uViewMatrix * uModelMatrix * aPosition;" +
        "}";

        var vertexShaderObject = gl.createShader(gl.VERTEX_SHADER);
        gl.shaderSource(vertexShaderObject, vertexShaderSourceCode);
        gl.compileShader(vertexShaderObject);

        if(gl.getShaderParameter(vertexShaderObject, gl.COMPILE_STATUS) == false)
        {
            var error = gl.getShaderInfoLog(vertexShaderObject);
            if(error.length > 0)
            {
                var log = "Vertex Shader Compilation Error : " + error;
                alert(log); 
            }
            this.uninitialize();
        }
        else
        {
            console.log("Vartex Shader Compiled Successfully!\n");
        }

        // Fragment Shader
        var fragmentShaderSourceCode = 
        "#version 300 es" +
        "\n" +
        "precision highp float;" +
        "precision highp int;" +
        "\n" +
        "uniform sampler2D uTextureSampler;" +
        "\n" +
        "in vec2 oTexCoord;" +
        "out vec4 FragColor;" +
        "\n" +
        "void main(void)" +
        "{" +
        "	FragColor = texture(uTextureSampler, oTexCoord);" +
        "}";

        var fragmentShaderObject = gl.createShader(gl.FRAGMENT_SHADER);
        gl.shaderSource(fragmentShaderObject, fragmentShaderSourceCode);
        gl.compileShader(fragmentShaderObject);

        if(gl.getShaderParameter(fragmentShaderObject, gl.COMPILE_STATUS) == false)
        {
            var error = gl.getShaderInfoLog(fragmentShaderObject);
            if(error.length > 0)
            {
                var log = "Fragment Shader Compilation Error : " + error;
                alert(log); 
            }
            this.uninitialize();
        }
        else
        {
            console.log("Fragment Shader Compiled Successfully!\n");
        }

        // Shader Program
        this.shaderProgramObject = gl.createProgram();
        gl.attachShader(this.shaderProgramObject, vertexShaderObject);
        gl.attachShader(this.shaderProgramObject, fragmentShaderObject);

        gl.bindAttribLocation(this.shaderProgramObject, VertexAttributeEnum.AMC_ATTRIBUTE_POSITION, "aPosition");
        gl.bindAttribLocation(this.shaderProgramObject, VertexAttributeEnum.AMC_ATTRIBUTE_TEXCOORD, "aTexCoord");

        gl.linkProgram(this.shaderProgramObject);

        if(gl.getProgramParameter(this.shaderProgramObject, gl.LINK_STATUS) == false)
        {
            var error = gl.getProgramInfoLog(this.shaderProgramObject);
            if(error.length > 0)
            {
                var log = "Shader Program Linking Error : " + error;
                alert(log); 
            }
            this.uninitialize();
        }
        else
        {
            console.log("Shader Program Linked Successfully!\n");
        }

        // Uniform 
        this.modelMatrixUniform = gl.getUniformLocation(this.shaderProgramObject, "uModelMatrix");
        this.viewMatrixUniform = gl.getUniformLocation(this.shaderProgramObject, "uViewMatrix");
	    this.projectionMatrixUniform = gl.getUniformLocation(this.shaderProgramObject, "uProjectionMatrix");
	    this.textureSamplerUniform = gl.getUniformLocation(this.shaderProgramObject, "uTextureSampler");


        // Geometry Attribute Declarations
        var quad = new Float32Array
        ([
	        1.0, 1.0, 0.0,     0.0, 0.0,
	        -1.0, 1.0, 0.0,    1.0, 0.0,
	        -1.0, -1.0, 0.0,   1.0, 1.0,
	        1.0, -1.0, 0.0,    0.0, 1.0
        ]);

        // VAO
        this.vao = gl.createVertexArray();
        gl.bindVertexArray(this.vao);

            this.vbo = gl.createBuffer();
            gl.bindBuffer(gl.ARRAY_BUFFER, this.vbo);

                gl.bufferData(gl.ARRAY_BUFFER, quad, gl.STATIC_DRAW);
                gl.vertexAttribPointer(VertexAttributeEnum.AMC_ATTRIBUTE_POSITION, 3, gl.FLOAT, false, 5 * 4, 0 * 4);
                gl.enableVertexAttribArray(VertexAttributeEnum.AMC_ATTRIBUTE_POSITION);
                gl.vertexAttribPointer(VertexAttributeEnum.AMC_ATTRIBUTE_TEXCOORD, 2, gl.FLOAT, false, 5 * 4, 3 * 4);
                gl.enableVertexAttribArray(VertexAttributeEnum.AMC_ATTRIBUTE_TEXCOORD);

            gl.bindBuffer(gl.ARRAY_BUFFER, null);

        gl.bindVertexArray(null);


        this.texture = loadGLTexture(textureFilename);
        if(this.texture == null)
        {
            alert("Loading marble texture failed!");
        }
        else
        {
            console.log("Loading marble texture succeded!");
        }
    }

    resize()
    {

    }

    draw(perspectiveProjectionMatrix)
    {
        if(this.texture == null || this.texture.loaded == false) 
        {
            return;
        }

        gl.useProgram(this.shaderProgramObject);

            // Transformation
            var modelMatrix = mat4.create();
            var viewMatrix = mat4.create();

            mat4.translate(viewMatrix, viewMatrix, [0.0, 0.0, -5.0]);

            gl.uniformMatrix4fv(this.modelMatrixUniform, false, modelMatrix);
            gl.uniformMatrix4fv(this.viewMatrixUniform, false, viewMatrix);
            gl.uniformMatrix4fv(this.projectionMatrixUniform, false, perspectiveProjectionMatrix);

            gl.activeTexture(gl.TEXTURE0);
            gl.bindTexture(gl.TEXTURE_2D, this.texture);
            gl.uniform1i(this.textureSamplerUniform, 0);

            gl.bindVertexArray(this.vao);

                gl.drawArrays(gl.TRIANGLE_FAN, 0, 4);

            gl.bindVertexArray(null);

            gl.bindTexture(gl.TEXTURE_2D, null);

        gl.useProgram(null);

        this.update();
    }

    update()
    {

    }

    uninitialize()
    {
        if(this.shaderProgramObject)
        {
            gl.useProgram(this.shaderProgramObject);
            var shaderObjects = gl.getAttachedShaders(this.shaderProgramObject);
            if(shaderObjects && shaderObjects.length > 0)
            {
                for(let i = 0; i < shaderObjects.length; i++)
                {
                    gl.detachShader(this.shaderProgramObject, shaderObjects[i]);
                    gl.deleteShader(shaderObjects[i]);
                    shaderObjects[i] = null;
                }
            }

            gl.useProgram(null);
            gl.deleteProgram(this.shaderProgramObject);
            this.shaderProgramObject = null;
        }

        if(this.vbo)
        {
            gl.deleteBuffer(this.vbo);
            this.vbo = null;
        }

        if(this.vao)
        {
            gl.deleteVertexArray(this.vao);
            this.vao = null;
        }

        if(this.texture)
        {
            gl.deleteTexture(this.texture);
            this.texture = null;
        }
    }
};


// Sample Effect with FBO adjustments
class Cube
{
    // Pipeline related variables
    shaderProgramObject = null;

    vao = null;
    vbo_position = null;
    vbo_texcoord = null;

    // Uniforms 
    modelMatrixUniform = null;
    viewMatrixUniform = null;
    projectionMatrixUniform = null;
    textureSamplerUniform = null;

    // Resources
    perspectiveProjectionMatrix = null;
    texture = null;
    angleCube = 0.0;

    // Only for FBO render
    FBO_FLAG = FBO_FLAGS.FBO_DISABLE;
    fbo = null;
    rbo = null;
    height = 0;
    width = 0;

    // Methods
    initialize()
    {
        // Vertex Shader
        var vertexShaderSourceCode = 
        "#version 300 es" +
        "\n" +
        "precision highp float;" +
        "precision highp int;" +
        "\n" +
        "uniform mat4 uModelMatrix;" +
        "uniform mat4 uViewMatrix;" +
        "uniform mat4 uProjectionMatrix;" +
        "\n" +
        "in vec4 aPosition;" +
        "in vec2 aTexCoord;" +
        "out vec2 oTexCoord;" +
        "\n" +
        "void main(void)" +
        "{" +
        "   oTexCoord = aTexCoord;" +
        "   gl_Position = uProjectionMatrix * uViewMatrix * uModelMatrix * aPosition;" +
        "}";

        var vertexShaderObject = gl.createShader(gl.VERTEX_SHADER);
        gl.shaderSource(vertexShaderObject, vertexShaderSourceCode);
        gl.compileShader(vertexShaderObject);

        if(gl.getShaderParameter(vertexShaderObject, gl.COMPILE_STATUS) == false)
        {
            var error = gl.getShaderInfoLog(vertexShaderObject);
            if(error.length > 0)
            {
                var log = "Vertex Shader Compilation Error : " + error;
                alert(log); 
            }
            this.uninitialize();
        }
        else
        {
            console.log("Vartex Shader Compiled Successfully!\n");
        }

        // Fragment Shader
        var fragmentShaderSourceCode = 
        "#version 300 es" +
        "\n" +
        "precision highp float;" +
        "precision highp int;" +
        "\n" +
        "uniform sampler2D uTextureSampler;" +
        "\n" +
        "in vec2 oTexCoord;" +
        "out vec4 FragColor;" +
        "\n" +
        "void main(void)" +
        "{" +
        "	FragColor = vec4(1.0) * texture(uTextureSampler, oTexCoord);" +
        "}";

        var fragmentShaderObject = gl.createShader(gl.FRAGMENT_SHADER);
        gl.shaderSource(fragmentShaderObject, fragmentShaderSourceCode);
        gl.compileShader(fragmentShaderObject);

        if(gl.getShaderParameter(fragmentShaderObject, gl.COMPILE_STATUS) == false)
        {
            var error = gl.getShaderInfoLog(fragmentShaderObject);
            if(error.length > 0)
            {
                var log = "Fragment Shader Compilation Error : " + error;
                alert(log); 
            }
            this.uninitialize();
        }
        else
        {
            console.log("Fragment Shader Compiled Successfully!\n");
        }

        // Shader Program
        this.shaderProgramObject = gl.createProgram();
        gl.attachShader(this.shaderProgramObject, vertexShaderObject);
        gl.attachShader(this.shaderProgramObject, fragmentShaderObject);

        gl.bindAttribLocation(this.shaderProgramObject, VertexAttributeEnum.AMC_ATTRIBUTE_POSITION, "aPosition");
        gl.bindAttribLocation(this.shaderProgramObject, VertexAttributeEnum.AMC_ATTRIBUTE_TEXCOORD, "aTexCoord");

        gl.linkProgram(this.shaderProgramObject);

        if(gl.getProgramParameter(this.shaderProgramObject, gl.LINK_STATUS) == false)
        {
            var error = gl.getProgramInfoLog(this.shaderProgramObject);
            if(error.length > 0)
            {
                var log = "Shader Program Linking Error : " + error;
                alert(log); 
            }
            this.uninitialize();
        }
        else
        {
            console.log("Shader Program Linked Successfully!\n");
        }

        // Uniform 
        this.modelMatrixUniform = gl.getUniformLocation(this.shaderProgramObject, "uModelMatrix");
        this.viewMatrixUniform = gl.getUniformLocation(this.shaderProgramObject, "uViewMatrix");
	    this.projectionMatrixUniform = gl.getUniformLocation(this.shaderProgramObject, "uProjectionMatrix");
        this.textureSamplerUniform = gl.getUniformLocation(this.shaderProgramObject, "uTextureSampler");

        // Geometry Attribute Declarations
        var cube_position = new Float32Array
        ([
	    	// top
	    	1.0, 1.0, -1.0,
	    	-1.0, 1.0, -1.0,
	    	-1.0, 1.0, 1.0,
	    	1.0, 1.0, 1.0,
	    	// bottom
	    	1.0, -1.0, -1.0,
	    	-1.0, -1.0, -1.0,
	    	-1.0, -1.0,  1.0,
	    	1.0, -1.0,  1.0,
	    	// front
	    	1.0, 1.0, 1.0,
	    	-1.0, 1.0, 1.0,
	    	-1.0, -1.0, 1.0,
	    	1.0, -1.0, 1.0,
	    	// back
	    	1.0, 1.0, -1.0,
	    	-1.0, 1.0, -1.0,
	    	-1.0, -1.0, -1.0,
	    	1.0, -1.0, -1.0,
	    	// right
	    	1.0, 1.0, -1.0,
	    	1.0, 1.0, 1.0,
	    	1.0, -1.0, 1.0,
	    	1.0, -1.0, -1.0,
	    	// left
	    	-1.0, 1.0, 1.0,
	    	-1.0, 1.0, -1.0,
	    	-1.0, -1.0, -1.0,
	    	-1.0, -1.0, 1.0
        ]);

        var cube_texcoord = new Float32Array
        ([
            0.0, 0.0,
            1.0, 0.0,
            1.0, 1.0,
            0.0, 1.0,

            0.0, 0.0,
            1.0, 0.0,
            1.0, 1.0,
            0.0, 1.0,

            0.0, 0.0,
            1.0, 0.0,
            1.0, 1.0,
            0.0, 1.0,

            0.0, 0.0,
            1.0, 0.0,
            1.0, 1.0,
            0.0, 1.0,

            0.0, 0.0,
            1.0, 0.0,
            1.0, 1.0,
            0.0, 1.0,

            0.0, 0.0,
            1.0, 0.0,
            1.0, 1.0,
            0.0, 1.0
        ]);


        // VAO
        this.vao = gl.createVertexArray();
        gl.bindVertexArray(this.vao);

            this.vbo_position = gl.createBuffer();
            gl.bindBuffer(gl.ARRAY_BUFFER, this.vbo_position);

                gl.bufferData(gl.ARRAY_BUFFER, cube_position, gl.STATIC_DRAW);
                gl.vertexAttribPointer(VertexAttributeEnum.AMC_ATTRIBUTE_POSITION, 3, gl.FLOAT, false, 0, 0);
                gl.enableVertexAttribArray(VertexAttributeEnum.AMC_ATTRIBUTE_POSITION);

            gl.bindBuffer(gl.ARRAY_BUFFER, null);

            this.vbo_texcoord = gl.createBuffer();
            gl.bindBuffer(gl.ARRAY_BUFFER, this.vbo_texcoord);

                gl.bufferData(gl.ARRAY_BUFFER, cube_texcoord, gl.STATIC_DRAW);
                gl.vertexAttribPointer(VertexAttributeEnum.AMC_ATTRIBUTE_TEXCOORD, 2, gl.FLOAT, false, 0, 0);
                gl.enableVertexAttribArray(VertexAttributeEnum.AMC_ATTRIBUTE_TEXCOORD);

            gl.bindBuffer(gl.ARRAY_BUFFER, null);

        gl.bindVertexArray(null);


        if(this.FBO_FLAG == FBO_FLAGS.FBO_DISPLAY)
        {
            // Initialize Scene which is going to be Texture.
            threeMovingLightsObject = new ThreeMovingLightsObject();
            // Create FBO texture with FBO width & height.
            this.texture = create_fbo(threeMovingLightsObject, 512, 512);
            threeMovingLightsObject.initialize();
        }

        this.perspectiveProjectionMatrix = mat4.create();
        gl.clearColor(1.0, 1.0, 1.0, 1.0);
        this.resize();        
    }

    resize()
    {
        if(this.FBO_FLAG == FBO_FLAGS.FBO_TEXTURE)
        {
            gl.viewport(0.0, 0.0, this.width, this.height);
            mat4.perspective(this.perspectiveProjectionMatrix, 45.0, parseFloat(this.width)/parseFloat(this.height), 0.1, 100.0);
        }
        else
        {
            if(bFullscreen == true)
            {
                canvas.width = window.innerWidth;
                canvas.height = window.innerHeight;
            }
            else
            {
                canvas.width = canvas_original_width;
                canvas.height = canvas_original_height;
            }

            if(canvas.height <= 0)
            {
                canvas.height = 1;
            }

            gl.viewport(0.0, 0.0, canvas.width, canvas.height);
            mat4.perspective(this.perspectiveProjectionMatrix, 45.0, parseFloat(canvas.width)/parseFloat(canvas.height), 0.1, 100.0);
        }
    }

    draw()
    {
        threeMovingLightsObject.draw();
        this.resize();
        gl.clearColor(1.0, 1.0, 1.0, 1.0);
        gl.clear(gl.COLOR_BUFFER_BIT | gl.DEPTH_BUFFER_BIT);

        gl.useProgram(this.shaderProgramObject);

            // Transformation
            var modelMatrix = mat4.create();
            var viewMatrix = mat4.create();

            mat4.rotateX(modelMatrix, modelMatrix, ((this.angleCube * Math.PI) / 180.0));
            mat4.rotateY(modelMatrix, modelMatrix, ((this.angleCube * Math.PI) / 180.0));
            mat4.rotateZ(modelMatrix, modelMatrix, ((this.angleCube * Math.PI) / 180.0));

            mat4.translate(viewMatrix, viewMatrix, [0.0, 0.0, -5.0]);

            gl.uniformMatrix4fv(this.modelMatrixUniform, false, modelMatrix);
            gl.uniformMatrix4fv(this.viewMatrixUniform, false, viewMatrix);
            gl.uniformMatrix4fv(this.projectionMatrixUniform, false, this.perspectiveProjectionMatrix);

            gl.activeTexture(gl.TEXTURE0);
            gl.bindTexture(gl.TEXTURE_2D, this.texture);
            gl.uniform1i(this.textureSamplerUniform, 0);

            gl.bindVertexArray(this.vao);

                gl.drawArrays(gl.TRIANGLE_FAN, 0, 4);
                gl.drawArrays(gl.TRIANGLE_FAN, 4, 4);
                gl.drawArrays(gl.TRIANGLE_FAN, 8, 4);
                gl.drawArrays(gl.TRIANGLE_FAN, 12, 4);
                gl.drawArrays(gl.TRIANGLE_FAN, 16, 4);
                gl.drawArrays(gl.TRIANGLE_FAN, 20, 4);

            gl.bindVertexArray(null);

            gl.bindTexture(gl.TEXTURE_2D, null);

        gl.useProgram(null);

        this.update();
    }

    update()
    {
        this.angleCube = this.angleCube + 0.1;
        if(this.angleCube >= 360.0)
        {
            this.angleCube = this.angleCube + 360.0;
        }
    }

    uninitialize()
    {
        if(this.shaderProgramObject)
        {
            gl.useProgram(this.shaderProgramObject);
            var shaderObjects = gl.getAttachedShaders(this.shaderProgramObject);
            if(shaderObjects && shaderObjects.length > 0)
            {
                for(let i = 0; i < shaderObjects.length; i++)
                {
                    gl.detachShader(this.shaderProgramObject, shaderObjects[i]);
                    gl.deleteShader(shaderObjects[i]);
                    shaderObjects[i] = null;
                }
            }

            gl.useProgram(null);
            gl.deleteProgram(this.shaderProgramObject);
            this.shaderProgramObject = null;
        }

        if(this.vbo_texcoord)
        {
            gl.deleteBuffer(this.vbo_texcoord);
            this.vbo_texcoord = null;
        }

        if(this.vbo_position)
        {
            gl.deleteBuffer(this.vbo_position);
            this.vbo_position = null;
        }

        if(this.vao)
        {
            gl.deleteVertexArray(this.vao);
            this.vao = null;
        }

        if (this.texture) 
        {
            gl.deleteTextures(this.texture);
            this.texture = null;
        }

        if (this.rbo) 
        {
            gl.deleteRenderbuffers(this.rbo);
            this.rbo = null;
        }

        if (this.fbo) 
        {
            gl.deleteFramebuffers(this.fbo);
            this.fbo = null;
        }
    }
};


class ThreeMovingLightsObject
{
    // Pipeline related variables
    shaderProgramObject = null;

    // Uniforms
    modelMatrixUniform = 0;
    viewMatrixUniform = 0;
    projectionMatrixUniform = 0;

    lightAmbientUniform = [];
    lightDiffuseUniform = [];
    lightSpecularUniform = [];
    lightPositionUniform = [];

    materialAmbientUniform = 0;
    materialDiffuseUniform = 0;
    materialSpecularUniform = 0;
    materialShininessUniform = 0;

    // Resources
    sphere = null;

    light = [];

    materialAmbient = new Float32Array([ 0.0, 0.0, 0.0 ]);
    materialDiffuse = new Float32Array([ 1.0, 1.0, 1.0 ]);
    materialSpecular = new Float32Array([ 1.0, 1.0, 1.0 ]);
    materialShininess = 128.0;

    perspectiveProjectionMatrix = null;

    lightAngleZero = 0.0;
    lightAngleOne = 0.0;
    lightAngleTwo = 0.0;

    // Only for FBO
    fbo = null;
    rbo = null;
    height = null;
    width = null;


    // Methods
    initialize()
    {
        // Vertex Shader
        var vertexShaderSourceCode = 
        "#version 300 es" +
        "\n" +
        "precision highp float;" +
        "precision highp int;" +
        "\n" +
		"uniform mat4 uModelMatrix;" +
		"uniform mat4 uViewMatrix;" +
		"uniform mat4 uProjectionMatrix;" +
		"uniform vec4 uLightPosition[3];" +
        "\n" +
        "in vec4 aPosition;" +
		"in vec3 aNormal;" +
		"out vec3 oTransformedNormals;" +
		"out vec3 oLightDirection[3];" +
		"out vec3 oViewerVector;" +
        "\n" +
		"void main(void)" +
		"{" +
		"   vec4 eyeCoordinates = uViewMatrix * uModelMatrix * aPosition;" +
		"   oTransformedNormals = normalize(mat3(uViewMatrix * uModelMatrix) * aNormal);" +
		"   oViewerVector = normalize(-eyeCoordinates.xyz);" +
		"   for(int i = 0; i < 3; i++)" +
		"   {" +
		"       oLightDirection[i] = normalize(vec3(uLightPosition[i] - eyeCoordinates));" +
		"   }" +
		"   gl_Position = uProjectionMatrix * uViewMatrix * uModelMatrix * aPosition;" +
		"}";

        var vertexShaderObject = gl.createShader(gl.VERTEX_SHADER);
        gl.shaderSource(vertexShaderObject, vertexShaderSourceCode);
        gl.compileShader(vertexShaderObject);

        if(gl.getShaderParameter(vertexShaderObject, gl.COMPILE_STATUS) == false)
        {
            var error = gl.getShaderInfoLog(vertexShaderObject);
            if(error.length > 0)
            {
                var log = "Vertex Shader Compilation Error : " + error;
                alert(log); 
            }
            this.uninitialize();
        }
        else
        {
            console.log("Vartex Shader Compiled Successfully!\n");
        }

        // Fragment Shader
        var fragmentShaderSourceCode = 
        "#version 300 es" +
        "\n" +
        "precision highp float;" +
        "precision highp int;" +
        "\n" +
        "uniform vec3 uLightAmbient[3];" +
        "uniform vec3 uLightDiffuse[3];" +
        "uniform vec3 uLightSpecular[3];" +
        "uniform vec3 uMaterialAmbient;" +
        "uniform vec3 uMaterialDiffuse;" +
        "uniform vec3 uMaterialSpecular;" +
        "uniform float uMaterialShininess;" +
        "\n" +
        "in vec3 oTransformedNormals;" +
        "in vec3 oLightDirection[3];" +
        "in vec3 oViewerVector;" +
        "out vec4 FragColor;" +
        "\n" +
        "void main(void)" +
        "{" +
        "   vec3 phongADSLight;" +
        "   vec3 normalizedTransformedNormals = normalize(oTransformedNormals);" +
        "   vec3 normalizedLightDirection[3];" +
        "   normalizedLightDirection[0] = normalize(oLightDirection[0]);" +
        "   normalizedLightDirection[1] = normalize(oLightDirection[1]);" +
        "   normalizedLightDirection[2] = normalize(oLightDirection[2]);" +
        "   vec3 normalizedViewerVector = normalize(oViewerVector);" +
        "   vec3 reflectionVector[3];" +
        "   vec3 ambientLight[3];" +
        "   vec3 diffuseLight[3];" +
        "   vec3 specularLight[3];" +
        "   for(int i = 0; i < 3; i++)" +
        "   {" +
        "       reflectionVector[i] = reflect(-normalizedLightDirection[i], oTransformedNormals);" +
        "       ambientLight[i] = uLightAmbient[i] * uMaterialAmbient;" +
        "       diffuseLight[i] = uLightDiffuse[i] * uMaterialDiffuse * max(dot(normalizedLightDirection[i], oTransformedNormals), 0.0);" +
        "       specularLight[i] = uLightSpecular[i] * uMaterialSpecular * pow(max(dot(reflectionVector[i], oViewerVector), 0.0), uMaterialShininess);" +
        "       phongADSLight = phongADSLight + ambientLight[i] + diffuseLight[i] + specularLight[i];" +
        "   }" +
        "   FragColor = vec4(phongADSLight, 1.0);" +
        "}";

        var fragmentShaderObject = gl.createShader(gl.FRAGMENT_SHADER);
        gl.shaderSource(fragmentShaderObject, fragmentShaderSourceCode);
        gl.compileShader(fragmentShaderObject);

        if(gl.getShaderParameter(fragmentShaderObject, gl.COMPILE_STATUS) == false)
        {
            var error = gl.getShaderInfoLog(fragmentShaderObject);
            if(error.length > 0)
            {
                var log = "Fragment Shader Compilation Error : " + error;
                alert(log); 
            }
            this.uninitialize();
        }
        else
        {
            console.log("Fragment Shader Compiled Successfully!\n");
        }

        // Shader Program
        this.shaderProgramObject = gl.createProgram();
        gl.attachShader(this.shaderProgramObject, vertexShaderObject);
        gl.attachShader(this.shaderProgramObject, fragmentShaderObject);

        gl.bindAttribLocation(this.shaderProgramObject, VertexAttributeEnum.AMC_ATTRIBUTE_POSITION, "aPosition");
        gl.bindAttribLocation(this.shaderProgramObject, VertexAttributeEnum.AMC_ATTRIBUTE_NORMAL, "aNormal");

        gl.linkProgram(this.shaderProgramObject);

        if(gl.getProgramParameter(this.shaderProgramObject, gl.LINK_STATUS) == false)
        {
            var error = gl.getProgramInfoLog(this.shaderProgramObject);
            if(error.length > 0)
            {
                var log = "Shader Program Linking Error : " + error;
                alert(log); 
            }
            this.uninitialize();
        }
        else
        {
            console.log("Shader Program Linked Successfully!\n");
        }

        // Uniform 
	    this.modelMatrixUniform = gl.getUniformLocation(this.shaderProgramObject, "uModelMatrix");
	    this.viewMatrixUniform = gl.getUniformLocation(this.shaderProgramObject, "uViewMatrix");
	    this.projectionMatrixUniform = gl.getUniformLocation(this.shaderProgramObject, "uProjectionMatrix");
	    this.lightAmbientUniform[0] = gl.getUniformLocation(this.shaderProgramObject, "uLightAmbient[0]");
	    this.lightDiffuseUniform[0] = gl.getUniformLocation(this.shaderProgramObject, "uLightDiffuse[0]");
	    this.lightSpecularUniform[0] = gl.getUniformLocation(this.shaderProgramObject, "uLightSpecular[0]");
	    this.lightPositionUniform[0] = gl.getUniformLocation(this.shaderProgramObject, "uLightPosition[0]");
	    this.lightAmbientUniform[1] = gl.getUniformLocation(this.shaderProgramObject, "uLightAmbient[1]");
	    this.lightDiffuseUniform[1] = gl.getUniformLocation(this.shaderProgramObject, "uLightDiffuse[1]");
	    this.lightSpecularUniform[1] = gl.getUniformLocation(this.shaderProgramObject, "uLightSpecular[1]");
	    this.lightPositionUniform[1] = gl.getUniformLocation(this.shaderProgramObject, "uLightPosition[1]");
	    this.lightAmbientUniform[2] = gl.getUniformLocation(this.shaderProgramObject, "uLightAmbient[2]");
	    this.lightDiffuseUniform[2] = gl.getUniformLocation(this.shaderProgramObject, "uLightDiffuse[2]");
	    this.lightSpecularUniform[2] = gl.getUniformLocation(this.shaderProgramObject, "uLightSpecular[2]");
	    this.lightPositionUniform[2] = gl.getUniformLocation(this.shaderProgramObject, "uLightPosition[2]");
	    this.materialAmbientUniform = gl.getUniformLocation(this.shaderProgramObject, "uMaterialAmbient");
	    this.materialDiffuseUniform = gl.getUniformLocation(this.shaderProgramObject, "uMaterialDiffuse");
	    this.materialSpecularUniform = gl.getUniformLocation(this.shaderProgramObject, "uMaterialSpecular");
	    this.materialShininessUniform = gl.getUniformLocation(this.shaderProgramObject, "uMaterialShininess");

        // Geometry Attribute Declarations
        this.sphere = new Mesh();
        makeSphere(this.sphere, 1.0, 30, 30);

        this.light[0] = new Light();
	    this.light[1] = new Light();
	    this.light[2] = new Light();
        this.light[0].ambient = new Float32Array([0.0, 0.0, 0.0]);
	    this.light[1].ambient = new Float32Array([0.0, 0.0, 0.0]);
	    this.light[2].ambient = new Float32Array([0.0, 0.0, 0.0]);
	    this.light[0].diffuse = new Float32Array([1.0, 0.0, 0.0]);
	    this.light[1].diffuse = new Float32Array([0.0, 1.0, 0.0]);
	    this.light[2].diffuse = new Float32Array([0.0, 0.0, 1.0]);
	    this.light[0].specular = new Float32Array([1.0, 0.0, 0.0]);
	    this.light[1].specular = new Float32Array([0.0, 1.0, 0.0]);
	    this.light[2].specular = new Float32Array([0.0, 0.0, 1.0]);
	    this.light[0].position = new Float32Array([0.0, 0.0, 0.0, 1.0]);
	    this.light[1].position = new Float32Array([0.0, 0.0, 0.0, 1.0]);
	    this.light[2].position = new Float32Array([0.0, 0.0, 0.0, 1.0]);

        this.perspectiveProjectionMatrix = mat4.create();
        gl.clearColor(0.0, 0.0, 0.0, 1.0);
        this.resize();
    }

    resize()
    {
        gl.viewport(0.0, 0.0, this.width, this.height);
        mat4.perspective(this.perspectiveProjectionMatrix, 45.0, parseFloat(this.width)/parseFloat(this.height), 0.1, 100.0);
    }

    draw()
    {
        gl.bindFramebuffer(gl.FRAMEBUFFER, this.fbo);
        gl.clearColor(0.0, 0.0, 0.0, 1.0);
        this.resize();
        gl.clear(gl.COLOR_BUFFER_BIT | gl.DEPTH_BUFFER_BIT);

        // Transformation
        var modelMatrix = mat4.create();
        mat4.translate(modelMatrix, modelMatrix, [0.0, 0.0, -3.0]); 

        var viewMatrix = mat4.create();


        gl.useProgram(this.shaderProgramObject);

            gl.uniformMatrix4fv(this.modelMatrixUniform, false, modelMatrix);
            gl.uniformMatrix4fv(this.viewMatrixUniform, false, viewMatrix);
            gl.uniformMatrix4fv(this.projectionMatrixUniform, false, this.perspectiveProjectionMatrix);

            gl.uniform3fv(this.lightAmbientUniform[0], this.light[0].ambient);
            gl.uniform3fv(this.lightDiffuseUniform[0], this.light[0].diffuse);
            gl.uniform3fv(this.lightSpecularUniform[0], this.light[0].specular);
            gl.uniform4fv(this.lightPositionUniform[0], this.light[0].position);
            gl.uniform3fv(this.lightAmbientUniform[1], this.light[1].ambient);
            gl.uniform3fv(this.lightDiffuseUniform[1], this.light[1].diffuse);
            gl.uniform3fv(this.lightSpecularUniform[1], this.light[1].specular);
            gl.uniform4fv(this.lightPositionUniform[1], this.light[1].position);
            gl.uniform3fv(this.lightAmbientUniform[2], this.light[2].ambient);
            gl.uniform3fv(this.lightDiffuseUniform[2], this.light[2].diffuse);
            gl.uniform3fv(this.lightSpecularUniform[2], this.light[2].specular);
            gl.uniform4fv(this.lightPositionUniform[2], this.light[2].position);
            gl.uniform3fv(this.materialAmbientUniform, this.materialAmbient);
            gl.uniform3fv(this.materialDiffuseUniform, this.materialDiffuse);
            gl.uniform3fv(this.materialSpecularUniform, this.materialSpecular);
            gl.uniform1f(this.materialShininessUniform, this.materialShininess);

        this.sphere.draw();

        gl.useProgram(null);

        gl.bindFramebuffer(gl.FRAMEBUFFER, null);

        this.update();
    }

    update()
    {
        this.light[0].position[0] = 0.0;
        this.light[0].position[1] = 5.0 * Math.sin(this.lightAngleZero);
        this.light[0].position[2] = 5.0 * Math.cos(this.lightAngleZero);
        this.light[0].position[3] = 1.0;

        this.lightAngleZero = this.lightAngleZero + 0.03;
        if (this.lightAngleZero > 360.0) 
        {
            this.lightAngleZero = this.lightAngleZero - 360.0;
        }

        this.light[1].position[0] = 5.0 * Math.sin(this.lightAngleOne);
        this.light[1].position[1] = 0.0;
        this.light[1].position[2] = 5.0 * Math.cos(this.lightAngleOne);
        this.light[1].position[3] = 1.0;

        this.lightAngleOne = this.lightAngleOne + 0.03;
        if (this.lightAngleOne > 360.0)
        {
            this.lightAngleOne = this.lightAngleOne - 360.0;
        }

        this.light[2].position[0] = 5.0 * Math.sin(this.lightAngleTwo);
        this.light[2].position[1] = 5.0 * Math.cos(this.lightAngleTwo);
        this.light[2].position[2] = 0.0;
        this.light[2].position[3] = 1.0;
    
        this.lightAngleTwo = this.lightAngleTwo + 0.03;
        if (this.lightAngleTwo > 360.0)
        {
            this.lightAngleTwo = this.lightAngleTwo - 360.0;
        }
    }

    uninitialize()
    {
        if(this.shaderProgramObject)
        {
            gl.useProgram(this.shaderProgramObject);
            var shaderObjects = gl.getAttachedShaders(this.shaderProgramObject);
            if(shaderObjects && shaderObjects.length > 0)
            {
                for(let i = 0; i < shaderObjects.length; i++)
                {
                    gl.detachShader(this.shaderProgramObject, shaderObjects[i]);
                    gl.deleteShader(shaderObjects[i]);
                    shaderObjects[i] = null;
                }
            }

            gl.useProgram(null);
            gl.deleteProgram(this.shaderProgramObject);
            this.shaderProgramObject = null;
        }

        if (this.rbo) 
        {
            gl.deleteRenderbuffers(this.rbo);
            this.rbo = null;
        }

        if (this.fbo) 
        {
            gl.deleteFramebuffers(this.fbo);
            this.fbo = null;
        }
    }
};    


class AtmosphericScattering
{
    // Pipeline related variables
    shaderProgramObject = null;

    vao = null;
    vbo = null;

    // Uniforms 
    modelMatrixUniform = null;
    viewMatrixUniform = null;
    projectionMatrixUniform = null;

    textureSamplerUniform = null;

    // Resources
    texture = null;


    // Methods
    initialize(textureFilename)
    {
        // Vertex Shader
        var vertexShaderSourceCode = 
        "#version 300 es" +
        "\n" +
        "precision highp float;" +
        "precision highp int;" +
        "\n" +
        "uniform mat4 uModelMatrix;" +
        "uniform mat4 uViewMatrix;" +
        "uniform mat4 uProjectionMatrix;" +
        "\n" +
        "in vec4 aPosition;" +
        "in vec2 aTexCoord;" +
        "out vec2 oTexCoord;" +
        "\n" +
        "void main(void)" +
        "{" +
        "   oTexCoord = aTexCoord;" +
        "   gl_Position = uProjectionMatrix * uViewMatrix * uModelMatrix * aPosition;" +
        "}";

        var vertexShaderObject = gl.createShader(gl.VERTEX_SHADER);
        gl.shaderSource(vertexShaderObject, vertexShaderSourceCode);
        gl.compileShader(vertexShaderObject);

        if(gl.getShaderParameter(vertexShaderObject, gl.COMPILE_STATUS) == false)
        {
            var error = gl.getShaderInfoLog(vertexShaderObject);
            if(error.length > 0)
            {
                var log = "Vertex Shader Compilation Error : " + error;
                alert(log); 
            }
            this.uninitialize();
        }
        else
        {
            console.log("Vartex Shader Compiled Successfully!\n");
        }

        // Fragment Shader
        var fragmentShaderSourceCode = 
        "#version 300 es" +
        "\n" +
        "precision highp float;" +
        "precision highp int;" +
        "\n" +
        "uniform sampler2D uTextureSampler;" +
        "\n" +
        "in vec2 oTexCoord;" +
        "out vec4 FragColor;" +
        "\n" +
        "void main(void)" +
        "{" +
        "	FragColor = texture(uTextureSampler, oTexCoord);" +
        "}";

        var fragmentShaderObject = gl.createShader(gl.FRAGMENT_SHADER);
        gl.shaderSource(fragmentShaderObject, fragmentShaderSourceCode);
        gl.compileShader(fragmentShaderObject);

        if(gl.getShaderParameter(fragmentShaderObject, gl.COMPILE_STATUS) == false)
        {
            var error = gl.getShaderInfoLog(fragmentShaderObject);
            if(error.length > 0)
            {
                var log = "Fragment Shader Compilation Error : " + error;
                alert(log); 
            }
            this.uninitialize();
        }
        else
        {
            console.log("Fragment Shader Compiled Successfully!\n");
        }

        // Shader Program
        this.shaderProgramObject = gl.createProgram();
        gl.attachShader(this.shaderProgramObject, vertexShaderObject);
        gl.attachShader(this.shaderProgramObject, fragmentShaderObject);

        gl.bindAttribLocation(this.shaderProgramObject, VertexAttributeEnum.AMC_ATTRIBUTE_POSITION, "aPosition");
        gl.bindAttribLocation(this.shaderProgramObject, VertexAttributeEnum.AMC_ATTRIBUTE_TEXCOORD, "aTexCoord");

        gl.linkProgram(this.shaderProgramObject);

        if(gl.getProgramParameter(this.shaderProgramObject, gl.LINK_STATUS) == false)
        {
            var error = gl.getProgramInfoLog(this.shaderProgramObject);
            if(error.length > 0)
            {
                var log = "Shader Program Linking Error : " + error;
                alert(log); 
            }
            this.uninitialize();
        }
        else
        {
            console.log("Shader Program Linked Successfully!\n");
        }

        // Uniform 
        this.modelMatrixUniform = gl.getUniformLocation(this.shaderProgramObject, "uModelMatrix");
        this.viewMatrixUniform = gl.getUniformLocation(this.shaderProgramObject, "uViewMatrix");
	    this.projectionMatrixUniform = gl.getUniformLocation(this.shaderProgramObject, "uProjectionMatrix");
	    this.textureSamplerUniform = gl.getUniformLocation(this.shaderProgramObject, "uTextureSampler");


        // Geometry Attribute Declarations
        var quad = new Float32Array
        ([
	        1.0, 1.0, 0.0,     0.0, 0.0,
	        -1.0, 1.0, 0.0,    1.0, 0.0,
	        -1.0, -1.0, 0.0,   1.0, 1.0,
	        1.0, -1.0, 0.0,    0.0, 1.0
        ]);

        // VAO
        this.vao = gl.createVertexArray();
        gl.bindVertexArray(this.vao);

            this.vbo = gl.createBuffer();
            gl.bindBuffer(gl.ARRAY_BUFFER, this.vbo);

                gl.bufferData(gl.ARRAY_BUFFER, quad, gl.STATIC_DRAW);
                gl.vertexAttribPointer(VertexAttributeEnum.AMC_ATTRIBUTE_POSITION, 3, gl.FLOAT, false, 5 * 4, 0 * 4);
                gl.enableVertexAttribArray(VertexAttributeEnum.AMC_ATTRIBUTE_POSITION);
                gl.vertexAttribPointer(VertexAttributeEnum.AMC_ATTRIBUTE_TEXCOORD, 2, gl.FLOAT, false, 5 * 4, 3 * 4);
                gl.enableVertexAttribArray(VertexAttributeEnum.AMC_ATTRIBUTE_TEXCOORD);

            gl.bindBuffer(gl.ARRAY_BUFFER, null);

        gl.bindVertexArray(null);


        this.texture = loadGLTexture(textureFilename);
        if(this.texture == null)
        {
            alert("Loading marble texture failed!");
        }
        else
        {
            console.log("Loading marble texture succeded!");
        }
    }

    resize()
    {

    }

    draw(perspectiveProjectionMatrix)
    {
        if(this.texture == null || this.texture.loaded == false) 
        {
            return;
        }

        gl.useProgram(this.shaderProgramObject);

            // Transformation
            var modelMatrix = mat4.create();
            var viewMatrix = mat4.create();

            mat4.translate(viewMatrix, viewMatrix, [0.0, 0.0, -5.0]);

            gl.uniformMatrix4fv(this.modelMatrixUniform, false, modelMatrix);
            gl.uniformMatrix4fv(this.viewMatrixUniform, false, viewMatrix);
            gl.uniformMatrix4fv(this.projectionMatrixUniform, false, perspectiveProjectionMatrix);

            gl.activeTexture(gl.TEXTURE0);
            gl.bindTexture(gl.TEXTURE_2D, this.texture);
            gl.uniform1i(this.textureSamplerUniform, 0);

            gl.bindVertexArray(this.vao);

                gl.drawArrays(gl.TRIANGLE_FAN, 0, 4);

            gl.bindVertexArray(null);

            gl.bindTexture(gl.TEXTURE_2D, null);

        gl.useProgram(null);

        this.update();
    }

    update()
    {

    }

    uninitialize()
    {
        if(this.shaderProgramObject)
        {
            gl.useProgram(this.shaderProgramObject);
            var shaderObjects = gl.getAttachedShaders(this.shaderProgramObject);
            if(shaderObjects && shaderObjects.length > 0)
            {
                for(let i = 0; i < shaderObjects.length; i++)
                {
                    gl.detachShader(this.shaderProgramObject, shaderObjects[i]);
                    gl.deleteShader(shaderObjects[i]);
                    shaderObjects[i] = null;
                }
            }

            gl.useProgram(null);
            gl.deleteProgram(this.shaderProgramObject);
            this.shaderProgramObject = null;
        }

        if(this.vbo)
        {
            gl.deleteBuffer(this.vbo);
            this.vbo = null;
        }

        if(this.vao)
        {
            gl.deleteVertexArray(this.vao);
            this.vao = null;
        }

        if(this.texture)
        {
            gl.deleteTexture(this.texture);
            this.texture = null;
        }
    }
};


class Rain
{
    // Pipeline related variables
    shaderProgramObject = null;

    vao = null;
    vbo = null;

    // Uniforms 
    modelMatrixUniform = null;
    viewMatrixUniform = null;
    projectionMatrixUniform = null;

    textureSamplerUniform = null;

    // Resources
    texture = null;


    // Methods
    initialize(textureFilename)
    {
        // Vertex Shader
        var vertexShaderSourceCode = 
        "#version 300 es" +
        "\n" +
        "precision highp float;" +
        "precision highp int;" +
        "\n" +
        "uniform mat4 uModelMatrix;" +
        "uniform mat4 uViewMatrix;" +
        "uniform mat4 uProjectionMatrix;" +
        "\n" +
        "in vec4 aPosition;" +
        "in vec2 aTexCoord;" +
        "out vec2 oTexCoord;" +
        "\n" +
        "void main(void)" +
        "{" +
        "   oTexCoord = aTexCoord;" +
        "   gl_Position = uProjectionMatrix * uViewMatrix * uModelMatrix * aPosition;" +
        "}";

        var vertexShaderObject = gl.createShader(gl.VERTEX_SHADER);
        gl.shaderSource(vertexShaderObject, vertexShaderSourceCode);
        gl.compileShader(vertexShaderObject);

        if(gl.getShaderParameter(vertexShaderObject, gl.COMPILE_STATUS) == false)
        {
            var error = gl.getShaderInfoLog(vertexShaderObject);
            if(error.length > 0)
            {
                var log = "Vertex Shader Compilation Error : " + error;
                alert(log); 
            }
            this.uninitialize();
        }
        else
        {
            console.log("Vartex Shader Compiled Successfully!\n");
        }

        // Fragment Shader
        var fragmentShaderSourceCode = 
        "#version 300 es" +
        "\n" +
        "precision highp float;" +
        "precision highp int;" +
        "\n" +
        "uniform sampler2D uTextureSampler;" +
        "\n" +
        "in vec2 oTexCoord;" +
        "out vec4 FragColor;" +
        "\n" +
        "void main(void)" +
        "{" +
        "	FragColor = texture(uTextureSampler, oTexCoord);" +
        "}";

        var fragmentShaderObject = gl.createShader(gl.FRAGMENT_SHADER);
        gl.shaderSource(fragmentShaderObject, fragmentShaderSourceCode);
        gl.compileShader(fragmentShaderObject);

        if(gl.getShaderParameter(fragmentShaderObject, gl.COMPILE_STATUS) == false)
        {
            var error = gl.getShaderInfoLog(fragmentShaderObject);
            if(error.length > 0)
            {
                var log = "Fragment Shader Compilation Error : " + error;
                alert(log); 
            }
            this.uninitialize();
        }
        else
        {
            console.log("Fragment Shader Compiled Successfully!\n");
        }

        // Shader Program
        this.shaderProgramObject = gl.createProgram();
        gl.attachShader(this.shaderProgramObject, vertexShaderObject);
        gl.attachShader(this.shaderProgramObject, fragmentShaderObject);

        gl.bindAttribLocation(this.shaderProgramObject, VertexAttributeEnum.AMC_ATTRIBUTE_POSITION, "aPosition");
        gl.bindAttribLocation(this.shaderProgramObject, VertexAttributeEnum.AMC_ATTRIBUTE_TEXCOORD, "aTexCoord");

        gl.linkProgram(this.shaderProgramObject);

        if(gl.getProgramParameter(this.shaderProgramObject, gl.LINK_STATUS) == false)
        {
            var error = gl.getProgramInfoLog(this.shaderProgramObject);
            if(error.length > 0)
            {
                var log = "Shader Program Linking Error : " + error;
                alert(log); 
            }
            this.uninitialize();
        }
        else
        {
            console.log("Shader Program Linked Successfully!\n");
        }

        // Uniform 
        this.modelMatrixUniform = gl.getUniformLocation(this.shaderProgramObject, "uModelMatrix");
        this.viewMatrixUniform = gl.getUniformLocation(this.shaderProgramObject, "uViewMatrix");
	    this.projectionMatrixUniform = gl.getUniformLocation(this.shaderProgramObject, "uProjectionMatrix");
	    this.textureSamplerUniform = gl.getUniformLocation(this.shaderProgramObject, "uTextureSampler");


        // Geometry Attribute Declarations
        var quad = new Float32Array
        ([
	        1.0, 1.0, 0.0,     0.0, 0.0,
	        -1.0, 1.0, 0.0,    1.0, 0.0,
	        -1.0, -1.0, 0.0,   1.0, 1.0,
	        1.0, -1.0, 0.0,    0.0, 1.0
        ]);

        // VAO
        this.vao = gl.createVertexArray();
        gl.bindVertexArray(this.vao);

            this.vbo = gl.createBuffer();
            gl.bindBuffer(gl.ARRAY_BUFFER, this.vbo);

                gl.bufferData(gl.ARRAY_BUFFER, quad, gl.STATIC_DRAW);
                gl.vertexAttribPointer(VertexAttributeEnum.AMC_ATTRIBUTE_POSITION, 3, gl.FLOAT, false, 5 * 4, 0 * 4);
                gl.enableVertexAttribArray(VertexAttributeEnum.AMC_ATTRIBUTE_POSITION);
                gl.vertexAttribPointer(VertexAttributeEnum.AMC_ATTRIBUTE_TEXCOORD, 2, gl.FLOAT, false, 5 * 4, 3 * 4);
                gl.enableVertexAttribArray(VertexAttributeEnum.AMC_ATTRIBUTE_TEXCOORD);

            gl.bindBuffer(gl.ARRAY_BUFFER, null);

        gl.bindVertexArray(null);


        this.texture = loadGLTexture(textureFilename);
        if(this.texture == null)
        {
            alert("Loading marble texture failed!");
        }
        else
        {
            console.log("Loading marble texture succeded!");
        }
    }

    resize()
    {

    }

    draw(perspectiveProjectionMatrix)
    {
        if(this.texture == null || this.texture.loaded == false) 
        {
            return;
        }

        gl.useProgram(this.shaderProgramObject);

            // Transformation
            var modelMatrix = mat4.create();
            var viewMatrix = mat4.create();

            mat4.translate(viewMatrix, viewMatrix, [0.0, 0.0, -5.0]);

            gl.uniformMatrix4fv(this.modelMatrixUniform, false, modelMatrix);
            gl.uniformMatrix4fv(this.viewMatrixUniform, false, viewMatrix);
            gl.uniformMatrix4fv(this.projectionMatrixUniform, false, perspectiveProjectionMatrix);

            gl.activeTexture(gl.TEXTURE0);
            gl.bindTexture(gl.TEXTURE_2D, this.texture);
            gl.uniform1i(this.textureSamplerUniform, 0);

            gl.bindVertexArray(this.vao);

                gl.drawArrays(gl.TRIANGLE_FAN, 0, 4);

            gl.bindVertexArray(null);

            gl.bindTexture(gl.TEXTURE_2D, null);

        gl.useProgram(null);

        this.update();
    }

    update()
    {

    }

    uninitialize()
    {
        if(this.shaderProgramObject)
        {
            gl.useProgram(this.shaderProgramObject);
            var shaderObjects = gl.getAttachedShaders(this.shaderProgramObject);
            if(shaderObjects && shaderObjects.length > 0)
            {
                for(let i = 0; i < shaderObjects.length; i++)
                {
                    gl.detachShader(this.shaderProgramObject, shaderObjects[i]);
                    gl.deleteShader(shaderObjects[i]);
                    shaderObjects[i] = null;
                }
            }

            gl.useProgram(null);
            gl.deleteProgram(this.shaderProgramObject);
            this.shaderProgramObject = null;
        }

        if(this.vbo)
        {
            gl.deleteBuffer(this.vbo);
            this.vbo = null;
        }

        if(this.vao)
        {
            gl.deleteVertexArray(this.vao);
            this.vao = null;
        }

        if(this.texture)
        {
            gl.deleteTexture(this.texture);
            this.texture = null;
        }
    }
};


class RainEffect
{
	shaderProgramObject = null;
	
	vao = null;
	vboLine = null;
	vboInstances = null;
	 
	// uniforms
	modelMatrixUniform = null;
	viewMatrixUniform = null;
	projectionMatrixUniform = null;

	timeUniform = null;
	windUniform = null;

	spotLightPosUniform = null;
	spotLightDirUniform = null;
	spotLightColorUniform = null;
	spotLightCutoffUniform = null;
	
	// particle data
	numDrops = 10000;
	instanceData = [];
	
	// wind parameters
	windStrength = 0.3;
	windDirection = 0.0;
	
	// spotlight parameters
	spotLightPos = [0.0, 0.0, -5.0];      // Position of spotlight
	spotLightDir = [0.0, 0.0, 1.0];       // Direction (pointing down and slightly forward)
	spotLightColor = [1.0, 0.95, 0.85];    // Warm white light
	spotLightCutoff = 0.85;                 // Cone angle (cosine of angle)
	spotLightOuterCutoff = 0.70;           // Outer cone for soft edges
	
	initialize()
	{
		// Create instance data
		this.instanceData = new Float32Array(this.numDrops * 4);
		
		for(let i = 0; i < this.numDrops; i++)
		{
			// X position
			this.instanceData[i * 4 + 0] = (Math.random() * 50.0) - 25.0;
			
			// Y starting position
			this.instanceData[i * 4 + 1] = (Math.random() * 35.0);
			
			// Z depth
			this.instanceData[i * 4 + 2] = (Math.random() * 30.0) - 5.0;
		
			// Speed variation
			this.instanceData[i * 4 + 3] = 0.7 + (Math.random() * 0.5);
		}
		
		// Enhanced Vertex Shader with spotlight
		const vertexShaderSourceCode =
			"#version 300 es\n" +
			"precision highp float;\n" +
			
			"in vec2 aVertexPos;\n" +
			"in vec4 aInstanceData;\n" +
			
			"uniform float uTime;\n" +
			"uniform vec2 uWind;\n" +
			"uniform mat4 uModelMatrix;\n" +
			"uniform mat4 uViewMatrix;\n" +
			"uniform mat4 uProjectionMatrix;\n" +
			
			"out float vAlpha;\n" +
			"out float vBrightness;\n" +
			"out vec3 vWorldPos;\n" +
			
			"void main() {\n" +
			"    vec3 basePos = aInstanceData.xyz;\n" +
			"    float speed = aInstanceData.w;\n" +
			"    \n" +
			"    // Calculate fall\n" +
			"    float t = uTime * speed * 10.0;\n" +
			"    float y = basePos.y - mod(t, 40.0);\n" +
			"    \n" +
			"    // Drop length based on speed\n" +
			"    float dropLength = 0.35 + speed * 0.45;\n" +
			"    \n" +
			"    // Wind effect\n" +
			"    float dropProgress = aVertexPos.y;\n" +
			"    vec2 windDisplace = uWind * dropLength * dropProgress;\n" +
			"    float windVar = sin(uTime * 0.6 + basePos.x * 0.15 + basePos.z * 0.1) * 0.3;\n" +
			"    windDisplace *= (1.0 + windVar);\n" +
			"    \n" +
			"    // Final position\n" +
			"    vec3 pos = vec3(\n" +
			"        basePos.x + windDisplace.x,\n" +
			"        y - dropProgress * dropLength,\n" +
			"        basePos.z + windDisplace.y\n" +
			"    );\n" +
			"    \n" +
			"    vWorldPos = pos;\n" +
			"    \n" +
			"    // Base alpha for blending\n" +
			"    vAlpha = 0.4 + speed * 0.3;\n" +
			"    \n" +
			"    // Brightness varies along drop\n" +
			"    vBrightness = mix(0.5, 1.0, 1.0 - dropProgress);\n" +
			"    \n" +
			"    gl_Position = uProjectionMatrix * uViewMatrix * uModelMatrix * vec4(pos, 1.0);\n" +
			"}\n";

		var vertexShaderObject = gl.createShader(gl.VERTEX_SHADER);
		gl.shaderSource(vertexShaderObject, vertexShaderSourceCode);
		gl.compileShader(vertexShaderObject);

		if(gl.getShaderParameter(vertexShaderObject, gl.COMPILE_STATUS) == false)
		{
			var error = gl.getShaderInfoLog(vertexShaderObject);
			if(error.length > 0)
			{
				alert("Vertex Shader 'Of Rain Effect' Compilation Error: " + error);
			}
			this.uninitialize();
		}
		else
		{
			console.log("Vertex Shader 'Of Rain Effect' Compiled Successfully!\n");
		}
		
		// Fragment Shader with SPOTLIGHT calculations
		const fragmentShaderSourceCode =
			"#version 300 es\n" +
			"precision highp float;\n" +
			
			"in float vAlpha;\n" +
			"in float vBrightness;\n" +
			"in vec3 vWorldPos;\n" +
			
			"uniform float uTime;\n" +
			"uniform vec3 uSpotLightPos;\n" +
			"uniform vec3 uSpotLightDir;\n" +
			"uniform vec3 uSpotLightColor;\n" +
			"uniform vec2 uSpotLightCutoff;\n" +  // x = inner cutoff, y = outer cutoff
			
			"out vec4 FragColor;\n" +
			
			"void main() {\n" +
			"    // Calculate spotlight effect\n" +
			"    vec3 lightDir = normalize(uSpotLightPos - vWorldPos);\n" +
			"    float distance = length(uSpotLightPos - vWorldPos);\n" +
			"    \n" +
			"    // Check if fragment is within spotlight cone\n" +
			"    float theta = dot(lightDir, normalize(-uSpotLightDir));\n" +
			"    \n" +
			"    // Smooth transition between inner and outer cone\n" +
			"    float epsilon = uSpotLightCutoff.x - uSpotLightCutoff.y;\n" +
			"    float intensity = clamp((theta - uSpotLightCutoff.y) / epsilon, 0.0, 1.0);\n" +
			"    \n" +
			"    // Distance attenuation\n" +
			"    float attenuation = 1.0 / (1.0 + 0.05 * distance + 0.01 * distance * distance);\n" +
			"    \n" +
			"    // Combine intensity and attenuation\n" +
			"    float spotEffect = intensity * attenuation;\n" +
			"    \n" +
			"    // Rain is only visible in spotlight\n" +
			"    if(spotEffect < 0.01) {\n" +
			"        discard; // Don't draw rain outside spotlight\n" +
			"    }\n" +
			"    \n" +
			"    // Base rain color\n" +
			"    vec3 rainColor = vec3(0.85, 0.92, 1.0);\n" +
			"    \n" +
			"    // Apply spotlight color\n" +
			"    vec3 litColor = rainColor * uSpotLightColor * spotEffect;\n" +
			"    \n" +
			"    // Add brightness variation along drop\n" +
			"    litColor *= vBrightness;\n" +
			"    \n" +
			"    // Add highlight to brightest parts\n" +
			"    float highlight = pow(vBrightness * spotEffect, 2.0);\n" +
			"    litColor += vec3(1.0, 0.98, 0.9) * highlight * 0.4;\n" +
			"    \n" +
			"    // Final alpha depends on spotlight intensity\n" +
			"    float finalAlpha = vAlpha * spotEffect;\n" +
			"    \n" +
			"    FragColor = vec4(litColor, finalAlpha);\n" +
			"}\n";

		var fragmentShaderObject = gl.createShader(gl.FRAGMENT_SHADER);
		gl.shaderSource(fragmentShaderObject, fragmentShaderSourceCode);
		gl.compileShader(fragmentShaderObject);

		if(gl.getShaderParameter(fragmentShaderObject, gl.COMPILE_STATUS) == false)
		{
			var error = gl.getShaderInfoLog(fragmentShaderObject);
			if(error.length > 0)
			{
				alert("Fragment Shader Compilation Error: " + error);
			}
			this.uninitialize();
		}
		else
		{
			console.log("Fragment Shader Compiled Successfully!\n");
		}
		
		// Shader Program
		this.shaderProgramObject = gl.createProgram();
		gl.attachShader(this.shaderProgramObject, vertexShaderObject);
		gl.attachShader(this.shaderProgramObject, fragmentShaderObject);

		gl.bindAttribLocation(this.shaderProgramObject, 0, "aVertexPos");
		gl.bindAttribLocation(this.shaderProgramObject, 1, "aInstanceData");

		gl.linkProgram(this.shaderProgramObject);

		if(gl.getProgramParameter(this.shaderProgramObject, gl.LINK_STATUS) == false)
		{
			var error = gl.getProgramInfoLog(this.shaderProgramObject);
			if(error.length > 0)
			{
				alert("Shader Program Linking Error: " + error);
			}
			this.uninitialize();
		}
		else
		{
			console.log("Shader Program Linked Successfully!\n");
		}
		
		// Get uniform locations
		this.modelMatrixUniform = gl.getUniformLocation(this.shaderProgramObject, "uModelMatrix");
		this.viewMatrixUniform = gl.getUniformLocation(this.shaderProgramObject, "uViewMatrix");
		this.projectionMatrixUniform = gl.getUniformLocation(this.shaderProgramObject, "uProjectionMatrix");
		this.timeUniform = gl.getUniformLocation(this.shaderProgramObject, "uTime");
		this.windUniform = gl.getUniformLocation(this.shaderProgramObject, "uWind");
		this.spotLightPosUniform = gl.getUniformLocation(this.shaderProgramObject, "uSpotLightPos");
		this.spotLightDirUniform = gl.getUniformLocation(this.shaderProgramObject, "uSpotLightDir");
		this.spotLightColorUniform = gl.getUniformLocation(this.shaderProgramObject, "uSpotLightColor");
		this.spotLightCutoffUniform = gl.getUniformLocation(this.shaderProgramObject, "uSpotLightCutoff");

		// Create VAO
		this.vao = gl.createVertexArray();
		gl.bindVertexArray(this.vao);
		
		// Line geometry
		const lineVertices = new Float32Array
		([
			0.0, 0.0,
			0.0, 1.0
		]);
		
		this.vboLine = gl.createBuffer();
		gl.bindBuffer(gl.ARRAY_BUFFER, this.vboLine);
		gl.bufferData(gl.ARRAY_BUFFER, lineVertices, gl.STATIC_DRAW);
		gl.vertexAttribPointer(0, 2, gl.FLOAT, false, 0, 0);
		gl.enableVertexAttribArray(0);
		
		// Instance data buffer
		this.vboInstances = gl.createBuffer();
		gl.bindBuffer(gl.ARRAY_BUFFER, this.vboInstances);
		gl.bufferData(gl.ARRAY_BUFFER, this.instanceData, gl.STATIC_DRAW);
		gl.vertexAttribPointer(1, 4, gl.FLOAT, false, 0, 0);
		gl.enableVertexAttribArray(1);
		gl.vertexAttribDivisor(1, 1);
		
		gl.bindBuffer(gl.ARRAY_BUFFER, null);
		gl.bindVertexArray(null);
	}
	
	update()
	{
		const time = performance.now() * 0.001;
		
		// Animate wind
		this.windDirection = Math.sin(time * 0.3) * Math.PI * 0.25;
		this.windStrength = 0.2 + Math.sin(time * 0.5) * 0.15;
		
		// Optional: Animate spotlight (uncomment to move spotlight)
		 this.spotLightPos[0] = Math.sin(time * 0.5) * 3.0;
		 this.spotLightPos[2] = -10.0 + Math.cos(time * 0.3) * 2.0;
	}
	
	draw(perspectiveProjectionMatrix)
	{
		gl.enable(gl.BLEND);
		gl.blendFunc(gl.SRC_ALPHA, gl.ONE_MINUS_SRC_ALPHA);
		gl.depthMask(false);
		
		gl.useProgram(this.shaderProgramObject);
		
		var modelMatrix = mat4.create();
		var viewMatrix = mat4.create();
		
		mat4.translate(viewMatrix, viewMatrix, [0.0, -3.0, -15.0]);
		
		gl.uniformMatrix4fv(this.modelMatrixUniform, false, modelMatrix);
		gl.uniformMatrix4fv(this.viewMatrixUniform, false, viewMatrix);
		gl.uniformMatrix4fv(this.projectionMatrixUniform, false, perspectiveProjectionMatrix);
		
		const time = performance.now() * 0.001;
		gl.uniform1f(this.timeUniform, time);
		
		// Wind vector
		const windX = Math.sin(this.windDirection) * this.windStrength;
		const windZ = Math.cos(this.windDirection) * this.windStrength * 0.3;
		gl.uniform2f(this.windUniform, windX, windZ);
		
		// Spotlight uniforms
		gl.uniform3fv(this.spotLightPosUniform, this.spotLightPos);
		gl.uniform3fv(this.spotLightDirUniform, this.spotLightDir);
		gl.uniform3fv(this.spotLightColorUniform, this.spotLightColor);
		gl.uniform2f(this.spotLightCutoffUniform, this.spotLightCutoff, this.spotLightOuterCutoff);
		
		gl.bindVertexArray(this.vao);
		
		gl.lineWidth(1.0);
		gl.drawArraysInstanced(gl.LINES, 0, 2, this.numDrops);
		
		gl.bindVertexArray(null);
		gl.useProgram(null);
		
		gl.depthMask(true);
	}
	
	// Method to control spotlight
	setSpotlight(position, direction, color, cutoffAngle)
	{
		if(position) this.spotLightPos = position;
		if(direction) this.spotLightDir = direction;
		if(color) this.spotLightColor = color;
		if(cutoffAngle) {
			this.spotLightCutoff = Math.cos(cutoffAngle * Math.PI / 180.0);
			this.spotLightOuterCutoff = Math.cos((cutoffAngle + 10.0) * Math.PI / 180.0);
		}
	}
	
	uninitialize()
	{
		if(this.vboLine)
		{
			gl.deleteBuffer(this.vboLine);
			this.vboLine = null;
		}
		
		if(this.vboInstances)
		{
			gl.deleteBuffer(this.vboInstances);
			this.vboInstances = null;
		}
		
		if(this.vao)
		{
			gl.deleteVertexArray(this.vao);
			this.vao = null;
		}
		
		if(this.shaderProgramObject)
		{
			gl.deleteProgram(this.shaderProgramObject);
			this.shaderProgramObject = null;
		}
	}
};


