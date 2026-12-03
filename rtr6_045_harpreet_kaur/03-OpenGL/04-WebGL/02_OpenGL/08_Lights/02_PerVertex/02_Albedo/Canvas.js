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
    AMC_ATTRIBUTE_NORMAL: 1
};
var shaderProgramObject_pv = null;
var vao = null;
var vbo_position  = null;
var vbo_element = null;
var vbo_normal = null;

var indexCount = 0;
var drawWireframe = false;

var modelMatrixUniform = undefined;
var viewMatrixUniform = undefined;
var projectionMatrixUniform = undefined;
var perspectiveProjectionMatrix = undefined;

var bLight = false;

var laUniform=[]; //uniform buffer object-UBO, array of uniform
var ldUniform=[];
var lsUniform=[];
var kaUniform = 0;
var kdUniform = 0;
var ksUniform = 0;
var materialShininessUniform = 0;
var lightPositionUniform=[];
var LKeyPressedUniform = 0;

var lightAmbient = new Float32Array([ 0.0, 0.0, 0.0 ]);
var lightDiffused = new Float32Array([ 1.0, 1.0, 1.0 ]);
var lightSpecular = new Float32Array([ 1.0, 1.0, 1.0 ]);
var lightPosition = new Float32Array([ 100.0, 100.0, 100.0, 1.0 ]);
var materialAmbient = new Float32Array([ 0.0, 0.0, 0.0 ]);
var materialDiffused = new Float32Array([ 0.5, 0.2, 0.7 ]);
var materialSpecular = new Float32Array([ 0.7, 0.7, 0.7 ]);
var materialShininess = 128.0;

function createSphere(radius, stacks, slices) {
    const positions = [];
    const normals = [];
    const indices = [];

    for (let i = 0; i <= stacks; i++) {
        const phi = Math.PI * i / stacks;
        const sinPhi = Math.sin(phi);
        const cosPhi = Math.cos(phi);

        for (let j = 0; j <= slices; j++) {
            const theta = 2.0 * Math.PI * j / slices;
            const sinTheta = Math.sin(theta);
            const cosTheta = Math.cos(theta);

            // position
            const x = radius * sinPhi * cosTheta;
            const y = radius * cosPhi;
            const z = radius * sinPhi * sinTheta;

            positions.push(x, y, z);

            // normal (unit vector)
            normals.push(
                sinPhi * cosTheta,
                cosPhi,
                sinPhi * sinTheta
            );
        }
    }

    for (let i = 0; i < stacks; i++) {
        for (let j = 0; j < slices; j++) {
            const first = i * (slices + 1) + j;
            const second = first + slices + 1;

            indices.push(first, second, first + 1);
            indices.push(second, second + 1, first + 1);
        }
    }

    return {
        positions: new Float32Array(positions),
        normals: new Float32Array(normals),
        indices: new Uint16Array(indices)
    };
}

function trianglesToLines(triIndices) {
  const lines = [];
  for (let i = 0; i < triIndices.length; i += 3) {
    const a = triIndices[i];
    const b = triIndices[i + 1];
    const c = triIndices[i + 2];
    lines.push(a, b, b, c, c, a);
  }
  return new Uint16Array(lines);
}

function updateElementBuffer() {
    gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER, vbo_element);
    gl.bufferData(
        gl.ELEMENT_ARRAY_BUFFER,
        drawWireframe ? lineIndices : sphere.indices,
        gl.DYNAMIC_DRAW
    );
    indexCount = drawWireframe ? lineIndices.length : sphere.indices.length;
}

const sphere = createSphere(1.0, 30, 30);
const lineIndices = trianglesToLines(sphere.indices);
 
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
        case 81:
        case 113:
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
        case 67:
        case 99: 
            drawWireframe = !drawWireframe
            updateElementBuffer();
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
    var vertexShaderObject_pv = gl.createShader(gl.VERTEX_SHADER);
    var vertexShaderSourceCode_pv = 
        "#version 300 es\n"+
        "in vec4 aPosition;\n"+
		"in vec3 aNormal;\n"+
		"uniform mat4 uModelMatrix;\n"+
		"uniform mat4 uViewMatrix;\n"+
		"uniform mat4 uProjectionMatrix;\n"+
		"uniform vec3 uLa;\n"+
		"uniform vec3 uLd;\n"+
		"uniform vec3 uLs;\n"+
		"uniform vec3 uKa;\n"+
		"uniform vec3 uKd;\n"+
		"uniform vec3 uKs;\n"+
		"uniform float uMaterialShininess;\n"+
		"uniform vec4 uLightPosition;\n"+
		"uniform int uLKeyPress;\n"+
		"out vec3 out_phong_ads_light;\n"+
		"void main(void) {\n"+
		"gl_Position = uProjectionMatrix*uViewMatrix*uModelMatrix*aPosition;\n"+
		"if(uLKeyPress == 1)\n"+
		"{\n"+
		"vec4 eyeCoordinates = uViewMatrix*uModelMatrix*aPosition;\n"+
		"mat3 normalMatrix = transpose(inverse(mat3(uViewMatrix * uModelMatrix)));\n"+
		"vec3 transformedNormal = normalize(normalMatrix*aNormal);\n"+
		"vec3 lightDirection = normalize(vec3(uLightPosition - eyeCoordinates));\n"+
		"vec3 ambientLight = uLa*uKa;\n"+
		"vec3 diffusedLight = uLd*uKd*max(dot(lightDirection, transformedNormal), 0.0f);\n"+
		"vec3 reflectionVector = reflect(-lightDirection, transformedNormal);\n"+
		"vec3 viewerVector = normalize(-eyeCoordinates.xyz);\n"+
		"vec3 specularLight = uLs*uKs*pow(max(dot(reflectionVector, viewerVector), 0.0f), uMaterialShininess);\n"+
		"out_phong_ads_light = ambientLight+diffusedLight+specularLight;\n"+
		"} else {\n"+
		"out_phong_ads_light = vec3(1.0f, 1.0f, 1.0f);\n"+
		"}\n"+
		"}\n";

    gl.shaderSource(vertexShaderObject_pv, vertexShaderSourceCode_pv);
    gl.compileShader(vertexShaderObject_pv);
    
    //using these three variables for error checking
    if(gl.getShaderParameter(vertexShaderObject_pv, gl.COMPILE_STATUS) == false) {
        var error = gl.getShaderInfoLog(vertexShaderObject_pv);
        if(error.length > 0) {
            alert("per vertex Vertex shader compilation log =", error);
            uninitialize();
        }
    } else {
        console.log("per vertex Vertex shader compilation successfull\n");
    }
    
    // *******************************************
    //FRAGMENT SHADER
    // *******************************************
    var fragmentShaderObject_pv = gl.createShader(gl.FRAGMENT_SHADER);
    var fragmentShaderSourceCode_pv =
        "#version 300 es\n"+
        "precision highp float;\n"+
        "precision highp int;\n"+
        "in vec3 out_phong_ads_light;\n"+
		"out vec4 FragColor;\n"+
		"void main(void)\n"+
		"{\n"+
		"FragColor = vec4(out_phong_ads_light, 1.0f);\n"+
		"}\n";
    
    gl.shaderSource(fragmentShaderObject_pv, fragmentShaderSourceCode_pv);
    gl.compileShader(fragmentShaderObject_pv);
    
    //using these three variables for error checking
    if(gl.getShaderParameter(fragmentShaderObject_pv, gl.COMPILE_STATUS) == false) {
        var error = gl.getShaderInfoLog(fragmentShaderObject_pv);
        if(error.length > 0) {
            alert("per vertex Fragment shader compilation log =", error);
            uninitialize();
        }
    } else {
        console.log("per vertex Fragment shader compilation successfull\n");
    }
    
    // *******************************************
    //CREATE, ATTACH, LINKING SHADERS PROGRAM OBJECT
    // *******************************************
    //per-vertex
    shaderProgramObject_pv = gl.createProgram();
    gl.attachShader(shaderProgramObject_pv, vertexShaderObject_pv);
    gl.attachShader(shaderProgramObject_pv, fragmentShaderObject_pv);

    //pre link attribute binding
    gl.bindAttribLocation(shaderProgramObject_pv, MyAttributes.AMC_ATTRIBUTE_POSITION, "aPosition");
    gl.bindAttribLocation(shaderProgramObject_pv, MyAttributes.AMC_ATTRIBUTE_NORMAL, "aNormal");
    gl.linkProgram(shaderProgramObject_pv);
    if(gl.getProgramParameter(shaderProgramObject_pv, gl.LINK_STATUS) == false) {
        var error = gl.getProgramInfoLog(shaderProgramObject_pv);
        if(error.length > 0) {
            alert("per vertex Shader linking log =", error);
            uninitialize();
        }
    } else {
        console.log("per vertex Shader linking successfull\n");
    }

    //get the required uniform location from the shader
    modelMatrixUniform = gl.getUniformLocation(shaderProgramObject_pv, "uModelMatrix");
    viewMatrixUniform = gl.getUniformLocation(shaderProgramObject_pv, "uViewMatrix");
	projectionMatrixUniform = gl.getUniformLocation(shaderProgramObject_pv, "uProjectionMatrix");
	laUniform = gl.getUniformLocation(shaderProgramObject_pv, "uLa");
	ldUniform = gl.getUniformLocation(shaderProgramObject_pv, "uLd");
	lsUniform = gl.getUniformLocation(shaderProgramObject_pv, "uLs");
	kaUniform = gl.getUniformLocation(shaderProgramObject_pv, "uKa");
	kdUniform = gl.getUniformLocation(shaderProgramObject_pv, "uKd");
	ksUniform = gl.getUniformLocation(shaderProgramObject_pv, "uKs");
	lightPositionUniform = gl.getUniformLocation(shaderProgramObject_pv, "uLightPosition");
	materialShininessUniform = gl.getUniformLocation(shaderProgramObject_pv, "uMaterialShininess");
	LKeyPressedUniform = gl.getUniformLocation(shaderProgramObject_pv, "uLKeyPress");

    //provide vertex position, color, normal, texcoord...
    //vertex array object for array of vertex attributes
    vao = gl.createVertexArray();
    gl.bindVertexArray(vao);
    //position
    vbo_position  = gl.createBuffer();
    gl.bindBuffer(gl.ARRAY_BUFFER, vbo_position );
    gl.bufferData(gl.ARRAY_BUFFER, sphere.positions, gl.STATIC_DRAW);
    gl.vertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_POSITION, 3, gl.FLOAT, false, 0, 0);
    gl.enableVertexAttribArray(MyAttributes.AMC_ATTRIBUTE_POSITION);
    gl.bindBuffer(gl.ARRAY_BUFFER, null);

    //normal 
    vbo_normal = gl.createBuffer();
    gl.bindBuffer(gl.ARRAY_BUFFER, vbo_normal);
    gl.bufferData(gl.ARRAY_BUFFER, sphere.normals, gl.STATIC_DRAW);
    gl.vertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_NORMAL, 3, gl.FLOAT, false, 0, 0);
    gl.enableVertexAttribArray(MyAttributes.AMC_ATTRIBUTE_NORMAL);
    gl.bindBuffer(gl.ARRAY_BUFFER, null);

    //element
    vbo_element  = gl.createBuffer();
    gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER, vbo_element );
    gl.bufferData(gl.ELEMENT_ARRAY_BUFFER, drawWireframe ? lineIndices : sphere.indices, gl.STATIC_DRAW);
    gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER, null);
    gl.bindVertexArray(null);

    indexCount = drawWireframe ? lineIndices.length : sphere.indices.length;

    //depth initialization
    gl.clearDepth(1.0);
    gl.enable(gl.DEPTH_TEST);
    gl.depthFunc(gl.LEQUAL);

    perspectiveProjectionMatrix = mat4.create();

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

function display() {
    //code
    gl.clear(gl.COLOR_BUFFER_BIT | gl.DEPTH_BUFFER_BIT);

    gl.useProgram(shaderProgramObject_pv);

    //transformations
    //analogous to glLoadIdentity() in display for model view matrix
    var modelMatrix = mat4.create();
    var viewMatrix = mat4.create();
    var translationMatrix = mat4.create();

    mat4.translate(translationMatrix, translationMatrix, [0.0, 0.0, -3.0]);
    modelMatrix = translationMatrix;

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

    //bind with vao
    gl.bindVertexArray(vao);
    //draw the vertex arrays
    gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER, vbo_element);
    gl.drawElements(
        drawWireframe ? gl.LINES : gl.TRIANGLES,
        indexCount,
        gl.UNSIGNED_SHORT,
        0
    );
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

    //free vbo_element  of position
	if (vbo_element ) {
		gl.deleteBuffer(vbo_element );
		vbo_element  = 0;
	}
    //free vbo_normal  of position
	if (vbo_normal ) {
		gl.deleteBuffer(vbo_normal );
		vbo_normal  = 0;
	}
    //free vbo_position  of position
	if (vbo_position ) {
		gl.deleteBuffer(vbo_position );
		vbo_position  = 0;
	}
	//free vao
	if (vao) {
		gl.deleteVertexArray(vao);
		vao = 0;
	}
    // delete/detach shader objects and delete shader program object
	if (shaderProgramObject_pv) {
		gl.useProgram(shaderProgramObject_pv);
        var shaderObjects = gl.getAttachedShaders(shaderProgramObject_pv);
        for(let i = 0; i < shaderObjects.length; i++) {
            gl.detachShader(shaderProgramObject_pv, shaderObjects[i]);
            gl.deleteShader(shaderObjects[i]);
            shaderObjects[i] = null;
        }
        gl.useProgram(null);
		gl.deleteProgram(shaderProgramObject_pv);
		shaderProgramObject_pv = null;
	}
}