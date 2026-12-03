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

var vao_graph = null;
var vbo_graph = null;

var vao_axis = null;
var vbo_axis = null;

var vao_triangle = null;
var vbo_triangle = null;

var vao_square = null;
var vbo_square = null;

var vao_circle = null;
var vbo_circle = null;

var mvpMatrixUniform = undefined;
var colorUniform = undefined;

var perspectiveProjectionMatrix = undefined;

var toggleSwitch = 0;
 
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
        case 84:
        case 116:
            if(toggleSwitch < 4) {
                toggleSwitch++;
            } else toggleSwitch = 0;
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
        "uniform vec3 lineColor;"+
        "void main(void)\n"+
        "{\n"+
        "FragColor = vec4(lineColor,1.0);"+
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
    colorUniform = gl.getUniformLocation(shaderProgramObject, "lineColor");
    //provide vertex position, color, normal, texcoord...
    let gridVertices = new Float32Array(480);
    let index = 0;

    let spacing = 2.0 / 40.0;

    for (let i = -20; i <= 20; i++) {

        if (i === 0) continue; // skip axis

        let pos = i * spacing;

        // vertical line
        gridVertices[index++] = pos;
        gridVertices[index++] = -1.0;
        gridVertices[index++] = 0.0;

        gridVertices[index++] = pos;
        gridVertices[index++] = 1.0;
        gridVertices[index++] = 0.0;

        // horizontal line
        gridVertices[index++] = -1.0;
        gridVertices[index++] = pos;
        gridVertices[index++] = 0.0;

        gridVertices[index++] = 1.0;
        gridVertices[index++] = pos;
        gridVertices[index++] = 0.0;
    }

    const axisVertices = new Float32Array([
        0.0, -1.0, 0.0,
        0.0,  1.0, 0.0,
        -1.0,  0.0, 0.0,
        1.0,  0.0, 0.0
    ]);

    const triangleVertices = new Float32Array([
        -0.3, 0.0, 0.0,
        0.0, 0.3, 0.0,
        0.3, 0.0, 0.0
    ]);

    const squareVertices = new Float32Array([
        -0.15, -0.15, 0.0,
        -0.15,  0.15, 0.0,
        0.15,  0.15, 0.0,
        0.15, -0.15, 0.0
    ]);

    let circleVertices = new Float32Array(360 * 3);

    for (let i = 0; i < 360; i++) {

        let angle = i * Math.PI / 180.0;

        circleVertices[i * 3 + 0] = 0.15 * Math.cos(angle);
        circleVertices[i * 3 + 1] = 0.15 * Math.sin(angle);
        circleVertices[i * 3 + 2] = 0.0;
    }

    //vertex array object for array of vertex attributes
    //graph
    vao_graph = gl.createVertexArray();
    gl.bindVertexArray(vao_graph);
    //position
    vbo_graph = gl.createBuffer();
    gl.bindBuffer(gl.ARRAY_BUFFER, vbo_graph);
    gl.bufferData(gl.ARRAY_BUFFER, gridVertices, gl.STATIC_DRAW);
    gl.vertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_POSITION, 3, gl.FLOAT, false, 0, 0);
    gl.enableVertexAttribArray(MyAttributes.AMC_ATTRIBUTE_POSITION);
    gl.bindBuffer(gl.ARRAY_BUFFER, null);
    gl.bindVertexArray(null);

    //axis
    vao_axis = gl.createVertexArray();
    gl.bindVertexArray(vao_axis);
    //position
    vbo_axis = gl.createBuffer();
    gl.bindBuffer(gl.ARRAY_BUFFER, vbo_axis);
    gl.bufferData(gl.ARRAY_BUFFER, axisVertices, gl.STATIC_DRAW);
    gl.vertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_POSITION, 3, gl.FLOAT, false, 0, 0);
    gl.enableVertexAttribArray(MyAttributes.AMC_ATTRIBUTE_POSITION);
    gl.bindBuffer(gl.ARRAY_BUFFER, null);
    gl.bindVertexArray(null);

    //triangle
    vao_triangle = gl.createVertexArray();
    gl.bindVertexArray(vao_triangle);
    //position
    vbo_triangle = gl.createBuffer();
    gl.bindBuffer(gl.ARRAY_BUFFER, vbo_triangle);
    gl.bufferData(gl.ARRAY_BUFFER, triangleVertices, gl.STATIC_DRAW);
    gl.vertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_POSITION, 3, gl.FLOAT, false, 0, 0);
    gl.enableVertexAttribArray(MyAttributes.AMC_ATTRIBUTE_POSITION);
    gl.bindBuffer(gl.ARRAY_BUFFER, null);
    gl.bindVertexArray(null);

    //square
    vao_square = gl.createVertexArray();
    gl.bindVertexArray(vao_square);
    //position
    vbo_square = gl.createBuffer();
    gl.bindBuffer(gl.ARRAY_BUFFER, vbo_square);
    gl.bufferData(gl.ARRAY_BUFFER, squareVertices, gl.STATIC_DRAW);
    gl.vertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_POSITION, 3, gl.FLOAT, false, 0, 0);
    gl.enableVertexAttribArray(MyAttributes.AMC_ATTRIBUTE_POSITION);
    gl.bindBuffer(gl.ARRAY_BUFFER, null);
    gl.bindVertexArray(null);

    //circle
    vao_circle = gl.createVertexArray();
    gl.bindVertexArray(vao_circle);
    //position
    vbo_circle = gl.createBuffer();
    gl.bindBuffer(gl.ARRAY_BUFFER, vbo_circle);
    gl.bufferData(gl.ARRAY_BUFFER, circleVertices, gl.STATIC_DRAW);
    gl.vertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_POSITION, 3, gl.FLOAT, false, 0, 0);
    gl.enableVertexAttribArray(MyAttributes.AMC_ATTRIBUTE_POSITION);
    gl.bindBuffer(gl.ARRAY_BUFFER, null);
    gl.bindVertexArray(null);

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
    
    if(toggleSwitch > 0)
    {
        gl.uniform3f(colorUniform, 0.0, 0.0, 0.7);

        //bind with vao_graph
        gl.bindVertexArray(vao_graph);
        //draw the vertex arrays
        gl.drawArrays(gl.LINES, 0, 160);
        //unbind with vao_graph
        gl.bindVertexArray(vao_axis);

        //horizontal
        gl.uniform3f(colorUniform, 0.0, 1.0, 0.0);
        gl.drawArrays(gl.LINES, 0, 2);

        //vertical
        gl.uniform3f(colorUniform, 1.0, 0.0, 0.0);
        gl.drawArrays(gl.LINES, 2, 2);

        gl.bindVertexArray(null);
        gl.bindVertexArray(null);
    }

    if (toggleSwitch > 1) {
        gl.uniform3f(colorUniform, 1.0, 1.0, 0.0);

        //bind with vao_graph
        gl.bindVertexArray(vao_triangle);
        //draw the vertex arrays
        gl.drawArrays(gl.LINE_LOOP, 0, 3);
        //unbind with vao_graph
        gl.bindVertexArray(null);
    }

    if (toggleSwitch > 2) {
        gl.uniform3f(colorUniform, 1.0, 1.0, 0.0);

        //bind with vao_graph
        gl.bindVertexArray(vao_square);
        //draw the vertex arrays
        gl.drawArrays(gl.LINE_LOOP, 0, 4);
        //unbind with vao_graph
        gl.bindVertexArray(null);
    }

    if (toggleSwitch > 3) {
        gl.uniform3f(colorUniform, 1.0, 1.0, 0.0);

        //bind with vao_graph
        gl.bindVertexArray(vao_circle);
        //draw the vertex arrays
        gl.drawArrays(gl.LINE_LOOP, 0, 360);
        //unbind with vao_graph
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
}

function uninitialize() {
    //code
    if(bFullscreen == true) {
        toggleFullscreen();
    }

    //free vbo_circle of position
	if (vbo_circle) {
		gl.deleteBuffer(vbo_circle);
		vbo_circle = 0;
	}
	//free vao_circle
	if (vao_circle) {
		gl.deleteVertexArray(vao_circle);
		vao_circle = 0;
	}

    //free vbo_square of position
	if (vbo_square) {
		gl.deleteBuffer(vbo_square);
		vbo_square = 0;
	}
	//free vao_square
	if (vao_square) {
		gl.deleteVertexArray(vao_square);
		vao_square = 0;
	}

    //free vbo_triangle of position
	if (vbo_triangle) {
		gl.deleteBuffer(vbo_triangle);
		vbo_triangle = 0;
	}
	//free vao_triangle
	if (vao_triangle) {
		gl.deleteVertexArray(vao_triangle);
		vao_triangle = 0;
	}

    //free vbo_axis of position
	if (vbo_axis) {
		gl.deleteBuffer(vbo_axis);
		vbo_axis = 0;
	}
	//free vao_axis
	if (vao_axis) {
		gl.deleteVertexArray(vao_axis);
		vao_axis = 0;
	}

    //free vbo_graph of position
	if (vbo_graph) {
		gl.deleteBuffer(vbo_graph);
		vbo_graph = 0;
	}
	//free vao_graph
	if (vao_graph) {
		gl.deleteVertexArray(vao_graph);
		vao_graph = 0;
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