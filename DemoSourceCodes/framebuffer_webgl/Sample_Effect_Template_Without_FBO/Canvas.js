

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


var perspectiveProjectionMatrix = null;

var textureTestObject = null; 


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
    window.addEventListener("keydown", keyDown, false);       // false to allow event bubble propagation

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

    // Depth related code
    gl.clearDepth(1.0);
    gl.enable(gl.DEPTH_TEST);
    gl.depthFunc(gl.LEQUAL);

    gl.clearColor(0.0, 0.0, 0.0, 1.0);

    perspectiveProjectionMatrix = mat4.create();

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

    mat4.perspective(perspectiveProjectionMatrix, 45.0, parseFloat(canvas.width)/parseFloat(canvas.height), 0.1, 100.0);

}


function display()
{
    gl.clear(gl.COLOR_BUFFER_BIT | gl.DEPTH_BUFFER_BIT);

    textureTestObject.draw(perspectiveProjectionMatrix);

    requestAnimationFrame(display, canvas);
}


function update()
{

}


function uninitialize()
{
    textureTestObject.uninitialize();
}








// An Sample Effect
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
    height = null;
    width = null;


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


