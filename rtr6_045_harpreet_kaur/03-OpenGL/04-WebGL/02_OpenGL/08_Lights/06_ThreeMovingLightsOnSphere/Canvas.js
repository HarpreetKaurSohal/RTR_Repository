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
var shaderProgramObject_pf = null;
var vao = null;
var vbo_position  = null;
var vbo_element = null;
var vbo_normal = null;

var indexCount = 0;
var drawWireframe = false;

// var modelMatrixUniform = undefined;
// var viewMatrixUniform = undefined;
// var projectionMatrixUniform = undefined;
var perspectiveProjectionMatrix = undefined;

var pvUniforms ={}

var pfUniforms ={}

var pv_pfToggle = 0;
var bLight = false;

var light = [];

var materialAmbient = new Float32Array([ 0.0, 0.0, 0.0 ]);
var materialDiffused = new Float32Array([ 1.0, 1.0, 1.0 ]);
var materialSpecular = new Float32Array([ 1.0, 1.0, 1.0 ]);
var materialShininess = 50.0;

var hk_lightAngle0 = 0.0;
var hk_lightAngle1 = 0.0;
var hk_lightAngle2 = 0.0;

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
        case 70:
		case 102:
			pv_pfToggle = 1;
			break;
		case 86:
		case 118:
			pv_pfToggle = 0;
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
    var vertexShaderObject_pf = gl.createShader(gl.VERTEX_SHADER);
    var vertexShaderSourceCode_pv = 
        "#version 300 es\n"+
        "in vec4 aPosition;\n"+
		"in vec3 aNormal;\n"+
		"uniform mat4 uModelMatrix;\n"+
		"uniform mat4 uViewMatrix;\n"+
		"uniform mat4 uProjectionMatrix;\n"+
		"uniform vec3 uLa[3];\n"+
		"uniform vec3 uLd[3];\n"+
		"uniform vec3 uLs[3];\n"+
		"uniform vec3 uKa;\n"+
		"uniform vec3 uKd;\n"+
		"uniform vec3 uKs;\n"+
		"uniform float uMaterialShininess;\n"+
		"uniform vec4 uLightPosition[3];\n"+
		"uniform int uLKeyPress;\n"+
		"out vec3 out_phong_ads_light;\n"+
		"void main(void) {\n"+
		"gl_Position = uProjectionMatrix*uViewMatrix*uModelMatrix*aPosition;\n"+
		"if(uLKeyPress == 1)\n"+
		"{\n"+
		"vec4 eyeCoordinates = uViewMatrix*uModelMatrix*aPosition;\n"+
		"mat3 normalMatrix = mat3(uViewMatrix*uModelMatrix);\n"+
		"vec3 transformedNormal = normalize(normalMatrix*aNormal);\n"+
		"vec3 viewerVector = normalize(-eyeCoordinates.xyz);\n"+
		"vec3 lightDirection[3];\n"+
		"vec3 ambientLight[3];\n"+
		"vec3 diffusedLight[3];\n"+
		"vec3 reflectionVector[3];\n"+
		"vec3 specularLight[3];\n"+
		"out_phong_ads_light = vec3(0.0f, 0.0f, 0.0f);\n"+
		"for(int i = 0; i < 3; i++) {\n"+
		"lightDirection[i] = normalize(vec3(uLightPosition[i] - eyeCoordinates));\n"+
		"ambientLight[i] = uLa[i]*uKa;\n"+
		"diffusedLight[i] = uLd[i]*uKd*max(dot(lightDirection[i], transformedNormal), 0.0f);\n"+
		"reflectionVector[i] = reflect(-lightDirection[i], transformedNormal);\n"+
		"specularLight[i] = uLs[i]*uKs*pow(max(dot(reflectionVector[i], viewerVector), 0.0f), uMaterialShininess);\n"+
		"out_phong_ads_light = out_phong_ads_light + ambientLight[i] + diffusedLight[i] + specularLight[i];\n"+
		"}\n"+
		"} else {\n"+
		"out_phong_ads_light = vec3(1.0f, 1.0f, 1.0f);\n"+
		"}\n"+
		"}\n";

    var vertexShaderSourceCode_pf = 
        "#version 300 es\n"+
        "in vec4 aPosition;\n"+
		"in vec3 aNormal;\n"+
		"uniform mat4 uModelMatrix;\n"+
		"uniform mat4 uViewMatrix;\n"+
		"uniform mat4 uProjectionMatrix;\n"+
		"uniform vec4 uLightPosition[3];\n"+
		"uniform int uLKeyPress;\n"+
		"out vec3 out_viewerVector;\n"+
		"out vec3 out_transformedNormal;\n"+
		"out vec3 out_lightDirection[3];\n"+
		"void main(void) {\n"+
		"gl_Position = uProjectionMatrix*uViewMatrix*uModelMatrix*aPosition;\n"+
		"if(uLKeyPress == 1)\n"+
		"{\n"+
		"vec4 eyeCoordinates = uViewMatrix*uModelMatrix*aPosition;\n"+
		"mat3 normalMatrix = mat3(uViewMatrix*uModelMatrix);\n"+
		"out_transformedNormal = normalMatrix*aNormal;\n"+
		"out_viewerVector = -eyeCoordinates.xyz;\n"+
		"for(int i = 0; i < 3; i++) {\n"+
		"out_lightDirection[i] = vec3(uLightPosition[i] - eyeCoordinates);\n"+
		"}\n"+
		"}\n"+
		"}\n";

    gl.shaderSource(vertexShaderObject_pv, vertexShaderSourceCode_pv);
    gl.shaderSource(vertexShaderObject_pf, vertexShaderSourceCode_pf);

    gl.compileShader(vertexShaderObject_pv);
    gl.compileShader(vertexShaderObject_pf);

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
    //using these three variables for error checking
    if(gl.getShaderParameter(vertexShaderObject_pf, gl.COMPILE_STATUS) == false) {
        var error = gl.getShaderInfoLog(vertexShaderObject_pf);
        if(error.length > 0) {
            alert("per fragment Vertex shader compilation log =", error);
            uninitialize();
        }
    } else {
        console.log("per fragment Vertex shader compilation successfull\n");
    }

    // *******************************************
    //FRAGMENT SHADER
    // *******************************************
    var fragmentShaderObject_pv = gl.createShader(gl.FRAGMENT_SHADER);
    var fragmentShaderObject_pf = gl.createShader(gl.FRAGMENT_SHADER);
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
    var fragmentShaderSourceCode_pf =
        "#version 300 es\n"+
        "precision highp float;\n"+
        "precision highp int;\n"+
        "vec3 phong_ads_light;\n"+
		"in vec3 out_lightDirection[3];\n"+
		"in vec3 out_transformedNormal;\n"+
		"in vec3 out_viewerVector;\n"+
		"uniform vec3 uLa[3];\n"+
		"uniform vec3 uLd[3];\n"+
		"uniform vec3 uLs[3];\n"+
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
		"vec3 ambientLight[3];\n"+
		"vec3 diffusedLight[3];\n"+
		"vec3 reflectionVector[3];\n"+
		"vec3 specularLight[3];\n"+
		"vec3 normalisedLightDirection[3];\n"+
		"phong_ads_light = vec3(0.0f, 0.0f, 0.0f);\n"+
		"for(int i = 0; i < 3; i++) {\n"+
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

    gl.shaderSource(fragmentShaderObject_pv, fragmentShaderSourceCode_pv);
    gl.shaderSource(fragmentShaderObject_pf, fragmentShaderSourceCode_pf);

    gl.compileShader(fragmentShaderObject_pv);
    gl.compileShader(fragmentShaderObject_pf);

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
    //using these three variables for error checking
    if(gl.getShaderParameter(fragmentShaderObject_pf, gl.COMPILE_STATUS) == false) {
        var error = gl.getShaderInfoLog(fragmentShaderObject_pf);
        if(error.length > 0) {
            alert("per fragment Fragment shader compilation log =", error);
            uninitialize();
        }
    } else {
        console.log("per fragment Fragment shader compilation successfull\n");
    }

    // *******************************************
    //CREATE, ATTACH, LINKING SHADERS PROGRAM OBJECT
    // *******************************************
    // Per-vertex uniforms container
    pvUniforms = {
        laUniform: [],
        ldUniform: [],
        lsUniform: [],
        lightPositionUniform: []
    };

    // Per-fragment uniforms container
    pfUniforms = {
        laUniform: [],
        ldUniform: [],
        lsUniform: [],
        lightPositionUniform: []
    };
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
    pvUniforms.modelMatrixUniform = gl.getUniformLocation(shaderProgramObject_pv, "uModelMatrix");
    pvUniforms.viewMatrixUniform = gl.getUniformLocation(shaderProgramObject_pv, "uViewMatrix");
	pvUniforms.projectionMatrixUniform = gl.getUniformLocation(shaderProgramObject_pv, "uProjectionMatrix");
	pvUniforms.laUniform[0] = gl.getUniformLocation(shaderProgramObject_pv, "uLa[0]");
	pvUniforms.ldUniform[0] = gl.getUniformLocation(shaderProgramObject_pv, "uLd[0]");
	pvUniforms.lsUniform[0] = gl.getUniformLocation(shaderProgramObject_pv, "uLs[0]");
    pvUniforms.laUniform[1] = gl.getUniformLocation(shaderProgramObject_pv, "uLa[1]");
	pvUniforms.ldUniform[1] = gl.getUniformLocation(shaderProgramObject_pv, "uLd[1]");
	pvUniforms.lsUniform[1] = gl.getUniformLocation(shaderProgramObject_pv, "uLs[1]");
    pvUniforms.laUniform[2] = gl.getUniformLocation(shaderProgramObject_pv, "uLa[2]");
	pvUniforms.ldUniform[2] = gl.getUniformLocation(shaderProgramObject_pv, "uLd[2]");
	pvUniforms.lsUniform[2] = gl.getUniformLocation(shaderProgramObject_pv, "uLs[2]");
	pvUniforms.kaUniform = gl.getUniformLocation(shaderProgramObject_pv, "uKa");
	pvUniforms.kdUniform = gl.getUniformLocation(shaderProgramObject_pv, "uKd");
	pvUniforms.ksUniform = gl.getUniformLocation(shaderProgramObject_pv, "uKs");
	pvUniforms.lightPositionUniform[0] = gl.getUniformLocation(shaderProgramObject_pv, "uLightPosition[0]");
	pvUniforms.lightPositionUniform[1] = gl.getUniformLocation(shaderProgramObject_pv, "uLightPosition[1]");
	pvUniforms.lightPositionUniform[2] = gl.getUniformLocation(shaderProgramObject_pv, "uLightPosition[2]");
	pvUniforms.materialShininessUniform = gl.getUniformLocation(shaderProgramObject_pv, "uMaterialShininess");
	pvUniforms.LKeyPressedUniform = gl.getUniformLocation(shaderProgramObject_pv, "uLKeyPress");

    //per-fragment
    shaderProgramObject_pf = gl.createProgram();
    gl.attachShader(shaderProgramObject_pf, vertexShaderObject_pf);
    gl.attachShader(shaderProgramObject_pf, fragmentShaderObject_pf);

    //pre link attribute binding
    gl.bindAttribLocation(shaderProgramObject_pf, MyAttributes.AMC_ATTRIBUTE_POSITION, "aPosition");
    gl.bindAttribLocation(shaderProgramObject_pf, MyAttributes.AMC_ATTRIBUTE_NORMAL, "aNormal");
    gl.linkProgram(shaderProgramObject_pf);
    if(gl.getProgramParameter(shaderProgramObject_pf, gl.LINK_STATUS) == false) {
        var error = gl.getProgramInfoLog(shaderProgramObject_pf);
        if(error.length > 0) {
            alert("per fragment Shader linking log =", error);
            uninitialize();
        }
    } else {
        console.log("per fragment Shader linking successfull\n");
    }

    //get the required uniform location from the shader
    pfUniforms.modelMatrixUniform = gl.getUniformLocation(shaderProgramObject_pf, "uModelMatrix");
    pfUniforms.viewMatrixUniform = gl.getUniformLocation(shaderProgramObject_pf, "uViewMatrix");
	pfUniforms.projectionMatrixUniform = gl.getUniformLocation(shaderProgramObject_pf, "uProjectionMatrix");
	pfUniforms.laUniform[0] = gl.getUniformLocation(shaderProgramObject_pf, "uLa[0]");
	pfUniforms.ldUniform[0] = gl.getUniformLocation(shaderProgramObject_pf, "uLd[0]");
	pfUniforms.lsUniform[0] = gl.getUniformLocation(shaderProgramObject_pf, "uLs[0]");
    pfUniforms.laUniform[1] = gl.getUniformLocation(shaderProgramObject_pf, "uLa[1]");
	pfUniforms.ldUniform[1] = gl.getUniformLocation(shaderProgramObject_pf, "uLd[1]");
	pfUniforms.lsUniform[1] = gl.getUniformLocation(shaderProgramObject_pf, "uLs[1]");
    pfUniforms.laUniform[2] = gl.getUniformLocation(shaderProgramObject_pf, "uLa[2]");
	pfUniforms.ldUniform[2] = gl.getUniformLocation(shaderProgramObject_pf, "uLd[2]");
	pfUniforms.lsUniform[2] = gl.getUniformLocation(shaderProgramObject_pf, "uLs[2]");
	pfUniforms.kaUniform = gl.getUniformLocation(shaderProgramObject_pf, "uKa");
	pfUniforms.kdUniform = gl.getUniformLocation(shaderProgramObject_pf, "uKd");
	pfUniforms.ksUniform = gl.getUniformLocation(shaderProgramObject_pf, "uKs");
	pfUniforms.lightPositionUniform[0] = gl.getUniformLocation(shaderProgramObject_pf, "uLightPosition[0]");
	pfUniforms.lightPositionUniform[1] = gl.getUniformLocation(shaderProgramObject_pf, "uLightPosition[1]");
	pfUniforms.lightPositionUniform[2] = gl.getUniformLocation(shaderProgramObject_pf, "uLightPosition[2]");
	pfUniforms.materialShininessUniform = gl.getUniformLocation(shaderProgramObject_pf, "uMaterialShininess");
	pfUniforms.LKeyPressedUniform = gl.getUniformLocation(shaderProgramObject_pf, "uLKeyPress");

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

    
    light[0] = {};
    light[1] = {};
    light[2] = {};

    //initialization of two lights
	light[0].ambient = new Float32Array([0.0, 0.0, 0.0]);
	light[0].diffused = new Float32Array([1.0, 0.0, 0.0]);
	light[0].specular = new Float32Array([1.0, 0.0, 0.0]);
	light[0].position = new Float32Array([0.0, 0.0, 0.0, 1.0]);
	light[1].ambient = new Float32Array([0.0, 0.0, 0.0]);
	light[1].diffused = new Float32Array([0.0, 1.0, 0.0]);
	light[1].specular = new Float32Array([0.0, 1.0, 0.0]);
	light[1].position = new Float32Array([0.0, 0.0, 0.0, 1.0]);
    light[2].ambient = new Float32Array([0.0, 0.0, 0.0]);
	light[2].diffused = new Float32Array([0.0, 0.0, 1.0]);
	light[2].specular = new Float32Array([0.0, 0.0, 1.0]);
	light[2].position = new Float32Array([0.0, 0.0, 0.0, 1.0]);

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

    let program = (pv_pfToggle === 0)
        ? shaderProgramObject_pv
        : shaderProgramObject_pf;

    let U = (pv_pfToggle === 0)
        ? pvUniforms
        : pfUniforms;

    gl.useProgram(program);

    //transformations
    //analogous to glLoadIdentity() in display for model view matrix
    var modelMatrix = mat4.create();
    var viewMatrix = mat4.create();
    var translationMatrix = mat4.create();

    mat4.translate(translationMatrix, translationMatrix, [0.0, 0.0, -3.0]);
    modelMatrix = translationMatrix;

    //send this matrix to the shader in uniform
    gl.uniformMatrix4fv(U.modelMatrixUniform, false, modelMatrix);
    gl.uniformMatrix4fv(U.viewMatrixUniform, false, viewMatrix);
    gl.uniformMatrix4fv(U.projectionMatrixUniform, false, perspectiveProjectionMatrix);

    //light movements
	var lightRadius = 10.0; 

	var rotationMatrixLight1 = mat4.create();
	var rotationMatrixLight2 = mat4.create();
	var rotationMatrixLight3 = mat4.create();

    mat4.identity(rotationMatrixLight1);
    mat4.rotateX(rotationMatrixLight1, rotationMatrixLight1, degToRad(hk_lightAngle0));
    var light1InitialPos = vec4.fromValues(0.0, 0.0, lightRadius, 1.0);
    var light1FinalPos = vec4.create();
    vec4.transformMat4(light1FinalPos, light1InitialPos, rotationMatrixLight1);
    light[0].position[0] = light1FinalPos[0];
	light[0].position[1] = light1FinalPos[1];
	light[0].position[2] = light1FinalPos[2];
	light[0].position[3] = 1.0; 

    mat4.identity(rotationMatrixLight2);
    mat4.rotateY(rotationMatrixLight2, rotationMatrixLight2, degToRad(hk_lightAngle1));
    var light2InitialPos = vec4.fromValues(0.0, 0.0, lightRadius, 1.0);
    var light2FinalPos = vec4.create();
    vec4.transformMat4(light2FinalPos, light2InitialPos, rotationMatrixLight2);
    light[1].position[0] = light2FinalPos[0];
	light[1].position[1] = light2FinalPos[1];
	light[1].position[2] = light2FinalPos[2];
	light[1].position[3] = 1.0; 

    mat4.identity(rotationMatrixLight3);
    mat4.rotateZ(rotationMatrixLight3, rotationMatrixLight3, degToRad(hk_lightAngle2));
    var light3InitialPos = vec4.fromValues(0.0, 0.0, lightRadius, 1.0);
    var light3FinalPos = vec4.create();
    vec4.transformMat4(light3FinalPos, light3InitialPos, rotationMatrixLight3);
    light[2].position[0] = light3FinalPos[0];
	light[2].position[1] = light3FinalPos[1];
	light[2].position[2] = light3FinalPos[2];
	light[2].position[3] = 1.0; 

    if (bLight == true) {
		gl.uniform3fv(U.laUniform[0], light[0].ambient);
		gl.uniform3fv(U.ldUniform[0], light[0].diffused);
		gl.uniform3fv(U.lsUniform[0], light[0].specular);
        gl.uniform3fv(U.laUniform[1], light[1].ambient);
		gl.uniform3fv(U.ldUniform[1], light[1].diffused);
		gl.uniform3fv(U.lsUniform[1], light[1].specular);
        gl.uniform3fv(U.laUniform[2], light[2].ambient);
		gl.uniform3fv(U.ldUniform[2], light[2].diffused);
		gl.uniform3fv(U.lsUniform[2], light[2].specular);
		gl.uniform3fv(U.kaUniform, materialAmbient);
		gl.uniform3fv(U.kdUniform, materialDiffused);
		gl.uniform3fv(U.ksUniform, materialSpecular);
		gl.uniform1f(U.materialShininessUniform, materialShininess);
		gl.uniform4fv(U.lightPositionUniform[0], light[0].position);
		gl.uniform4fv(U.lightPositionUniform[1], light[1].position);
		gl.uniform4fv(U.lightPositionUniform[2], light[2].position);
		gl.uniform1i(U.LKeyPressedUniform, 1);
	}
	else {
		gl.uniform1i(U.LKeyPressedUniform, 0);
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
    if (bLight)
	{
		//update red light position
		hk_lightAngle0 = hk_lightAngle0 + 1.0;
		if (hk_lightAngle0 >= 360.0) hk_lightAngle0 -= 360.0;

		//update green light position
		hk_lightAngle1 = hk_lightAngle1 + 1.0;
		if (hk_lightAngle1 >= 360.0) hk_lightAngle1 -= 360.0;

		//update blue light position
		hk_lightAngle2 = hk_lightAngle2 + 1.0;
		if (hk_lightAngle2 >= 360.0) hk_lightAngle2 -= 360.0;
	}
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