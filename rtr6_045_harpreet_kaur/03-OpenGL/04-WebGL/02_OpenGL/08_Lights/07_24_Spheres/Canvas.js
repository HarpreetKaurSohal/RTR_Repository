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
var vao = [];
var vbo_position  = [];
var vbo_element = [];
var vbo_normal = [];

var indexCount = 0;
var drawWireframe = false;

var perspectiveProjectionMatrix = undefined;

var pvUniforms ={}

var pfUniforms ={}

var pv_pfToggle = 0;
var bLight = false;

var light = {};

//MATERIALS
// Ambient colors
const materialAmbient = new Float32Array([
  0.0215, 0.1745, 0.0215, 1.0,
  0.135, 0.2225, 0.1575, 1.0,
  0.05375, 0.05, 0.06625, 1.0,
  0.25, 0.20725, 0.20725, 1.0,
  0.1745, 0.01175, 0.01175, 1.0,
  0.1, 0.18725, 0.1745, 1.0,
  0.329412, 0.223529, 0.027451, 1.0,
  0.2125, 0.1275, 0.054, 1.0,
  0.25, 0.25, 0.25, 1.0,
  0.19125, 0.0735, 0.0225, 1.0,
  0.24725, 0.1995, 0.0745, 1.0,
  0.19225, 0.19225, 0.19225, 1.0,
  0.0, 0.0, 0.0, 1.0,
  0.0, 0.1, 0.06, 1.0,
  0.0, 0.0, 0.0, 1.0,
  0.0, 0.0, 0.0, 1.0,
  0.0, 0.0, 0.0, 1.0,
  0.0, 0.0, 0.0, 1.0,
  0.02, 0.02, 0.02, 1.0,
  0.0, 0.05, 0.05, 1.0,
  0.0, 0.05, 0.0, 1.0,
  0.05, 0.0, 0.0, 1.0,
  0.05, 0.05, 0.05, 1.0,
  0.05, 0.05, 0.0, 1.0
]);

const materialDiffuse = new Float32Array([
  0.07568, 0.61424, 0.07568, 1.0,
  0.54, 0.89, 0.63, 1.0,
  0.18275, 0.17, 0.22525, 1.0,
  1.0, 0.829, 0.829, 1.0,
  0.61424, 0.04136, 0.04136, 1.0,
  0.396, 0.74151, 0.69102, 1.0,
  0.780392, 0.568627, 0.113725, 1.0,
  0.714, 0.4284, 0.18144, 1.0,
  0.4, 0.4, 0.4, 1.0,
  0.7038, 0.27048, 0.0828, 1.0,
  0.75164, 0.60648, 0.22648, 1.0,
  0.50754, 0.50754, 0.50754, 1.0,
  0.01, 0.01, 0.01, 1.0,
  0.0, 0.5098039, 0.5098039, 1.0,
  0.1, 0.35, 0.1, 1.0,
  0.5, 0.0, 0.0, 1.0,
  0.55, 0.55, 0.55, 1.0,
  0.5, 0.5, 0.0, 1.0,
  0.01, 0.01, 0.01, 1.0,
  0.4, 0.5, 0.5, 1.0,
  0.4, 0.5, 0.4, 1.0,
  0.5, 0.4, 0.4, 1.0,
  0.5, 0.5, 0.5, 1.0,
  0.5, 0.5, 0.4, 1.0
]);

const materialSpecular = new Float32Array([
  0.633, 0.727811, 0.633, 1.0,
  0.316228, 0.316228, 0.316228, 1.0,
  0.332741, 0.328634, 0.346435, 1.0,
  0.296648, 0.296648, 0.296648, 1.0,
  0.727811, 0.626959, 0.626959, 1.0,
  0.297254, 0.30829, 0.306678, 1.0,
  0.992157, 0.941176, 0.807843, 1.0,
  0.393548, 0.271906, 0.166721, 1.0,
  0.774597, 0.774597, 0.774597, 1.0,
  0.256777, 0.137622, 0.086014, 1.0,
  0.628281, 0.555802, 0.366065, 1.0,
  0.508273, 0.508273, 0.508273, 1.0,
  0.5, 0.5, 0.5, 1.0,
  0.5019608, 0.5019608, 0.5019608, 1.0,
  0.45, 0.55, 0.45, 1.0,
  0.7, 0.6, 0.6, 1.0,
  0.7, 0.7, 0.7, 1.0,
  0.6, 0.6, 0.5, 1.0,
  0.4, 0.4, 0.4, 1.0,
  0.04, 0.7, 0.7, 1.0,
  0.04, 0.7, 0.04, 1.0,
  0.7, 0.04, 0.04, 1.0,
  0.7, 0.7, 0.7, 1.0,
  0.7, 0.7, 0.04, 1.0
]);

const materialShininess = new Float32Array([
  76.8, 12.8, 38.4, 11.264, 76.8, 12.8,
  27.897, 25.6, 76.8, 12.8, 51.2, 51.2,
  32.0, 32.0, 32.0, 32.0, 32.0, 32.0,
  10.0, 10.0, 10.0, 10.0, 10.0, 10.0
]);

const sphereTranslations = new Float32Array([
  -1.0, 1.0, -6.0,   -1.0, 0.6, -6.0,   -1.0, 0.2, -6.0,
  -1.0, -0.2, -6.0,  -1.0, -0.6, -6.0,  -1.0, -1.0, -6.0,

  -0.33, 1.0, -6.0,  -0.33, 0.6, -6.0,  -0.33, 0.2, -6.0,
  -0.33, -0.2, -6.0, -0.33, -0.6, -6.0, -0.33, -1.0, -6.0,

  0.33, 1.0, -6.0,   0.33, 0.6, -6.0,   0.33, 0.2, -6.0,
  0.33, -0.2, -6.0,  0.33, -0.6, -6.0,  0.33, -1.0, -6.0,

  1.0, 1.0, -6.0,    1.0, 0.6, -6.0,    1.0, 0.2, -6.0,
  1.0, -0.2, -6.0,   1.0, -0.6, -6.0,   1.0, -1.0, -6.0
]);

var hk_angleForXRotation = 0.0;
var hk_angleForYRotation = 0.0;
var hk_angleForZRotation = 0.0;
var hk_keyPressed = -1;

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
        case 88:
		case 120:
			hk_keyPressed = 1;
			hk_angleForXRotation = 0.0;
			break;
		case 89:
		case 121:
			hk_keyPressed = 2;
			hk_angleForYRotation = 0.0;
			break;
		case 90:
		case 122:
			hk_keyPressed = 3;
			hk_angleForZRotation = 0.0;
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
		"mat3 normalMatrix = mat3(uViewMatrix*uModelMatrix);\n"+
		"vec3 transformedNormal = normalize(normalMatrix*aNormal);\n"+
		"vec3 viewerVector = normalize(-eyeCoordinates.xyz);\n"+
		"vec3 lightDirection;\n"+
		"vec3 ambientLight;\n"+
		"vec3 diffusedLight;\n"+
		"vec3 reflectionVector;\n"+
		"vec3 specularLight;\n"+
		"out_phong_ads_light = vec3(0.0f, 0.0f, 0.0f);\n"+
		"lightDirection = normalize(vec3(uLightPosition - eyeCoordinates));\n"+
		"ambientLight = uLa*uKa;\n"+
		"diffusedLight = uLd*uKd*max(dot(lightDirection, transformedNormal), 0.0f);\n"+
		"reflectionVector = reflect(-lightDirection, transformedNormal);\n"+
		"specularLight = uLs*uKs*pow(max(dot(reflectionVector, viewerVector), 0.0f), uMaterialShininess);\n"+
		"out_phong_ads_light = out_phong_ads_light + ambientLight + diffusedLight + specularLight;\n"+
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
		"uniform vec4 uLightPosition;\n"+
		"uniform int uLKeyPress;\n"+
		"out vec3 out_viewerVector;\n"+
		"out vec3 out_transformedNormal;\n"+
		"out vec3 out_lightDirection;\n"+
		"void main(void) {\n"+
		"gl_Position = uProjectionMatrix*uViewMatrix*uModelMatrix*aPosition;\n"+
		"if(uLKeyPress == 1)\n"+
		"{\n"+
		"vec4 eyeCoordinates = uViewMatrix*uModelMatrix*aPosition;\n"+
		"mat3 normalMatrix = mat3(uViewMatrix*uModelMatrix);\n"+
		"out_transformedNormal = normalMatrix*aNormal;\n"+
		"out_viewerVector = -eyeCoordinates.xyz;\n"+
		"out_lightDirection = vec3(uLightPosition - eyeCoordinates);\n"+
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
		"in vec3 out_lightDirection;\n"+
		"in vec3 out_transformedNormal;\n"+
		"in vec3 out_viewerVector;\n"+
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
		"if(uLKeyPress == 1)\n"+
		"{\n"+
		"vec3 normalisedTransformedNormals = normalize(out_transformedNormal);\n"+
		"vec3 normalisedViewerVector = normalize(out_viewerVector);\n"+
		"vec3 ambientLight;\n"+
		"vec3 diffusedLight;\n"+
		"vec3 reflectionVector;\n"+
		"vec3 specularLight;\n"+
		"vec3 normalisedLightDirection;\n"+
		"phong_ads_light = vec3(0.0f, 0.0f, 0.0f);\n"+
		"normalisedLightDirection = normalize(out_lightDirection);\n"+
		"ambientLight = uLa*uKa;\n"+
		"diffusedLight = uLd*uKd*max(dot(normalisedLightDirection, normalisedTransformedNormals), 0.0f);\n"+
		"reflectionVector = reflect(-normalisedLightDirection, normalisedTransformedNormals);\n"+
		"specularLight = uLs*uKs*pow(max(dot(reflectionVector, normalisedViewerVector), 0.0f), uMaterialShininess);\n"+
		"phong_ads_light = phong_ads_light + ambientLight + diffusedLight + specularLight;\n"+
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
	pvUniforms.laUniform = gl.getUniformLocation(shaderProgramObject_pv, "uLa");
	pvUniforms.ldUniform = gl.getUniformLocation(shaderProgramObject_pv, "uLd");
	pvUniforms.lsUniform = gl.getUniformLocation(shaderProgramObject_pv, "uLs");
	pvUniforms.kaUniform = gl.getUniformLocation(shaderProgramObject_pv, "uKa");
	pvUniforms.kdUniform = gl.getUniformLocation(shaderProgramObject_pv, "uKd");
	pvUniforms.ksUniform = gl.getUniformLocation(shaderProgramObject_pv, "uKs");
	pvUniforms.lightPositionUniform = gl.getUniformLocation(shaderProgramObject_pv, "uLightPosition");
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
	pfUniforms.laUniform = gl.getUniformLocation(shaderProgramObject_pf, "uLa");
	pfUniforms.ldUniform = gl.getUniformLocation(shaderProgramObject_pf, "uLd");
	pfUniforms.lsUniform = gl.getUniformLocation(shaderProgramObject_pf, "uLs");
	pfUniforms.kaUniform = gl.getUniformLocation(shaderProgramObject_pf, "uKa");
	pfUniforms.kdUniform = gl.getUniformLocation(shaderProgramObject_pf, "uKd");
	pfUniforms.ksUniform = gl.getUniformLocation(shaderProgramObject_pf, "uKs");
	pfUniforms.lightPositionUniform = gl.getUniformLocation(shaderProgramObject_pf, "uLightPosition");
	pfUniforms.materialShininessUniform = gl.getUniformLocation(shaderProgramObject_pf, "uMaterialShininess");
	pfUniforms.LKeyPressedUniform = gl.getUniformLocation(shaderProgramObject_pf, "uLKeyPress");

    //provide vertex position, color, normal, texcoord...
    //vertex array object for array of vertex attributes
    for (var i = 0; i < 24; i++) {
        vao[i] = gl.createVertexArray();
        gl.bindVertexArray(vao[i]);
        //position
        vbo_position[i]  = gl.createBuffer();
        gl.bindBuffer(gl.ARRAY_BUFFER, vbo_position[i] );
        gl.bufferData(gl.ARRAY_BUFFER, sphere.positions, gl.STATIC_DRAW);
        gl.vertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_POSITION, 3, gl.FLOAT, false, 0, 0);
        gl.enableVertexAttribArray(MyAttributes.AMC_ATTRIBUTE_POSITION);
        gl.bindBuffer(gl.ARRAY_BUFFER, null);

        //normal 
        vbo_normal[i] = gl.createBuffer();
        gl.bindBuffer(gl.ARRAY_BUFFER, vbo_normal[i]);
        gl.bufferData(gl.ARRAY_BUFFER, sphere.normals, gl.STATIC_DRAW);
        gl.vertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_NORMAL, 3, gl.FLOAT, false, 0, 0);
        gl.enableVertexAttribArray(MyAttributes.AMC_ATTRIBUTE_NORMAL);
        gl.bindBuffer(gl.ARRAY_BUFFER, null);

        //element
        vbo_element[i]  = gl.createBuffer();
        gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER, vbo_element[i] );
        gl.bufferData(gl.ELEMENT_ARRAY_BUFFER, drawWireframe ? lineIndices : sphere.indices, gl.STATIC_DRAW);
        gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER, null);
        gl.bindVertexArray(null);
    }

    indexCount = drawWireframe ? lineIndices.length : sphere.indices.length;

    //depth initialization
    gl.clearDepth(1.0);
    gl.enable(gl.DEPTH_TEST);
    gl.depthFunc(gl.LEQUAL);

    perspectiveProjectionMatrix = mat4.create();

    //initialization of two lights
	light.ambient = new Float32Array([0.0, 0.0, 0.0]);
	light.diffused = new Float32Array([1.0, 1.0, 1.0]);
	light.specular = new Float32Array([1.0, 1.0, 1.0]);
	light.position = new Float32Array([0.0, 0.0, 0.0, 1.0]);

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
    var rotationMatrixLight = mat4.create();

    //light movements
	var lightRadius = 10.0; 

    for (var i = 0; i < 24; i++) {
        mat4.identity(translationMatrix);
        mat4.identity(modelMatrix);

        mat4.translate(translationMatrix, translationMatrix, [
            sphereTranslations[i * 3 + 0],
            sphereTranslations[i * 3 + 1],
            sphereTranslations[i * 3 + 2]
        ]);
        modelMatrix = translationMatrix;
        mat4.scale(modelMatrix, modelMatrix, [0.2, 0.2, 0.2]);

        //send this matrix to the shader in uniform
        gl.uniformMatrix4fv(U.modelMatrixUniform, false, modelMatrix);
        gl.uniformMatrix4fv(U.viewMatrixUniform, false, viewMatrix);
        gl.uniformMatrix4fv(U.projectionMatrixUniform, false, perspectiveProjectionMatrix);

        mat4.identity(rotationMatrixLight);
        let lightInitialPos = vec4.create();
        let lightFinalPos   = vec4.create();
        vec4.set(lightInitialPos, 0.0, 0.0, 10.0, 1.0);

        if (hk_keyPressed === 1) {
            mat4.rotateX(rotationMatrixLight, rotationMatrixLight, degToRad(hk_angleForXRotation));
            vec4.set(lightInitialPos, 0.0, 0.0, lightRadius, 1.0);
        }
        else if (hk_keyPressed === 2) {
            mat4.rotateY(rotationMatrixLight, rotationMatrixLight, degToRad(hk_angleForYRotation));
            vec4.set(lightInitialPos, lightRadius, 0.0, 0.0, 1.0);
        }
        else if (hk_keyPressed === 3) {
            mat4.rotateZ(rotationMatrixLight, rotationMatrixLight, degToRad(hk_angleForZRotation));
            vec4.set(lightInitialPos, 0.0, lightRadius, 0.0, 1.0);
        }

        vec4.transformMat4(lightFinalPos, lightInitialPos, rotationMatrixLight);

        light.position[0] = lightFinalPos[0];
        light.position[1] = lightFinalPos[1];
        light.position[2] = lightFinalPos[2];
        light.position[3] = 1.0;

        if (bLight == true) {
            gl.uniform3fv(U.laUniform, light.ambient);
            gl.uniform3fv(U.ldUniform, light.diffused);
            gl.uniform3fv(U.lsUniform, light.specular);
            gl.uniform3fv(U.kaUniform, materialAmbient.subarray(i * 4, i * 4 + 3));
            gl.uniform3fv(U.kdUniform, materialDiffuse.subarray(i * 4, i * 4 + 3));
            gl.uniform3fv(U.ksUniform, materialSpecular.subarray(i * 4, i * 4 + 3));
            gl.uniform1f(U.materialShininessUniform, materialShininess[i]);
            gl.uniform4fv(U.lightPositionUniform, light.position);
            gl.uniform1i(U.LKeyPressedUniform, 1);
        }
        else {
            gl.uniform1i(U.LKeyPressedUniform, 0);
        }

        //bind with vao
        gl.bindVertexArray(vao[i]);
        //draw the vertex arrays
        gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER, vbo_element[i]);
        gl.drawElements(
            drawWireframe ? gl.LINES : gl.TRIANGLES,
            indexCount,
            gl.UNSIGNED_SHORT,
            0
        );
        //unbind with vao
        gl.bindVertexArray(null);
    }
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
		if (hk_keyPressed == 1)
			hk_angleForXRotation += 1.0;
		else if (hk_keyPressed == 2)
			hk_angleForYRotation += 1.0;
		else if (hk_keyPressed == 3)
			hk_angleForZRotation += 1.0;

		if (hk_angleForXRotation >= 360.0) hk_angleForXRotation -= 360.0;
		if (hk_angleForYRotation >= 360.0) hk_angleForYRotation -= 360.0;
		if (hk_angleForZRotation >= 360.0) hk_angleForZRotation -= 360.0;
	}
}

function uninitialize() {
    //code
    if(bFullscreen == true) {
        toggleFullscreen();
    }

    for (var i = 0; i < 24; i++) {
        //free vbo_element  of position
        if (vbo_element[i]) {
            gl.deleteBuffer(vbo_element[i] );
            vbo_element[i]  = 0;
        }
        //free vbo_normal  of position
        if (vbo_normal[i] ) {
            gl.deleteBuffer(vbo_normal[i] );
            vbo_normal[i]  = 0;
        }
        //free vbo_position  of position
        if (vbo_position[i] ) {
            gl.deleteBuffer(vbo_position[i] );
            vbo_position[i]  = 0;
        }
        //free vao
        if (vao[i]) {
            gl.deleteVertexArray(vao[i]);
            vao[i] = 0;
        }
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