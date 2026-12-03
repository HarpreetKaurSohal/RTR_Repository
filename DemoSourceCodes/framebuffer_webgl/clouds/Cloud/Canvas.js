var canvas = null;
var gl = null;
var bFullscreen = false;
var canvas_original_width;
var canvas_original_height;
var requestAnimationFrame =
    window.requestAnimationFrame ||
    window.mozRequestAnimationFrame ||
    window.oRequestAnimationFrame ||
    window.webkitRequestAnimationFrame ||
    window.msRequestAnimationFrame;

//webgl related variables
const MyAttributes = {
    AMC_ATTRIBUTE_POSITION: 0,
};
var cloud_shaderProgramObject = null;
var cloud_vao = null;
var cloud_vbo_position = null;

// uniform locations
var uni_uTime = -1;
var uni_uResolution = -1; 

function main() {
    canvas = document.getElementById("AMC");

    if (canvas == null) {
        console.log("Canvas element cannot be obtained. \n");
    } else {
        console.log("Canvas element successfully obtained. \n");
    }

    canvas_original_width = canvas.width;
    canvas_original_height = canvas.height;

    initialize();

    window.addEventListener("keydown", keydown, false);
    window.addEventListener("mousedown", mousedown, false);
    window.addEventListener("resize", resize, false);

    resize();
    display();
}

function keydown(event) {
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
}

function toggleFullscreen() {
    var fullscreen_element =
        document.fullscreenElement ||
        document.mozFullScreenElement ||
        document.webkitFullscreenElement ||
        document.msFullscreenElement ||
        null;

    if (fullscreen_element == null) {
        if (canvas.requestFullscreen) {
            canvas.requestFullscreen();
        } else if (canvas.mozRequestFullScreen) {
            canvas.mozRequestFullScreen();
        } else if (canvas.webkitRequestFullscreen) {
            canvas.webkitRequestFullscreen();
        } else if (canvas.msRequestFullscreen) {
            canvas.msRequestFullscreen();
        }
    } else {
        if (document.exitFullscreen) {
            document.exitFullscreen();
        } else if (document.mozExitFullScreen) {
            document.mozExitFullScreen();
        } else if (document.webkitExitFullscreen) {
            document.webkitExitFullscreen();
        } else if (document.msExitFullscreen) {
            document.msExitFullscreen();
        }
    }
}

function initialize() {
    gl = canvas.getContext("webgl2");
    if (gl == null) {
        console.log("webgl2 context cannot be obtained. \n");
    } else {
        console.log("webgl2 context successfully obtained. \n");
    }

    gl.viewportWidth = canvas.width;
    gl.viewportHeight = canvas.height;

    // VERTEX SHADER - cloud
    var cloud_vertexShaderObject = gl.createShader(gl.VERTEX_SHADER);
    var cloud_vertexShaderSourceCode = 
        "#version 300 es\n"+
        "layout(location = 0) in vec2 aPos;\n"+
        "out vec2 uv;\n"+
        "void main()\n"+
        "{\n"+
        "uv = 0.5 * (aPos + 1.0);\n"+
        "gl_Position = vec4(aPos, 0.0, 1.0);\n"+
        "}\n";

    gl.shaderSource(cloud_vertexShaderObject, cloud_vertexShaderSourceCode);
    gl.compileShader(cloud_vertexShaderObject);

    if(gl.getShaderParameter(cloud_vertexShaderObject, gl.COMPILE_STATUS) == false) {
        var error = gl.getShaderInfoLog(cloud_vertexShaderObject);
        if(error.length > 0) {
            alert("Cloud Vertex shader compilation log = " + error);
            uninitialize();
        }
    } else {
        console.log("Cloud Vertex shader compilation successfull\n");
    }

    // FRAGMENT SHADER - cloud
    var cloud_fragmentShaderObject = gl.createShader(gl.FRAGMENT_SHADER);
    var cloud_fragmentShaderSourceCode =
    "#version 300 es\n"+
    "precision highp float;\n"+
    "precision highp int;\n"+
    "precision highp sampler2D;\n"+
    "uniform float uTime;\n"+
    "uniform vec2 uResolution;\n"+

    "in vec2 uv;\n"+
    "out vec4 FragColor;\n"+

    "const float cloudscale = 1.1;\n"+
    "const float speed = 0.02;\n"+
    "const float clouddark = 0.5;\n"+
    "const float cloudlight = 0.3;\n"+
    "const float cloudcover = 0.03;\n"+
    "const float cloudalpha = 1.0;\n"+
    
    "const mat2 m = mat2(1.6, 1.2, -1.2, 1.6);\n"+

    "vec2 hash(vec2 p) {\n"+
        "p = vec2(dot(p, vec2(127.1, 311.7)), dot(p, vec2(269.5, 183.3)));\n"+
        "return -1.0 + 2.0 * fract(sin(p) * 43758.5453123);\n"+
    "}\n"+

    "float noise(in vec2 p) {\n"+
        "const float K1 = 0.366025404;\n"+
        "const float K2 = 0.211324865;\n"+
        "vec2 i = floor(p + (p.x + p.y) * K1);\n"+
        "vec2 a = p - i + (i.x + i.y) * K2;\n"+
        "vec2 o = (a.x > a.y) ? vec2(1.0, 0.0) : vec2(0.0, 1.0);\n"+
        "vec2 b = a - o + K2;\n"+
        "vec2 c = a - 1.0 + 2.0 * K2;\n"+
        "vec3 h = max(0.5 - vec3(dot(a, a), dot(b, b), dot(c, c)), 0.0);\n"+
        "vec3 n = h * h * h * h * vec3(dot(a, hash(i + 0.0)), dot(b, hash(i + o)), dot(c, hash(i + 1.0)));\n"+
        "return dot(n, vec3(70.0));\n"+
    "}\n"+

    "float fbm(vec2 n) {\n"+
        "float total = 0.0, amplitude = 0.1;\n"+
        "for (int i = 0; i < 7; i++) {\n"+
        "    total += noise(n) * amplitude;\n"+
        "    n = m * n;\n"+
        "    amplitude *= 0.4;\n"+
        "}\n"+
        "return total;\n"+
    "}\n"+
    
    "void main() {\n"+
        "vec2 p = uv;\n"+
        "vec2 res = uResolution;\n"+
        "vec2 uv_coord = p * vec2(res.x / res.y, 1.0);\n"+
        "float time = uTime * speed;\n"+
        "float q = fbm(uv_coord * cloudscale * 0.5);\n"+

        "float r = 0.0;\n"+
        "uv_coord *= cloudscale;\n"+
        "uv_coord -= q - time;\n"+
        "float weight = 0.8;\n"+
        "for (int i = 0; i < 8; i++) {\n"+
        "    r += abs(weight * noise(uv_coord));\n"+
        "    uv_coord = m * uv_coord + time;\n"+
        "    weight *= 0.7;\n"+
        "}\n"+

        "float f = 0.0;\n"+
        "uv_coord = p * vec2(res.x / res.y, 1.0);\n"+
        "uv_coord *= cloudscale;\n"+
        "uv_coord -= q - time;\n"+
        "weight = 0.7;\n"+
        "for (int i = 0; i < 8; i++) {\n"+
        "    f += weight * noise(uv_coord);\n"+
        "    uv_coord = m * uv_coord + time;\n"+
        "    weight *= 0.6;\n"+
        "}\n"+

        "f *= r + f;\n"+

        "float c = 0.0;\n"+
        "time = uTime * speed * 2.0;\n"+
        "uv_coord = p * vec2(res.x / res.y, 1.0);\n"+
        "uv_coord *= cloudscale * 2.0;\n"+
        "uv_coord -= q - time;\n"+
        "weight = 0.4;\n"+
        "for (int i = 0; i < 7; i++) {\n"+
        "    c += weight * noise(uv_coord);\n"+
        "    uv_coord = m * uv_coord + time;\n"+
        "    weight *= 0.6;\n"+
        "}\n"+

        "float c1 = 0.0;\n"+
        "time = uTime * speed * 3.0;\n"+
        "uv_coord = p * vec2(res.x / res.y, 1.0);\n"+
        "uv_coord *= cloudscale * 3.0;\n"+
        "uv_coord -= q - time;\n"+
        "weight = 0.4;\n"+
        "for (int i = 0; i < 7; i++) {\n"+
        "    c1 += abs(weight * noise(uv_coord));\n"+
        "    uv_coord = m * uv_coord + time;\n"+
        "    weight *= 0.6;\n"+
        "}\n"+

        "c += c1;\n"+

        "vec3 cloudcolour = vec3(1.0, 1.0, 0.9) * clamp((clouddark + cloudlight * c), 0.0, 1.0);\n"+
        "f = cloudcover + cloudalpha * f * r;\n"+
        "float cloudAlpha = clamp(f + c, 0.0, 1.0);\n"+
        
        "FragColor = vec4(cloudcolour, cloudAlpha);\n"+
    "}\n";

    gl.shaderSource(cloud_fragmentShaderObject, cloud_fragmentShaderSourceCode);
    gl.compileShader(cloud_fragmentShaderObject);

    if(gl.getShaderParameter(cloud_fragmentShaderObject, gl.COMPILE_STATUS) == false) {
        var error = gl.getShaderInfoLog(cloud_fragmentShaderObject);
        if(error.length > 0) {
            alert("Cloud Fragment shader compilation log = " + error);
            uninitialize();
        }
    } else {
        console.log("Cloud Fragment shader compilation successfull\n");
    }

    // CREATE, ATTACH, LINK SHADER PROGRAM
    cloud_shaderProgramObject = gl.createProgram();
    gl.attachShader(cloud_shaderProgramObject, cloud_vertexShaderObject);
    gl.attachShader(cloud_shaderProgramObject, cloud_fragmentShaderObject);

    gl.bindAttribLocation(cloud_shaderProgramObject, MyAttributes.AMC_ATTRIBUTE_POSITION, "aPos");
    gl.linkProgram(cloud_shaderProgramObject);
    
    if(gl.getProgramParameter(cloud_shaderProgramObject, gl.LINK_STATUS) == false) {
        var error = gl.getProgramInfoLog(cloud_shaderProgramObject);
        if(error.length > 0) {
            alert("Cloud Shader linking log = " + error);
            uninitialize();
        }
    } else {
        console.log("Cloud Shader linking successfull\n");
    }

    // Get uniform locations
    uni_uTime = gl.getUniformLocation(cloud_shaderProgramObject, "uTime");
    uni_uResolution = gl.getUniformLocation(cloud_shaderProgramObject, "uResolution");

    // Create quad vertices (fullscreen quad)
    var rectangle_position = new Float32Array([
        -1.0,  1.0,
        -1.0, -1.0,
         1.0, -1.0,
         1.0,  1.0,
    ]);

    // Create VAO and VBO
    cloud_vao = gl.createVertexArray();
    gl.bindVertexArray(cloud_vao);
    
    cloud_vbo_position = gl.createBuffer();
    gl.bindBuffer(gl.ARRAY_BUFFER, cloud_vbo_position);
    gl.bufferData(gl.ARRAY_BUFFER, rectangle_position, gl.STATIC_DRAW);
    gl.vertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_POSITION, 2, gl.FLOAT, false, 0, 0);
    gl.enableVertexAttribArray(MyAttributes.AMC_ATTRIBUTE_POSITION);
    gl.bindBuffer(gl.ARRAY_BUFFER, null);
    
    gl.bindVertexArray(null);

    gl.enable(gl.BLEND);
	gl.blendFunc(gl.SRC_ALPHA, gl.ONE_MINUS_SRC_ALPHA);

    // Clear color (black background)
    gl.clearColor(0.0, 0.0, 0.0, 1.0);
}

function resize() {
    if (bFullscreen == true) {
        canvas.width = window.innerWidth;
        canvas.height = window.innerHeight;
    } else {
        canvas.width = canvas_original_width;
        canvas.height = canvas_original_height;
    }

    gl.viewport(0, 0, canvas.width, canvas.height);
}

function display() {
    gl.clear(gl.COLOR_BUFFER_BIT);

    if (!window._startTime) window._startTime = performance.now();
    const t = (performance.now() - window._startTime) * 0.001; // seconds

    // Use cloud shader
    gl.useProgram(cloud_shaderProgramObject);
    
    // Set uniforms
    gl.uniform1f(uni_uTime, t);
    gl.uniform2f(uni_uResolution, canvas.width, canvas.height);

    // Draw fullscreen quad
    gl.bindVertexArray(cloud_vao);
    gl.drawArrays(gl.TRIANGLE_FAN, 0, 4);
    gl.bindVertexArray(null);

    gl.useProgram(null);

    update();
    requestAnimationFrame(display, canvas);
}

function update() {
    //code
}

function uninitialize() {
    if(bFullscreen == true) {
        toggleFullscreen();
    }

    if (cloud_vbo_position) {
        gl.deleteBuffer(cloud_vbo_position);
        cloud_vbo_position = null;
    }
    
    if (cloud_vao) {
        gl.deleteVertexArray(cloud_vao);
        cloud_vao = null;
    }

    if (cloud_shaderProgramObject) {
        gl.useProgram(cloud_shaderProgramObject);
        var shaderObjects = gl.getAttachedShaders(cloud_shaderProgramObject);
        for(let i = 0; i < shaderObjects.length; i++) {
            gl.detachShader(cloud_shaderProgramObject, shaderObjects[i]);
            gl.deleteShader(shaderObjects[i]);
            shaderObjects[i] = null;
        }
        gl.useProgram(null);
        gl.deleteProgram(cloud_shaderProgramObject);
        cloud_shaderProgramObject = null;
    }

    window.removeEventListener("keydown", keydown);
    window.removeEventListener("mousedown", mousedown);
    window.removeEventListener("resize", resize);
}