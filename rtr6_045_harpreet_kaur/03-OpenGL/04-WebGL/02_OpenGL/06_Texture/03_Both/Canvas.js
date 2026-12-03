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
var vao_pyramid = null;
var vao_cube = null;
var vbo_position_pyramid = null;
var vbo_texcoord_pyramid = null;
var vbo_position_cube = null;
var vbo_texcoord_cube = null;
var mvpMatrixUniform = undefined;
var perspectiveProjectionMatrix = undefined;

//Rotation angles
var anglePyramid = 0.0;
var angleCube = 0.0;
 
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

function loadGLTexture(imageFileNotation) {
    //code
    var tex = gl.createTexture();
    tex.image = new Image();
    tex.image.src = imageFileNotation;
    tex.image.onload = function() //lambda closure function
    {
        gl.pixelStorei(gl.UNPACK_FLIP_Y_WEBGL, true);
        gl.bindTexture(gl.TEXTURE_2D, tex);
        gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MAG_FILTER, gl.LINEAR);
        gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MIN_FILTER, gl.LINEAR_MIPMAP_LINEAR);
		gl.texImage2D(gl.TEXTURE_2D, 0, gl.RGBA, gl.RGBA, gl.UNSIGNED_BYTE, tex.image);;
		gl.generateMipmap(gl.TEXTURE_2D);

		gl.bindTexture(gl.TEXTURE_2D, null);
    }
    return tex;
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
    var pyramid_position = new Float32Array([
        // front
		0.0,  1.0,  0.0, // front-top
	   -1.0, -1.0,  1.0, // front-left
		1.0, -1.0,  1.0, // front-right

		// right
		0.0,  1.0,  0.0, // right-top
		1.0, -1.0,  1.0, // right-left
		1.0, -1.0, -1.0, // right-right

		// back
		0.0,  1.0,  0.0, // back-top
		1.0, -1.0, -1.0, // back-left
	   -1.0, -1.0, -1.0, // back-right

	   // left
	   0.0,  1.0,  0.0, // left-top
	  -1.0, -1.0, -1.0, // left-left
	  -1.0, -1.0,  1.0, // left-right
    ]);
    var pyramid_texcoord = new Float32Array([
       // front
		0.5, 1.0, // front-top
		0.0, 0.0, // front-left
		1.0, 0.0, // front-right

		// right
		0.5, 1.0, // right-top
		1.0, 0.0, // right-left
		0.0, 0.0, // right-right

		// back
		0.5, 1.0, // back-top
		0.0, 0.0, // back-left
		1.0, 0.0, // back-right

		// left
		0.5, 1.0, // left-top
		1.0, 0.0, // left-left
		0.0, 0.0, // left-right
    ]);
    var cube_position = new Float32Array([
        // front
		 1.0,  1.0,  1.0, // top-right of front
		-1.0,  1.0,  1.0, // top-left of front
		-1.0, -1.0,  1.0, // bottom-left of front
		 1.0, -1.0,  1.0, // bottom-right of front

		 // right
		  1.0,  1.0, -1.0, // top-right of right
		  1.0,  1.0,  1.0, // top-left of right
		  1.0, -1.0,  1.0, // bottom-left of right
		  1.0, -1.0, -1.0, // bottom-right of right

		  // back
		   1.0,  1.0, -1.0, // top-right of back
		  -1.0,  1.0, -1.0, // top-left of back
		  -1.0, -1.0, -1.0, // bottom-left of back
		   1.0, -1.0, -1.0, // bottom-right of back

		   // left
		   -1.0,  1.0,  1.0, // top-right of left
		   -1.0,  1.0, -1.0, // top-left of left
		   -1.0, -1.0, -1.0, // bottom-left of left
		   -1.0, -1.0,  1.0, // bottom-right of left

		   // top
			1.0,  1.0, -1.0, // top-right of top
		   -1.0,  1.0, -1.0, // top-left of top
		   -1.0,  1.0,  1.0, // bottom-left of top
			1.0,  1.0,  1.0, // bottom-right of top

			// bottom
			 1.0, -1.0,  1.0, // top-right of bottom
			-1.0, -1.0,  1.0, // top-left of bottom
			-1.0, -1.0, -1.0, // bottom-left of bottom
			 1.0, -1.0, -1.0, // bottom-right of bottom
    ]);
    var cube_texcoord = new Float32Array([
        // front
		1.0, 1.0, // top-right of front
		0.0, 1.0, // top-left of front
		0.0, 0.0, // bottom-left of front
		1.0, 0.0, // bottom-right of front

		// right
		1.0, 1.0, // top-right of right
		0.0, 1.0, // top-left of right
		0.0, 0.0, // bottom-left of right
		1.0, 0.0, // bottom-right of right

		// back
		1.0, 1.0, // top-right of back
		0.0, 1.0, // top-left of back
		0.0, 0.0, // bottom-left of back
		1.0, 0.0, // bottom-right of back

		// left
		1.0, 1.0, // top-right of left
		0.0, 1.0, // top-left of left
		0.0, 0.0, // bottom-left of left
		1.0, 0.0, // bottom-right of left

		// top
		1.0, 1.0, // top-right of top
		0.0, 1.0, // top-left of top
		0.0, 0.0, // bottom-left of top
		1.0, 0.0, // bottom-right of top

		// bottom
		1.0, 1.0, // top-right of bottom
		0.0, 1.0, // top-left of bottom
		0.0, 0.0, // bottom-left of bottom
		1.0, 0.0, // bottom-right of bottom
    ]);
    //PYRAMID
    //vertex array object for array of vertex attributes
    vao_pyramid = gl.createVertexArray();
    gl.bindVertexArray(vao_pyramid);
    //position
    vbo_position_pyramid = gl.createBuffer();
    gl.bindBuffer(gl.ARRAY_BUFFER, vbo_position_pyramid);
    gl.bufferData(gl.ARRAY_BUFFER, pyramid_position, gl.STATIC_DRAW);
    gl.vertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_POSITION, 3, gl.FLOAT, false, 0, 0);
    gl.enableVertexAttribArray(MyAttributes.AMC_ATTRIBUTE_POSITION);
    gl.bindBuffer(gl.ARRAY_BUFFER, null);

    //texture
    vbo_texcoord_pyramid = gl.createBuffer();
    gl.bindBuffer(gl.ARRAY_BUFFER, vbo_texcoord_pyramid);
    gl.bufferData(gl.ARRAY_BUFFER, pyramid_texcoord, gl.STATIC_DRAW);
    gl.vertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_TEXCOORD, 2, gl.FLOAT, false, 0, 0);
    gl.enableVertexAttribArray(MyAttributes.AMC_ATTRIBUTE_TEXCOORD);
    gl.bindBuffer(gl.ARRAY_BUFFER, null);
    gl.bindVertexArray(null);

    //CUBE
    //vertex array object for array of vertex attributes
    vao_cube = gl.createVertexArray();
    gl.bindVertexArray(vao_cube);
    //position
    vbo_position_cube = gl.createBuffer();
    gl.bindBuffer(gl.ARRAY_BUFFER, vbo_position_cube);
    gl.bufferData(gl.ARRAY_BUFFER, cube_position, gl.STATIC_DRAW);
    gl.vertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_POSITION, 3, gl.FLOAT, false, 0, 0);
    gl.enableVertexAttribArray(MyAttributes.AMC_ATTRIBUTE_POSITION);
    gl.bindBuffer(gl.ARRAY_BUFFER, null);

    //texcoord
    vbo_texcoord_cube = gl.createBuffer();
    gl.bindBuffer(gl.ARRAY_BUFFER, vbo_texcoord_cube);
    gl.bufferData(gl.ARRAY_BUFFER, cube_texcoord, gl.STATIC_DRAW);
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
    gl.clearColor(0.0, 0.0, 0.0, 1.0);

    //loadTexture
    textureStone = loadGLTexture("Stone.png");
    textureKundali = loadGLTexture("Kundali.png");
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
    var scaleMatrix = mat4.create();
    var rotationMatrix = mat4.create();
    var scaledAndTranslated = mat4.create();

    mat4.translate(translationMatrix, translationMatrix, [-1.5, 0.0, -6.0]);
    mat4.rotateY(rotationMatrix, rotationMatrix, degToRad(anglePyramid));
    mat4.multiply(modelViewMatrix, translationMatrix, rotationMatrix);
    var modelViewProjectionMatrix = mat4.create();

    mat4.multiply(modelViewProjectionMatrix, perspectiveProjectionMatrix, modelViewMatrix);

    //send this matrix to the shader in uniform
    gl.uniformMatrix4fv(mvpMatrixUniform, false, modelViewProjectionMatrix);
    //for texture
	gl.activeTexture(gl.TEXTURE0);
	gl.bindTexture(gl.TEXTURE_2D, textureStone);
	gl.uniform1i(textureSamplerUniform, 0);
    //bind with vao_pyramid
    gl.bindVertexArray(vao_pyramid);
    //draw the vertex arrays
    gl.drawArrays(gl.TRIANGLES, 0, 12);
    gl.bindTexture(gl.TEXTURE_2D, null);
    //unbind with vao_pyramid
    gl.bindVertexArray(null);

    //CUBE
    mat4.identity(translationMatrix);
    mat4.identity(rotationMatrix);
    mat4.identity(modelViewMatrix);

    mat4.scale(scaleMatrix, scaleMatrix, [0.75, 0.75, 0.75])
    mat4.translate(translationMatrix, translationMatrix, [1.5, 0.0, -6.0]);
    mat4.rotateX(rotationMatrix, rotationMatrix, degToRad(angleCube));
    mat4.rotateY(rotationMatrix, rotationMatrix, degToRad(angleCube));
    mat4.rotateZ(rotationMatrix, rotationMatrix, degToRad(angleCube));
    mat4.multiply(scaledAndTranslated, translationMatrix, scaleMatrix);
    mat4.multiply(modelViewMatrix, scaledAndTranslated, rotationMatrix);
    var modelViewProjectionMatrix = mat4.create();

    mat4.multiply(modelViewProjectionMatrix, perspectiveProjectionMatrix, modelViewMatrix);

    //send this matrix to the shader in uniform
    gl.uniformMatrix4fv(mvpMatrixUniform, false, modelViewProjectionMatrix);
    //for texture
	gl.activeTexture(gl.TEXTURE0);
	gl.bindTexture(gl.TEXTURE_2D, textureKundali);
	gl.uniform1i(textureSamplerUniform, 0);
    //bind with vao_pyramid
    gl.bindVertexArray(vao_cube);
    //draw the vertex arrays
    gl.drawArrays(gl.TRIANGLE_FAN, 0, 4);
	gl.drawArrays(gl.TRIANGLE_FAN, 4, 4);
	gl.drawArrays(gl.TRIANGLE_FAN, 8, 4);
	gl.drawArrays(gl.TRIANGLE_FAN, 12, 4);
	gl.drawArrays(gl.TRIANGLE_FAN, 16, 4); 
	gl.drawArrays(gl.TRIANGLE_FAN, 20, 4);
    gl.bindTexture(gl.TEXTURE_2D, null);
    //unbind with vao_pyramid
    gl.bindVertexArray(null);
    //un-use shader program object
    gl.useProgram(null);

    update(); //for animation
    //double buffering
    requestAnimationFrame(display, canvas);
}

function update() {
    //code
    anglePyramid += 1.0;
	if (anglePyramid >= 360.0)
	{
		anglePyramid -= 360.0;
	}
    angleCube += 1.0;
	if (angleCube >= 360.0)
	{
		angleCube -= 360.0;
	}
}

function uninitialize() {
    //code
    if(bFullscreen == true) {
        toggleFullscreen();
    }

    //clear textures
	if (textureStone) {
		gl.deleteTextures(textureStone);
		textureStone = 0;
	}
    //free vbo_texcoord_pyramid of position
	if (vbo_texcoord_pyramid) {
		gl.deleteBuffer(vbo_texcoord_pyramid);
		vbo_texcoord_pyramid = 0;
	}
    //free vbo_position_pyramid of position
	if (vbo_position_pyramid) {
		gl.deleteBuffer(vbo_position_pyramid);
		vbo_position_pyramid = 0;
	}
	//free vao_pyramid
	if (vao_pyramid) {
		gl.deleteVertexArray(vao_pyramid);
		vao_pyramid = 0;
	}
    if (vbo_texcoord_cube) {
		gl.deleteBuffer(vbo_texcoord_cube);
		vbo_texcoord_cube = 0;
	}
    //free vbo_position_pyramid of position
	if (vbo_position_cube) {
		gl.deleteBuffer(vbo_position_cube);
		vbo_position_cube = 0;
	}
	//free vao_pyramid
	if (vao_cube) {
		gl.deleteVertexArray(vao_cube);
		vao_cube = 0;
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
}