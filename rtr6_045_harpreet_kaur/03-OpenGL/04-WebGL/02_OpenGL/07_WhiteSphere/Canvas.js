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
var vao = null;
var vbo_position  = null;
var vbo_element = null;
var indexCount = 0;
var drawWireframe = false;
var mvpMatrixUniform = undefined;
var perspectiveProjectionMatrix = undefined;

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
            if(drawWireframe)
                drawWireframe = false;
            else
                drawWireframe = true;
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
        "out vec4 FragColor;\n"+
        "void main(void) \n"+
        "{\n"+
        "FragColor = vec4(1.0f, 1.0f, 1.0f, 1.0f);\n"+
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

    //use shader program object
    gl.useProgram(shaderProgramObject);

    //transformations
    //analogous to glLoadIdentity() in display for model view matrix
    var modelViewMatrix = mat4.create();
    var translationMatrix = mat4.create();

    mat4.translate(translationMatrix, translationMatrix, [0.0, 0.0, -3.0]);
    modelViewMatrix = translationMatrix;
    var modelViewProjectionMatrix = mat4.create();

    mat4.multiply(modelViewProjectionMatrix, perspectiveProjectionMatrix, modelViewMatrix);

    //send this matrix to the shader in uniform
    gl.uniformMatrix4fv(mvpMatrixUniform, false, modelViewProjectionMatrix);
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