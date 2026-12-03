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
    AMC_ATTRIBUTE_NORMAL:1,
};
var shaderProgramObject = null;
var vao_pyramid = null;
var vbo_position_pyramid = null;
var vbo_normal_pyramid = null;
var modelMatrixUniform = undefined;
var viewMatrixUniform = undefined;
var projectionMatrixUniform = undefined;
var perspectiveProjectionMatrix = undefined;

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

var light = [];

var materialAmbient = new Float32Array([ 0.0, 0.0, 0.0 ]);
var materialDiffused = new Float32Array([ 1.0, 1.0, 1.0 ]);
var materialSpecular = new Float32Array([ 1.0, 1.0, 1.0 ]);
var materialShininess = 50.0;

//Rotation angles
var anglePyramid = 0.0;
 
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
        case 76:
		case 108:
			if (bLight == false)
			{
				bLight = true;
			}
			else {
				bLight = false;
			}
			break;
        case 65:
		case 97:
			if (bAnimate == false)
			{
				bAnimate = true;
			}
			else {
				bAnimate = false;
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
		"in vec3 aNormal;\n"+
		"uniform mat4 uModelMatrix;\n"+
		"uniform mat4 uViewMatrix;\n"+
		"uniform mat4 uProjectionMatrix;\n"+
		"uniform vec4 uLightPosition[2];\n"+
		"uniform int uLKeyPress;\n"+
		"out vec3 out_viewerVector;\n"+
		"out vec3 out_transformedNormal;\n"+
		"out vec3 out_lightDirection[2];\n"+
		"void main(void) {\n"+
		"gl_Position = uProjectionMatrix*uViewMatrix*uModelMatrix*aPosition;\n"+
        "out_transformedNormal = vec3(0.0);\n"+
        "out_viewerVector = vec3(0.0);\n"+
        "for(int i = 0; i < 2; i++)\n"+
        "out_lightDirection[i] = vec3(0.0);\n"+
		"if(uLKeyPress == 1)\n"+
		"{\n"+
		"vec4 eyeCoordinates = uViewMatrix*uModelMatrix*aPosition;\n"+
		"mat3 normalMatrix = mat3(uViewMatrix*uModelMatrix);\n"+
		"out_transformedNormal = normalMatrix*aNormal;\n"+
		"out_viewerVector = -eyeCoordinates.xyz;\n"+
		"for(int i = 0; i < 2; i++) {\n"+
		"out_lightDirection[i] = vec3(uLightPosition[i] - eyeCoordinates);\n"+
		"}\n"+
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
        "precision highp int;\n"+
        "vec3 phong_ads_light;\n"+
		"in vec3 out_lightDirection[2];\n"+
		"in vec3 out_transformedNormal;\n"+
		"in vec3 out_viewerVector;\n"+
		"uniform vec3 uLa[2];\n"+
		"uniform vec3 uLd[2];\n"+
		"uniform vec3 uLs[2];\n"+
		"uniform vec3 uKa;\n"+
		"uniform vec3 uKd;\n"+
		"uniform vec3 uKs;\n"+
		"uniform float uMaterialShininess;\n"+
		"uniform int uLKeyPress;\n"+
		"out vec4 FragColor;\n"+
		"void main(void)\n"+
		"{\n"+
		"if(uLKeyPress == 1)\n"+
		"{\n"+
		"vec3 normalisedTransformedNormals = normalize(out_transformedNormal);\n"+
		"vec3 normalisedViewerVector = normalize(out_viewerVector);\n"+
		"vec3 ambientLight[2];\n"+
		"vec3 diffusedLight[2];\n"+
		"vec3 reflectionVector[2];\n"+
		"vec3 specularLight[2];\n"+
		"vec3 normalisedLightDirection[2];\n"+
		"phong_ads_light = vec3(0.0f, 0.0f, 0.0f);\n"+
		"for(int i = 0; i < 2; i++) {\n"+
		"normalisedLightDirection[i] = normalize(out_lightDirection[i]);\n"+
		"ambientLight[i] = uLa[i]*uKa;\n"+
		"diffusedLight[i] = uLd[i]*uKd*max(dot(normalisedLightDirection[i], normalisedTransformedNormals), 0.0f);\n"+
		"reflectionVector[i] = reflect(-normalisedLightDirection[i], normalisedTransformedNormals);\n"+
		"specularLight[i] = uLs[i]*uKs*pow(max(dot(reflectionVector[i], normalisedViewerVector), 0.0f), uMaterialShininess);\n"+
		"phong_ads_light = phong_ads_light + ambientLight[i] + diffusedLight[i] + specularLight[i];\n"+
		"}\n"+
		"} else {\n"+
		"phong_ads_light = vec3(1.0f, 1.0f, 1.0f);\n"+
		"}\n"+
		"FragColor = vec4(phong_ads_light, 1.0f);\n"+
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
    gl.bindAttribLocation(shaderProgramObject, MyAttributes.AMC_ATTRIBUTE_NORMAL, "aNormal");
    gl.linkProgram(shaderProgramObject);
    if(gl.getProgramParameter(shaderProgramObject, gl.LINK_STATUS) == false) {
        var error = gl.getProgramInfoLog(shaderProgramObject);
        if(error.length > 0) {
            alert("Shader linking log =", error);
            uninitialize();
            return;
        }
    } else {
        console.log("Shader linking successfull\n");
    }

    //get the required uniform location from the shader
    modelMatrixUniform = gl.getUniformLocation(shaderProgramObject, "uModelMatrix");
    viewMatrixUniform = gl.getUniformLocation(shaderProgramObject, "uViewMatrix");
    projectionMatrixUniform = gl.getUniformLocation(shaderProgramObject, "uProjectionMatrix");
	laUniform[0] = gl.getUniformLocation(shaderProgramObject, "uLa[0]");
	ldUniform[0] = gl.getUniformLocation(shaderProgramObject, "uLd[0]");
	lsUniform[0] = gl.getUniformLocation(shaderProgramObject, "uLs[0]");
	laUniform[1] = gl.getUniformLocation(shaderProgramObject, "uLa[1]");
	ldUniform[1] = gl.getUniformLocation(shaderProgramObject, "uLd[1]");
	lsUniform[1] = gl.getUniformLocation(shaderProgramObject, "uLs[1]");
	kaUniform = gl.getUniformLocation(shaderProgramObject, "uKa");
	kdUniform = gl.getUniformLocation(shaderProgramObject, "uKd");
	ksUniform = gl.getUniformLocation(shaderProgramObject, "uKs");
	lightPositionUniform[0] = gl.getUniformLocation(shaderProgramObject, "uLightPosition[0]");
	lightPositionUniform[1] = gl.getUniformLocation(shaderProgramObject, "uLightPosition[1]");
	materialShininessUniform = gl.getUniformLocation(shaderProgramObject, "uMaterialShininess");
	LKeyPressedUniform = gl.getUniformLocation(shaderProgramObject, "uLKeyPress");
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
    var pyramid_normals = new Float32Array([
       // front
		0.000000, 0.447214,  0.894427, // front-top
		0.000000, 0.447214,  0.894427, // front-left
		0.000000, 0.447214,  0.894427, // front-right

		// right			    
		0.894427, 0.447214,  0.000000, // right-top
		0.894427, 0.447214,  0.000000, // right-left
		0.894427, 0.447214,  0.000000, // right-right

		// back
		0.000000, 0.447214, -0.894427, // back-top
		0.000000, 0.447214, -0.894427, // back-left
		0.000000, 0.447214, -0.894427, // back-right

		// left
	   -0.894427, 0.447214,  0.000000, // left-top
	   -0.894427, 0.447214,  0.000000, // left-left
	   -0.894427, 0.447214,  0.000000, // left-right
    ]);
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

    //normal
    vbo_normal_pyramid = gl.createBuffer();
    gl.bindBuffer(gl.ARRAY_BUFFER, vbo_normal_pyramid);
    gl.bufferData(gl.ARRAY_BUFFER, pyramid_normals, gl.STATIC_DRAW);
    gl.vertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_NORMAL, 3, gl.FLOAT, false, 0, 0);
    gl.enableVertexAttribArray(MyAttributes.AMC_ATTRIBUTE_NORMAL);
    gl.bindBuffer(gl.ARRAY_BUFFER, null);
    gl.bindVertexArray(null);

    //depth initialization
    gl.clearDepth(1.0);
    gl.enable(gl.DEPTH_TEST);
    gl.depthFunc(gl.LEQUAL);

    perspectiveProjectionMatrix = mat4.create();

    light[0] = {};
    light[1] = {};

    //initialization of two lights
	light[0].ambient = new Float32Array([0.0, 0.0, 0.0]);
	light[0].diffused = new Float32Array([1.0, 0.0, 0.0]);
	light[0].specular = new Float32Array([1.0, 0.0, 0.0]);
	light[0].position = new Float32Array([-2.0, 0.0, 0.0, 1.0]);
	light[1].ambient = new Float32Array([0.0, 0.0, 0.0]);
	light[1].diffused = new Float32Array([0.0, 0.0, 1.0]);
	light[1].specular = new Float32Array([0.0, 0.0, 1.0]);
	light[1].position = new Float32Array([2.0, 0.0, 0.0, 1.0]);

    //clear color
    gl.clearColor(0.0, 0.0, 0.0, 1.0);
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
    mat4.rotateY(rotationMatrix, rotationMatrix, degToRad(anglePyramid));
    mat4.multiply(modelMatrix, translationMatrix, rotationMatrix);

    //send this matrix to the shader in uniform
    gl.uniformMatrix4fv(modelMatrixUniform, false, modelMatrix);
    gl.uniformMatrix4fv(viewMatrixUniform, false, viewMatrix);
    gl.uniformMatrix4fv(projectionMatrixUniform, false, perspectiveProjectionMatrix);

    if (bLight == true) {
		gl.uniform3fv(laUniform[0], light[0].ambient);
		gl.uniform3fv(ldUniform[0], light[0].diffused);
		gl.uniform3fv(lsUniform[0], light[0].specular);
		gl.uniform3fv(laUniform[1], light[1].ambient);
		gl.uniform3fv(ldUniform[1], light[1].diffused);
		gl.uniform3fv(lsUniform[1], light[1].specular);
		gl.uniform3fv(kaUniform, materialAmbient);
		gl.uniform3fv(kdUniform, materialDiffused);
		gl.uniform3fv(ksUniform, materialSpecular);
		gl.uniform1f(materialShininessUniform, materialShininess);
		gl.uniform4fv(lightPositionUniform[0], light[0].position);
		gl.uniform4fv(lightPositionUniform[1], light[1].position);
		gl.uniform1i(LKeyPressedUniform, 1);
	}
	else {
		gl.uniform1i(LKeyPressedUniform, 0);
	}

    //bind with vao_pyramid
    gl.bindVertexArray(vao_pyramid);
    //draw the vertex arrays
    gl.drawArrays(gl.TRIANGLES, 0, 12);
    //unbind with vao_pyramid
    gl.bindVertexArray(null);
    //un-use shader program object
    gl.useProgram(null);

    if(bAnimate) {
        update(); //for animation
    }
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
}

function uninitialize() {
    //code
    if(bFullscreen == true) {
        toggleFullscreen();
    }

    //free vbo_normal_pyramid of position
	if (vbo_normal_pyramid) {
		gl.deleteBuffer(vbo_normal_pyramid);
		vbo_normal_pyramid = 0;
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