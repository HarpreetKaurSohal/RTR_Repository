var canvas = null;
var gl = null;
var bFullscreen = false;
var canvas_original_width;
var canvas_original_height;
var requestAnimationFrame =
    window.requestAnimationFrame || //chrome
    window.mozRequestAnimationFrame || //mozilla
    window.oRequestAnimationFrame || //opera
    window.webkitRequestAnimationFrame || //safari
    window.msRequestAnimationFrame; //edge

//webgl related variables
const MyAttributes = {
    AMC_ATTRIBUTE_POSITION: 0,
    AMC_ATTRIBUTE_TEXCOORD:1
};
var shaderProgramObject = null;
var vao = null;
var vbo_position = null;
var vbo_texcoord = null;
var mvpMatrixUniform = undefined;
var perspectiveProjectionMatrix = undefined;

//Texture variable
var cheakerboard = new Uint8Array(
    64 * 64 * 4
);
var textureCheakerboard = null;
var textureSamplerUniform = 0;
 
function main() {
    //get canvas
    canvas = document.getElementById("AMC");

    //error checking
    if (canvas == null) {
        console.log("Canvas element cannot be obtained. \n");
    } else {
        console.log("Canvas element successfully obtained. \n");
    }

    canvas_original_width = canvas.width;
    canvas_original_height = canvas.height;

    //initialize
    initialize();

    //register our callback functions as event listeners
    window.addEventListener("keydown", keydown, false);
    window.addEventListener("mousedown", mousedown, false);
    window.addEventListener("resize", resize, false);

    resize();
    display();
}

function keydown(event) {
    //code
    switch (event.keyCode) {
        case 70:
        case 102:
            if (bFullscreen == false) {
                toggleFullscreen();
                bFullscreen = true;
            } else {
                toggleFullscreen();
                bFullscreen = false;
            }
            break;
        case 27:
        case 69:
        case 101:
            uninitialize();
            window.close();
            break;
    }
}
function mousedown() {
    //code
    //alert("Mouse is clicked.");
}

function toggleFullscreen() {
    //code
    var fullscreen_element =
        document.fullscreenElement || //google chrome
        document.mozFullScreenElement || //mozilla
        document.webkitFullscreenElement || //mac safari
        document.msFullscreenElement || //microsoft edge
        null;

    if (fullscreen_element == null) {
        if (canvas.requestFullscreen) { //if google chrome is used we will get request fullscreen true
            canvas.requestFullscreen();
        } else if (canvas.mozRequestFullScreen) { //if mozilla is used we will get request fullscreen true
            canvas.mozRequestFullScreen();
        } else if (canvas.webkitRequestFullscreen) { //if safari is used we will get request fullscreen true
            canvas.webkitRequestFullscreen();
        } else if (canvas.msRequestFullscreen) { //if ms edge is used we will get request fullscreen true
            canvas.msRequestFullscreen();
        }
    } else {
        if (document.exitFullscreen) { //for chrome and opera
            document.exitFullscreen();
        } else if (document.mozExitFullScreen) { //for mozilla
            document.mozExitFullScreen();
        } else if (document.webkitExitFullscreen) { //for safari
            document.webkitExitFullscreen();
        } else if (document.msExitFullscreen) { //for ms edge
            document.msExitFullscreen();
        }
    }
}

function makeCheakerboard()
{
	//variables
	var i, j, c;

	//code
	for (i = 0; i < 64; i++)
	{
		for (j = 0; j < 64; j++)
		{
			c = (((i & 0x8) == 0) ^ ((j & 0x8) == 0)) * 255;
            index = (i * 64 + j) * 4;
			cheakerboard[index + 0] = c;
			cheakerboard[index + 1] = c;
			cheakerboard[index + 2] = c;
			cheakerboard[index + 3] = 255;
		}
	}
}

function loadGLTexture() {
    //code
    makeCheakerboard();

    textureCheakerboard = gl.createTexture();
    gl.bindTexture(gl.TEXTURE_2D, textureCheakerboard);

    gl.pixelStorei(gl.UNPACK_FLIP_Y_WEBGL, true);
    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MAG_FILTER, gl.NEAREST);
    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MIN_FILTER, gl.NEAREST);
    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_S, gl.REPEAT);
    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_T, gl.REPEAT);
	gl.texImage2D(gl.TEXTURE_2D, 0, gl.RGBA, 64, 64, 0, gl.RGBA, gl.UNSIGNED_BYTE, cheakerboard);

	gl.bindTexture(gl.TEXTURE_2D, null);
}

//stub functions
function initialize() {
    //code
    //get 2D context from canvas
    gl = canvas.getContext("webgl2");
    if (gl == null) {
        console.log("webgl2 context cannot be obtained. \n");
    } else {
        console.log("webgl2 context successfully obtained. \n");
    }

    //set viewport width and height
    gl.viewportWidth = canvas.width;
    gl.viewportHeight = canvas.height;

    //VERTEX SHADER
    // *******************************************
    //300 because mobile supports 3.0 version and above
    var vertexShaderObject = gl.createShader(gl.VERTEX_SHADER);
    var vertexShaderSourceCode = 
        "#version 300 es\n"+
        "in vec4 aPosition;\n"+
        "uniform mat4 uMVPMatrix;\n"+
        "in vec2 aTexCoord;\n"+
		"out vec2 out_texcoord;\n"+
		"void main(void) {\n"+
		"gl_Position = uMVPMatrix*aPosition;\n"+
		"out_texcoord = aTexCoord;\n"+
		"}\n";

    gl.shaderSource(vertexShaderObject, vertexShaderSourceCode);

    gl.compileShader(vertexShaderObject);

    //using these three variables for error checking
    if(gl.getShaderParameter(vertexShaderObject, gl.COMPILE_STATUS) == false) {
        var error = gl.getShaderInfoLog(vertexShaderObject);
        if(error.length > 0) {
            alert("Vertex shader compilation log =", error);
            uninitialize();
        }
    } else {
        console.log("Vertex shader compilation successfull\n");
    }

    // *******************************************
    //FRAGMENT SHADER
    // *******************************************
    var fragmentShaderObject = gl.createShader(gl.FRAGMENT_SHADER);
    var fragmentShaderSourceCode =
        "#version 300 es\n"+
        "precision highp float;\n"+
        "out vec4 FragColor;\n"+
        "in vec2 out_texcoord;\n"+
        "uniform sampler2D uTextureSampler;\n"+
        "void main(void) \n"+
        "{\n"+
        "FragColor = texture(uTextureSampler, out_texcoord);\n"+
        "}\n";

    gl.shaderSource(fragmentShaderObject, fragmentShaderSourceCode);

    gl.compileShader(fragmentShaderObject);

    //using these three variables for error checking
    if(gl.getShaderParameter(fragmentShaderObject, gl.COMPILE_STATUS) == false) {
        var error = gl.getShaderInfoLog(fragmentShaderObject);
        if(error.length > 0) {
            alert("Fragment shader compilation log =", error);
            uninitialize();
        }
    } else {
        console.log("Fragment shader compilation successfull\n");
    }

    // *******************************************
    //CREATE, ATTACH, LINKING SHADERS PROGRAM OBJECT
    // *******************************************
    shaderProgramObject = gl.createProgram();
    gl.attachShader(shaderProgramObject, vertexShaderObject);
    gl.attachShader(shaderProgramObject, fragmentShaderObject);

    //pre link attribute binding
    gl.bindAttribLocation(shaderProgramObject, MyAttributes.AMC_ATTRIBUTE_POSITION, "aPosition");
    gl.bindAttribLocation(shaderProgramObject, MyAttributes.AMC_ATTRIBUTE_TEXCOORD, "aTexCoord");
    gl.linkProgram(shaderProgramObject);
    if(gl.getProgramParameter(shaderProgramObject, gl.LINK_STATUS) == false) {
        var error = gl.getProgramInfoLog(shaderProgramObject);
        if(error.length > 0) {
            alert("Shader linking log =", error);
            uninitialize();
        }
    } else {
        console.log("Shader linking successfull\n");
    }

    //get the required uniform location from the shader
        mvpMatrixUniform = gl.getUniformLocation(shaderProgramObject, "uMVPMatrix");
        textureSamplerUniform = gl.getUniformLocation(shaderProgramObject, "uTextureSampler");
    //provide vertex position, color, normal, texcoord...
    var rectangle_texcoord =new Float32Array([
		0.0, 1.0,
		0.0, 0.0,
		1.0, 0.0,
		1.0, 1.0,
    ]);
    //vertex array object for array of vertex attributes
    vao = gl.createVertexArray();
    gl.bindVertexArray(vao);
    //position
    vbo_position = gl.createBuffer();
    gl.bindBuffer(gl.ARRAY_BUFFER, vbo_position);
    gl.bufferData(gl.ARRAY_BUFFER, 4*4*3, gl.DYNAMIC_DRAW);
    gl.vertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_POSITION, 3, gl.FLOAT, false, 0, 0);
    gl.enableVertexAttribArray(MyAttributes.AMC_ATTRIBUTE_POSITION);
    gl.bindBuffer(gl.ARRAY_BUFFER, null);
    
    //color
    vbo_texcoord = gl.createBuffer();
    gl.bindBuffer(gl.ARRAY_BUFFER, vbo_texcoord);
    gl.bufferData(gl.ARRAY_BUFFER, rectangle_texcoord, gl.STATIC_DRAW);
    gl.vertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_TEXCOORD, 2, gl.FLOAT, false, 0, 0);
    gl.enableVertexAttribArray(MyAttributes.AMC_ATTRIBUTE_TEXCOORD);
    gl.bindBuffer(gl.ARRAY_BUFFER, null);
    gl.bindVertexArray(null);

    //depth initialization
    gl.clearDepth(1.0);
    gl.enable(gl.DEPTH_TEST);
    gl.depthFunc(gl.LEQUAL);

    perspectiveProjectionMatrix = mat4.create();

    //clear color
    gl.clearColor(0.25, 0.25, 0.25, 1.0);

    //loadProceduralTexture
	loadGLTexture();
}

function resize() {
    //code
    if (bFullscreen == true) {
        canvas.width = window.innerWidth;
        canvas.height = window.innerHeight;
    } else {
        canvas.width = canvas_original_width;
        canvas.height = canvas_original_height;
    }

    gl.viewport(0, 0, canvas.width, canvas.height);
    //set perspective projection
    mat4.perspective(perspectiveProjectionMatrix, 45.0, parseFloat(canvas.width)/parseFloat(canvas.height), 0.1, 100.0);
}

function degToRad(deg) {
    return (deg * Math.PI/180.0);
}

function display() {
    //code
    gl.clear(gl.COLOR_BUFFER_BIT | gl.DEPTH_BUFFER_BIT);

    //use shader program object
    gl.useProgram(shaderProgramObject);

    //transformations
    //analogous to glLoadIdentity() in display for model view matrix
    var modelViewMatrix = mat4.create();
    var translationMatrix = mat4.create();

    mat4.translate(translationMatrix, translationMatrix, [0.0, 0.0, -4.0]);
    modelViewMatrix= translationMatrix;
    var modelViewProjectionMatrix = mat4.create();

    mat4.multiply(modelViewProjectionMatrix, perspectiveProjectionMatrix, modelViewMatrix);

    //send this matrix to the shader in uniform
    gl.uniformMatrix4fv(mvpMatrixUniform, false, modelViewProjectionMatrix);
    //for texture
	gl.activeTexture(gl.TEXTURE0);
	gl.bindTexture(gl.TEXTURE_2D, textureCheakerboard);
	gl.uniform1i(textureSamplerUniform, 0);
    //bind with vao
    gl.bindVertexArray(vao);
    var  rectangle_position = new Float32Array([0.0, 1.0, 0.0, -2.0, 1.0, 0.0, -2.0, -1.0, 0.0, 0.0, -1.0, 0.0]);
    gl.bindBuffer(gl.ARRAY_BUFFER, vbo_position);
    gl.bufferData(gl.ARRAY_BUFFER, rectangle_position, gl.DYNAMIC_DRAW);
    gl.vertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_POSITION, 3, gl.FLOAT, false, 0, 0);
    gl.enableVertexAttribArray(MyAttributes.AMC_ATTRIBUTE_POSITION);
    gl.bindBuffer(gl.ARRAY_BUFFER, null);
    
    //draw the vertex arrays
    gl.drawArrays(gl.TRIANGLE_FAN, 0, 4);
    
    var  rectangle_position = new Float32Array([2.41421, 1.0, -1.41421, 1.0, 1.0, 0.0, 1.0, -1.0, 0.0, 2.41421, -1.0, -1.41421]);
    gl.bindBuffer(gl.ARRAY_BUFFER, vbo_position);
    gl.bufferData(gl.ARRAY_BUFFER, rectangle_position, gl.DYNAMIC_DRAW);
    gl.vertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_POSITION, 3, gl.FLOAT, false, 0, 0);
    gl.enableVertexAttribArray(MyAttributes.AMC_ATTRIBUTE_POSITION);
    gl.bindBuffer(gl.ARRAY_BUFFER, null);
    
    //draw the vertex arrays
    gl.drawArrays(gl.TRIANGLE_FAN, 0, 4);
    //unbind texture
	gl.bindTexture(gl.TEXTURE_2D, null);
    //unbind with vao
    gl.bindVertexArray(null);
    //un-use shader program object
    gl.useProgram(null);

    update();
    //double buffering
    requestAnimationFrame(display, canvas);
}

function update() {
    //code
}

function uninitialize() {
    //code
    if(bFullscreen == true) {
        toggleFullscreen();
    }

    //clear textures
	if (textureCheakerboard) {
		gl.deleteTextures(textureCheakerboard);
		textureCheakerboard = 0;
	}
    //free vbo_texcoord_pyramid of position
	if (vbo_texcoord) {
		gl.deleteBuffer(vbo_texcoord);
		vbo_texcoord = 0;
	}
    //free vbo_position of position
	if (vbo_position) {
		gl.deleteBuffer(vbo_position);
		vbo_position = 0;
	}
	//free vao
	if (vao) {
		gl.deleteVertexArray(vao);
		vao = 0;
	}
    // delete/detach shader objects and delete shader program object
	if (shaderProgramObject) {
		gl.useProgram(shaderProgramObject);
        var shaderObjects = gl.getAttachedShaders(shaderProgramObject);
        for(let i = 0; i < shaderObjects.length; i++) {
            gl.detachShader(shaderProgramObject, shaderObjects[i]);
            gl.deleteShader(shaderObjects[i]);
            shaderObjects[i] = null;
        }
        gl.useProgram(null);
		gl.deleteProgram(shaderProgramObject);
		shaderProgramObject = null;
	}

    window.removeEventListener("keydown", keydown);
    window.removeEventListener("mousedown", mousedown);
    window.removeEventListener("resize", resize);
}