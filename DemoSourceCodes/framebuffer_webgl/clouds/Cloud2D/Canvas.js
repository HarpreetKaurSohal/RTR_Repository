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

//shader related variables
var skyCubemap = 0;
var captureFBO = 0;
var captureRBO = 0;

//webgl related variables
const MyAttributes = {
    AMC_ATTRIBUTE_POSITION: 0,
};
var cloud_shaderProgramObject = null;
var grey_shaderProgramObject = null;
var cube_shaderProgramObject = null;

var cloud_vao = null;
var cloud_vbo_position = null;
var cube_vao = null;
var cube_vbo_position = null;

var perspectiveProjectionMatrix = undefined;

// uniform locations
var uni_uTime = -1;
var uni_uResolution = -1; 
var uni_cubemap = -1; 
var uni_vp = -1; 

const CUBEMAP_SIZE = 1024;
 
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
    //cloud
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

    //using these three variables for error checking
    if(gl.getShaderParameter(cloud_vertexShaderObject, gl.COMPILE_STATUS) == false) {
        var error = gl.getShaderInfoLog(cloud_vertexShaderObject);
        if(error.length > 0) {
            alert("Cloud Vertex shader compilation log =", error);
            uninitialize();
        }
    } else {
        console.log("Cloud Vertex shader compilation successfull\n");
    }

    //grey shader
    var grey_vertexShaderObject = gl.createShader(gl.VERTEX_SHADER);
    var grey_vertexShaderSourceCode = 
        "#version 300 es\n"+
        "layout(location = 0) in vec2 aPos;\n"+
		"void main()\n"+
		"{\n"+
		"gl_Position = vec4(aPos, 0.0, 1.0);\n"+
		"}\n";

    gl.shaderSource(grey_vertexShaderObject, grey_vertexShaderSourceCode);

    gl.compileShader(grey_vertexShaderObject);

    //using these three variables for error checking
    if(gl.getShaderParameter(grey_vertexShaderObject, gl.COMPILE_STATUS) == false) {
        var error = gl.getShaderInfoLog(grey_vertexShaderObject);
        if(error.length > 0) {
            alert("Grey Vertex shader compilation log =", error);
            uninitialize();
        }
    } else {
        console.log("Grey Vertex shader compilation successfull\n");
    }

    //cube
    var cube_vertexShaderObject = gl.createShader(gl.VERTEX_SHADER);
    var cube_vertexShaderSourceCode = 
        "#version 300 es\n"+
        "layout(location = 0) in vec3 aPos;\n"+
		"out vec3 vDir;\n"+
		"uniform mat4 vp;\n"+
		"void main()\n"+
		"{\n"+
		"vDir = aPos;\n"+
		"vec4 pos = vp * vec4(aPos,1.0);\n"+
		"gl_Position = pos.xyww;\n"+
		"}\n";

    gl.shaderSource(cube_vertexShaderObject, cube_vertexShaderSourceCode);

    gl.compileShader(cube_vertexShaderObject);

    //using these three variables for error checking
    if(gl.getShaderParameter(cube_vertexShaderObject, gl.COMPILE_STATUS) == false) {
        var error = gl.getShaderInfoLog(cube_vertexShaderObject);
        if(error.length > 0) {
            alert("Cube Vertex shader compilation log =", error);
            uninitialize();
        }
    } else {
        console.log("Cube Vertex shader compilation successfull\n");
    }

    // *******************************************
    //FRAGMENT SHADER
    // *******************************************
    //cloud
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
		"const float speed = 0.03;\n"+
		"const float clouddark = 0.5;\n"+
		"const float cloudlight = 0.3;\n"+
		//toggle these two for cloud density adjustment
		"const float cloudcover = 0.3;\n"+ //0.2-0.3
		"const float cloudalpha = 1.0;\n"+ //increase for cloud density 4-12
		//for clear blue sky
		"const float skytint = 0.5;\n"+
		"const vec3 skycolour1 = vec3(0.2, 0.4, 0.6);\n"+ 
		"const vec3 skycolour2 = vec3(0.4, 0.7, 1.0);\n"+

		//for dark rainy clouds
		// "const float skytint = 0.3;\n"+ 
		// "const vec3 skycolour1 = vec3(0.5, 0.5, 0.5);\n"+ 
		// "const vec3 skycolour2 = vec3(0.6, 0.6, 0.6);\n"+
        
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
    
    		
			//for light clear sky
    		"vec3 skycolour = mix(skycolour2, skycolour1, p.y);\n"+
			"vec3 cloudcolour = vec3(1.1, 1.1, 0.9) * clamp((clouddark + cloudlight * c), 0.0, 1.0);\n"+
			"f = cloudcover + cloudalpha * f * r;\n"+

			//for dark sky 
			// "vec3 skycolour = mix(skycolour2, skycolour1, p.y);\n"+
			// // Make dense clouds darker, lighter at edges
			// "float cloudDensity = clamp(f + c, 0.0, 1.0);\n"+
			// // Higher density = darker
			// "float darkFactor = cloudDensity; \n"+
			// // Lower density = lighter (fade to sky)
			// "float lightFactor = 1.0 - cloudDensity * 0.7;\n"+
			// "vec3 cloudcolour = vec3(0.3, 0.35, 0.4) * darkFactor + vec3(0.6, 0.65, 0.7) * lightFactor;\n"+    
    		// "f = cloudcover + cloudalpha * f * r;\n"+

			"vec3 result = mix(skycolour, clamp(skytint * skycolour + cloudcolour, 0.0, 1.0), clamp(f + c, 0.0, 1.0));\n"+
			"FragColor = vec4(result, 1.0);\n"+
		"}\n";

    gl.shaderSource(cloud_fragmentShaderObject, cloud_fragmentShaderSourceCode);

    gl.compileShader(cloud_fragmentShaderObject);

    //using these three variables for error checking
    if(gl.getShaderParameter(cloud_fragmentShaderObject, gl.COMPILE_STATUS) == false) {
        var error = gl.getShaderInfoLog(cloud_fragmentShaderObject);
        if(error.length > 0) {
            alert("Cloud Fragment shader compilation log =", error);
            uninitialize();
        }
    } else {
        console.log("Cloud Fragment shader compilation successfull\n");
    }

    //grey
    var grey_fragmentShaderObject = gl.createShader(gl.FRAGMENT_SHADER);
    var grey_fragmentShaderSourceCode =
        "#version 300 es\n"+
        "precision highp float;\n"+
        "precision highp int;\n"+
        "precision highp sampler2D;\n"+
        "out vec4 FragColor;\n"+
		"void main(){\n"+
		"FragColor = vec4(0.5, 0.5, 0.5, 1.0);\n"+  // plain grey color
		"}\n";

    gl.shaderSource(grey_fragmentShaderObject, grey_fragmentShaderSourceCode);

    gl.compileShader(grey_fragmentShaderObject);

    //using these three variables for error checking
    if(gl.getShaderParameter(grey_fragmentShaderObject, gl.COMPILE_STATUS) == false) {
        var error = gl.getShaderInfoLog(grey_fragmentShaderObject);
        if(error.length > 0) {
            alert("Grey Fragment shader compilation log =", error);
            uninitialize();
        }
    } else {
        console.log("Grey Fragment shader compilation successfull\n");
    }

     //cube
    var cube_fragmentShaderObject = gl.createShader(gl.FRAGMENT_SHADER);
    var cube_fragmentShaderSourceCode =
        "#version 300 es\n"+
        "precision highp float;\n"+
        "precision highp int;\n"+
        "precision highp sampler2D;\n"+
        "in vec3 vDir;\n"+
        "out vec4 FragColor;\n"+
        "uniform samplerCube sky;\n"+
        "void main(){\n"+
        "FragColor=texture(sky,vDir);\n"+
        "}\n";

    gl.shaderSource(cube_fragmentShaderObject, cube_fragmentShaderSourceCode);

    gl.compileShader(cube_fragmentShaderObject);

    //using these three variables for error checking
    if(gl.getShaderParameter(cube_fragmentShaderObject, gl.COMPILE_STATUS) == false) {
        var error = gl.getShaderInfoLog(cube_fragmentShaderObject);
        if(error.length > 0) {
            alert("Cube Fragment shader compilation log =", error);
            uninitialize();
        }
    } else {
        console.log("Cube Fragment shader compilation successfull\n");
    }

    // *******************************************
    //CREATE, ATTACH, LINKING SHADERS PROGRAM OBJECT
    // *******************************************
    //cloud
    cloud_shaderProgramObject = gl.createProgram();
    gl.attachShader(cloud_shaderProgramObject, cloud_vertexShaderObject);
    gl.attachShader(cloud_shaderProgramObject, cloud_fragmentShaderObject);

    //pre link attribute binding
    gl.bindAttribLocation(cloud_shaderProgramObject, MyAttributes.AMC_ATTRIBUTE_POSITION, "aPos");
    gl.linkProgram(cloud_shaderProgramObject);
    if(gl.getProgramParameter(cloud_shaderProgramObject, gl.LINK_STATUS) == false) {
        var error = gl.getProgramInfoLog(cloud_shaderProgramObject);
        if(error.length > 0) {
            alert("Cloud Shader linking log =", error);
            uninitialize();
        }
    } else {
        console.log("Cloud Shader linking successfull\n");
    }

    //grey
    grey_shaderProgramObject = gl.createProgram();
    gl.attachShader(grey_shaderProgramObject, grey_vertexShaderObject);
    gl.attachShader(grey_shaderProgramObject, grey_fragmentShaderObject);

    //pre link attribute binding
    gl.bindAttribLocation(grey_shaderProgramObject, MyAttributes.AMC_ATTRIBUTE_POSITION, "aPos");
    gl.linkProgram(grey_shaderProgramObject);
    if(gl.getProgramParameter(grey_shaderProgramObject, gl.LINK_STATUS) == false) {
        var error = gl.getProgramInfoLog(grey_shaderProgramObject);
        if(error.length > 0) {
            alert("GreyShader linking log =", error);
            uninitialize();
        }
    } else {
        console.log("GreyShader linking successfull\n");
    }

    //cube
    cube_shaderProgramObject = gl.createProgram();
    gl.attachShader(cube_shaderProgramObject, cube_vertexShaderObject);
    gl.attachShader(cube_shaderProgramObject, cube_fragmentShaderObject);

    //pre link attribute binding
    gl.bindAttribLocation(cube_shaderProgramObject, MyAttributes.AMC_ATTRIBUTE_POSITION, "aPos");
    gl.linkProgram(cube_shaderProgramObject);
    if(gl.getProgramParameter(cube_shaderProgramObject, gl.LINK_STATUS) == false) {
        var error = gl.getProgramInfoLog(cube_shaderProgramObject);
        if(error.length > 0) {
            alert("CubeShader linking log =", error);
            uninitialize();
        }
    } else {
        console.log("CubeShader linking successfull\n");
    }

    //get the required uniform location from the shader
    uni_uTime = gl.getUniformLocation(cloud_shaderProgramObject, "uTime");
    uni_uResolution = gl.getUniformLocation(cloud_shaderProgramObject, "uResolution");
    uni_cubemap = gl.getUniformLocation(cube_shaderProgramObject, "sky");
    uni_vp = gl.getUniformLocation(cube_shaderProgramObject, "vp");
    //provide vertex position, color, normal, texcoord...
    var rectangle_position =new Float32Array([
		-1.0, 1.0, 0.0,
		-1.0, -1.0, 0.0,
		1.0, -1.0, 0.0,
		1.0, 1.0, 0.0,
    ]);

    var cubeVertices =new Float32Array([
		// Front face (z = -1, facing inward means we reverse winding)
		-1,-1,-1,  -1, 1,-1,  1, 1,-1,  1, 1,-1,  1,-1,-1,  -1,-1,-1,
		// Back face (z = 1)
		-1,-1, 1,   1,-1, 1,   1, 1, 1,  1, 1, 1,  -1, 1, 1,  -1,-1, 1,
		// Left face (x = -1)
		-1,-1,-1,  -1,-1, 1,  -1, 1, 1, -1, 1, 1,  -1, 1,-1,  -1,-1,-1,
		// Right face (x = 1)
		 1,-1,-1,   1, 1,-1,   1, 1, 1,  1, 1, 1,   1,-1, 1,   1,-1,-1,
		// Bottom face (y = -1)
		-1,-1,-1,   1,-1,-1,   1,-1, 1,  1,-1, 1,  -1,-1, 1,  -1,-1,-1,
		// Top face (y = 1) - this is the sky
		-1, 1,-1,  -1, 1, 1,   1, 1, 1,  1, 1, 1,   1, 1,-1,  -1, 1,-1
    ]);
    //vertex array object for array of vertex attributes
    cloud_vao = gl.createVertexArray();
    gl.bindVertexArray(cloud_vao);
    //position
    cloud_vbo_position = gl.createBuffer();
    gl.bindBuffer(gl.ARRAY_BUFFER, cloud_vbo_position);
    gl.bufferData(gl.ARRAY_BUFFER, rectangle_position, gl.STATIC_DRAW);
    gl.vertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_POSITION, 3, gl.FLOAT, false, 0, 0);
    gl.enableVertexAttribArray(MyAttributes.AMC_ATTRIBUTE_POSITION);
    gl.bindBuffer(gl.ARRAY_BUFFER, null);
    gl.bindVertexArray(null);

    //cubemap
    cube_vao = gl.createVertexArray();
    gl.bindVertexArray(cube_vao);
    //position
    cube_vbo_position = gl.createBuffer();
    gl.bindBuffer(gl.ARRAY_BUFFER, cube_vbo_position);
    gl.bufferData(gl.ARRAY_BUFFER, cubeVertices, gl.STATIC_DRAW);
    gl.vertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_POSITION, 3, gl.FLOAT, false, 0, 0);
    gl.enableVertexAttribArray(MyAttributes.AMC_ATTRIBUTE_POSITION);
    gl.bindBuffer(gl.ARRAY_BUFFER, null);
    gl.bindVertexArray(null);

    // texture
    gl.getExtension('EXT_color_buffer_float');
    gl.getExtension('OES_texture_float_linear');

    skyCubemap = gl.createTexture();
    gl.bindTexture(gl.TEXTURE_CUBE_MAP, skyCubemap);

    for (let i = 0; i < 6; i++) {
        gl.texImage2D(
            gl.TEXTURE_CUBE_MAP_POSITIVE_X + i,
            0,
            gl.RGBA16F,              // internal format
            CUBEMAP_SIZE,
            CUBEMAP_SIZE,
            0,
            gl.RGBA,                 // format
            gl.FLOAT,                // type
            null
        );
    }

    gl.texParameteri(gl.TEXTURE_CUBE_MAP, gl.TEXTURE_MIN_FILTER, gl.LINEAR);
    gl.texParameteri(gl.TEXTURE_CUBE_MAP, gl.TEXTURE_MAG_FILTER, gl.LINEAR);
    gl.texParameteri(gl.TEXTURE_CUBE_MAP, gl.TEXTURE_WRAP_S, gl.CLAMP_TO_EDGE);
    gl.texParameteri(gl.TEXTURE_CUBE_MAP, gl.TEXTURE_WRAP_T, gl.CLAMP_TO_EDGE);
    gl.texParameteri(gl.TEXTURE_CUBE_MAP, gl.TEXTURE_WRAP_R, gl.CLAMP_TO_EDGE);

    gl.bindTexture(gl.TEXTURE_CUBE_MAP, null);

    //fbo
    captureFBO = gl.createFramebuffer();
    captureRBO = gl.createRenderbuffer();

    gl.bindFramebuffer(gl.FRAMEBUFFER, captureFBO);
    gl.bindRenderbuffer(gl.RENDERBUFFER, captureRBO);
    gl.renderbufferStorage(
        gl.RENDERBUFFER,
        gl.DEPTH_COMPONENT16,
        CUBEMAP_SIZE,
        CUBEMAP_SIZE
    );
    gl.framebufferRenderbuffer(
        gl.FRAMEBUFFER,
        gl.DEPTH_ATTACHMENT,
        gl.RENDERBUFFER,
        captureRBO
    );

    const status = gl.checkFramebufferStatus(gl.FRAMEBUFFER);
    if (status !== gl.FRAMEBUFFER_COMPLETE) {
        console.error("Cubemap FBO incomplete:", status.toString(16));
    }

    gl.bindFramebuffer(gl.FRAMEBUFFER, null);

    // Enable depth test for cubemap rendering
	gl.enable(gl.DEPTH_TEST);
	gl.depthFunc(gl.LEQUAL);

    // Ensure proper blending if needed
	gl.disable(gl.BLEND);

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

    const windowWidth  = canvas.width;
    const windowHeight = canvas.height;

    if (!window._startTime) window._startTime = performance.now();
    const t = (performance.now() - window._startTime) * 0.001; // seconds

    gl.disable(gl.DEPTH_TEST);
    gl.viewport(0, 0, CUBEMAP_SIZE, CUBEMAP_SIZE);
    gl.bindFramebuffer(gl.FRAMEBUFFER, captureFBO);

    for (let i = 0; i < 6; i++) {
        // Attach cubemap face
        gl.framebufferTexture2D(
            gl.FRAMEBUFFER,
            gl.COLOR_ATTACHMENT0,
            gl.TEXTURE_CUBE_MAP_POSITIVE_X + i,
            skyCubemap,
            0
        );

        gl.clear(gl.COLOR_BUFFER_BIT | gl.DEPTH_BUFFER_BIT);

        if (i === 2) {
            // Top face - cloud shader
            gl.useProgram(cloud_shaderProgramObject);
            gl.uniform1f(uni_uTime, t);
            gl.uniform2f(
                uni_uResolution,
                CUBEMAP_SIZE,
                CUBEMAP_SIZE
            );
        } else {
            // Other faces - grey shader
            gl.useProgram(grey_shaderProgramObject);
        }

        gl.bindVertexArray(cloud_vao);
        gl.drawArrays(gl.TRIANGLE_FAN, 0, 4);
        gl.bindVertexArray(null);
    }

    gl.bindFramebuffer(gl.FRAMEBUFFER, null);
    gl.useProgram(null);

    gl.viewport(0, 0, windowWidth, windowHeight);

    gl.disable(gl.CULL_FACE);
    gl.enable(gl.DEPTH_TEST);
    gl.depthFunc(gl.LEQUAL);
    gl.depthMask(false);

    gl.useProgram(cube_shaderProgramObject);

    //use shader program object
    const viewMatrix  = mat4.create();
    const modelMatrix = mat4.create();
    const vpMatrix    = mat4.create();

    mat4.rotateX(viewMatrix, viewMatrix, -45 * Math.PI / 180);
    mat4.scale(modelMatrix, modelMatrix, [50.0, 50.0, 50.0]);

    // vp = projection * view * model
    mat4.multiply(vpMatrix, perspectiveProjectionMatrix, viewMatrix);
    mat4.multiply(vpMatrix, vpMatrix, modelMatrix);

    gl.uniformMatrix4fv(uni_vp, false, vpMatrix);

    gl.activeTexture(gl.TEXTURE0);
    gl.bindTexture(gl.TEXTURE_CUBE_MAP, skyCubemap);
    gl.uniform1i(uni_cubemap, 0);

    gl.bindVertexArray(cube_vao);
    gl.drawArrays(gl.TRIANGLES, 0, 36);
    gl.bindVertexArray(null);
    gl.depthMask(true);
    gl.enable(gl.CULL_FACE);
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

    if(skyCubemap) {
        gl.deleteTextures(skyCubemap);
        skyCubemap = 0;
    }
     //free cloud_vbo_position of position
	if (cube_vbo_position) {
		gl.deleteBuffer(cube_vbo_position);
		cube_vbo_position = 0;
	}
	//free cloud_vao
	if (cube_vao) {
		gl.deleteVertexArray(cube_vao);
		cube_vao = 0;
	}
    //free cloud_vbo_position of position
	if (cloud_vbo_position) {
		gl.deleteBuffer(cloud_vbo_position);
		cloud_vbo_position = 0;
	}
	//free cloud_vao
	if (cloud_vao) {
		gl.deleteVertexArray(cloud_vao);
		cloud_vao = 0;
	}
    if(captureFBO){
		gl.deleteFramebuffers(captureFBO);
		captureFBO = 0;
	}
	if(captureRBO){
		gl.deleteRenderbuffers(captureRBO);
		captureRBO = 0;
	}
    // delete/detach shader objects and delete shader program object
	if (cube_shaderProgramObject) {
		gl.useProgram(cube_shaderProgramObject);
        var shaderObjects = gl.getAttachedShaders(cube_shaderProgramObject);
        for(let i = 0; i < shaderObjects.length; i++) {
            gl.detachShader(cube_shaderProgramObject, shaderObjects[i]);
            gl.deleteShader(shaderObjects[i]);
            shaderObjects[i] = null;
        }
        gl.useProgram(null);
		gl.deleteProgram(cube_shaderProgramObject);
		cube_shaderProgramObject = null;
	}
    // delete/detach shader objects and delete shader program object
	if (grey_shaderProgramObject) {
		gl.useProgram(grey_shaderProgramObject);
        var shaderObjects = gl.getAttachedShaders(grey_shaderProgramObject);
        for(let i = 0; i < shaderObjects.length; i++) {
            gl.detachShader(grey_shaderProgramObject, shaderObjects[i]);
            gl.deleteShader(shaderObjects[i]);
            shaderObjects[i] = null;
        }
        gl.useProgram(null);
		gl.deleteProgram(grey_shaderProgramObject);
		grey_shaderProgramObject = null;
	}
    // delete/detach shader objects and delete shader program object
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