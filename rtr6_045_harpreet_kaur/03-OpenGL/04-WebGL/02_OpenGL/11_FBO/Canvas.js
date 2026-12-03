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
    AMC_ATTRIBUTE_NORMAL: 1,
	AMC_ATTRIBUTE_COLOR: 2,
	AMC_ATTRIBUTE_TEXCOORD: 3,
};
var shaderProgramObject_cube = null;
var shaderProgramObject_sphere = null;

//sphere
var vao_sphere = null;
var vbo_position_sphere  = null;
var vbo_element_sphere = null;
var vbo_normal_sphere = null;
var indexCount = 0;
var modelMatrixUniform_sphere = undefined;
var viewMatrixUniform_sphere = undefined;
var projectionMatrixUniform_sphere = undefined;

var perspectiveProjectionMatrix_sphere = undefined;

var bLight_sphere = false;

var laUniform_sphere =0; //uniform buffer object-UBO, array of uniform
var ldUniform_sphere =0;
var lsUniform_sphere =0;
var kaUniform_sphere = 0;
var kdUniform_sphere = 0;
var ksUniform_sphere = 0;
var materialShininessUniform_sphere = 0;
var lightPositionUniform_sphere =0;
var LKeyPressedUniform_sphere = 0;

var lightAmbient_sphere = new Float32Array([ 0.0, 0.0, 0.0 ]);
var lightDiffused_sphere = new Float32Array([ 1.0, 1.0, 1.0 ]);
var lightSpecular_sphere = new Float32Array([ 1.0, 1.0, 1.0 ]);
var lightPosition_sphere = new Float32Array([ 100.0, 100.0, 100.0, 1.0 ]);
var materialAmbient_sphere = new Float32Array([ 0.0, 0.0, 0.0 ]);
var materialDiffused_sphere = new Float32Array([ 0.5, 0.2, 0.7 ]);
var materialSpecular_sphere = new Float32Array([ 0.7, 0.7, 0.7 ]);
var materialShininess_sphere = 128.0;

//cube
var vao_cube = null;
var vbo_position_cube = null;
var vbo_texcoord_cube = null;
var mvpMatrixUniform_cube = undefined;

var perspectiveProjectionMatrix_cube = undefined;

var textureSamplerUniform = 0;

//Rotation angles
var angleCube = 0.0;

//fbo related global variables
let fbo_width = 512;
let fbo_height = 512;
let winWidth;
let winHeight;

var fbo = 0;
var rbo = 0; //render buffer object
var fbo_texture;
var fboResult = -1;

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
    window.addEventListener("resize", resize_cube, false);

    resize_cube();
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
			if (bLight_sphere == false)
			{
				bLight_sphere = true;
			}
			else {
				bLight_sphere = false;
			}
			break;
        case 'E':
        case 'e':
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
    shaderProgramObject_cube = gl.createProgram();
    gl.attachShader(shaderProgramObject_cube, vertexShaderObject);
    gl.attachShader(shaderProgramObject_cube, fragmentShaderObject);

    //pre link attribute binding
    gl.bindAttribLocation(shaderProgramObject_cube, MyAttributes.AMC_ATTRIBUTE_POSITION, "aPosition");
    gl.bindAttribLocation(shaderProgramObject_cube, MyAttributes.AMC_ATTRIBUTE_TEXCOORD, "aTexCoord");
    gl.linkProgram(shaderProgramObject_cube);
    if(gl.getProgramParameter(shaderProgramObject_cube, gl.LINK_STATUS) == false) {
        var error = gl.getProgramInfoLog(shaderProgramObject_cube);
        if(error.length > 0) {
            alert("Shader linking log =", error);
            uninitialize();
        }
    } else {
        console.log("Shader linking successfull\n");
    }

    //get the required uniform location from the shader
        mvpMatrixUniform_cube = gl.getUniformLocation(shaderProgramObject_cube, "uMVPMatrix");
        textureSamplerUniform = gl.getUniformLocation(shaderProgramObject_cube, "uTextureSampler");
    //provide vertex position, color, normal, texcoord...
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

    perspectiveProjectionMatrix_cube = mat4.create();

    //clear color
    gl.clearColor(1.0, 1.0, 1.0, 1.0);

    //create fbo and if successfull call initialize sphere
	if (createAndPrepareFBOForDrawing(fbo_width, fbo_height) == true)
	{
		console.log("FBO creation successfull!");
		fboResult = initializeSphere();
		if (fboResult != 0) {
			console.log("Initialize sphere failed!");
            uninitialize();
		}
		else {
			console.log("Initialize sphere successfull!");
		}
	} 
	else {
		console.log("createAndPrepareFBOForDrawing() failed!");
        uninitialize();
	}
}

function createAndPrepareFBOForDrawing(textureWidth, textureHeight)
{
    let maxRenderBufferSize = gl.getParameter(gl.MAX_RENDERBUFFER_SIZE);

    // check whether width/height are valid
    if (maxRenderBufferSize <= textureWidth || maxRenderBufferSize <= textureHeight) {
        console.error("FBO width/height exceed MAX_RENDERBUFFER_SIZE");
        return false;
    }

    // create framebuffer
    fbo = gl.createFramebuffer();
    gl.bindFramebuffer(gl.FRAMEBUFFER, fbo);

    // create depth renderbuffer
    rbo = gl.createRenderbuffer();
    gl.bindRenderbuffer(gl.RENDERBUFFER, rbo);

    gl.renderbufferStorage(
        gl.RENDERBUFFER,
        gl.DEPTH_COMPONENT16,
        textureWidth,
        textureHeight
    );

    // create texture for color attachment
    fbo_texture = gl.createTexture();
    gl.bindTexture(gl.TEXTURE_2D, fbo_texture);

    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_S, gl.CLAMP_TO_EDGE);
    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_T, gl.CLAMP_TO_EDGE);
    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MAG_FILTER, gl.LINEAR);
    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MIN_FILTER, gl.LINEAR);

    // create empty texture storage
    gl.texImage2D(
        gl.TEXTURE_2D,
        0,
        gl.RGB,
        textureWidth,
        textureHeight,
        0,
        gl.RGB,
        gl.UNSIGNED_SHORT_5_6_5,
        null
    );

    gl.generateMipmap(gl.TEXTURE_2D);

    // attach texture to framebuffer
    gl.framebufferTexture2D(
        gl.FRAMEBUFFER,
        gl.COLOR_ATTACHMENT0,
        gl.TEXTURE_2D,
        fbo_texture,
        0
    );

    // attach depth buffer
    gl.framebufferRenderbuffer(
        gl.FRAMEBUFFER,
        gl.DEPTH_ATTACHMENT,
        gl.RENDERBUFFER,
        rbo
    );

    // check framebuffer completeness
    if (gl.checkFramebufferStatus(gl.FRAMEBUFFER) !== gl.FRAMEBUFFER_COMPLETE) {
        console.error("FBO creation failed!");
        gl.bindFramebuffer(gl.FRAMEBUFFER, null);
        return false;
    }

    // unbind framebuffer
    gl.bindFramebuffer(gl.FRAMEBUFFER, null);

    return true;
}

function initializeSphere() {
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
		"mat3 normalMatrix = transpose(inverse(mat3(uViewMatrix * uModelMatrix)));\n"+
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
            uninitialize_sphere();
            return -1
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
		"vec3 normalisedLightDirection = normalize(out_lightDirection);\n"+
		"vec3 normalisedViewerVector = normalize(out_viewerVector);\n"+
		"vec3 ambientLight = uLa*uKa;\n"+
		"vec3 diffusedLight = uLd*uKd*max(dot(normalisedLightDirection, normalisedTransformedNormals), 0.0f);\n"+
		"vec3 reflectionVector = reflect(-normalisedLightDirection, normalisedTransformedNormals);\n"+
		"vec3 specularLight = uLs*uKs*pow(max(dot(reflectionVector, normalisedViewerVector), 0.0f), uMaterialShininess);\n"+
		"phong_ads_light = ambientLight+diffusedLight+specularLight;\n"+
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
            uninitialize_sphere();
            return -1
        }
    } else {
        console.log("Fragment shader compilation successfull\n");
    }

    // *******************************************
    //CREATE, ATTACH, LINKING SHADERS PROGRAM OBJECT
    // *******************************************
    shaderProgramObject_sphere = gl.createProgram();
    gl.attachShader(shaderProgramObject_sphere, vertexShaderObject);
    gl.attachShader(shaderProgramObject_sphere, fragmentShaderObject);

    //pre link attribute binding
    gl.bindAttribLocation(shaderProgramObject_sphere, MyAttributes.AMC_ATTRIBUTE_POSITION, "aPosition");
    gl.bindAttribLocation(shaderProgramObject_sphere, MyAttributes.AMC_ATTRIBUTE_NORMAL, "aNormal");
    gl.linkProgram(shaderProgramObject_sphere);
    if(gl.getProgramParameter(shaderProgramObject_sphere, gl.LINK_STATUS) == false) {
        var error = gl.getProgramInfoLog(shaderProgramObject_sphere);
        if(error.length > 0) {
            alert("Shader linking log =", error);
            uninitialize_sphere();
            return -1
        }
    } else {
        console.log("Shader linking successfull\n");
    }

    //get the required uniform location from the shader
    modelMatrixUniform_sphere = gl.getUniformLocation(shaderProgramObject_sphere, "uModelMatrix");
    viewMatrixUniform_sphere = gl.getUniformLocation(shaderProgramObject_sphere, "uViewMatrix");
	projectionMatrixUniform_sphere = gl.getUniformLocation(shaderProgramObject_sphere, "uProjectionMatrix");
	laUniform_sphere = gl.getUniformLocation(shaderProgramObject_sphere, "uLa");
	ldUniform_sphere = gl.getUniformLocation(shaderProgramObject_sphere, "uLd");
	lsUniform_sphere = gl.getUniformLocation(shaderProgramObject_sphere, "uLs");
	kaUniform_sphere = gl.getUniformLocation(shaderProgramObject_sphere, "uKa");
	kdUniform_sphere = gl.getUniformLocation(shaderProgramObject_sphere, "uKd");
	ksUniform_sphere = gl.getUniformLocation(shaderProgramObject_sphere, "uKs");
	lightPositionUniform_sphere = gl.getUniformLocation(shaderProgramObject_sphere, "uLightPosition");
	materialShininessUniform_sphere = gl.getUniformLocation(shaderProgramObject_sphere, "uMaterialShininess");
	LKeyPressedUniform_sphere = gl.getUniformLocation(shaderProgramObject_sphere, "uLKeyPress");
    
    //vertex array object for array of vertex attributes
    vao_sphere = gl.createVertexArray();
    gl.bindVertexArray(vao_sphere);
    //position
    vbo_position_sphere  = gl.createBuffer();
    gl.bindBuffer(gl.ARRAY_BUFFER, vbo_position_sphere );
    gl.bufferData(gl.ARRAY_BUFFER, sphere.positions, gl.STATIC_DRAW);
    gl.vertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_POSITION, 3, gl.FLOAT, false, 0, 0);
    gl.enableVertexAttribArray(MyAttributes.AMC_ATTRIBUTE_POSITION);
    gl.bindBuffer(gl.ARRAY_BUFFER, null);

    //normal 
    vbo_normal_sphere = gl.createBuffer();
    gl.bindBuffer(gl.ARRAY_BUFFER, vbo_normal_sphere);
    gl.bufferData(gl.ARRAY_BUFFER, sphere.normals, gl.STATIC_DRAW);
    gl.vertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_NORMAL, 3, gl.FLOAT, false, 0, 0);
    gl.enableVertexAttribArray(MyAttributes.AMC_ATTRIBUTE_NORMAL);
    gl.bindBuffer(gl.ARRAY_BUFFER, null);

    //element
    vbo_element_sphere  = gl.createBuffer();
    gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER, vbo_element_sphere );
    gl.bufferData(gl.ELEMENT_ARRAY_BUFFER, sphere.indices, gl.STATIC_DRAW);
    gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER, null);
    gl.bindVertexArray(null);

    indexCount = sphere.indices.length;

    //depth initialization
    gl.clearDepth(1.0);
    gl.enable(gl.DEPTH_TEST);
    gl.depthFunc(gl.LEQUAL);

    perspectiveProjectionMatrix_sphere = mat4.create();

    //clear color
    gl.clearColor(0.0, 0.0, 0.0, 1.0);

    return 0
}

function resize_cube() {
    //code
    if (bFullscreen == true) {
        canvas.width = window.innerWidth;
        canvas.height = window.innerHeight;
    } else {
        canvas.width = canvas_original_width;
        canvas.height = canvas_original_height;
    }
    winWidth = canvas.width;
	winHeight = canvas.height;

    gl.viewport(0, 0, canvas.width, canvas.height);
    //set perspective projection
    mat4.perspective(perspectiveProjectionMatrix_cube, 45.0, parseFloat(canvas.width)/parseFloat(canvas.height), 0.1, 100.0);
}

function resize_sphere() {

    gl.viewport(0, 0, fbo_width, fbo_height);

    mat4.perspective(
        perspectiveProjectionMatrix_sphere,
        45.0,
        fbo_width / fbo_height,
        0.1,
        100.0
    );
}

function degToRad(deg) {
    return (deg * Math.PI/180.0);
}

function display() {
    //code
    //Call sphere related code
	if (fboResult == 0) {
		display_sphere();
	}
	//call cube's resize to compensate sphere's resize
	resize_cube();

	//clear color again to compensate the effect of clearcolor of sphere
	gl.clearColor(1.0, 1.0, 1.0, 1.0);

    gl.clear(gl.COLOR_BUFFER_BIT | gl.DEPTH_BUFFER_BIT);

    //use shader program object
    gl.useProgram(shaderProgramObject_cube);

    //transformations
    //analogous to glLoadIdentity() in display for model view matrix
    var modelViewMatrix = mat4.create();
    var translationMatrix = mat4.create();
    var rotationMatrix = mat4.create();

    mat4.translate(translationMatrix, translationMatrix, [0.0, 0.0, -6.0]);
    mat4.rotateX(rotationMatrix, rotationMatrix, degToRad(angleCube));
    mat4.rotateY(rotationMatrix, rotationMatrix, degToRad(angleCube));
    mat4.rotateZ(rotationMatrix, rotationMatrix, degToRad(angleCube));
    mat4.multiply(modelViewMatrix, translationMatrix, rotationMatrix);
    var modelViewProjectionMatrix = mat4.create();

    mat4.multiply(modelViewProjectionMatrix, perspectiveProjectionMatrix_cube, modelViewMatrix);

    //send this matrix to the shader in uniform
    gl.uniformMatrix4fv(mvpMatrixUniform_cube, false, modelViewProjectionMatrix);
    
    //for texture
	gl.activeTexture(gl.TEXTURE0);
	gl.bindTexture(gl.TEXTURE_2D, fbo_texture);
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
    //unbind with vao_cube
    gl.bindVertexArray(null);
    //un-use shader program object
    gl.useProgram(null);

    update(); //for animation
    //double buffering
    requestAnimationFrame(display, canvas);
}

function display_sphere() {
    // do fbo related changes
	if (fbo) {
		gl.bindFramebuffer(gl.FRAMEBUFFER, fbo);
	}

	//call sphere's resize to compensate resize of cube's resize
	resize_sphere();

    //clear color again to compensate the effect of clearcolor of sphere
	gl.clearColor(0.0, 0.0, 0.0, 1.0);

    gl.clear(gl.COLOR_BUFFER_BIT | gl.DEPTH_BUFFER_BIT);

    //use shader program object
    gl.useProgram(shaderProgramObject_sphere);

    //transformations
    //analogous to glLoadIdentity() in display for model view matrix
    var modelMatrix = mat4.create();
    var viewMatrix = mat4.create();
    var translationMatrix = mat4.create();

    mat4.translate(translationMatrix, translationMatrix, [0.0, 0.0, -3.0]);
    modelMatrix = translationMatrix;

    //send this matrix to the shader in uniform
    gl.uniformMatrix4fv(modelMatrixUniform_sphere, false, modelMatrix);
    gl.uniformMatrix4fv(viewMatrixUniform_sphere, false, viewMatrix);
    gl.uniformMatrix4fv(projectionMatrixUniform_sphere, false, perspectiveProjectionMatrix_sphere);

    if (bLight_sphere == true) {
		gl.uniform3fv(laUniform_sphere, lightAmbient_sphere);
		gl.uniform3fv(ldUniform_sphere, lightDiffused_sphere);
		gl.uniform3fv(lsUniform_sphere, lightSpecular_sphere);
		gl.uniform3fv(kaUniform_sphere, materialAmbient_sphere);
		gl.uniform3fv(kdUniform_sphere, materialDiffused_sphere);
		gl.uniform3fv(ksUniform_sphere, materialSpecular_sphere);
		gl.uniform1f(materialShininessUniform_sphere, materialShininess_sphere);
		gl.uniform4fv(lightPositionUniform_sphere, lightPosition_sphere);
		gl.uniform1i(LKeyPressedUniform_sphere, 1);
	}
	else {
		gl.uniform1i(LKeyPressedUniform_sphere, 0);
	}

    //bind with vao
    gl.bindVertexArray(vao_sphere);
    //draw the vertex arrays
    gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER, vbo_element_sphere);
    gl.drawElements(
        gl.TRIANGLES,
        indexCount,
        gl.UNSIGNED_SHORT,
        0
    );
    //unbind with vao
    gl.bindVertexArray(null);
    //un-use shader program object
    gl.useProgram(null);

    if(fbo) {
        gl.bindFramebuffer(gl.FRAMEBUFFER, null);
    }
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

    if (fboResult == 0) {
		uninitialize_sphere();
	}

    if (rbo) {
		gl.deleteRenderbuffer(rbo);
		rbo = 0;
	}
	if (fbo) {
		gl.deleteFramebuffer(fbo);
		fbo = 0;
	}
	//clear textures
	if (fbo_texture) {
		gl.deleteTexture(fbo_texture);
		fbo_texture = 0;
	}
	//free vbo of color
	if (vbo_texcoord_cube) {
		gl.deleteBuffer(vbo_texcoord_cube);
		vbo_texcoord_cube = 0;
	}
    //free vbo_position_cube of position
	if (vbo_position_cube) {
		gl.deleteBuffer(vbo_position_cube);
		vbo_position_cube = 0;
	}
	//free vao_cube
	if (vao_cube) {
		gl.deleteVertexArray(vao_cube);
		vao_cube = 0;
	}
    // delete/detach shader objects and delete shader program object
	if (shaderProgramObject_cube) {
		gl.useProgram(shaderProgramObject_cube);
        var shaderObjects = gl.getAttachedShaders(shaderProgramObject_cube);
        for(let i = 0; i < shaderObjects.length; i++) {
            gl.detachShader(shaderProgramObject_cube, shaderObjects[i]);
            gl.deleteShader(shaderObjects[i]);
            shaderObjects[i] = null;
        }
        gl.useProgram(null);
		gl.deleteProgram(shaderProgramObject_cube);
		shaderProgramObject_cube = null;
	}
}

function uninitialize_sphere() {
    //free vbo of color
	if (vbo_normal_sphere) {
		gl.deleteBuffer(vbo_normal_sphere);
		vbo_normal_sphere = 0;
	}
    //free vbo_position_cube of position
	if (vbo_position_sphere) {
		gl.deleteBuffer(vbo_position_sphere);
		vbo_position_sphere = 0;
	}
	//free vao_cube
	if (vao_sphere) {
		gl.deleteVertexArray(vao_sphere);
		vao_sphere = 0;
	}
    // delete/detach shader objects and delete shader program object
	if (shaderProgramObject_sphere) {
		gl.useProgram(shaderProgramObject_sphere);
        var shaderObjects = gl.getAttachedShaders(shaderProgramObject_sphere);
        for(let i = 0; i < shaderObjects.length; i++) {
            gl.detachShader(shaderProgramObject_sphere, shaderObjects[i]);
            gl.deleteShader(shaderObjects[i]);
            shaderObjects[i] = null;
        }
        gl.useProgram(null);
		gl.deleteProgram(shaderProgramObject_sphere);
		shaderProgramObject_sphere = null;
	}
}