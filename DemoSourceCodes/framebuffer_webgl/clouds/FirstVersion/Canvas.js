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
    AMC_ATTRIBUTE_UV:1
};
var shaderProgramObject = null;
var vao = null;
var vbo = null;
var perspectiveProjectionMatrix = undefined;

// noise texture
var noiseTexture = 0;

// uniform locations
var uni_uTime = -1;
var uni_uResolution = -1;
var uni_uNoise = -1;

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
    var vertexShaderObject = gl.createShader(gl.VERTEX_SHADER);
    var vertexShaderSourceCode = 
        "#version 300 es\n"+
        "layout(location = 0) in vec3 aPos;\n"+
		"layout(location = 1) in vec2 aUV;\n"+
		"out vec2 vUv;\n"+
		"void main()\n"+
		"{\n"+
		"vUv = aUV;\n"+
		"gl_Position = vec4(aPos, 1.0);\n"+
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
		"const float CAMERA_HEIGHT = 1.8;  \n"+
		"const float GROUND_Y      = 0.0; \n"+

		"float sdSphere(vec3 p, float r)\n"+
		"{\n"+
		"    return length(p) - r;\n"+
		"}\n"+
		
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

			"float d = smoothstep(0.05, 0.55, n);       // grow big masses\n"+
			"d *= 1.1;                                  // overall stronger density\n"+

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

            		"vec3 lin = vec3(0.60, 0.60, 0.80) * 1.0 +"+
                       "0.7 * vec3(1.0, 0.7, 0.4) * diffuse;\n"+

					"vec4 color = vec4(mix(vec3(1.0), vec3(0.0), density), density);\n"+
					"color.rgb *= lin;\n"+
					"color.rgb *= color.a;\n"+
					"res += color * (1.0 - res.a);\n"+
				"}\n"+
				"depth += STEP;\n"+
				"if (res.a > 0.995) break;\n"+
			"}\n"+
			"return res;\n"+
		"}\n"+

		"float intersectGround(vec3 ro, vec3 rd)\n"+
		"{\n"+
			"if (rd.y >= 0.0) return -1.0;\n"+
			"return (GROUND_Y - ro.y) / rd.y; \n"+
		"}\n"+

		"vec3 shadeGround(vec3 pos)\n"+
		"{\n"+
			"float dist = length(pos.xz);\n"+

			"vec3 nearCol = vec3(0.25, 0.30, 0.22);\n"+
			"vec3 farCol  = vec3(0.35, 0.38, 0.40);\n"+

			"float h = clamp(dist / 60.0, 0.0, 1.0);\n"+
			"vec3 col = mix(nearCol, farCol, h);\n"+

			"float stripe = sin(pos.x * 0.15) * sin(pos.z * 0.15);\n"+
			"stripe = stripe * 0.15 + 0.85;\n"+
			"col *= stripe;\n"+

			"float fog = 1.0 - exp(-dist * 0.02);  // 0 near, 1 far\n"+
			"vec3 fogCol = vec3(0.65, 0.70, 0.85);\n"+
			"col = mix(col, fogCol, fog);\n"+

			"return col;\n"+
		"}\n"+

		"vec3 shadeSkyNoClouds(vec3 rd)\n"+
		"{\n"+
			"vec3 sunDir = normalize(SUN_POSITION);\n"+
			"float sun   = clamp(dot(sunDir, rd), 0.0, 1.0);\n"+
			
			"vec3 topCol    = vec3(0.40, 0.55, 0.95);\n"+
			"vec3 horizonCol= vec3(0.90, 0.78, 0.95);\n"+
			"float h        = clamp(rd.y * 0.5 + 0.5, 0.0, 1.0);\n"+
			"vec3 color     = mix(horizonCol, topCol, h);\n"+

			"color += 0.6 * vec3(1.0, 0.6, 0.3) * pow(sun, 35.0);\n"+
			"return color;\n"+
		"}\n"+

		"void main(void)\n"+
		"{\n"+
			"vec2 uv = gl_FragCoord.xy / uResolution.xy;\n"+
			"uv = uv * 2.0 - 1.0;\n"+
			"uv.x *= uResolution.x / uResolution.y;\n"+

			"vec3 ro = vec3(0.0, CAMERA_HEIGHT, 0.0);\n"+
			"vec3 rd = normalize(vec3(uv.x, uv.y * 0.8, -1.5));\n"+

			"float tGround = intersectGround(ro, rd);\n"+
			"vec3 baseColor;\n"+

			"vec3 skyCol = shadeSkyNoClouds(rd);\n"+

			"if (tGround > 0.0) {\n"+
				"vec3 pGround = ro + rd * tGround;\n"+
				"vec3 gCol    = shadeGround(pGround);\n"+
		
				"float fog = 1.0 - exp(-tGround * 0.02);\n"+
				"baseColor = mix(gCol, skyCol, fog);\n"+
			"} else {\n"+
				"baseColor = skyCol;\n"+
			"}\n"+

			"vec4 clouds = raymarch(ro, rd);\n"+
			"vec3 color  = baseColor * (1.0 - clouds.a) + clouds.rgb;\n"+
			"FragColor = vec4(color, 1.0);\n"+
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
    gl.bindAttribLocation(shaderProgramObject, MyAttributes.AMC_ATTRIBUTE_POSITION, "aPos");
    gl.bindAttribLocation(shaderProgramObject, MyAttributes.AMC_ATTRIBUTE_UV, "aUV");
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
        uni_uTime = gl.getUniformLocation(shaderProgramObject, "uTime");
        uni_uResolution = gl.getUniformLocation(shaderProgramObject, "uResolution");
        uni_uNoise = gl.getUniformLocation(shaderProgramObject, "uNoise");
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
    vao = gl.createVertexArray();
    gl.bindVertexArray(vao);
    //position
    vbo = gl.createBuffer();
    gl.bindBuffer(gl.ARRAY_BUFFER, vbo);
    gl.bufferData(gl.ARRAY_BUFFER, rectangle_position, gl.STATIC_DRAW);
    gl.vertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_POSITION, 3, gl.FLOAT, false, stride, positionOffset);
    gl.enableVertexAttribArray(MyAttributes.AMC_ATTRIBUTE_POSITION);
    gl.vertexAttribPointer(MyAttributes.AMC_ATTRIBUTE_UV, 2, gl.FLOAT, false, stride, uvOffset);
    gl.enableVertexAttribArray(MyAttributes.AMC_ATTRIBUTE_UV);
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

    gl.disable(gl.DEPTH_TEST);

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

    //use shader program object
    gl.useProgram(shaderProgramObject);

    // ---------- time ----------
    if (startTime === 0.0) {
        startTime = performance.now(); // milliseconds
    }

    const now = performance.now();
    const t = (now - startTime) * 0.001; // convert to seconds

    if (uni_uTime !== null) {
        gl.uniform1f(uni_uTime, t);
    }

    const w = canvas.width;
    const h = canvas.height;

    if (uni_uResolution !== null) {
        gl.uniform2f(uni_uResolution, w, h);
    }

    gl.activeTexture(gl.TEXTURE0);
    gl.bindTexture(gl.TEXTURE_2D, noiseTexture);

    if (uni_uNoise !== null) {
        gl.uniform1i(uni_uNoise, 0);
    }

    //bind with vao
    gl.bindVertexArray(vao);
    //draw the vertex arrays
    gl.drawArrays(gl.TRIANGLE_STRIP, 0, 4);
    //unbind with vao
    gl.bindVertexArray(null);
    gl.bindTexture(gl.TEXTURE_2D, null);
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

    if (noiseTexture) {
        gl.deleteTextures(noiseTexture);
        noiseTexture = 0;
    }
    //free vbo of position
	if (vbo) {
		gl.deleteBuffer(vbo);
		vbo = 0;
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

    window.removeEventListener("keydown", keydown);
    window.removeEventListener("mousedown", mousedown);
    window.removeEventListener("resize", resize);
}