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
    AMC_ATTRIBUTE_COLOR:1,
	AMC_ATTRIBUTE_TEXCOORD:2,
	AMC_ATTRIBUTE_NORMAL:3
};
var shaderProgramObject = null;
var vao_cube = null;
var vbo = null;
var modelMatrixUniform = undefined;
var viewMatrixUniform = undefined;
var projectionMatrixUniform = undefined;
var perspectiveProjectionMatrix = undefined;

//Rotation angles
var angleCube = 0.0;

//Texture variable
var textureMarble = null;
var textureSamplerUniform = 0;

var laUniform=[]; //uniform buffer object-UBO, array of uniform
var ldUniform=[];
var lsUniform=[];
var kaUniform = 0;
var kdUniform = 0;
var ksUniform = 0;
var materialShininessUniform = 0;
var lightPositionUniform=[];
var LKeyPressedUniform = 0;

var bAnimate = false;
var bLight = false;

var lightAmbient = new Float32Array([ 0.0, 0.0, 0.0 ]);
var lightSpecular = new Float32Array([ 1.0, 1.0, 1.0 ]);
var lightDiffused = new Float32Array([ 1.0, 1.0, 1.0 ]);
var lightPosition = new Float32Array([ 100.0, 100.0, 100.0, 1.0 ]);
var materialAmbient = new Float32Array([ 0.25, 0.25, 0.25 ]);
var materialDiffused = new Float32Array([ 1.0, 1.0, 1.0 ]);
var materialSpecular = new Float32Array([ 1.0, 1.0, 1.0 ]);
var materialShininess = 128.0;
 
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
    switch (event.key) {
        case 'F':
        case 'f':
            if (bFullscreen == false) {
                toggleFullscreen();
                bFullscreen = true;
            } else {
                toggleFullscreen();
                bFullscreen = false;
            }
            break;
        case 'L':
		case 'l':
			if (bLight == false)
			{
				bLight = true;
			}
			else {
				bLight = false;
			}
			break;
		case 'A':
		case 'a':
			if (bAnimate == false)
			{
				bAnimate = true;
			}
			else {
				bAnimate = false;
			}
			break;
        case 'Q':
        case 'q':
        case 'Escape':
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
        "precision highp float;\n"+
        "precision mediump int;\n"+
        "in vec4 aPosition;\n"+
        "in vec3 aNormal;\n"+
		"in vec4 aColor;\n"+
		"uniform mat4 uMVPMatrix;\n"+
		"in vec2 aTexCoord;\n"+
		"out vec2 out_texcoord;\n"+
		"uniform mat4 uModelMatrix;\n"+
		"uniform mat4 uViewMatrix;\n"+
		"uniform mat4 uProjectionMatrix;\n"+
		"uniform vec4 uLightPosition;\n"+
		"uniform int uLKeyPress;\n"+
		"out vec3 out_viewerVector;\n"+
		"out vec3 out_transformedNormal;\n"+
		"out vec3 out_lightDirection;\n"+
		"out vec4 out_color;\n"+
		"void main(void) {\n"+
		"gl_Position = uProjectionMatrix*uViewMatrix*uModelMatrix*aPosition;\n"+
		"if(uLKeyPress == 1)\n"+
		"{\n"+
		"vec4 eyeCoordinates = uViewMatrix*uModelMatrix*aPosition;\n"+
		"mat3 normalMatrix = mat3(uViewMatrix*uModelMatrix);\n"+
		"out_color = aColor;\n"+
		"out_texcoord = aTexCoord;\n"+
		"out_transformedNormal = normalMatrix*aNormal;\n"+
		"out_lightDirection = vec3(uLightPosition - eyeCoordinates);\n"+
		"out_viewerVector = -eyeCoordinates.xyz;\n"+
		"}\n"+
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
        "precision mediump int;\n"+
        "vec3 phong_ads_light;\n"+
		"in vec3 out_lightDirection;\n"+
		"in vec3 out_transformedNormal;\n"+
		"in vec3 out_viewerVector;\n"+
		"in vec2 out_texcoord;\n"+
		"in vec4 out_color;\n"+
		"uniform sampler2D uTextureSampler;\n"+
		"uniform vec3 uLa;\n"+
		"uniform vec3 uLd;\n"+
		"uniform vec3 uLs;\n"+
		"uniform vec3 uKa;\n"+
		"uniform vec3 uKd;\n"+
		"uniform vec3 uKs;\n"+
		"uniform float uMaterialShininess;\n"+
		"uniform int uLKeyPress;\n"+
		"out vec4 FragColor;\n"+
		"void main(void)\n"+
		"{\n"+
		"vec4 texColor = texture(uTextureSampler, out_texcoord);\n"+
		"if(uLKeyPress == 1)\n"+
		"{\n"+
		"vec3 normalisedTransformedNormals = normalize(out_transformedNormal);\n"+
		"vec3 normalisedLightDirection = normalize(out_lightDirection);\n"+
		"vec3 normalisedViewerVector = normalize(out_viewerVector);\n"+
		"vec3 ambientLight = uLa*uKa;\n"+
		"vec3 diffusedLight = uLd*uKd*max(dot(normalisedLightDirection, normalisedTransformedNormals), 0.0f);\n"+
		"vec3 reflectionVector = reflect(-normalisedLightDirection, normalisedTransformedNormals);\n"+
		"vec3 specularLight = uLs*uKs*pow(max(dot(reflectionVector, normalisedViewerVector), 0.0f), uMaterialShininess);\n"+
		"phong_ads_light = ambientLight+diffusedLight+specularLight;\n"+
		"} else {\n"+
		"phong_ads_light = vec3(1.0, 1.0, 1.0);\n"+
		"}\n"+
		"FragColor = vec4(phong_ads_light, 1.0) * texColor * out_color;\n"+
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
    gl.bindAttribLocation(shaderProgramObject, MyAttributes.AMC_ATTRIBUTE_NORMAL, "aNormal");
    gl.bindAttribLocation(shaderProgramObject, MyAttributes.AMC_ATTRIBUTE_COLOR, "aColor");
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
    modelMatrixUniform = gl.getUniformLocation(shaderProgramObject, "uModelMatrix");
    viewMatrixUniform = gl.getUniformLocation(shaderProgramObject, "uViewMatrix");
    projectionMatrixUniform = gl.getUniformLocation(shaderProgramObject, "uProjectionMatrix");
	laUniform = gl.getUniformLocation(shaderProgramObject, "uLa");
	ldUniform = gl.getUniformLocation(shaderProgramObject, "uLd");
	lsUniform = gl.getUniformLocation(shaderProgramObject, "uLs");
	kaUniform = gl.getUniformLocation(shaderProgramObject, "uKa");
	kdUniform = gl.getUniformLocation(shaderProgramObject, "uKd");
	ksUniform = gl.getUniformLocation(shaderProgramObject, "uKs");
	lightPositionUniform = gl.getUniformLocation(shaderProgramObject, "uLightPosition");
	materialShininessUniform = gl.getUniformLocation(shaderProgramObject, "uMaterialShininess");
	LKeyPressedUniform = gl.getUniformLocation(shaderProgramObject, "uLKeyPress");
    textureSamplerUniform = gl.getUniformLocation(shaderProgramObject, "uTextureSampler");
    
    //provide vertex position, color, normal, texcoord...
    var cube_PCNT = new Float32Array([
        // front
		// position				// color			 // normals				// texcoords
		 1.0,  1.0,  1.0,	1.0, 0.0, 0.0,	 0.0,  0.0,  1.0,	1.0, 1.0,
		-1.0,  1.0,  1.0,	1.0, 0.0, 0.0,	 0.0,  0.0,  1.0,	0.0, 1.0,
		-1.0, -1.0,  1.0,	1.0, 0.0, 0.0,	 0.0,  0.0,  1.0,	0.0, 0.0,
		 1.0, -1.0,  1.0,	1.0, 0.0, 0.0,	 0.0,  0.0,  1.0,	1.0, 0.0,

		 // right			 
		 // position				// color			 // normals				// texcoords
		  1.0,  1.0, -1.0,	0.0, 0.0, 1.0,	 1.0,  0.0,  0.0,	1.0, 1.0,
		  1.0,  1.0,  1.0,	0.0, 0.0, 1.0,	 1.0,  0.0,  0.0,	0.0, 1.0,
		  1.0, -1.0,  1.0,	0.0, 0.0, 1.0,	 1.0,  0.0,  0.0,	0.0, 0.0,
		  1.0, -1.0, -1.0,	0.0, 0.0, 1.0,	 1.0,  0.0,  0.0,	1.0, 0.0,

		  // back				 
		  // position				// color			 // normals				// texcoords
		   1.0,  1.0, -1.0,	1.0, 1.0, 0.0,	 0.0,  0.0, -1.0,	1.0, 1.0,
		  -1.0,  1.0, -1.0,	1.0, 1.0, 0.0,	 0.0,  0.0, -1.0,	0.0, 1.0,
		  -1.0, -1.0, -1.0,	1.0, 1.0, 0.0,	 0.0,  0.0, -1.0,	0.0, 0.0,
		   1.0, -1.0, -1.0,	1.0, 1.0, 0.0,	 0.0,  0.0, -1.0,	1.0, 0.0,

		   // left				 
		   // position				// color			 // normals				// texcoords
		   -1.0,  1.0,  1.0,	1.0, 0.0, 1.0,	-1.0,  0.0,  0.0,	1.0, 1.0,
		   -1.0,  1.0, -1.0,	1.0, 0.0, 1.0,	-1.0,  0.0,  0.0,	0.0, 1.0,
		   -1.0, -1.0, -1.0,	1.0, 0.0, 1.0,	-1.0,  0.0,  0.0,	0.0, 0.0,
		   -1.0, -1.0,  1.0,	1.0, 0.0, 1.0,	-1.0,  0.0,  0.0,	1.0, 0.0,

		   // top				 
		   // position				// color			 // normals				// texcoords
			1.0,  1.0, -1.0,	0.0, 1.0, 0.0,	 0.0,  1.0,  0.0,	1.0, 1.0,
		   -1.0,  1.0, -1.0,	0.0, 1.0, 0.0,	 0.0,  1.0,  0.0,	0.0, 1.0,
		   -1.0,  1.0,  1.0,	0.0, 1.0, 0.0,	 0.0,  1.0,  0.0,	0.0, 0.0,
			1.0,  1.0,  1.0,	0.0, 1.0, 0.0,	 0.0,  1.0,  0.0,	1.0, 0.0,

			// bottom			 
			// position				// color			 // normals				// texcoords
			 1.0, -1.0,  1.0,	1.0, 0.5, 0.0,	 0.0, -1.0,  0.0,	1.0, 1.0,
			-1.0, -1.0,  1.0,	1.0, 0.5, 0.0,	 0.0, -1.0,  0.0,	0.0, 1.0,
			-1.0, -1.0, -1.0,	1.0, 0.5, 0.0,	 0.0, -1.0,  0.0,	0.0, 0.0,
			 1.0, -1.0, -1.0,	1.0, 0.5, 0.0,	 0.0, -1.0,  0.0,	1.0, 0.0,
	
    ]);
    //vertex array object for array of vertex attributes
    const stride = 11 * 4;

    vao_cube = gl.createVertexArray();
    gl.bindVertexArray(vao_cube);
    //position
    vbo = gl.createBuffer();
    gl.bindBuffer(gl.ARRAY_BUFFER, vbo);
    gl.bufferData(gl.ARRAY_BUFFER, cube_PCNT, gl.STATIC_DRAW);

    gl.vertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_POSITION, 3, gl.FLOAT, false, stride, 0);
    gl.enableVertexAttribArray(MyAttributes.AMC_ATTRIBUTE_POSITION);

    gl.vertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_COLOR, 3, gl.FLOAT, false, stride, 3*4);
    gl.enableVertexAttribArray(MyAttributes.AMC_ATTRIBUTE_COLOR);
    
    gl.vertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_NORMAL, 3, gl.FLOAT, false, stride, 6*4);
    gl.enableVertexAttribArray(MyAttributes.AMC_ATTRIBUTE_NORMAL);
    
    gl.vertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_TEXCOORD, 2, gl.FLOAT, false, stride, 9*4);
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
    textureMarble = loadGLTexture("marble.png");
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
    var modelMatrix = mat4.create();
    var viewMatrix = mat4.create();
    var translationMatrix = mat4.create();
    var rotationMatrix = mat4.create();

    mat4.translate(translationMatrix, translationMatrix, [0.0, 0.0, -4.0]);
    mat4.rotateX(rotationMatrix, rotationMatrix, degToRad(angleCube));
    mat4.rotateY(rotationMatrix, rotationMatrix, degToRad(angleCube));
    mat4.rotateZ(rotationMatrix, rotationMatrix, degToRad(angleCube));
    mat4.multiply(modelMatrix, translationMatrix, rotationMatrix);

    //send this matrix to the shader in uniform
    gl.uniformMatrix4fv(modelMatrixUniform, false, modelMatrix);
    gl.uniformMatrix4fv(viewMatrixUniform, false, viewMatrix);
    gl.uniformMatrix4fv(projectionMatrixUniform, false, perspectiveProjectionMatrix);
   
    if (bLight == true) {
		gl.uniform3fv(laUniform, lightAmbient);
		gl.uniform3fv(ldUniform, lightDiffused);
		gl.uniform3fv(lsUniform, lightSpecular);
		gl.uniform3fv(kaUniform, materialAmbient);
		gl.uniform3fv(kdUniform, materialDiffused);
		gl.uniform3fv(ksUniform, materialSpecular);
		gl.uniform1f(materialShininessUniform, materialShininess);
		gl.uniform4fv(lightPositionUniform, lightPosition);
		gl.uniform1i(LKeyPressedUniform, 1);
	}
	else {
		gl.uniform1i(LKeyPressedUniform, 0);
	}
    
    //for texture
	gl.activeTexture(gl.TEXTURE0);
	gl.bindTexture(gl.TEXTURE_2D, textureMarble);
	gl.uniform1i(textureSamplerUniform, 0);
    //bind with vao_cube
    gl.bindVertexArray(vao_cube);
    //draw the vertex arrays
    gl.drawArrays(gl.TRIANGLE_FAN, 0, 4);
	gl.drawArrays(gl.TRIANGLE_FAN, 4, 4);
	gl.drawArrays(gl.TRIANGLE_FAN, 8, 4);
	gl.drawArrays(gl.TRIANGLE_FAN, 12, 4);
	gl.drawArrays(gl.TRIANGLE_FAN, 16, 4); 
	gl.drawArrays(gl.TRIANGLE_FAN, 20, 4);
    //unbind texture
	gl.bindTexture(gl.TEXTURE_2D, null);
    //unbind with vao_cube
    gl.bindVertexArray(null);
    //un-use shader program object
    gl.useProgram(null);

    if(bAnimate){
        update(); //for animation
    }
    //double buffering
    requestAnimationFrame(display, canvas);
}

function update() {
    //code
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
	if (textureMarble) {
		gl.deleteTextures(textureMarble);
		textureMarble = 0;
	}
    //free vbo_texcoord_pyramid of position
	if (vbo) {
		gl.deleteBuffer(vbo);
		vbo = 0;
	}
	//free vao_cube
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