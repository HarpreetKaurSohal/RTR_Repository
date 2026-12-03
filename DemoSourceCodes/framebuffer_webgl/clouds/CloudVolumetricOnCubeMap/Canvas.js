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

var skyCubemap = 0;
var captureFBO = 0;
var captureRBO = 0;

//webgl related variables
const MyAttributes = {
    AMC_ATTRIBUTE_POSITION: 0,
    AMC_ATTRIBUTE_UV:1
};

var cloud_shaderProgramObject = null;
var grey_shaderProgramObject = null;
var cube_shaderProgramObject = null;

var cloud_vao = null;
var cloud_vbo = null;
var cube_vao = null;
var cube_vbo_position = null;

var perspectiveProjectionMatrix = undefined;

// noise texture
var noiseTexture = 0;

// uniform locations
var uni_uTime = -1;
var uni_uResolution = -1;
var uni_uNoise = -1;
var uni_cubemap = -1;
var uni_vp = -1;

const CUBEMAP_SIZE = 1024;
let startTime = 0.0;
 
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

    // CLOUD VERTEX SHADER
    var cloud_vertexShaderObject = gl.createShader(gl.VERTEX_SHADER);
    var cloud_vertexShaderSourceCode = 
        "#version 300 es\n"+
        "layout(location = 0) in vec3 aPos;\n"+
		"layout(location = 1) in vec2 aUV;\n"+
		"out vec2 vUv;\n"+
		"void main()\n"+
		"{\n"+
		"vUv = aUV;\n"+
		"gl_Position = vec4(aPos, 1.0);\n"+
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

    // *******************************************
    //FRAGMENT SHADER
    // *******************************************
    // CLOUD FRAGMENT SHADER
    var cloud_fragmentShaderObject = gl.createShader(gl.FRAGMENT_SHADER);
    var cloud_fragmentShaderSourceCode =
        "#version 300 es\n"+
        "precision highp float;\n"+
        "precision highp int;\n"+
        "precision highp sampler2D;\n"+
        "in vec2 vUv;\n"+
		"out vec4 FragColor;\n"+

		"uniform float uTime;\n"+
		"uniform vec2 uResolution;\n"+
		"uniform sampler2D uNoise;\n"+

		"#define MAX_STEPS 100\n"+
		"#define MARCH_SIZE 0.08\n"+

		"vec3 SUN_POSITION = vec3(1.0, 0.2, 0.0);\n"+

        "const float CLOUD_DENSITY = 1.1;\n"+ //0.1-1.5-bigger number more dense clouds
        "const float CLOUD_COVER = 0.6;\n"+ //0.4-0.6-bigger number less clouds
		
		"float noise( in vec3 x ) {\n"+
			"vec3 p = floor(x);\n"+
			"vec3 f = fract(x);\n"+
			"f = f*f*(3.0-2.0*f);\n"+

			"vec2 uv = (p.xy + vec2(37.0,239.0) * p.z) + f.xy;\n"+
			"vec2 tex = textureLod(uNoise, (uv+0.5)/256.0, 0.0).yx;\n"+

			"return mix(tex.x, tex.y, f.z) * 2.0 - 1.0;\n"+
		"}\n"+

		"float fbm(vec3 p) {\n"+
			"vec3 q = p + uTime * 0.5 * vec3(1.0, -0.2, -1.0);\n"+
			"float g = noise(q);\n"+

			"float f = 0.0;\n"+
			"float scale = 0.5;\n"+
			"float factor = 2.02;\n"+

			"for (int i = 0; i < 6; i++) {\n"+
				"f += scale * noise(q);\n"+
				"q *= factor;\n"+
				"factor += 0.21;\n"+
				"scale *= 0.5;\n"+
			"}\n"+

			"return f;\n"+
		"}\n"+

		"float scene(vec3 p)\n"+
		"{\n"+
			"const float CLOUD_BASE = 11.0;  // bottom of clouds\n"+
			"const float CLOUD_TOP  = 30.0;  // top of clouds\n"+

			"if (p.y < CLOUD_BASE || p.y > CLOUD_TOP) return 0.0;\n"+

			"vec3 q = p * 0.12;\n"+
			"q.xz += vec2(0.0, uTime * 0.25);   // wind\n"+
			"q.y  += uTime * 0.05;\n"+

			"float n = fbm(q);                  // ~[-1,1] shaped by fbm\n"+

			// "float d = smoothstep(0.05, 0.55, n);       // grow big masses\n"+
			"float d = smoothstep(CLOUD_COVER - 0.45, CLOUD_COVER + 0.05, n);       // grow big masses\n"+
			"d *= CLOUD_DENSITY;                                  // overall stronger density\n"+

			"float h = (p.y - CLOUD_BASE) / (CLOUD_TOP - CLOUD_BASE);   // 0..1\n"+
			"float verticalMask = smoothstep(0.02, 0.20, h) * (1.0 - smoothstep(0.70, 0.98, h));\n"+

			"return clamp(d * verticalMask, 0.0, 1.0);\n"+
		"}\n"+

		"vec4 raymarch(vec3 rayOrigin, vec3 rayDirection)\n"+
		"{\n"+
			"if (rayDirection.y <= 0.02) return vec4(0.0);\n"+

			"const float CLOUD_BASE = 11.0;  // bottom of clouds\n"+
			"const float CLOUD_TOP  = 30.0;  // top of clouds\n"+

			// intersection with planes y = CLOUD_BASE / CLOUD_TOP
			"float tEnter = (CLOUD_BASE - rayOrigin.y) / rayDirection.y;\n"+
			"float tExit  = (CLOUD_TOP  - rayOrigin.y) / rayDirection.y;\n"+

			"if (tExit <= 0.0) return vec4(0.0);\n"+
			"if (tEnter < 0.0) tEnter = 0.0;\n"+

			"float depth = tEnter;\n"+
			"vec3  sunDirection = normalize(SUN_POSITION);\n"+
			"vec4  res = vec4(0.0);\n"+

			"const float STEP = 0.10;  // smaller step → smoother, fluffier\n"+

			"for (int i = 0; i < 160; i++) {     // more steps allowed\n"+
				"if (depth > tExit) break;\n"+

				"vec3 p = rayOrigin + depth * rayDirection;\n"+
				"float density = scene(p);\n"+

				"if (density > 0.002) {\n"+
					"float diffuse = clamp( (density - scene(p + 0.25 * sunDirection)) / 0.25, 0.0, 1.0 );\n"+

            		// WHITE CLOUDS - Pure white base with subtle shading
                    "vec3 cloudBase1 = vec3(1.0, 1.0, 1.0);\n"+  // Pure white
                    "vec3 cloudShadow1 = vec3(0.9, 0.95, 1.0);\n"+  // Slight blue-gray in shadows
                    "vec3 cloudBase2 = vec3(0.60, 0.60, 0.80);\n"+  // sunset
                    "vec3 cloudShadow2 = vec3(1.0, 0.7, 0.4);\n"+
                    "vec3 lin = (cloudBase2 * 1.0 +"+
                       "0.7 * cloudShadow2 * diffuse);\n"+

                    //mixing white with darker gray for more structured white clouds 
					"vec4 color = vec4(mix(vec3(1.0), vec3(0.5), density), density);\n"+
					// "vec4 color = vec4(mix(vec3(1.0), vec3(0.75), density), density);\n"+
					"color.rgb *= lin;\n"+
					"color.rgb *= color.a;\n"+
					"res += color * (1.0 - res.a);\n"+
				"}\n"+
				"depth += STEP;\n"+
				"if (res.a > 0.995) break;\n"+
			"}\n"+
			"return res;\n"+
		"}\n"+

		"void main(void)\n"+
		"{\n"+
			"vec2 uv = vUv * 2.0 - 1.0;\n"+
			"uv.x *= uResolution.x / uResolution.y;\n"+
			"vec3 ro = vec3(0.0, 1.8, 0.0);\n"+
			"vec3 rd = normalize(vec3(uv.x, 1.0, uv.y));\n"+
			"vec4 clouds = raymarch(ro, rd);\n"+
            "vec3 skyCol2 = vec3(0.65, 0.65, 0.95);\n"+ //sunset 
            "vec3 skyCol1 = vec3(0.4, 0.6, 0.9);\n"+ // plain
			"vec3 color  = skyCol2 * (1.0 - clouds.a) + clouds.rgb;\n"+
			"FragColor = vec4(color, 1.0);\n"+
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

    // GREY VERTEX SHADER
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

    if(gl.getShaderParameter(grey_vertexShaderObject, gl.COMPILE_STATUS) == false) {
        var error = gl.getShaderInfoLog(grey_vertexShaderObject);
        if(error.length > 0) {
            alert("Grey Vertex shader compilation log = " + error);
            uninitialize();
        }
    } else {
        console.log("Grey Vertex shader compilation successful\n");
    }

    // GREY FRAGMENT SHADER
    var grey_fragmentShaderObject = gl.createShader(gl.FRAGMENT_SHADER);
    var grey_fragmentShaderSourceCode =
        "#version 300 es\n"+
        "precision highp float;\n"+
        "out vec4 FragColor;\n"+
        "void main(){\n"+
        "FragColor = vec4(0.35, 0.38, 0.40, 1.0);\n"+
        "}\n";

    gl.shaderSource(grey_fragmentShaderObject, grey_fragmentShaderSourceCode);
    gl.compileShader(grey_fragmentShaderObject);

    if(gl.getShaderParameter(grey_fragmentShaderObject, gl.COMPILE_STATUS) == false) {
        var error = gl.getShaderInfoLog(grey_fragmentShaderObject);
        if(error.length > 0) {
            alert("Grey Fragment shader compilation log = " + error);
            uninitialize();
        }
    } else {
        console.log("Grey Fragment shader compilation successful\n");
    }

    // CUBE VERTEX SHADER
    var cube_vertexShaderObject = gl.createShader(gl.VERTEX_SHADER);
    var cube_vertexShaderSourceCode = 
        "#version 300 es\n"+
        "layout(location = 0) in vec3 aPos;\n"+
        "out vec3 vDir;\n"+
        "uniform mat4 vp;\n"+
        "void main()\n"+
        "{\n"+
        "vDir = aPos;\n"+
        "vec4 pos = vp * vec4(aPos, 1.0);\n"+
        "gl_Position = pos.xyww;\n"+
        "}\n";

    gl.shaderSource(cube_vertexShaderObject, cube_vertexShaderSourceCode);
    gl.compileShader(cube_vertexShaderObject);

    if(gl.getShaderParameter(cube_vertexShaderObject, gl.COMPILE_STATUS) == false) {
        var error = gl.getShaderInfoLog(cube_vertexShaderObject);
        if(error.length > 0) {
            alert("Cube Vertex shader compilation log = " + error);
            uninitialize();
        }
    } else {
        console.log("Cube Vertex shader compilation successful\n");
    }

    // CUBE FRAGMENT SHADER
    var cube_fragmentShaderObject = gl.createShader(gl.FRAGMENT_SHADER);
    var cube_fragmentShaderSourceCode =
        "#version 300 es\n"+
        "precision highp float;\n"+
        "in vec3 vDir;\n"+
        "out vec4 FragColor;\n"+
        "uniform samplerCube sky;\n"+
        "void main(){\n"+
        "FragColor = texture(sky, vDir);\n"+
        "}\n";

    gl.shaderSource(cube_fragmentShaderObject, cube_fragmentShaderSourceCode);
    gl.compileShader(cube_fragmentShaderObject);

    if(gl.getShaderParameter(cube_fragmentShaderObject, gl.COMPILE_STATUS) == false) {
        var error = gl.getShaderInfoLog(cube_fragmentShaderObject);
        if(error.length > 0) {
            alert("Cube Fragment shader compilation log = " + error);
            uninitialize();
        }
    } else {
        console.log("Cube Fragment shader compilation successful\n");
    }

    // *******************************************
    //CREATE, ATTACH, LINKING SHADERS PROGRAM OBJECT
    // *******************************************
    cloud_shaderProgramObject = gl.createProgram();
    gl.attachShader(cloud_shaderProgramObject, cloud_vertexShaderObject);
    gl.attachShader(cloud_shaderProgramObject, cloud_fragmentShaderObject);

    //pre link attribute binding
    gl.bindAttribLocation(cloud_shaderProgramObject, MyAttributes.AMC_ATTRIBUTE_POSITION, "aPos");
    gl.bindAttribLocation(cloud_shaderProgramObject, MyAttributes.AMC_ATTRIBUTE_UV, "aUV");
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

    grey_shaderProgramObject = gl.createProgram();
    gl.attachShader(grey_shaderProgramObject, grey_vertexShaderObject);
    gl.attachShader(grey_shaderProgramObject, grey_fragmentShaderObject);
    gl.bindAttribLocation(grey_shaderProgramObject, MyAttributes.AMC_ATTRIBUTE_POSITION, "aPos");
    gl.linkProgram(grey_shaderProgramObject);
    
    if(gl.getProgramParameter(grey_shaderProgramObject, gl.LINK_STATUS) == false) {
        var error = gl.getProgramInfoLog(grey_shaderProgramObject);
        if(error.length > 0) {
            alert("Grey Shader linking log = " + error);
            uninitialize();
        }
    } else {
        console.log("Grey Shader linking successful\n");
    }

    cube_shaderProgramObject = gl.createProgram();
    gl.attachShader(cube_shaderProgramObject, cube_vertexShaderObject);
    gl.attachShader(cube_shaderProgramObject, cube_fragmentShaderObject);
    gl.bindAttribLocation(cube_shaderProgramObject, MyAttributes.AMC_ATTRIBUTE_POSITION, "aPos");
    gl.linkProgram(cube_shaderProgramObject);
    
    if(gl.getProgramParameter(cube_shaderProgramObject, gl.LINK_STATUS) == false) {
        var error = gl.getProgramInfoLog(cube_shaderProgramObject);
        if(error.length > 0) {
            alert("Cube Shader linking log = " + error);
            uninitialize();
        }
    } else {
        console.log("Cube Shader linking successful\n");
    }

    //get the required uniform location from the shader
    uni_uTime = gl.getUniformLocation(cloud_shaderProgramObject, "uTime");
    uni_uResolution = gl.getUniformLocation(cloud_shaderProgramObject, "uResolution");
    uni_uNoise = gl.getUniformLocation(cloud_shaderProgramObject, "uNoise");
    uni_cubemap = gl.getUniformLocation(cube_shaderProgramObject, "sky");
    uni_vp = gl.getUniformLocation(cube_shaderProgramObject, "vp");

    //provide vertex position, color, normal, texcoord...
    var rectangle_position =new Float32Array([
		// positions     // UV
		-1.0, -1.0, 0.0,   0.0, 0.0,
		1.0, -1.0, 0.0,   1.0, 0.0,
		-1.0,  1.0, 0.0,   0.0, 1.0,
		1.0,  1.0, 0.0,   1.0, 1.0,
    ]);

    const stride = 5 * 4;      // 5 floats × 4 bytes
    const positionOffset = 0;
    const uvOffset = 3 * 4;

    //vertex array object for array of vertex attributes
    cloud_vao = gl.createVertexArray();
    gl.bindVertexArray(cloud_vao);
    //position
    cloud_vbo = gl.createBuffer();
    gl.bindBuffer(gl.ARRAY_BUFFER, cloud_vbo);
    gl.bufferData(gl.ARRAY_BUFFER, rectangle_position, gl.STATIC_DRAW);
    gl.vertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_POSITION, 3, gl.FLOAT, false, stride, positionOffset);
    gl.enableVertexAttribArray(MyAttributes.AMC_ATTRIBUTE_POSITION);
    gl.vertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_UV, 2, gl.FLOAT, false, stride, uvOffset);
    gl.enableVertexAttribArray(MyAttributes.AMC_ATTRIBUTE_UV);
    gl.bindBuffer(gl.ARRAY_BUFFER, null);
    gl.bindVertexArray(null);

    // CUBE VERTICES
    var cubeVertices = new Float32Array([
        -1,-1,-1,  -1, 1,-1,  1, 1,-1,  1, 1,-1,  1,-1,-1,  -1,-1,-1,
        -1,-1, 1,   1,-1, 1,   1, 1, 1,  1, 1, 1,  -1, 1, 1,  -1,-1, 1,
        -1,-1,-1,  -1,-1, 1,  -1, 1, 1, -1, 1, 1,  -1, 1,-1,  -1,-1,-1,
         1,-1,-1,   1, 1,-1,   1, 1, 1,  1, 1, 1,   1,-1, 1,   1,-1,-1,
        -1,-1,-1,   1,-1,-1,   1,-1, 1,  1,-1, 1,  -1,-1, 1,  -1,-1,-1,
        -1, 1,-1,  -1, 1, 1,   1, 1, 1,  1, 1, 1,   1, 1,-1,  -1, 1,-1
    ]);

    cube_vao = gl.createVertexArray();
    gl.bindVertexArray(cube_vao);
    cube_vbo_position = gl.createBuffer();
    gl.bindBuffer(gl.ARRAY_BUFFER, cube_vbo_position);
    gl.bufferData(gl.ARRAY_BUFFER, cubeVertices, gl.STATIC_DRAW);
    gl.vertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_POSITION, 3, gl.FLOAT, false, 0, 0);
    gl.enableVertexAttribArray(MyAttributes.AMC_ATTRIBUTE_POSITION);
    gl.bindBuffer(gl.ARRAY_BUFFER, null);
    gl.bindVertexArray(null);

    // ---------- create noise texture 256x256 RG8 (two channels) ----------
    {
        const N = 256;
        const data = new Uint8Array(N * N * 2);

        // C's rand() LCG implementation (glibc version)
        let seed = 12345;
        function cRand() {
            seed = (seed * 1103515245 + 12345) >>> 0;
            return (seed / 65536) & 0x7fff;  // returns 0-32767
        }

        for (let y = 0; y < N; ++y) {
            for (let x = 0; x < N; ++x) {
                const idx = (y * N + x) * 2;
                data[idx + 0] = cRand() & 0xFF; // R channel
                data[idx + 1] = cRand() & 0xFF; // G channel
            }
        }

        noiseTexture = gl.createTexture();
        gl.bindTexture(gl.TEXTURE_2D, noiseTexture);
        gl.pixelStorei(gl.UNPACK_ALIGNMENT, 1);
        gl.texImage2D(
            gl.TEXTURE_2D,
            0,              
            gl.RG8,         
            N,
            N,
            0,              
            gl.RG,          
            gl.UNSIGNED_BYTE,
            data
        );
        gl.generateMipmap(gl.TEXTURE_2D);
        gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MIN_FILTER, gl.LINEAR_MIPMAP_LINEAR);
        gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MAG_FILTER, gl.LINEAR);
        gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_S, gl.REPEAT);
        gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_T, gl.REPEAT);
        gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_BASE_LEVEL, 0);
        gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MAX_LEVEL, Math.floor(Math.log2(N)));
        gl.bindTexture(gl.TEXTURE_2D, null);
    }

    // CREATE CUBEMAP
    gl.getExtension('EXT_color_buffer_float');
    gl.getExtension('OES_texture_float_linear');

    skyCubemap = gl.createTexture();
    gl.bindTexture(gl.TEXTURE_CUBE_MAP, skyCubemap);

    for (let i = 0; i < 6; i++) {
        gl.texImage2D(
            gl.TEXTURE_CUBE_MAP_POSITIVE_X + i,
            0,
            gl.RGBA16F,
            CUBEMAP_SIZE,
            CUBEMAP_SIZE,
            0,
            gl.RGBA,
            gl.FLOAT,
            null
        );
    }

    gl.texParameteri(gl.TEXTURE_CUBE_MAP, gl.TEXTURE_MIN_FILTER, gl.LINEAR);
    gl.texParameteri(gl.TEXTURE_CUBE_MAP, gl.TEXTURE_MAG_FILTER, gl.LINEAR);
    gl.texParameteri(gl.TEXTURE_CUBE_MAP, gl.TEXTURE_WRAP_S, gl.CLAMP_TO_EDGE);
    gl.texParameteri(gl.TEXTURE_CUBE_MAP, gl.TEXTURE_WRAP_T, gl.CLAMP_TO_EDGE);
    gl.texParameteri(gl.TEXTURE_CUBE_MAP, gl.TEXTURE_WRAP_R, gl.CLAMP_TO_EDGE);
    gl.bindTexture(gl.TEXTURE_CUBE_MAP, null);

    // CREATE FBO
    captureFBO = gl.createFramebuffer();
    captureRBO = gl.createRenderbuffer();

    gl.bindFramebuffer(gl.FRAMEBUFFER, captureFBO);
    gl.bindRenderbuffer(gl.RENDERBUFFER, captureRBO);
    gl.renderbufferStorage(gl.RENDERBUFFER, gl.DEPTH_COMPONENT16, CUBEMAP_SIZE, CUBEMAP_SIZE);
    gl.framebufferRenderbuffer(gl.FRAMEBUFFER, gl.DEPTH_ATTACHMENT, gl.RENDERBUFFER, captureRBO);

    const status = gl.checkFramebufferStatus(gl.FRAMEBUFFER);
    if (status !== gl.FRAMEBUFFER_COMPLETE) {
        console.error("Cubemap FBO incomplete:", status.toString(16));
    }

    gl.bindFramebuffer(gl.FRAMEBUFFER, null);

    gl.enable(gl.DEPTH_TEST);
    gl.depthFunc(gl.LEQUAL);
    gl.disable(gl.BLEND);

    perspectiveProjectionMatrix = mat4.create();

    //clear color
    gl.clearColor(0.0, 0.0, 1.0, 1.0);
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

    const windowWidth = canvas.width;
    const windowHeight = canvas.height;

    if (startTime === 0.0) {
        startTime = performance.now();
    }

    const now = performance.now();
    const t = (now - startTime) * 0.001;

    // RENDER TO CUBEMAP
    gl.disable(gl.DEPTH_TEST);
    gl.viewport(0, 0, CUBEMAP_SIZE, CUBEMAP_SIZE);
    gl.bindFramebuffer(gl.FRAMEBUFFER, captureFBO);

    for (let i = 0; i < 6; i++) {
        gl.framebufferTexture2D(
            gl.FRAMEBUFFER,
            gl.COLOR_ATTACHMENT0,
            gl.TEXTURE_CUBE_MAP_POSITIVE_X + i,
            skyCubemap,
            0
        );

        gl.clear(gl.COLOR_BUFFER_BIT | gl.DEPTH_BUFFER_BIT);

        if (i === 2) {
            // Top face (Y+) - volumetric clouds
            gl.useProgram(cloud_shaderProgramObject);
            gl.uniform1f(uni_uTime, t);
            gl.uniform2f(uni_uResolution, CUBEMAP_SIZE, CUBEMAP_SIZE);
            
            gl.activeTexture(gl.TEXTURE0);
            gl.bindTexture(gl.TEXTURE_2D, noiseTexture);
            gl.uniform1i(uni_uNoise, 0);
        } else {
            // Other faces - grey/ground color
            gl.useProgram(grey_shaderProgramObject);
        }

        gl.bindVertexArray(cloud_vao);
        gl.drawArrays(gl.TRIANGLE_STRIP, 0, 4);
        gl.bindVertexArray(null);
        gl.bindTexture(gl.TEXTURE_2D, null);
    }

    gl.bindFramebuffer(gl.FRAMEBUFFER, null);
    gl.useProgram(null);

    // RENDER CUBEMAP TO SCREEN
    gl.viewport(0, 0, windowWidth, windowHeight);
    gl.disable(gl.CULL_FACE);
    gl.enable(gl.DEPTH_TEST);
    gl.depthFunc(gl.LEQUAL);
    gl.depthMask(false);

    gl.useProgram(cube_shaderProgramObject);

    const viewMatrix = mat4.create();
    const modelMatrix = mat4.create();
    const vpMatrix = mat4.create();

    mat4.rotateX(viewMatrix, viewMatrix, -45 * Math.PI / 180);
    // mat4.scale(modelMatrix, modelMatrix, [50.0, 50.0, 50.0]);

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

    if (noiseTexture) {
        gl.deleteTextures(noiseTexture);
        noiseTexture = 0;
    }
    if(skyCubemap) {
        gl.deleteTexture(skyCubemap);
        skyCubemap = 0;
    }

    if (cube_vbo_position) {
        gl.deleteBuffer(cube_vbo_position);
        cube_vbo_position = 0;
    }

    if (cube_vao) {
        gl.deleteVertexArray(cube_vao);
        cube_vao = 0;
    }

    if (cloud_vbo) {
        gl.deleteBuffer(cloud_vbo);
        cloud_vbo = 0;
    }

    if (cloud_vao) {
        gl.deleteVertexArray(cloud_vao);
        cloud_vao = 0;
    }

    if(captureFBO){
        gl.deleteFramebuffer(captureFBO);
        captureFBO = 0;
    }

    if(captureRBO){
        gl.deleteRenderbuffer(captureRBO);
        captureRBO = 0;
    }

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