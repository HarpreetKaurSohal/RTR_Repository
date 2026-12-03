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
};
var shaderProgramObject = null;
var vao = [];
var vbo_position  = [];
var vbo_element = [];

var indexCount = 0;
var drawWireframe = false;

var mvpMatrixUniform = undefined;
var sphereColorUniform = undefined;

var perspectiveProjectionMatrix = undefined;

//robotic arm related variables
let shoulder = 0;
let elbow = 0;
let wrist = 0;

function createSphere(radius, stacks, slices) {
  const positions = [];
  const indices = [];

  for (let i = 0; i <= stacks; i++) {
    const phi = i * Math.PI / stacks;
    for (let j = 0; j <= slices; j++) {
      const theta = j * 2 * Math.PI / slices;

      positions.push(
        radius * Math.sin(phi) * Math.cos(theta),
        radius * Math.cos(phi),
        radius * Math.sin(phi) * Math.sin(theta)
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
            if(drawWireframe)
                drawWireframe = false;
            else
                drawWireframe = true;
            break;
        case 'S':
			shoulder = (shoulder + 3) % 360;
			break;
		case 's':
			shoulder = (shoulder - 3) % 360;
			break;
		case 'E':
			elbow = (elbow + 3) % 360;
			break;
		case 'e':
			elbow = (elbow - 3) % 360;
			break;
		case 'W':
			wrist = (wrist + 3) % 360;
			break;
		case 'w':
			wrist = (wrist - 3) % 360;
			break;
        case 'Escape':
        case 'E':
        case 'e':
            uninitialize();
            window.close();
            break;
        default: break;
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
        "void main(void)\n"+
        "{\n"+
        "gl_Position = uMVPMatrix*aPosition;\n"+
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
        "uniform vec3 uSphereColor;"+
        "out vec4 FragColor;\n"+
        "void main(void) \n"+
        "{\n"+
        "FragColor = vec4(1.0, 1.0, 1.0, 1.0) * vec4(uSphereColor, 1.0);\n"+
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
    sphereColorUniform = gl.getUniformLocation(shaderProgramObject, "uSphereColor");
    //provide vertex position, color, normal, texcoord...
    //vertex array object for array of vertex attributes
    for (var i = 0; i < 3; i++) {
        vao[i] = gl.createVertexArray();
        gl.bindVertexArray(vao[i]);
        //position
        vbo_position[i]  = gl.createBuffer();
        gl.bindBuffer(gl.ARRAY_BUFFER, vbo_position[i] );
        gl.bufferData(gl.ARRAY_BUFFER, sphere.positions, gl.STATIC_DRAW);
        gl.vertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_POSITION, 3, gl.FLOAT, false, 0, 0);
        gl.enableVertexAttribArray(MyAttributes.AMC_ATTRIBUTE_POSITION);
        gl.bindBuffer(gl.ARRAY_BUFFER, null);

        //element
        vbo_element[i]  = gl.createBuffer();
        gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER, vbo_element[i] );
        gl.bufferData(gl.ELEMENT_ARRAY_BUFFER, drawWireframe ? lineIndices : sphere.indices, gl.STATIC_DRAW);

        gl.bindVertexArray(null);
    }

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

    //use shader program object
    gl.useProgram(shaderProgramObject);

    //transformations
    //analogous to glLoadIdentity() in display for model view matrix
    var modelViewMatrix = mat4.create();
    var commonTranslationMatrix = mat4.create();
    var translationMatrix = mat4.create();
    var shoulderMatrixStack = mat4.create();
    var elbowMatrixStack = mat4.create();
    var wristMatrixStack = mat4.create();
    var scaleMatrix = mat4.create();
    var shoulderRotationMatrix = mat4.create();
    var elbowRotationMatrix = mat4.create();
    var wristRotationMatrix = mat4.create();
    var shoulderMatrix = mat4.create();
    var elbowMatrix = mat4.create();
    var wristMatrix = mat4.create();

    //common translate
    mat4.translate(commonTranslationMatrix, commonTranslationMatrix, [0.0, 0.0, -15.0]);

    // common color
    gl.uniform3f(sphereColorUniform, 0.5, 0.35, 0.05);


    // SHOULDER
    mat4.rotateZ(shoulderRotationMatrix, shoulderRotationMatrix, shoulder * Math.PI / 180.0);
    mat4.translate(translationMatrix, translationMatrix, [1.0, 0.0, 0.0]);

    mat4.multiply(shoulderMatrixStack, shoulderRotationMatrix, translationMatrix);

    mat4.scale(scaleMatrix, scaleMatrix, [1.0, 0.4, 0.4]);

    mat4.multiply(modelViewMatrix, shoulderMatrixStack, scaleMatrix);
    mat4.multiply(modelViewMatrix, commonTranslationMatrix, modelViewMatrix);
    mat4.multiply(shoulderMatrix, perspectiveProjectionMatrix, modelViewMatrix);

    gl.uniformMatrix4fv(mvpMatrixUniform, false, shoulderMatrix);

    gl.bindVertexArray(vao[0]);
    gl.drawElements(gl.TRIANGLES, indexCount, gl.UNSIGNED_SHORT, 0);
    gl.bindVertexArray(null);


    // ELBOW
    mat4.rotateZ(elbowRotationMatrix, elbowRotationMatrix, elbow * Math.PI / 180.0);

    var temp1 = mat4.create();
    var temp2 = mat4.create();

    mat4.translate(temp1, temp1, [1.0, 0.0, 0.0]);
    mat4.multiply(elbowMatrixStack, shoulderMatrixStack, temp1);
    mat4.multiply(elbowMatrixStack, elbowMatrixStack, elbowRotationMatrix);

    mat4.translate(temp2, temp2, [0.8, 0.0, 0.0]);
    mat4.multiply(elbowMatrixStack, elbowMatrixStack, temp2);

    mat4.identity(scaleMatrix);
    mat4.scale(scaleMatrix, scaleMatrix, [0.8, 0.3, 0.3]);

    mat4.multiply(modelViewMatrix, elbowMatrixStack, scaleMatrix);
    mat4.multiply(modelViewMatrix, commonTranslationMatrix, modelViewMatrix);
    mat4.multiply(elbowMatrix, perspectiveProjectionMatrix, modelViewMatrix);

    gl.uniformMatrix4fv(mvpMatrixUniform, false, elbowMatrix);

    gl.bindVertexArray(vao[1]);
    gl.drawElements(gl.TRIANGLES, indexCount, gl.UNSIGNED_SHORT, 0);
    gl.bindVertexArray(null);


    // WRIST
    mat4.rotateZ(wristRotationMatrix, wristRotationMatrix, wrist * Math.PI / 180.0);

    var temp3 = mat4.create();
    var temp4 = mat4.create();

    mat4.translate(temp3, temp3, [0.8, 0.0, 0.0]);
    mat4.multiply(wristMatrixStack, elbowMatrixStack, temp3);
    mat4.multiply(wristMatrixStack, wristMatrixStack, wristRotationMatrix);

    mat4.translate(temp4, temp4, [0.6, 0.0, 0.0]);
    mat4.multiply(wristMatrixStack, wristMatrixStack, temp4);

    mat4.identity(scaleMatrix);
    mat4.scale(scaleMatrix, scaleMatrix, [0.6, 0.2, 0.2]);

    mat4.multiply(modelViewMatrix, wristMatrixStack, scaleMatrix);
    mat4.multiply(modelViewMatrix, commonTranslationMatrix, modelViewMatrix);
    mat4.multiply(wristMatrix, perspectiveProjectionMatrix, modelViewMatrix);

    gl.uniformMatrix4fv(mvpMatrixUniform, false, wristMatrix);

    gl.bindVertexArray(vao[2]);
    gl.drawElements(gl.TRIANGLES, indexCount, gl.UNSIGNED_SHORT, 0);
    gl.bindVertexArray(null);

    // un-use shader program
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

    for (var i = 0; i < 3; i++) {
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