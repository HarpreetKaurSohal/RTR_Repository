// JavaScript source code
// Global variable declarations
var canvas = null;
var gl = null;

var bFullScreen = false;

var canvas_original_width;
var canvas_original_height;

var requestAnimationFrame =
    window.requestAnimationFrame ||         // Google Chrome
    window.mozRequestAnimationFrame ||      // Mozilla Firefox
    window.oRequestAnimationFrame ||        // Opera Browser
    window.webkitAnimationFrame ||          // Safari
    window.msRequestAnimationFrame;         // Microsoft Edge

// WebGL related variables
const VertexAttributeEnum =
{
    AMC_ATTRIBUTE_POSITION: 0,
    AMC_ATTRIBUTE_COLOR: 1,
    AMC_ATTRIBUTE_TEXCOORD: 2,
    AMC_ATTRIBUTE_NORMAL: 3
};

// Shader related global variables
var perspectiveProjectionMatrix = null;

var rainTestObject = null;

// Main Function
function main() {
    // Get Canvas
    canvas = document.getElementById("Framebuffer");
    if (!canvas) {
        console.log("Canvas Element Couldn't be Obtained!\n");
        return;
    }
    else {
        console.log("Canvas Element Obtained Successfully!\n");
    }

    // Set canvas width & height for future use
    canvas_original_width = canvas.width;
    canvas_original_height = canvas.height;

    // Register our callback functions as event listeners
    window.addEventListener("keydown", keyDown, false);
    window.addEventListener("click", mouseDown, false);
    window.addEventListener("resize", resize, false);

    // Initialize
    initialize();

    // Warm-up Resize
    resize();

    // Start time
    startTime = performance.now();

    // Render
    requestAnimationFrame(display);
}

function keyDown(event) {
    // Code
    switch (event.keyCode) {
        case 70:    // F
        case 102:   // f
            if (bFullScreen == false) {
                toggleFullScreen();
                bFullScreen = true;
            }
            else {
                toggleFullScreen();
                bFullScreen = false;
            }
            break;

        case 27:    // Esc
            uninitialize();
            window.close();
            break;
    }
}

function mouseDown() {
    // Code
}

function toggleFullScreen() {
    // Code
    var fullscreen_element =
        document.fullscreenElement ||           // Google chrome or Opera Browser
        document.mozFullScreenElement ||        // Mozilla Firefox
        document.webkitFullscreenElement ||     // Safari
        document.msFullscreenElement ||         // Microsoft Edge
        null;

    if (fullscreen_element == null) {
        if (canvas.requestFullscreen) {             // Google chrome or Opera Browser
            canvas.requestFullscreen();
        }
        else if (canvas.mozRequestFullScreen) {     // Mozilla Firefox
            canvas.mozRequestFullScreen();
        }
        else if (canvas.webkitRequestFullscreen) {  // Safari
            canvas.webkitRequestFullscreen();
        }
        else if (canvas.msRequestFullscreen) {      // Microsoft Edge
            canvas.msRequestFullscreen();
        }
    }
    else {
        if (document.exitFullscreen) {              // Google chrome or Opera Browser
            document.exitFullscreen();
        }
        else if (document.mozCancelFullScreen()) {  // Mozilla Firefox
            document.mozCancelFullScreen();
        }
        else if (document.webkitExitFullscreen) {   // Safari
            document.webkitExitFullscreen();
        }
        else if (document.msExitFullscreen) {       // Microsoft Edge
            document.msExitFullscreen();
        }
    }
}

function initialize() {
    // Code
    // Get 2D Context from Canvas
    gl = canvas.getContext("webgl2");
    if (!gl) {
        console.log("WebGL2 Context Element Couldn't be Obtained!\n");
        return;
    }
    else {
        console.log("WebGL2 Context Element Obtained Successfully!\n");
    }

    // Set Viewport width and Viewport height
    gl.viewportWidth = canvas.width;
    gl.viewportHeight = canvas.height;

    // Effect related object's initializations
    rainTestObject = new RainTest();
    rainTestObject.initialize("rainDrop.png");

    // Depth Initialization related function calls
    gl.clearDepth(1.0);
    gl.enable(gl.DEPTH_TEST);
    gl.depthFunc(gl.LEQUAL);

    // From here onwards, OpenGL code starts...
    // Tell OpenGL to choose the color to clear the screen
    gl.clearColor(0.0, 0.0, 0.0, 1.0);

    // This line is analogous to glLoadIdentity in resize() for GL_PROJECTION in FFP
    perspectiveProjectionMatrix = mat4.create();
}

function resize() {
    // Code
    if (bFullScreen == true) {
        canvas.width = window.innerWidth;
        canvas.height = window.innerHeight;
    }
    else {
        canvas.width = canvas_original_width;
        canvas.height = canvas_original_height;
    }

    // Set the ViewPort
    gl.viewport(0, 0, canvas.width, canvas.height);

    // This line is analogous to glMatrixMode(GL_PROJECTION); from resize() in FFP
    // Set Perspective Projection
    mat4.perspective(perspectiveProjectionMatrix, 45.0, parseFloat(canvas.width) / parseFloat(canvas.height), 0.1, 100.0);
}

function loadGLTexture(imageFileResourceName) {
    // Variable declarations
    var texture = null;

    // Code
    // Create OpenGL-ES texture object
    texture = gl.createTexture();

    texture.image = new Image();
    texture.image.src = imageFileResourceName;
    texture.loaded = false;
    texture.image.onload = function () {
        gl.bindTexture(gl.TEXTURE_2D, texture);
        gl.pixelStorei(gl.UNPACK_FLIP_Y_WEBGL, true);
        gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_S, gl.CLAMP_TO_EDGE);
        gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_T, gl.CLAMP_TO_EDGE);
        gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MIN_FILTER, gl.LINEAR);
        gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MAG_FILTER, gl.LINEAR);

        gl.texImage2D(
            gl.TEXTURE_2D,
            0,
            gl.RGBA,
            gl.RGBA,
            gl.UNSIGNED_BYTE,
            texture.image
        );
        gl.generateMipmap(gl.TEXTURE_2D);

        gl.bindTexture(gl.TEXTURE_2D, null);
        texture.loaded = true;
    };

    return (texture);
}

function display() {
    // Code
    // Clear OpenGL-ES buffers
    gl.clear(gl.COLOR_BUFFER_BIT | gl.DEPTH_BUFFER_BIT);

    rainTestObject.draw(perspectiveProjectionMatrix);

    // Double Buffering
    requestAnimationFrame(display, canvas);
}

function update() {

}

function uninitialize() {
    rainTestObject.uninitialize();
}

// Rain Effect
class RainTest {
    // Pipeline related variables
    shaderProgramObject = null;

    // Rain related global variables
    vao = null;
    vbo = null;
    startTime = null;
    lastTime = 0.0;

    // Uniforms 
    rainUniforms = {};

    // Rain parameters
    RAIN_INTENSITY = 5.5;
    WIND = 0.0;     // Negative or positive for wind
    SPEED = 0.15;   // Fall speed multiplier
    SPLASH_LEVEL = 0.12;  // Fraction from bottom where splashes appear
    rainTexture = null;

    // Lightning effect related global variables
    lightningTimer = 0.0;
    lightningStrength = 0.0;

    // Methods
    initialize(textureFilename) {
        // Vertex Shader
        var vertexShaderSourceCode =
            "#version 300 es\n" +
            "in vec2 aPosition;\n" +
            "out vec2 vUv;\n" +
            "void main(void)\n" +
            "{\n" +
                "vUv = aPosition * 0.5 + 0.5;\n" +
                "gl_Position = vec4(aPosition, 0.0, 1.0);\n" +
            "}\n";

        var vertexShaderObject = gl.createShader(gl.VERTEX_SHADER);
        gl.shaderSource(vertexShaderObject, vertexShaderSourceCode);
        gl.compileShader(vertexShaderObject);

        if (gl.getShaderParameter(vertexShaderObject, gl.COMPILE_STATUS) == false) {
            var error = gl.getShaderInfoLog(vertexShaderObject);
            if (error.length > 0) {
                var log = "Vertex Shader Compilation Error : " + error;
                alert(log);
            }
            this.uninitialize();
        }
        else {
            console.log("Vartex Shader Compiled Successfully!\n");
        }

        // Fragment Shader
        var fragmentShaderSourceCode =
            "#version 300 es\n" +
            "precision highp float;\n" +
            "in vec2 vUv;\n" +
            "out vec4 outColor;\n" +
            "uniform float uTime;\n" +
            "uniform vec2 uResolution;\n" +
            "uniform float uIntensity;\n" +
            "uniform float uWind;\n" +
            "uniform float uSpeed;\n" +
            "uniform sampler2D uRainTexture;\n" +
            "uniform float uSplashLevel;\n" +
            "uniform float uLightningTime;\n" +
            "uniform float uLightningIntensity;\n" +

            // Small hash for pseudo-random
            "float hash21(vec2 p)\n" +
            "{\n" +
                "p = fract(p * vec2(123.34, 456.21));\n" +
                "p += dot(p, p + 45.32);\n" +
                "return fract(p.x * p.y);\n" +
            "}\n" +

            // Streak - uses vector math properly
            "float streak(vec2 p, float width, float lengthMult)\n" +
            "{\n" +
                // FIXED DROP TILT (independent of wind)
                "float angle = radians(0.0);\n" +
                "mat2 rot = mat2(cos(angle), -sin(angle), sin(angle), cos(angle));\n" +

                // Rotate the raindrop itself
                "vec2 rp = rot * p;\n" +
                "float along = -rp.y * lengthMult;\n" +
                "float d = abs(rp.x) / width;\n" +
                "float fade = exp(-d * d * 2.0);\n" +
                "float lineShape = smoothstep(0.0, 1.0, along);\n" +
                "return fade * lineShape;\n" +
            "}\n" +

            "float lightningFlash(float time)\n" +
            "{\n" +
                // Random lightning strikes
                "float flash = sin(time * 12.0) * 0.5 + 0.5;\n" +
                "flash = pow(flash, 18.0);\n" +
                "return flash;\n" +
            "}\n" +

            "void main()\n" +
            "{\n" +
                "vec2 uv = vUv;\n" +
                "vec2 ap = uv;\n" +
                "ap.x *= uResolution.x / uResolution.y;\n" +
                "float t = uTime * uSpeed;\n" +
                "vec3 color = vec3(0.02 + 0.03 * (1.0 - uv.y));\n" +
                "float accum = 0.0;\n" +
                "float glow = 0.0;\n" +
                "const int LAYERS = 2;\n" +
                "for (int i = 0; i < LAYERS; i++)\n" +
                "{\n" +
                    "float layerDepth = float(i) / float(LAYERS - 1);\n" +
                    "float scale = mix(0.5, 2.6, layerDepth);\n" +
                    "float density = mix(0.8, 0.35, layerDepth);\n" +
                    "float lengthMult = mix(6.0, 20.0, layerDepth);\n" +
                    "float speedFactor = mix(0.8, 1.6, layerDepth);\n" +

                    "float gridY = 25.0 * density * (1.0 + layerDepth*2.0);\n" +
                    "float gridX = 35.0 * density * (0.7 + layerDepth);\n" +

                    "vec2 gv = vec2((ap.x + uWind * t * speedFactor + hash21(vec2(floor(ap.y * gridY), float(i))) * 0.3) * gridX,(ap.y + t * speedFactor) * gridY);\n" +
                    "vec2 id = floor(gv);\n" +
                    "vec2 f  = fract(gv);\n" +

                    "float rnd = hash21(id + vec2(12.34, 56.78));\n" +
                    "vec2 dropCenter = (f - 0.5) + vec2((rnd - 0.5)*0.4, (hash21(id + 9.1) - 0.5) * 0.3);\n" +
                    "vec2 sp = dropCenter / scale;\n" +
                    "float base = exp(-dot(sp, sp) * 2.0);\n" +

                    "vec2 texUV = sp * 0.5 + 0.5;   // -1..1 → 0..1\n" +
                    "float texMask = texture(uRainTexture, texUV).r;\n" +
                    "float s = streak(sp,0.02 * (1.0 / scale),lengthMult);\n" +

                    "s *= texMask;\n" +
                    "s *= base;\n" +

                    "glow += s * 0.8;\n" +
                    "accum += s;\n" +
                "}\n" +

                // Splashes at bottom
                "float splash = 0.0;\n" +
                "float th = uSplashLevel;\n" +
                "if (uv.y < th)\n" +
                "{\n" +
                    "float gridX = 120.0;\n" +
                    "float gx = floor(uv.x * gridX);\n" +
                    "float rnd = hash21(vec2(gx, floor(t * 5.0)));\n" +
                    "float px = fract(uv.x * gridX) - 0.5;\n" +
                    "float splashStrength = smoothstep(0.02, 0.0, abs(px)) * (0.4 + 0.6*rnd);\n" +
                    "float flicker = pow(sin(uTime * 12.0 + gx * 0.3), 2.0);\n" +
                    "splash = splashStrength * flicker * (1.0 - uv.y / th);\n" +
                    "splash *= uIntensity * 0.6;\n" +
                "}\n" +

                "float rain = clamp(accum, 0.0, 2.0);\n" +
                "vec3 rainColor = vec3(0.8, 0.85, 0.95) * (0.6 + glow*2.5);\n" +
                "color = mix(color, rainColor, clamp(rain*0.6, 0.0, 1.0));\n" +
                "color += splash * vec3(0.9, 0.95, 1.0);\n" +
                "float vign = smoothstep(0.0, 1.0, distance(uv, vec2(0.5, 0.55))*0.9);\n" +
                "color *= mix(1.0, 0.85, vign * 0.25);\n" +
                "float alpha = clamp(0.35*uIntensity + rain*0.35 + splash*0.15, 0.0, 0.95);\n" +

                // Lightning
                "float lightning = lightningFlash(uLightningTime) * uLightningIntensity;\n" +
                "vec3 lightningColor = vec3(0.9, 0.95, 1.0);\n" +

                // Flash affects entire screen but stronger at top
                "float heightFade = smoothstep(0.0, 1.0, uv.y);\n" +
                "color += lightning * lightningColor * (0.4 + heightFade * 0.6);\n" +

                "outColor = vec4(color, alpha);\n" +
            "}";

        var fragmentShaderObject = gl.createShader(gl.FRAGMENT_SHADER);
        gl.shaderSource(fragmentShaderObject, fragmentShaderSourceCode);
        gl.compileShader(fragmentShaderObject);

        if (gl.getShaderParameter(fragmentShaderObject, gl.COMPILE_STATUS) == false) {
            var error = gl.getShaderInfoLog(fragmentShaderObject);
            if (error.length > 0) {
                var log = "Fragment Shader Compilation Error : " + error;
                alert(log);
            }
            this.uninitialize();
        }
        else {
            console.log("Fragment Shader Compiled Successfully!\n");
        }

        // Shader Program
        this.shaderProgramObject = gl.createProgram();
        gl.attachShader(this.shaderProgramObject, vertexShaderObject);
        gl.attachShader(this.shaderProgramObject, fragmentShaderObject);

        gl.bindAttribLocation(this.shaderProgramObject, VertexAttributeEnum.AMC_ATTRIBUTE_POSITION, "aPosition");

        gl.linkProgram(this.shaderProgramObject);

        if (gl.getProgramParameter(this.shaderProgramObject, gl.LINK_STATUS) == false) {
            var error = gl.getProgramInfoLog(this.shaderProgramObject);
            if (error.length > 0) {
                var log = "Shader Program Linking Error : " + error;
                alert(log);
            }
            this.uninitialize();
        }
        else {
            console.log("Shader Program Linked Successfully!\n");
        }

        // Get the required uniform location from the shader
        this.rainUniforms.uTime = gl.getUniformLocation(this.shaderProgramObject, "uTime");
        this.rainUniforms.uResolution = gl.getUniformLocation(this.shaderProgramObject, "uResolution");
        this.rainUniforms.uIntensity = gl.getUniformLocation(this.shaderProgramObject, "uIntensity");
        this.rainUniforms.uWind = gl.getUniformLocation(this.shaderProgramObject, "uWind");
        this.rainUniforms.uSpeed = gl.getUniformLocation(this.shaderProgramObject, "uSpeed");
        this.rainUniforms.uSplashLevel = gl.getUniformLocation(this.shaderProgramObject, "uSplashLevel");
        this.rainUniforms.uRainTexture = gl.getUniformLocation(this.shaderProgramObject, "uRainTexture");
        this.rainUniforms.uLightningTime = gl.getUniformLocation(this.shaderProgramObject, "uLightningTime");
        this.rainUniforms.uLightningIntensity = gl.getUniformLocation(this.shaderProgramObject, "uLightningIntensity");

        // Geometry Attribute Declarations
        const quadVerts = new Float32Array([
            -1.0, -1.0,
            1.0, -1.0,
            -1.0, 1.0,
            1.0, 1.0
        ]);

        // VAO
        this.vao = gl.createVertexArray();
        gl.bindVertexArray(this.vao);

            this.vbo = gl.createBuffer();
            gl.bindBuffer(gl.ARRAY_BUFFER, this.vbo);

                gl.bufferData(gl.ARRAY_BUFFER, quadVerts, gl.STATIC_DRAW);
                gl.vertexAttribPointer(VertexAttributeEnum.AMC_ATTRIBUTE_POSITION, 2, gl.FLOAT, false, 0, 0);
                gl.enableVertexAttribArray(VertexAttributeEnum.AMC_ATTRIBUTE_POSITION);

            gl.bindBuffer(gl.ARRAY_BUFFER, null);

        gl.bindVertexArray(null);

        this.rainTexture = loadGLTexture(textureFilename);
        if (this.rainTexture == null) {
            alert("Loading Rain texture failed!");
        }
        else {
            console.log("Loading Rain texture succeded!");
        }
    }

    resize() {

    }

    draw(perspectiveProjectionMatrix) {
        if (this.rainTexture == null || this.rainTexture.loaded == false) {
            return;
        }

        // Enable Blending
        gl.enable(gl.BLEND);
        gl.blendFunc(gl.SRC_ALPHA, gl.ONE_MINUS_SRC_ALPHA);

        // Use Shader Program Object
        gl.useProgram(this.shaderProgramObject);

            gl.bindVertexArray(this.vao);

            gl.activeTexture(gl.TEXTURE0);
            gl.bindTexture(gl.TEXTURE_2D, this.rainTexture);
            gl.uniform1i(this.rainUniforms.uRainTexture, 0);

            // Elapsed seconds
            let t = (performance.now() - startTime) * 0.001;

            // Random lightning
            if (Math.random() < 0.004) {
                this.lightningStrength = 1.0;
            }

            // Decay lightning
            this.lightningStrength *= 0.92;

            // Set uniforms
            gl.uniform1f(this.rainUniforms.uTime, t);
            gl.uniform2f(this.rainUniforms.uResolution, canvas.width, canvas.height);
            gl.uniform1f(this.rainUniforms.uIntensity, this.RAIN_INTENSITY);
            gl.uniform1f(this.rainUniforms.uWind, this.WIND);
            gl.uniform1f(this.rainUniforms.uSpeed, this.SPEED);
            gl.uniform1f(this.rainUniforms.uSplashLevel, this.SPLASH_LEVEL);
            gl.uniform1f(this.rainUniforms.uLightningTime, t);
            gl.uniform1f(this.rainUniforms.uLightningIntensity, this.lightningStrength);

            // Draw the vertex arrays
            gl.drawArrays(gl.TRIANGLE_STRIP, 0, 4);

            gl.bindTexture(gl.TEXTURE_2D, null);

            gl.bindVertexArray(null);

        // Unuse Shader Program Object
        gl.useProgram(null);

        // Disable Blending
        gl.disable(gl.BLEND);

        this.update();
    }

    update() {

    }

    uninitialize() {
        if (this.shaderProgramObject) {
            gl.useProgram(this.shaderProgramObject);
            var shaderObjects = gl.getAttachedShaders(this.shaderProgramObject);
            if (shaderObjects && shaderObjects.length > 0) {
                for (let i = 0; i < shaderObjects.length; i++) {
                    gl.detachShader(this.shaderProgramObject, shaderObjects[i]);
                    gl.deleteShader(shaderObjects[i]);
                    shaderObjects[i] = null;
                }
            }

            gl.useProgram(null);
            gl.deleteProgram(this.shaderProgramObject);
            this.shaderProgramObject = null;
        }

        if (this.vbo) {
            gl.deleteBuffer(this.vbo);
            this.vbo = null;
        }

        if (this.vao) {
            gl.deleteVertexArray(this.vao);
            this.vao = null;
        }

        if (this.rainTexture) {
            gl.deleteTexture(this.rainTexture);
            this.rainTexture = null;
        }
    }
};
