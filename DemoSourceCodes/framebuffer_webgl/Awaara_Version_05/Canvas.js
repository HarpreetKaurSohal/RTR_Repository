

var canvas = null;

var gl = null;

var bFullscreen = false;

var canvas_original_width;
var canvas_original_height;

var requestAnimationFrame = 
window.requestAnimationFrame ||
window.webkitRequestAnimationFrame ||
window.mozRequestAnimationFrame ||
window.oRequestAnimationFrame ||
window.msRequestAnimationFrame ;

// WebGL related Variables
const VertexAttributeEnum = 
{
    AMC_ATTRIBUTE_POSITION : 0,
    AMC_ATTRIBUTE_COLOR : 1,
    AMC_ATTRIBUTE_TEXCOORD : 2,
    AMC_ATTRIBUTE_NORMAL : 3
};







class Float3 
{ 
	constructor(x, y, z) 
	{ 
		this.x = x; 
		this.y = y; 
		this.z = z; 
	} 
	
	multiply(scalar) 
	{ 
		return new Float3(this.x * scalar, this.y * scalar, this.z * scalar); 
	} 
	
	add(other) 
	{ 
		return new Float3(this.x + other.x, this.y + other.y, this.z + other.z); 
	} 
}; 


var canvasPerspectiveProjectionMatrix = null;
var offsetTranslate = 0.5;
var offsetRotate = 5.0;
var start_demo = false;
var start_outro = false;
var models_loaded = 0; 
var offset = 0.1;


var cameraPosition = [0.0, 0.0, 0.0, 0.0, 0.0, -1000.0];
var camera1 = null;
var controlPoints1 = 
[ 
	new Float3(0.0, 0.0, 0.0), 
	new Float3(0,-5,-10), 
	new Float3(0,-12.5,-30), 
	new Float3(0,-17.5,-40), 
	new Float3(0,-22.5,-50), 
	new Float3(-3,-24,-60), 
	new Float3(-6.5,-25,-67.5), 
	new Float3(-8.5,-25,-71),
	new Float3(-8.7,-25,-71.5),
	new Float3(-9.0,-25,-72)
];


var masterScreenObject = null;
var textureScreenObject = null;
var mainRenderingObject = null;
var atmosphericScatteringObject = null;
var cloudsObject = null;
var bloodObject = null;

var tileObject1 = null;
var tileObject2 = null;
var mainDogModel = null;
var sideDogModel = null;
var cityModel = null;
var huskyModel = null;
var manModel = null;
var womanModel = null;
var breadModel = null;
var houseModel = null;
var doghouseModel = null;
var animalControlVanModel = null;
var accidentCarModel = null;






// Main Function
function main()
{
    // Get Canvas
    canvas = document.getElementById("Framebuffer");

    if(canvas == null)
    {
        console.log("Getting canvas failed!\n");
    }
    else
    {
        console.log("Getting canvas succeded!\n");
    }

    // Set canvas width & height for future use
    canvas_original_width = canvas.width;
    canvas_original_height = canvas.height;

    // Events
    // Register for keyboard events
    window.addEventListener("keydown", keyDown, false);

    // Register for mouse events
    window.addEventListener("click", mouseDown, false);

    window.addEventListener("resize", resize, false);


    initialize();

    resize();

    display();

}


function keyDown(event)
{
    // Code
    switch(event.keyCode)
    {
        case 81:
        case 113:
            uninitialize();
            window.close();
            break;

        //////////////////////////////////////////////
		// W
		case 87:
        case 119:
            cameraPosition[2] += offsetTranslate;
            break;

		// S
        case 83:
        case 115:
            cameraPosition[2] -= offsetTranslate;
            break;            

		// D
        case 68:
        case 100:
            cameraPosition[0] -= offsetTranslate;
            break;  
            
		// A
        case 65:
        case 97:
            cameraPosition[0] += offsetTranslate;
            break;

		// I
        case 73:
        case 105:
            cameraPosition[1] -= offsetTranslate;
            break;

        // K
        case 75:
        case 107:
            cameraPosition[1] += offsetTranslate;
            break;


		// T
		case 84:
        case 116:
            cameraPosition[5] += offsetRotate;
            break;            

		// G
        case 71:
        case 103:
            cameraPosition[5] -= offsetRotate;
            break;  
            
		// F
        case 70:
        case 102:
            cameraPosition[3] += offsetRotate;
            break;

		// H
        case 72:
        case 104:
            cameraPosition[3] -= offsetRotate;
            break;  
            
		// O
        case 79:
        case 111:
            cameraPosition[4] += offsetRotate;
            break;

		// L
		case 76:
        case 108:
            cameraPosition[4] -= offsetRotate;
            break;
        ///////////////////////////////////////////////
		// B
        case 66:
        case 98:
            toggleFullscreen();
            if(start_demo == false)
            {
                // (document.getElementById('audio')).play();
                start_demo = true; 
            }
            else
            {
                start_flag = false;
            }
            break;
    }

	switch(event.key)
	{
		case 'ArrowUp':
			mainDogModel.rotation[2] += offset;
			console.log("tileobject : " + mainDogModel.rotation);
            break;

        case 'ArrowDown':
			mainDogModel.rotation[2] -= offset;
			console.log("tileobject : " + mainDogModel.rotation);
            break;

        case 'ArrowLeft':
			mainDogModel.rotation[0] -= offset;
			console.log("tileobject : " + mainDogModel.rotation);
            break;

        case 'ArrowRight':
			mainDogModel.rotation[0] += offset;
			console.log("tileobject : " + mainDogModel.rotation);
            break;

		case 'PageUp':
			mainDogModel.rotation[1] += offset;
			console.log("tileobject : " + mainDogModel.rotation);
			break;			
	
		case 'PageDown':
			mainDogModel.rotation[1] -= offset;
			console.log("tileobject : " + mainDogModel.rotation);
			break;	
			
		case '+':
			accidentCarModel.scale[0] += offset;
			accidentCarModel.scale[1] += offset;
			accidentCarModel.scale[2] += offset;
			console.log("scale : " + accidentCarModel.scale);
			break;

		case '-':
			accidentCarModel.scale[0] -= offset;
			accidentCarModel.scale[1] -= offset;
			accidentCarModel.scale[2] -= offset;
			console.log("scale : " + accidentCarModel.scale);
			break;
	}
}


function mouseDown()
{
	console.log("Clicked : " + cameraPosition);
}


function toggleFullscreen()
{
    var fullscreen_element = 
    document.fullscreenElement ||
    document.webkitFullscreenElement ||
    document.mozFullScreenElement ||
    document.msFullscreenElement ||
    null;

    if(fullscreen_element == null)
    {
        if(canvas.requestFullscreen)
            canvas.requestFullscreen();
        else if(canvas.webkitRequestFullscreen)
            canvas.webkitRequestFullscreen();
        else if(canvas.mozRequestFullScreen)
            canvas.mozRequestFullScreen();
        else if(canvas.msRequestFullscreen)
            canvas.msRequestFullscreen();

        bFullscreen = true;
    }
    else
    {
        if(document.exitFullscreen)
            document.exitFullscreen();
        else if(document.webkitExitFullscreen)
            document.webkitExitFullscreen();
        else if(document.mozCancelFullScreen)
            document.mozCancelFullScreen();
        else if(document.msExitFullscreen)
            document.msExitFullscreen();
    
        bFullscreen = false;
    }
}


function initialize()
{
    // Code
    gl = canvas.getContext("webgl2");
    if(gl == null)
    {
        console.log("Getting WebGL2 context failed!\n");
    }
    else
    {
        console.log("Getting WebGL2 Context Succeded!\n");
    }

    // Set WebGL2 Context's view width and view height properties
    gl.viewportWidth = canvas.width;
    gl.viewportHeight = canvas.height;

	///////////////////////////////////////////

	cityModel = new ModelLoader();
	cityModel.initialize();
	cityModel.loadModel('./City.glb')
	.then
	(	
		() => 
		{
			models_loaded++;
    		console.log("City Model loading completed!");
    		console.log("Model Loaded : " + models_loaded + "/8");
		}
	)
	.catch(
		(error) => 
		{
    		console.error("City Model loading error:", error);
		}
	);
	cityModel.position[0] = -2.0;
	cityModel.position[1] = -25.0;
	cityModel.position[2] = -103.0;
	cityModel.scale[0] = 1.0;
	cityModel.scale[1] = 1.0;
	cityModel.scale[2] = 1.0;
	cityModel.rotation[0] = 1.6;
	cityModel.rotation[1] = -1.942890293094024e-16;
	cityModel.rotation[2] = -1.6000000000000003;

	tileObject1 = new Texture();
	tileObject1.initialize("Tile.png");
	tileObject1.position[0] = -15.0;
	tileObject1.position[1] = -23.0;
	tileObject1.position[2] = -176.0;
	tileObject1.scale[0] = 10.0;
	tileObject1.scale[1] = 10.0;
	tileObject1.scale[2] = 10.0;
	tileObject1.rotation[0] = 1.6;
	tileObject1.rotation[1] = 0.0;
	tileObject1.rotation[2] = 0.0;	

	tileObject2 = new Texture();
	tileObject2.initialize("Tile.png");
	tileObject2.position[0] = -19.0;
	tileObject2.position[1] = -24.0;
	tileObject2.position[2] = -155.5;
	tileObject2.scale[0] = 10.0;
	tileObject2.scale[1] = 10.0;
	tileObject2.scale[2] = 10.0;
	tileObject2.rotation[0] = 1.6;
	tileObject2.rotation[1] = 0.0;
	tileObject2.rotation[2] = 0.0;		
		


	mainDogModel = new ModelLoader();
	mainDogModel.initialize();
	mainDogModel.loadModel('./Main_Dog.glb')
	.then
	(	
		() => 
		{
			models_loaded++;
    		console.log("Dog Model loading completed!");
    		console.log("Model Loaded : " + models_loaded + "/8");
			mainDogModel.autoPlayAnimation = true;
			mainDogModel.animationIndex = 75;
			mainDogModel.animationSpeed = 0.1;
			mainDogModel.playAnimation();
		}
	)
	.catch(
		(error) => 
		{
    		console.error("Dog Model loading error:", error);
		}
	);
	mainDogModel.position[0] = -9.6;
	mainDogModel.position[1] = -25.75;
	mainDogModel.position[2] = -73.0;
	mainDogModel.scale[0] = 0.47;
	mainDogModel.scale[1] = 0.47;
	mainDogModel.scale[2] = 0.47;
	mainDogModel.rotation[0] = 0.0;
	mainDogModel.rotation[1] = 1.6;
	mainDogModel.rotation[2] = 0.0;


	animalControlVanModel = new ModelLoader();
	animalControlVanModel.initialize();
	animalControlVanModel.loadModel('./AnimalControlCar.glb')
	.then
	(	
		() => 
		{
			models_loaded++;
    		console.log("animalControlVanModel loading completed!");
	    	console.log("Model Loaded : " + models_loaded + "/8");
		}
	)
	.catch(
		(error) => 
		{
    		console.error("animalControlVanModel loading error:", error);
		}
	);
	animalControlVanModel.position[0] = -4.8;
	animalControlVanModel.position[1] = -26.6;
	animalControlVanModel.position[2] = -44.6;
	animalControlVanModel.scale[0] = 1.0;
	animalControlVanModel.scale[1] = 1.0;
	animalControlVanModel.scale[2] = 1.0;
	animalControlVanModel.rotation[0] = 1.6;
	animalControlVanModel.rotation[1] = 3.1415;
	animalControlVanModel.rotation[2] = 0.0;		

	houseModel = new ModelLoader();
	houseModel.initialize();
	houseModel.loadModel('./american_house.glb')
	.then
	(	
		() => 
		{
			models_loaded++;
    		console.log("american_house Model loading completed!");
    		console.log("Model Loaded : " + models_loaded + "/8");
		}
	)
	.catch(
		(error) => 
		{
    		console.error("american_house Model loading error:", error);
		}
	);
	houseModel.position[0] = -14.0;
	houseModel.position[1] = -20.5;
	houseModel.position[2] = -172.0;
	houseModel.scale[0] = 0.005;
	houseModel.scale[1] = 0.005;
	houseModel.scale[2] = 0.005;
	houseModel.rotation[0] = 0.0;
	houseModel.rotation[1] = -1.6;
	houseModel.rotation[2] = 0.0;	


	huskyModel = new ModelLoader();
	huskyModel.initialize();
	huskyModel.loadModel('./Husky.glb')
	.then
	(	
		() => 
		{
			models_loaded++;
    		console.log("Husky Model loading completed!");
    		console.log("Model Loaded : " + models_loaded + "/8");
		}
	)
	.catch(
		(error) => 
		{
    		console.error("Husky Model loading error:", error);
		}
	);
	huskyModel.position[0] = -15.4;
	huskyModel.position[1] = -22.8;
	huskyModel.position[2] = -168.4;
	huskyModel.scale[0] = 1.1;
	huskyModel.scale[1] = 1.1;
	huskyModel.scale[2] = 1.1;
	huskyModel.rotation[0] = 0.0;
	huskyModel.rotation[1] = 0.0;
	huskyModel.rotation[2] = 0.0;


	womanModel = new ModelLoader();
	womanModel.initialize();
	womanModel.loadModel('./Woman_Petting.glb')
	.then
	(	
		() => 
		{
			models_loaded++;
    		console.log("Woman Model loading completed!");
    		console.log("Model Loaded : " + models_loaded + "/8");
			womanModel.autoPlayAnimation = true;
			womanModel.playAnimation(0);
			womanModel.animationSpeed = 0.1;
		}
	)
	.catch(
		(error) => 
		{
    		console.error("Woman Model loading error:", error);
		}
	);
	womanModel.position[0] = -15.0;
	womanModel.position[1] = -23.2;
	womanModel.position[2] = -169.0;
	womanModel.scale[0] = 1.0;
	womanModel.scale[1] = 1.0;
	womanModel.scale[2] = 1.0;
	womanModel.rotation[0] = 0.0;
	womanModel.rotation[1] = 0.0;
	womanModel.rotation[2] = 0.0;


	accidentCarModel = new ModelLoader();
	accidentCarModel.initialize();
	accidentCarModel.loadModel('./AccidentCar.glb')
	.then
	(	
		() => 
		{
			models_loaded++;
    		console.log("Accident Car Model loading completed!");
    		console.log("Model Loaded : " + models_loaded + "/8");
		}
	)
	.catch(
		(error) => 
		{
    		console.error("Accident Car Model loading error:", error);
		}
	);
	accidentCarModel.position[0] = 0.3;
	accidentCarModel.position[1] = -25.0;
	accidentCarModel.position[2] = -88.5;
	accidentCarModel.scale[0] = 0.4;
	accidentCarModel.scale[1] = 0.4;
	accidentCarModel.scale[2] = 0.4;
	accidentCarModel.rotation[0] = 4.7;
	accidentCarModel.rotation[1] = -6.3;
	accidentCarModel.rotation[2] = -1.5;

	// manModel = new ModelLoader();
	// manModel.initialize();
	// manModel.loadModel('./Man1.glb')
	// .then
	// (	
	// 	() => 
	// 	{
    // 		console.log("Man Model loading completed!");
	// 		manModel.autoPlayAnimation = true;
	// 		manModel.playAnimation(0);
	// 		manModel.animationSpeed = 0.1;
	// 	}
	// )
	// .catch(
	// 	(error) => 
	// 	{
    // 		console.error("Man Model loading error:", error);
	// 	}
	// );
	// manModel.position[0] = -8.3;
	// manModel.position[1] = -25.7;
	// manModel.position[2] = -70;
	// manModel.scale[0] = 0.3;
	// manModel.scale[1] = 0.3;
	// manModel.scale[2] = 0.3;
	// manModel.rotation[0] = 0.0;
	// manModel.rotation[1] = 3.1415;
	// manModel.rotation[2] = 0.0;


    ///////////////////////////////////////////

    // Demo related initializations
    masterScreenObject = new MasterScreen();
    masterScreenObject.initialize();

	textureScreenObject = new TextureScreen();
	textureScreenObject.initialize();

	// Effects Initialize
	atmosphericScatteringObject = new AtmosphericScattering();
	atmosphericScatteringObject.initialize();

	cloudsObject = new Clouds();
	cloudsObject.initialize();


	camera1 = new CatmullRomSpline(controlPoints1, 0.01); 
	camera1.generateCurve(); 



    // Depth related code
    gl.clearDepth(1.0);
    gl.enable(gl.DEPTH_TEST);
    gl.depthFunc(gl.LEQUAL);

	gl.enable(gl.BLEND);
	gl.blendFunc(gl.SRC_ALPHA, gl.ONE_MINUS_SRC_ALPHA);

    gl.clearColor(0.0, 0.0, 0.0, 1.0);

    canvasPerspectiveProjectionMatrix = mat4.create();

    resize(); 
}


function loadGLTexture(filename)
{
    var texture = gl.createTexture();
    texture.image = new Image();
    texture.image.src = filename;
    texture.loaded = false;
    texture.image.onload = function()
    {
        gl.bindTexture(gl.TEXTURE_2D, texture);
        gl.pixelStorei(gl.UNPACK_FLIP_Y_WEBGL, true);
        gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MAG_FILTER, gl.NEAREST);
        gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MIN_FILTER, gl.NEAREST);
        gl.texImage2D(gl.TEXTURE_2D, 0, gl.RGBA, gl.RGBA, gl.UNSIGNED_BYTE, texture.image);
        gl.generateMipmap(gl.TEXTURE_2D);
        gl.bindTexture(gl.TEXTURE_2D, null);
        texture.loaded = true;
    }

    return(texture);
}


function create_fbo(effect, FBO_WIDTH, FBO_HEIGHT)
{
    effect.height = FBO_HEIGHT;
    effect.width = FBO_WIDTH;

    effect.fbo = gl.createFramebuffer();
    gl.bindFramebuffer(gl.FRAMEBUFFER, effect.fbo);

    texture_fbo = gl.createTexture();
    gl.bindTexture(gl.TEXTURE_2D, texture_fbo);

	gl.pixelStorei(gl.UNPACK_FLIP_Y_WEBGL, true);

    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_S, gl.CLAMP_TO_EDGE);
    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_T, gl.CLAMP_TO_EDGE);
    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MAG_FILTER, gl.LINEAR);
    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MIN_FILTER, gl.LINEAR);

    gl.texImage2D(gl.TEXTURE_2D, 0, gl.RGBA8, FBO_WIDTH, FBO_HEIGHT, 0, gl.RGBA, gl.UNSIGNED_BYTE, null);
    //gl.texImage2D(gl.TEXTURE_2D, 0, gl.RGBA, gl.RGBA, gl.UNSIGNED_BYTE, null);

    gl.framebufferTexture2D(gl.FRAMEBUFFER, gl.COLOR_ATTACHMENT0, gl.TEXTURE_2D, texture_fbo, 0);

    effect.rbo = gl.createRenderbuffer();
    gl.bindRenderbuffer(gl.RENDERBUFFER, effect.rbo);

    gl.renderbufferStorage(gl.RENDERBUFFER, gl.DEPTH_COMPONENT16, FBO_WIDTH, FBO_HEIGHT);

    gl.framebufferRenderbuffer(gl.FRAMEBUFFER, gl.DEPTH_ATTACHMENT, gl.RENDERBUFFER, effect.rbo);

    if(gl.checkFramebufferStatus(gl.FRAMEBUFFER) != gl.FRAMEBUFFER_COMPLETE)
    {
        console.log("Framebuffer status is not complete.");
        return(-1);
    }

    gl.bindFramebuffer(gl.FRAMEBUFFER, null);

    return(texture_fbo);
}


function resize()
{
    // Code
    if(bFullscreen == true)
    {
        canvas.width = window.innerWidth;
        canvas.height = window.innerHeight;
    }
    else
    {
        canvas.width = canvas_original_width;
        canvas.height = canvas_original_height;
    }

    if(canvas.height <= 0)
    {
        canvas.height = 1;
    }

    gl.viewport(0.0, 0.0, canvas.width, canvas.height);

    mat4.perspective(canvasPerspectiveProjectionMatrix, 45.0, parseFloat(canvas.width)/parseFloat(canvas.height), 0.1, 1000.0);

}


function display()
{
	gl.clear(gl.COLOR_BUFFER_BIT | gl.DEPTH_BUFFER_BIT);

	masterScreenObject.draw();
	textureScreenObject.draw();
    
	requestAnimationFrame(display, canvas);
}


function update()
{

}


function uninitialize()
{
    textureTestObject.uninitialize();
    cubeTestObject.uninitialize();
    masterScreenObject.uninitialize();
}

	


class CatmullRomSpline 
{ 
	controlPoints = null;
	step = null; 
	curvePoints = null;
	index = 0;

	constructor(controlPoints = [], step = 0.05) 
	{ 
		this.controlPoints = controlPoints;  
		this.step = step; 
		this.curvePoints = []; 
	} 
	
	static interpolate(P0, P1, P2, P3, t) 
	{ 
		const t2 = t * t; 
		const t3 = t2 * t; 
		return P0.multiply(-0.5 * t3 + t2 - 0.5 * t).add(P1.multiply(1.5 * t3 - 2.5 * t2 + 1.0)).add(P2.multiply(-1.5 * t3 + 2.0 * t2 + 0.5 * t)).add(P3.multiply(0.5 * t3 - 0.5 * t2)); 
	}
	 
	generateCurve() 
	{ 
		this.curvePoints = [];
		for (let i = 0; i < this.controlPoints.length - 3; i++) 
		{ 
			for (let t = 0; t <= 1.0; t += this.step) 
			{ 
				const point = CatmullRomSpline.interpolate( this.controlPoints[i], this.controlPoints[i + 1], this.controlPoints[i + 2], this.controlPoints[i + 3], t ); 
				this.curvePoints.push(new Float3(point.x, point.y, point.z)); 
			} 
		}
		this.curvePoints.push(this.controlPoints[this.controlPoints.length - 1]); 
	} 
}; 


class MasterScreen
{
    // Pipeline related variables
    shaderProgramObject = null;

    vao = null;
    vbo_position = null;
    vbo_texcoord = null;

    // Uniforms 
    modelMatrixUniform = null;
    viewMatrixUniform = null;
    projectionMatrixUniform = null;
    textureSamplerUniform = null;
    radiusUniform = null;
    softnessUniform = null;

    // Resources
    fbo_texture = null;

    vignetteRadius = 0.0; 
    vignetteSoftness = 1.0;

    fade_flag = 0;
	scene = 0;
	timer = 0;


    // Methods
    initialize()
    {
        // Vertex Shader
        var vertexShaderSourceCode = 
        "#version 300 es" +
        "\n" +
        "precision highp float;" +
        "precision highp int;" +
        "\n" +
        "uniform mat4 uModelMatrix;" +
        "uniform mat4 uViewMatrix;" +
        "uniform mat4 uProjectionMatrix;" +
        "\n" +
        "in vec4 aPosition;" +
        "in vec2 aTexCoord;" +
        "out vec2 oTexCoord;" +
        "\n" +
        "void main(void)" +
        "{" +
        "   oTexCoord = aTexCoord;" +
        "   gl_Position = uProjectionMatrix * uViewMatrix * uModelMatrix * aPosition;" +
        "}";

        var vertexShaderObject = gl.createShader(gl.VERTEX_SHADER);
        gl.shaderSource(vertexShaderObject, vertexShaderSourceCode);
        gl.compileShader(vertexShaderObject);

        if(gl.getShaderParameter(vertexShaderObject, gl.COMPILE_STATUS) == false)
        {
            var error = gl.getShaderInfoLog(vertexShaderObject);
            if(error.length > 0)
            {
                var log = "Vertex Shader Compilation Error : " + error;
                alert(log); 
            }
            this.uninitialize();
        }
        else
        {
            console.log("Vartex Shader Compiled Successfully!\n");
        }

        // Fragment Shader
        var fragmentShaderSourceCode = 
        "#version 300 es" +
        "\n" +
        "precision highp float;" +
        "precision highp int;" +
        "\n" +
        "uniform sampler2D uTextureSampler;" +
        "uniform float uRadius;" +
        "uniform float uSoftness;" +
        "\n" +
        "in vec2 oTexCoord;" +
        "out vec4 FragColor;" +
        "\n" +
        "void main(void)" +
        "{" +
        "	FragColor = texture(uTextureSampler, oTexCoord);" +
        "   vec2 screenpos = oTexCoord * vec2(1.0, 1.0);" +
        "   float dist = length(screenpos - 0.5);" +
        "   float vignette = smoothstep(uRadius, uRadius - uSoftness, dist);" +
        "   FragColor.rgb = mix(FragColor.rgb, FragColor.rgb * vignette, 1.0);" +
        "}";

        var fragmentShaderObject = gl.createShader(gl.FRAGMENT_SHADER);
        gl.shaderSource(fragmentShaderObject, fragmentShaderSourceCode);
        gl.compileShader(fragmentShaderObject);

        if(gl.getShaderParameter(fragmentShaderObject, gl.COMPILE_STATUS) == false)
        {
            var error = gl.getShaderInfoLog(fragmentShaderObject);
            if(error.length > 0)
            {
                var log = "Fragment Shader Compilation Error : " + error;
                alert(log); 
            }
            this.uninitialize();
        }
        else
        {
            console.log("Fragment Shader Compiled Successfully!\n");
        }

        // Shader Program
        this.shaderProgramObject = gl.createProgram();
        gl.attachShader(this.shaderProgramObject, vertexShaderObject);
        gl.attachShader(this.shaderProgramObject, fragmentShaderObject);

        gl.bindAttribLocation(this.shaderProgramObject, VertexAttributeEnum.AMC_ATTRIBUTE_POSITION, "aPosition");
        gl.bindAttribLocation(this.shaderProgramObject, VertexAttributeEnum.AMC_ATTRIBUTE_TEXCOORD, "aTexCoord");

        gl.linkProgram(this.shaderProgramObject);

        if(gl.getProgramParameter(this.shaderProgramObject, gl.LINK_STATUS) == false)
        {
            var error = gl.getProgramInfoLog(this.shaderProgramObject);
            if(error.length > 0)
            {
                var log = "Shader Program Linking Error : " + error;
                alert(log); 
            }
            this.uninitialize();
        }
        else
        {
            console.log("Shader Program Linked Successfully!\n");
        }

        // Uniform 
        this.modelMatrixUniform = gl.getUniformLocation(this.shaderProgramObject, "uModelMatrix");
        this.viewMatrixUniform = gl.getUniformLocation(this.shaderProgramObject, "uViewMatrix");
	    this.projectionMatrixUniform = gl.getUniformLocation(this.shaderProgramObject, "uProjectionMatrix");
        this.textureSamplerUniform = gl.getUniformLocation(this.shaderProgramObject, "uTextureSampler");
        this.radiusUniform = gl.getUniformLocation(this.shaderProgramObject, "uRadius");
        this.softnessUniform = gl.getUniformLocation(this.shaderProgramObject, "uSoftness");

        // Geometry Attribute Declarations
        var position = new Float32Array
        ([
	    	1.0, 1.0, 0.0,
	    	-1.0, 1.0, 0.0,
	    	-1.0, -1.0, 0.0,
	    	1.0, -1.0, 0.0
        ]);

        var texcoord = new Float32Array
        ([
            1.0, 1.0,
            0.0, 1.0,
            0.0, 0.0,
            1.0, 0.0
        ]);


        // VAO
        this.vao = gl.createVertexArray();
        gl.bindVertexArray(this.vao);

            this.vbo_position = gl.createBuffer();
            gl.bindBuffer(gl.ARRAY_BUFFER, this.vbo_position);

                gl.bufferData(gl.ARRAY_BUFFER, position, gl.STATIC_DRAW);
                gl.vertexAttribPointer(VertexAttributeEnum.AMC_ATTRIBUTE_POSITION, 3, gl.FLOAT, false, 0, 0);
                gl.enableVertexAttribArray(VertexAttributeEnum.AMC_ATTRIBUTE_POSITION);

            gl.bindBuffer(gl.ARRAY_BUFFER, null);

            this.vbo_texcoord = gl.createBuffer();
            gl.bindBuffer(gl.ARRAY_BUFFER, this.vbo_texcoord);

                gl.bufferData(gl.ARRAY_BUFFER, texcoord, gl.STATIC_DRAW);
                gl.vertexAttribPointer(VertexAttributeEnum.AMC_ATTRIBUTE_TEXCOORD, 2, gl.FLOAT, false, 0, 0);
                gl.enableVertexAttribArray(VertexAttributeEnum.AMC_ATTRIBUTE_TEXCOORD);

            gl.bindBuffer(gl.ARRAY_BUFFER, null);

        gl.bindVertexArray(null);


        // Initialize Scene which is going to be Texture.
        mainRenderingObject = new RenderScene();
        // Create FBO texture with FBO width & height.
        this.fbo_texture = create_fbo(mainRenderingObject, 2560, 1440);
        mainRenderingObject.initialize();  
    }

    draw()
    {
        mainRenderingObject.draw();
        resize();
        gl.clearColor(0.0, 0.0, 0.0, 1.0);
        gl.clear(gl.COLOR_BUFFER_BIT | gl.DEPTH_BUFFER_BIT);

        gl.useProgram(this.shaderProgramObject);

            // Transformation
            var modelMatrix = mat4.create();
            var viewMatrix = mat4.create();

            mat4.scale(modelMatrix, modelMatrix, [2.1, 1.12, 1.0]);
            mat4.translate(viewMatrix, viewMatrix, [0.0, 0.0, -2.0]);

            gl.uniformMatrix4fv(this.modelMatrixUniform, false, modelMatrix);
            gl.uniformMatrix4fv(this.viewMatrixUniform, false, viewMatrix);
            gl.uniformMatrix4fv(this.projectionMatrixUniform, false, canvasPerspectiveProjectionMatrix);

            gl.uniform1f(this.radiusUniform, this.vignetteRadius);
            gl.uniform1f(this.softnessUniform, this.vignetteSoftness);

            gl.activeTexture(gl.TEXTURE0);
            gl.bindTexture(gl.TEXTURE_2D, this.fbo_texture);
            gl.uniform1i(this.textureSamplerUniform, 0);

            gl.bindVertexArray(this.vao);

                gl.drawArrays(gl.TRIANGLE_FAN, 0, 4);

            gl.bindVertexArray(null);

            gl.bindTexture(gl.TEXTURE_2D, null);

        gl.useProgram(null);

        this.update();
    }

    update()
    {
		// Check Demo started
        if(start_demo == true)
        {
			// First Scene : Running from Animal Control Car
			if(this.scene == 0)
			{
				// First scene opening vignette
            	if(this.fade_flag == 0)
            	{
                	if(this.vignetteRadius < 1.0)
                	{
                	    this.vignetteRadius += 0.1;
						if(this.vignetteRadius >= 1.0)
                		{
                		    this.fade_flag = 1;
                		}
					}
            	}
            	else if(this.fade_flag == 1)
            	{
					// Dog started running and animal control car behind him
					if(mainDogModel.position[2] < -80.0)
					{
						// change scene
						if(this.vignetteRadius > 0.0)
						{
                	    	this.vignetteRadius -= 0.1;
							if(this.vignetteRadius <= 0.0)
                			{
								mainDogModel.position[2] = -161.3;
								mainDogModel.position[1] = -23.10;
								mainDogModel.position[0] = 4.0;
								mainDogModel.rotation[1] = -1.6;
								mainDogModel.scale[0] *= 1.02;
								mainDogModel.scale[1] *= 1.02;
								mainDogModel.scale[2] *= 1.02;
								cameraPosition[0] = 2.0; 
								cameraPosition[1] = -22.5; 
								cameraPosition[2] = -160.0; 
								cameraPosition[3] = 1730.0; 
								cameraPosition[4] = 0.0; 
								cameraPosition[5] = -1000.0; 

								this.scene = 1;
                			    this.fade_flag = 0;
                			}
						}
					}
            	}
			}
			// Second Scene : Slow Running and stopping near bunglow & eating bread
			else if(this.scene == 1)
			{
				// Second scene opening vignette
            	if(this.fade_flag == 0)
            	{
                	if(this.vignetteRadius < 1.0)
                	{
                	    this.vignetteRadius += 0.1;
						if(this.vignetteRadius >= 1.0)
                		{
                		    this.fade_flag = 1;
                		}
					}
            	}
				else if(this.fade_flag == 1)
            	{
					// Saw petting domestic dog
					if(mainDogModel.animationIndex == 118)
					{
						if(this.timer < 2000)
						{
							// change scene
							if(this.vignetteRadius > 0.0)
							{
                	    		this.vignetteRadius -= 0.02;
								if(this.vignetteRadius <= 0.0)
                				{
									this.timer = 0;

									mainDogModel.position[0] = -15.32;
									mainDogModel.position[1] = -23.2;
									mainDogModel.position[2] = -168.5;
									mainDogModel.scale[0] = 1.20262;
									mainDogModel.scale[1] = 1.20262;
									mainDogModel.scale[2] = 1.20262;
									mainDogModel.rotation[1] = 1.6;

									cameraPosition[0] = -14.92;
									cameraPosition[1] = -22.5;
									cameraPosition[2] = -163.;
									cameraPosition[3] = 0.0;
									cameraPosition[4] = 0.0;
									cameraPosition[5] = -1000.0;

									this.scene = 2;
                				    this.fade_flag = 0;
                				}
							}
						}
					}
            	}
			}
			// Third Scene : Seeing himself getting pet
			else if(this.scene == 2)
			{
				// Third scene opening vignette
            	if(this.fade_flag == 0)
            	{
                	if(this.vignetteRadius < 0.75)
                	{
                	    this.vignetteRadius += 0.03;
						if(this.vignetteRadius >= 0.75)
                		{
                		    this.fade_flag = 1;
                		}
					}
            	}
				else if(this.fade_flag == 1)
            	{
					// Woke up from dream
					if(this.timer < 300)
					{
						this.timer++;
					}
					else if(this.timer >= 300)
					{
						// change scene
						if(this.vignetteRadius > 0.0)
						{
                			this.vignetteRadius -= 0.01;
							if(this.vignetteRadius <= 0.0)
                			{ 
								cameraPosition[0] = -16.92;
								cameraPosition[1] = -22.5;
								cameraPosition[2] = -161.0;
								cameraPosition[3] = 1790;
								cameraPosition[4] = 0.0;
								cameraPosition[5] = -1000.0;

								mainDogModel.position[0] = -14.22;
								mainDogModel.position[1] = -23.1;
								mainDogModel.position[2] = -161.3;
								mainDogModel.scale[0] = 0.5546800000000002;
								mainDogModel.scale[1] = 0.5546800000000002;
								mainDogModel.scale[2] = 0.5546800000000002;
								mainDogModel.rotation[0] = 0.0;
								mainDogModel.rotation[1] = -2.2;
								mainDogModel.rotation[2] = 0.0;

								animalControlVanModel.position[0] = 0.0;
								animalControlVanModel.position[1] = -23.1;
								animalControlVanModel.position[2] = -163.0;
								animalControlVanModel.scale[0] = 0.8;
								animalControlVanModel.scale[1] = 0.8;
								animalControlVanModel.scale[2] = 0.8;
								animalControlVanModel.rotation[0] = 1.6;
								animalControlVanModel.rotation[1] = 3.2;
								animalControlVanModel.rotation[2] = 1.6;

								this.scene = 3;
                			    this.fade_flag = 0;
                			}
						}
					}
            	}
			}
			// Fourth Scene : Woke up from dream, saw behind animal control car getting near, started running again
			else if(this.scene == 3)
			{
				// Fourth scene opening vignette
            	if(this.fade_flag == 0)
            	{
                	if(this.vignetteRadius < 1.0)
                	{
                	    this.vignetteRadius += 0.01;
						if(this.vignetteRadius >= 1.0)
                		{
                		    this.fade_flag = 1;
                		}
					}
            	}
				else if(this.fade_flag == 1)
            	{
					// Started Running similar as first scene
					if(mainDogModel.position[0] < -16.0)
					{
						// change scene
						if(this.vignetteRadius > 0.0)
						{
                	    	this.vignetteRadius -= 0.01;
							if(this.vignetteRadius <= 0.0)
                			{
								animalControlVanModel.position[0] = 30.1;
								animalControlVanModel.position[1] = -24.8;
								animalControlVanModel.position[2] = -102.6;

								mainDogModel.position[0] = 20.7;
								mainDogModel.position[1] = -24.9;
								mainDogModel.position[2] = -101.8;

								cameraPosition[0] = 18.28;
								cameraPosition[1] = -24.5;
								cameraPosition[2] = -101;
								cameraPosition[3] = 9465;
								cameraPosition[4] = 0;
								cameraPosition[5] = -1000;

								this.scene = 4;
                			    this.fade_flag = 0;
                			}
						}
					}
            	}
			}
			// Fifth scene : Running from footpath, crossing road, accident
			else if(this.scene == 4)
			{
				// Fifth scene opening vignette
            	if(this.fade_flag == 0)
            	{
                	if(this.vignetteRadius < 1.0)
                	{
                	    this.vignetteRadius += 0.01;
						if(this.vignetteRadius >= 1.0)
                		{
                		    this.fade_flag = 1;
                		}
					}
            	}
				else if(this.fade_flag == 1)
            	{
					// Hit by car
					if(accidentCarModel.position[2] <= -98.0)
					{
						// change scene
						if(this.vignetteRadius > 0.0)
						{
                	    	this.vignetteRadius -= 0.01;
							if(this.vignetteRadius <= 0.0)
                			{
								mainDogModel.isAnimating = false;

								mainDogModel.rotation[0] = 0.0;
								mainDogModel.rotation[1] = -1.6;
								mainDogModel.rotation[2] = 13.9;

								cameraPosition[0] = 0.16;
								cameraPosition[1] = -23.5;
								cameraPosition[2] = -102.0;
								cameraPosition[3] = 0.16;
								cameraPosition[4] = -1000.0;
								cameraPosition[5] = 0.0;

								this.scene = 5;
                			    this.fade_flag = 0;
                			}
						}
					}
            	}
			}
			// sixth & last scene : Dead on road, blood spreading
			else if(this.scene == 5)
			{
				// Sixth scene opening vignette
            	if(this.fade_flag == 0)
            	{
                	if(this.vignetteRadius < 1.0)
                	{
                	    this.vignetteRadius += 0.01;
						if(this.vignetteRadius >= 1.0)
                		{
                		    this.fade_flag = 1;
                		}
					}
            	}
				else if(this.fade_flag == 1)
            	{
					// // Camera Upto particular height
					// if(cameraPosition[1] >= -10.0)
					// {
					// 	// change scene
					// 	if(this.vignetteRadius > 0.0)
					// 	{
                	//     	this.vignetteRadius -= 0.01;
					// 		if(this.vignetteRadius <= 0.0)
                	// 		{
					// 			start_outro = true;	
					// 			this.scene = 6;
                	// 		    this.fade_flag = 0;
                	// 		}
					// 	}
					// }
            	}
			}
        }
    }

    uninitialize()
    {
        if(this.shaderProgramObject)
        {
            gl.useProgram(this.shaderProgramObject);
            var shaderObjects = gl.getAttachedShaders(this.shaderProgramObject);
            if(shaderObjects && shaderObjects.length > 0)
            {
                for(let i = 0; i < shaderObjects.length; i++)
                {
                    gl.detachShader(this.shaderProgramObject, shaderObjects[i]);
                    gl.deleteShader(shaderObjects[i]);
                    shaderObjects[i] = null;
                }
            }

            gl.useProgram(null);
            gl.deleteProgram(this.shaderProgramObject);
            this.shaderProgramObject = null;
        }

        if(this.vbo_texcoord)
        {
            gl.deleteBuffer(this.vbo_texcoord);
            this.vbo_texcoord = null;
        }

        if(this.vbo_position)
        {
            gl.deleteBuffer(this.vbo_position);
            this.vbo_position = null;
        }

        if(this.vao)
        {
            gl.deleteVertexArray(this.vao);
            this.vao = null;
        }

        if (this.fbo_texture) 
        {
            gl.deleteTextures(this.fbo_texture);
            this.fbo_texture = null;
        }
    }
};


class TextureScreen
{
    // Pipeline related variables
    shaderProgramObject = null;

    vao = null;
    vbo_position = null;
    vbo_texcoord = null;

    // Uniforms 
    modelMatrixUniform = null;
    viewMatrixUniform = null;
    projectionMatrixUniform = null;
    textureSamplerUniform = null;
    radiusUniform = null;
    softnessUniform = null;

    // Resources
    logo_texture = null;
    title_texture = null;
	group_members_texture = null;
	music_texture = null;
	reference_texture = null;
	valuable_guidance_texture = null;
	ignited_by_texture = null;
	thank_you_texture = null;
	texture_index = 0;  

    vignetteRadius = 0.0; 
    vignetteSoftness = 1.0;
    fade_flag = 0;


    // Methods
    initialize()
    {
        // Vertex Shader
        var vertexShaderSourceCode = 
        "#version 300 es" +
        "\n" +
        "precision highp float;" +
        "precision highp int;" +
        "\n" +
        "uniform mat4 uModelMatrix;" +
        "uniform mat4 uViewMatrix;" +
        "uniform mat4 uProjectionMatrix;" +
        "\n" +
        "in vec4 aPosition;" +
        "in vec2 aTexCoord;" +
        "out vec2 oTexCoord;" +
        "\n" +
        "void main(void)" +
        "{" +
        "   oTexCoord = aTexCoord;" +
        "   gl_Position = uProjectionMatrix * uViewMatrix * uModelMatrix * aPosition;" +
        "}";

        var vertexShaderObject = gl.createShader(gl.VERTEX_SHADER);
        gl.shaderSource(vertexShaderObject, vertexShaderSourceCode);
        gl.compileShader(vertexShaderObject);

        if(gl.getShaderParameter(vertexShaderObject, gl.COMPILE_STATUS) == false)
        {
            var error = gl.getShaderInfoLog(vertexShaderObject);
            if(error.length > 0)
            {
                var log = "Vertex Shader Compilation Error : " + error;
                alert(log); 
            }
            this.uninitialize();
        }
        else
        {
            console.log("Vartex Shader Compiled Successfully!\n");
        }

        // Fragment Shader
        var fragmentShaderSourceCode = 
        "#version 300 es" +
        "\n" +
        "precision highp float;" +
        "precision highp int;" +
        "\n" +
        "uniform sampler2D uTextureSampler;" +
        "uniform float uRadius;" +
        "uniform float uSoftness;" +
        "\n" +
        "in vec2 oTexCoord;" +
        "out vec4 FragColor;" +
        "\n" +
        "void main(void)" +
        "{" +
        "	FragColor = texture(uTextureSampler, oTexCoord);" +
        "   vec2 screenpos = oTexCoord * vec2(1.0, 1.0);" +
        "   float dist = length(screenpos - 0.5);" +
        "   float vignette = smoothstep(uRadius, uRadius - uSoftness, dist);" +
        "   FragColor.rgb = mix(FragColor.rgb, FragColor.rgb * vignette, 1.0);" +
        "   if(FragColor.r < 0.1 && FragColor.g < 0.1 && FragColor.b < 0.1)" +
        "   {" +
        "   	FragColor[3] = 0.0;" +
        "   }" +
        "   else" +
        "   {" +
        "   	FragColor[3] = 1.0;" +
        "   }" +
        "}";

        var fragmentShaderObject = gl.createShader(gl.FRAGMENT_SHADER);
        gl.shaderSource(fragmentShaderObject, fragmentShaderSourceCode);
        gl.compileShader(fragmentShaderObject);

        if(gl.getShaderParameter(fragmentShaderObject, gl.COMPILE_STATUS) == false)
        {
            var error = gl.getShaderInfoLog(fragmentShaderObject);
            if(error.length > 0)
            {
                var log = "Fragment Shader Compilation Error : " + error;
                alert(log); 
            }
            this.uninitialize();
        }
        else
        {
            console.log("Fragment Shader Compiled Successfully!\n");
        }

        // Shader Program
        this.shaderProgramObject = gl.createProgram();
        gl.attachShader(this.shaderProgramObject, vertexShaderObject);
        gl.attachShader(this.shaderProgramObject, fragmentShaderObject);

        gl.bindAttribLocation(this.shaderProgramObject, VertexAttributeEnum.AMC_ATTRIBUTE_POSITION, "aPosition");
        gl.bindAttribLocation(this.shaderProgramObject, VertexAttributeEnum.AMC_ATTRIBUTE_TEXCOORD, "aTexCoord");

        gl.linkProgram(this.shaderProgramObject);

        if(gl.getProgramParameter(this.shaderProgramObject, gl.LINK_STATUS) == false)
        {
            var error = gl.getProgramInfoLog(this.shaderProgramObject);
            if(error.length > 0)
            {
                var log = "Shader Program Linking Error : " + error;
                alert(log); 
            }
            this.uninitialize();
        }
        else
        {
            console.log("Shader Program Linked Successfully!\n");
        }

        // Uniform 
        this.modelMatrixUniform = gl.getUniformLocation(this.shaderProgramObject, "uModelMatrix");
        this.viewMatrixUniform = gl.getUniformLocation(this.shaderProgramObject, "uViewMatrix");
	    this.projectionMatrixUniform = gl.getUniformLocation(this.shaderProgramObject, "uProjectionMatrix");
        this.textureSamplerUniform = gl.getUniformLocation(this.shaderProgramObject, "uTextureSampler");
        this.radiusUniform = gl.getUniformLocation(this.shaderProgramObject, "uRadius");
        this.softnessUniform = gl.getUniformLocation(this.shaderProgramObject, "uSoftness");

        // Geometry Attribute Declarations
        var position = new Float32Array
        ([
	    	1.0, 1.0, 0.0,
	    	-1.0, 1.0, 0.0,
	    	-1.0, -1.0, 0.0,
	    	1.0, -1.0, 0.0
        ]);

        var texcoord = new Float32Array
        ([
            1.0, 1.0,
            0.0, 1.0,
            0.0, 0.0,
            1.0, 0.0
        ]);


        // VAO
        this.vao = gl.createVertexArray();
        gl.bindVertexArray(this.vao);

            this.vbo_position = gl.createBuffer();
            gl.bindBuffer(gl.ARRAY_BUFFER, this.vbo_position);

                gl.bufferData(gl.ARRAY_BUFFER, position, gl.STATIC_DRAW);
                gl.vertexAttribPointer(VertexAttributeEnum.AMC_ATTRIBUTE_POSITION, 3, gl.FLOAT, false, 0, 0);
                gl.enableVertexAttribArray(VertexAttributeEnum.AMC_ATTRIBUTE_POSITION);

            gl.bindBuffer(gl.ARRAY_BUFFER, null);

            this.vbo_texcoord = gl.createBuffer();
            gl.bindBuffer(gl.ARRAY_BUFFER, this.vbo_texcoord);

                gl.bufferData(gl.ARRAY_BUFFER, texcoord, gl.STATIC_DRAW);
                gl.vertexAttribPointer(VertexAttributeEnum.AMC_ATTRIBUTE_TEXCOORD, 2, gl.FLOAT, false, 0, 0);
                gl.enableVertexAttribArray(VertexAttributeEnum.AMC_ATTRIBUTE_TEXCOORD);

            gl.bindBuffer(gl.ARRAY_BUFFER, null);

        gl.bindVertexArray(null);

		this.logo_texture = loadGLTexture("./Framebuffer_Intro.png");
    	this.title_texture = loadGLTexture("./Awaara_Title.png");  
    }

    draw()
    {
        gl.useProgram(this.shaderProgramObject);

            // Transformation
            var modelMatrix = mat4.create();
            var viewMatrix = mat4.create();

            mat4.scale(modelMatrix, modelMatrix, [2.1, 1.12, 1.0]);
            mat4.translate(viewMatrix, viewMatrix, [0.0, 0.0, -1.99]);

            gl.uniformMatrix4fv(this.modelMatrixUniform, false, modelMatrix);
            gl.uniformMatrix4fv(this.viewMatrixUniform, false, viewMatrix);
            gl.uniformMatrix4fv(this.projectionMatrixUniform, false, canvasPerspectiveProjectionMatrix);

            gl.uniform1f(this.radiusUniform, this.vignetteRadius);
            gl.uniform1f(this.softnessUniform, this.vignetteSoftness);

            gl.activeTexture(gl.TEXTURE0);
			if(this.texture_index == 0)
			{
            	gl.bindTexture(gl.TEXTURE_2D, this.logo_texture);
			}
			else if(this.texture_index == 1)
			{
            	gl.bindTexture(gl.TEXTURE_2D, this.title_texture);
			}
            gl.uniform1i(this.textureSamplerUniform, 0);

            gl.bindVertexArray(this.vao);

                gl.drawArrays(gl.TRIANGLE_FAN, 0, 4);

            gl.bindVertexArray(null);

            gl.bindTexture(gl.TEXTURE_2D, null);

        gl.useProgram(null);

        this.update();
    }

    update()
    {
		// Check Demo started
        if(start_demo == true)
        {
			// First Texture : Logo
			if(this.texture_index == 0)
			{
				// Open vignette for logo texture
            	if(this.fade_flag == 0)
            	{
					// When first scene on masterScreenObject is visible
					if(masterScreenObject.scene == 0 && masterScreenObject.fade_flag == 1)
					{
                		if(this.vignetteRadius < 1.0)
                		{
                		    this.vignetteRadius += 0.1;
							if(this.vignetteRadius >= 1.0)
                			{
                			    this.fade_flag = 1;
                			}
						}
					}
            	}
            	else if(this.fade_flag == 1)
            	{
					// No furthur condition to be checked other than this.fade_flag 
					if(this.vignetteRadius > 0.0)
					{
                		this.vignetteRadius -= 0.1;
						if(this.vignetteRadius <= 0.0)
                		{
							this.texture_index = 1;
                		    this.fade_flag = 0;
                		}
					}
            	}
			}
			// Second Texture : Awaara title
			else if(this.texture_index == 1)
			{
				// Open vignette for title texture
            	if(this.fade_flag == 0)
            	{
					// Camera stopped at Dog
					if(camera1.index >= camera1.curvePoints.length - 30)
					{
                		if(this.vignetteRadius < 1.0)
                		{
                		    this.vignetteRadius += 0.01;
							if(this.vignetteRadius >= 1.0)
                			{
                			    this.fade_flag = 1;
                			}
						}
					}
            	}
				else if(this.fade_flag == 1)
            	{
					// No furthur condition to be checked other than this.fade_flag 
					if(this.vignetteRadius > 0.0)
					{
                		this.vignetteRadius -= 0.01;
						if(this.vignetteRadius <= 0.0)
                		{
							this.texture_index = 2;
                		    this.fade_flag = 0;
                		}
					}
            	}
			}
			// Third texture : Group Members
			else if(this.texture_index == 2)
			{
				// Third texture opening vignette
            	if(this.fade_flag == 0)
            	{
					// Flag check to start outro
					if(start_outro == true)
					{
                		if(this.vignetteRadius < 1.0)
                		{
                		    this.vignetteRadius += 0.001;
							if(this.vignetteRadius >= 1.0)
                			{
                			    this.fade_flag = 1;
                			}
						}
					}
            	}
				else if(this.fade_flag == 1)
            	{
					// No furthur condition to be checked other than this.fade_flag 
					if(this.vignetteRadius > 0.0)
					{
                		this.vignetteRadius -= 0.001;
						if(this.vignetteRadius <= 0.0)
                		{
							this.texture_index = 3;
                		    this.fade_flag = 0;
                		}
					}
            	}
			}
			// Fourth Texture : Music Track
			else if(this.texture_index == 3)
			{
				// Fourth texture opening vignette
            	if(this.fade_flag == 0)
            	{
                	if(this.vignetteRadius < 1.0)
                	{
                	    this.vignetteRadius += 0.001;
						if(this.vignetteRadius >= 1.0)
                		{
                		    this.fade_flag = 1;
                		}
					}
            	}
				else if(this.fade_flag == 1)
            	{
					// No furthur condition to be checked other than this.fade_flag 
					if(this.vignetteRadius > 0.0)
					{
                		this.vignetteRadius -= 0.001;
						if(this.vignetteRadius <= 0.0)
                		{
							this.texture_index = 4;
                		    this.fade_flag = 0;
                		}
					}
            	}
			}
			// Fifth texture : References
			else if(this.texture_index == 4)
			{
				// Fifth texture opening vignette
            	if(this.fade_flag == 0)
            	{
                	if(this.vignetteRadius < 1.0)
                	{
                	    this.vignetteRadius += 0.001;
						if(this.vignetteRadius >= 1.0)
                		{
                		    this.fade_flag = 1;
                		}
					}
            	}
				else if(this.fade_flag == 1)
            	{
					// No furthur condition to be checked other than this.fade_flag 
					if(this.vignetteRadius > 0.0)
					{
                		this.vignetteRadius -= 0.001;
						if(this.vignetteRadius <= 0.0)
                		{
							this.texture_index = 5;
                		    this.fade_flag = 0;
                		}
					}
            	}
			}
			// sixth texture : Valuable Guidance
			else if(this.texture_index == 5)
			{
				// Sixth texture opening vignette
            	if(this.fade_flag == 0)
            	{
                	if(this.vignetteRadius < 1.0)
                	{
                	    this.vignetteRadius += 0.001;
						if(this.vignetteRadius >= 1.0)
                		{
                		    this.fade_flag = 1;
                		}
					}
            	}
				else if(this.fade_flag == 1)
            	{
					// No furthur condition to be checked other than this.fade_flag 
					if(this.vignetteRadius > 0.0)
					{
                		this.vignetteRadius -= 0.001;
						if(this.vignetteRadius <= 0.0)
                		{
							this.texture_index = 6;
                		    this.fade_flag = 0;
                		}
					}
            	}
			}
			// seventh texture : Ignited By
			else if(this.texture_index == 6)
			{
				// Sixth texture opening vignette
            	if(this.fade_flag == 0)
            	{
                	if(this.vignetteRadius < 1.0)
                	{
                	    this.vignetteRadius += 0.001;
						if(this.vignetteRadius >= 1.0)
                		{
                		    this.fade_flag = 1;
                		}
					}
            	}
				else if(this.fade_flag == 1)
            	{
					// No furthur condition to be checked other than this.fade_flag 
					if(this.vignetteRadius > 0.0)
					{
                		this.vignetteRadius -= 0.001;
						if(this.vignetteRadius <= 0.0)
                		{
							this.texture_index = 7;
                		    this.fade_flag = 0;
                		}
					}
            	}
			}
			// eighth & last texture : Thank You
			else if(this.texture_index == 7)
			{
				// Sixth texture opening vignette
            	if(this.fade_flag == 0)
            	{
                	if(this.vignetteRadius < 1.0)
                	{
                	    this.vignetteRadius += 0.001;
						if(this.vignetteRadius >= 1.0)
                		{
                		    this.fade_flag = 1;
                		}
					}
            	}
				else if(this.fade_flag == 1)
            	{
					// No furthur condition to be checked other than this.fade_flag 
					if(this.vignetteRadius > 0.0)
					{
                		this.vignetteRadius -= 0.001;
						if(this.vignetteRadius <= 0.0)
                		{
							this.texture_index = 8;
                		    this.fade_flag = 0;
                		}
					}
            	}
			}
        }		
    }

    uninitialize()
    {
        if(this.shaderProgramObject)
        {
            gl.useProgram(this.shaderProgramObject);
            var shaderObjects = gl.getAttachedShaders(this.shaderProgramObject);
            if(shaderObjects && shaderObjects.length > 0)
            {
                for(let i = 0; i < shaderObjects.length; i++)
                {
                    gl.detachShader(this.shaderProgramObject, shaderObjects[i]);
                    gl.deleteShader(shaderObjects[i]);
                    shaderObjects[i] = null;
                }
            }

            gl.useProgram(null);
            gl.deleteProgram(this.shaderProgramObject);
            this.shaderProgramObject = null;
        }

        if(this.vbo_texcoord)
        {
            gl.deleteBuffer(this.vbo_texcoord);
            this.vbo_texcoord = null;
        }

        if(this.vbo_position)
        {
            gl.deleteBuffer(this.vbo_position);
            this.vbo_position = null;
        }

        if(this.vao)
        {
            gl.deleteVertexArray(this.vao);
            this.vao = null;
        }

    	if (this.logo_texture) 
    	{
    		gl.deleteTextures(this.logo_texture);
    		this.logo_texture = null;
    	}
		
    	if (this.title_texture) 
    	{
    		gl.deleteTextures(this.title_texture);
    		this.title_texture = null;
    	}
    }
};


class RenderScene
{
    // Resources
    perspectiveProjectionMatrix = null;

    // FBO
    fbo = null;
    rbo = null;
    height = null;
    width = null;  

	// Resources
    timer = 0;
	camera = [0.0, 0.0, 0.0, 0.0, 0.0, -1000.0];


    // Methods
    initialize()
    {
        this.perspectiveProjectionMatrix = mat4.create();
        gl.clearColor(0.0, 0.0, 0.0, 1.0);
        this.resize();
    }

    resize()
    {
        gl.viewport(0.0, 0.0, this.width, this.height);
        mat4.perspective(this.perspectiveProjectionMatrix, 45.0, parseFloat(this.width)/parseFloat(this.height), 0.1, 1000.0);
    }

    draw()
    {
        gl.bindFramebuffer(gl.FRAMEBUFFER, this.fbo);
        gl.clearColor(0.0, 0.0, 0.0, 1.0);
        this.resize();
        gl.clear(gl.COLOR_BUFFER_BIT | gl.DEPTH_BUFFER_BIT);

		let now = performance.now() * 0.001;
		
		///////////////////////////////////////

		cityModel.draw(this.perspectiveProjectionMatrix, this.camera);
		
		mainDogModel.deltaSeconds = now - mainDogModel.lastTime;
		if(mainDogModel.deltaSeconds > 0.1)
		{
			mainDogModel.deltaSeconds = 0.1;
		}    
		mainDogModel.update(mainDogModel.deltaSeconds);		
		mainDogModel.draw(this.perspectiveProjectionMatrix, this.camera);

		// sideDogModel.deltaSeconds = now - sideDogModel.lastTime;
		// if(sideDogModel.deltaSeconds > 0.1)
		// {
		// 	sideDogModel.deltaSeconds = 0.1;
		// }    
		// sideDogModel.update(sideDogModel.deltaSeconds);		
		// sideDogModel.draw(this.perspectiveProjectionMatrix, this.camera);			
		animalControlVanModel.draw(this.perspectiveProjectionMatrix, this.camera);

		tileObject1.draw(this.perspectiveProjectionMatrix, this.camera);
		tileObject2.draw(this.perspectiveProjectionMatrix, this.camera);
		houseModel.draw(this.perspectiveProjectionMatrix, this.camera);

		if(masterScreenObject.scene == 1)
		{
			huskyModel.draw(this.perspectiveProjectionMatrix, this.camera);
		}

		if(masterScreenObject.scene == 1 || masterScreenObject.scene == 2)
		{
			womanModel.deltaSeconds = now - womanModel.lastTime;
			if(womanModel.deltaSeconds > 0.1)
			{
				womanModel.deltaSeconds = 0.1;
			}    
			womanModel.update(womanModel.deltaSeconds);
			womanModel.draw(this.perspectiveProjectionMatrix, this.camera);	
		}

		if(masterScreenObject.scene >= 4)
		{
			accidentCarModel.draw(this.perspectiveProjectionMatrix, this.camera);
		}

		// manModel.deltaSeconds = now - manModel.lastTime;
		// if(manModel.deltaSeconds > 0.1)
		// {
		// 	manModel.deltaSeconds = 0.1;
		// }    
		// manModel.update(manModel.deltaSeconds);
		// manModel.draw(this.perspectiveProjectionMatrix, this.camera);	


		///////////////////////////////////////////

        // Render Effects here
		atmosphericScatteringObject.draw(this.perspectiveProjectionMatrix, this.camera);
		// cloudsObject.draw(this.perspectiveProjectionMatrix, this.camera);

        gl.bindFramebuffer(gl.FRAMEBUFFER, null);

        this.update();
    }

    update()
    {
		// First Scene
		if(masterScreenObject.scene == 0)
		{
			// Intro Logo Done
			if(textureScreenObject.texture_index == 1)
			{
				// Camera Trace
				if(camera1.index < camera1.curvePoints.length - 30)
				{
					this.camera[0] = camera1.curvePoints[camera1.index].x;
					this.camera[1] = camera1.curvePoints[camera1.index].y;
					this.camera[2] = camera1.curvePoints[camera1.index].z;
					this.camera[3] = 0.0;
					this.camera[4] = 0.0;
					this.camera[5] = -1000.0;
					camera1.index++;
				}
			}
			else if(textureScreenObject.texture_index == 2)
			{
				// Change animation of dog from sniff to stand 
				if(this.timer <= 0 && mainDogModel.animationIndex != 35)
				{
					mainDogModel.animationIndex = 35;
					mainDogModel.animationSpeed = 0.1;
					mainDogModel.playAnimation();
				}
				// Start timer to stop Animation of standing 
				else if(mainDogModel.animationIndex == 35)
				{
					this.timer++;
					// Standing Animation stopped
					if(this.timer >= 200)
					{	
						animalControlVanModel.position[2] -= 0.04;
						animalControlVanModel.position[1] += 0.0011;
						animalControlVanModel.position[0] -= 0.0012;

						if(animalControlVanModel.position[2] > -65.0)
						{
							this.camera[0] = camera1.curvePoints[camera1.index].x;
							this.camera[1] = camera1.curvePoints[camera1.index].y;
							this.camera[2] = camera1.curvePoints[camera1.index].z;
							this.camera[3] = 200.0;
							this.camera[4] = 0.0;
							this.camera[5] = 1000.0;
						}
						else if(animalControlVanModel.position[2] <= -65.0)
						{
							this.camera[0] = camera1.curvePoints[camera1.index].x;
							this.camera[1] = camera1.curvePoints[camera1.index].y;
							this.camera[2] = camera1.curvePoints[camera1.index].z;
							this.camera[3] = 0.0;
							this.camera[4] = 0.0;
							this.camera[5] = -1000.0;
							if(mainDogModel.animationIndex != 79)
							{
								mainDogModel.animationIndex = 79;
								mainDogModel.animationSpeed = 0.1;
								mainDogModel.playAnimation();
							}							
						}
					}
				}
				else if(mainDogModel.animationIndex == 79)
				{
					animalControlVanModel.position[2] -= 0.04;
					animalControlVanModel.position[1] += 0.0011;
					animalControlVanModel.position[0] -= 0.0012;

					if(mainDogModel.position[0] < -8.6)
					{
						mainDogModel.position[0] += 0.02;
						if(mainDogModel.position[0] >= -8.6)
						{
							mainDogModel.rotation[1] = 3.1415;
						}
					}
					else
					{
						mainDogModel.position[2] -= 0.03;
						mainDogModel.position[1] += 0.0014;
						mainDogModel.position[0] -= 0.001;					
					}
				}
			}
		}
		// Second Scene
		else if(masterScreenObject.scene == 1)
		{	
			if(mainDogModel.position[0] > -14.5)
			{
				if(cameraPosition[0] > -16.0)
				{
					cameraPosition[0] -= 0.02;
				}

				mainDogModel.position[0] -= 0.02;
				mainDogModel.position[2] += 0.0001;
				if(mainDogModel.position[0] <= -14.5)
				{
					if(mainDogModel.animationIndex != 92)
					{
						mainDogModel.animationIndex = 92;
						mainDogModel.animationSpeed = 0.1;
						mainDogModel.playAnimation();
						this.timer = 0;
					}
				}
			}

			if(mainDogModel.animationIndex == 92)
			{			
				this.timer++;
				if(this.timer >= 200)
				{
					cameraPosition[0] = -14.92;
					cameraPosition[1] = -22.5;
					cameraPosition[2] = -159.5;
					cameraPosition[3] = 0.0;
					cameraPosition[4] = 0.0;
					cameraPosition[5] = -1000.0;

					mainDogModel.animationIndex = 118;
					mainDogModel.animationSpeed = 0.01;
					mainDogModel.playAnimation();

					console.log(mainDogModel.position);
					console.log(mainDogModel.scale);
					console.log(mainDogModel.rotation);
					mainDogModel.rotation[1] = -2.2;
				}
			}

			this.camera[0] = cameraPosition[0];
			this.camera[1] = cameraPosition[1];
			this.camera[2] = cameraPosition[2];
			this.camera[3] = cameraPosition[3];
			this.camera[4] = cameraPosition[4];
			this.camera[5] = cameraPosition[5];
		}
		// Third Scene
		else if(masterScreenObject.scene == 2)
		{
			this.camera[0] = cameraPosition[0];
			this.camera[1] = cameraPosition[1];
			this.camera[2] = cameraPosition[2];
			this.camera[3] = cameraPosition[3];
			this.camera[4] = cameraPosition[4];
			this.camera[5] = cameraPosition[5];	
		}
		// Fourth Scene
		else if(masterScreenObject.scene == 3)
		{
			animalControlVanModel.position[0] -= 0.03;
			if(animalControlVanModel.position[0] < -10.0)
			{
				mainDogModel.rotation[1] = -1.6;
				if(mainDogModel.animationIndex != 79)
				{
					mainDogModel.animationIndex = 79;
					mainDogModel.animationSpeed = 0.1;
					mainDogModel.playAnimation();
				}
				mainDogModel.position[0] -= 0.03;
				cameraPosition[0] -= 0.03;			
			}

			this.camera[0] = cameraPosition[0];
			this.camera[1] = cameraPosition[1];
			this.camera[2] = cameraPosition[2];
			this.camera[3] = cameraPosition[3];
			this.camera[4] = cameraPosition[4];
			this.camera[5] = cameraPosition[5];	
		}	
		// Fifth Scene
		else if(masterScreenObject.scene == 4)
		{
			if(mainDogModel.position[0] > 0.2)
			{
				this.timer = 0;
				animalControlVanModel.position[0] -= 0.035;
				animalControlVanModel.position[1] -= 0.00025;

				mainDogModel.position[0] -= 0.03;
				mainDogModel.position[1] -= 0.00025;

				cameraPosition[0] -= 0.03;
				if(cameraPosition[0] < 5.0)
				{
					if(cameraPosition[2] != -106.0)
					{
						cameraPosition[0] += 2.4;
					}
					cameraPosition[2] = -106.0;
					cameraPosition[3] = cameraPosition[0];
					cameraPosition[4] = 0.0;
					cameraPosition[5] = 1000.0;
				}

				if(cameraPosition[0] < 7.0)
				{
					if(accidentCarModel.position[2] > -99.9)
					{
						accidentCarModel.position[2] -= 0.04;
					}
				}
			}

			this.camera[0] = cameraPosition[0];
			this.camera[1] = cameraPosition[1];
			this.camera[2] = cameraPosition[2];
			this.camera[3] = cameraPosition[3];
			this.camera[4] = cameraPosition[4];
			this.camera[5] = cameraPosition[5];	
		}
		// Sixth Scene
		else if(masterScreenObject.scene == 5)
		{
			this.camera[0] = cameraPosition[0];
			this.camera[1] = cameraPosition[1];
			this.camera[2] = cameraPosition[2];
			this.camera[3] = cameraPosition[3];
			this.camera[4] = cameraPosition[4];
			this.camera[5] = cameraPosition[5];	
		}	
    }

    uninitialize()
    {
        if (this.rbo) 
        {
            gl.deleteRenderbuffers(this.rbo);
            this.rbo = null;
        }

        if (this.fbo) 
        {
            gl.deleteFramebuffers(this.fbo);
            this.fbo = null;
        }
    }
};


class AtmosphericScattering
{
    // Pipeline related variables
    shaderProgramObject = null;

    vao = null;
    vbo = null;

    // Uniforms 
    modelMatrixUniform = null;
    viewMatrixUniform = null;
    projectionMatrixUniform = null;
	viewPositionUniform = null;
	sunPositionUniform = null;
	exposureUniform = null;
	objectTypeUniform = null;

    // Resources
    sphere = null;
    texture = null;

	sunPosition = [0.0, 0.0, -10000.0];
	sunAngle = -10.0;


    // Methods
    initialize()
    {
        // Vertex Shader
        var vertexShaderSourceCode = 
        "#version 300 es" +
        "\n" +
        "precision highp float;" +
        "precision highp int;" +
        "\n" +
        "uniform mat4 uModelMatrix;" +
        "uniform mat4 uViewMatrix;" +
        "uniform mat4 uProjectionMatrix;" +
        "\n" +
        "in vec3 aPosition;" +
        "in vec3 aNormal;" +
        "\n" +
        "out vec3 FragPosition;" +
        "out vec3 FragNormal;" +
        "\n" +
        "void main(void)" +
        "{" +
        "   FragPosition = vec3(uModelMatrix * vec4(aPosition, 1.0));" +
        "   FragNormal = mat3(transpose(inverse(uModelMatrix))) * aNormal;" +
        "   gl_Position = uProjectionMatrix * uViewMatrix * vec4(FragPosition, 1.0);" +
        "}";


        var vertexShaderObject = gl.createShader(gl.VERTEX_SHADER);
        gl.shaderSource(vertexShaderObject, vertexShaderSourceCode);
        gl.compileShader(vertexShaderObject);

        if(gl.getShaderParameter(vertexShaderObject, gl.COMPILE_STATUS) == false)
        {
            var error = gl.getShaderInfoLog(vertexShaderObject);
            if(error.length > 0)
            {
                var log = "Vertex Shader Compilation Error : " + error;
                alert(log); 
            }
            this.uninitialize();
        }
        else
        {
            console.log("Vartex Shader Compiled Successfully!\n");
        }

        // Fragment Shader
        var fragmentShaderSourceCode = 
        "#version 300 es" +
        "\n" +
        "precision highp float;" +
        "precision highp int;" +
        "\n" +
        "in vec3 FragPosition;" +
        "in vec3 FragNormal;" +
        "\n" +
        "out vec4 FragColor;" +
        "\n" +
        "uniform vec3 uViewPos;" +
        "uniform vec3 uSunPos;" +
        "uniform float uExposure;" +
        "uniform int uObjectType;" +
        "\n" +
        "const float PI = 3.14159265359;" +
        "const vec3 betaR = vec3(5.8e-6, 13.5e-6, 33.1e-6);" +
        "const vec3 betaM = vec3(21e-6);" +
        "const float Hr = 8000.0;" +
        "const float Hm = 1200.0;" +
        "const float g = 0.76;" +
        "const float earthRadius = 180.0;" +
        "const float atmosphereRadius = 200.0;" +
        "\n" +
        "float phaseRayleigh(float cosTheta)" +
        "{" +
        "	return((3.0/(16.0*PI))*(1.0 + cosTheta*cosTheta));" +
        "}" +
        "\n" +
        "float phaseMie(float cosTheta)" +
        "{" +
        "	float g2 = g*g;" +
        "	float denom = pow(1.0 + g2 - 2.0*g*cosTheta, 1.5);" +
        "	return((3.0/(8.0*PI))*((1.0-g2)/(2.0+g2))*(1.0 + cosTheta*cosTheta)/denom);" +
        "}" +
        "\n" +
		"float atmosphericDensity(vec3 position)" +
		"{" +
		"   float height = length(position) - earthRadius;" +
		"   height = max(0.0, height);" +
		"   return(exp(-height / 20.0));" +
		"}" +
		"\n" +
		"vec3 computeScattering(vec3 viewDir, vec3 sunDir, vec3 position)" +
		"{" +
		"	float cosTheta = dot(viewDir, sunDir);" +
		"   float distFromCenter = length(position);" +
		"   float heightAboveSurface = distFromCenter - earthRadius;" +
		"   heightAboveSurface = max(0.0, heightAboveSurface);" +
		"   float heightKm = heightAboveSurface / 10.0;" +
		"   float opticalDepthR = exp(-heightKm * 1000.0 / Hr);" +
		"   float opticalDepthM = exp(-heightKm * 1000.0 / Hm);" +
		"	vec3 rayleigh = betaR * phaseRayleigh(cosTheta) * opticalDepthR;" +
		"	vec3 mie = betaM * phaseMie(cosTheta) * opticalDepthM;" +
		"   float sunAltitude = sunDir.y;" +
		"	float sunIntensity = max(0.0, sunAltitude + 0.3);" +
		"   sunIntensity = pow(sunIntensity, 0.8);" +
		"	return((rayleigh + mie) * sunIntensity * 18000.0);" +
		"}" +
		"\n" +
        "void main(void)" +
        "{" +
		"	vec3 viewDir = normalize(FragPosition - uViewPos);" +
		"	vec3 sunDir = normalize(uSunPos);" +
		"	vec3 color = computeScattering(viewDir, sunDir, FragPosition);" +
		"	float horizonFactor = pow(1.0 - abs(viewDir.y), 3.0);" +
		"	vec3 horizonColor = vec3(2.8, 1.2, 0.45) * horizonFactor * 1.5;" +
		"   float sunVisibility = smoothstep(-0.2, 0.3, sunDir.y);" +
		"	color += horizonColor * sunVisibility * 1.5;" +
		"	if(uObjectType == 1)" +
		"	{" +
		"		vec3 seaTint = vec3(0.02, 0.12, 0.18);" +
		"		float fresnel = pow(1.0 - max(dot(-viewDir, normalize(FragNormal)), 0.0), 5.0);" +
		"		color = mix(seaTint, color, 0.25) * (0.6 + 0.4*fresnel);" +
		"	}" +
		"	float sunAngle = max(dot(viewDir, sunDir), 0.0);" +
		"	float sunDisk = smoothstep(0.9999, 1.0, sunAngle);" +
		"	color += vec3(3.5, 1.8, 0.55) * sunDisk * 5.0;" +
		"	vec3 mapped = vec3(1.0) - exp(-color * uExposure);" +
		"	mapped = pow(mapped, vec3(1.0/2.2));" +
		"	FragColor = vec4(mapped, 1.0);" +
        "}";



		// const fragmentShaderSourceCode =
    	// "#version 300 es\n" +
    	// "precision highp float;\n" +
    	// "\n" +
    	// "in vec3 FragPosition;            // world-space position (uModel * aPos)\n" +
    	// "in vec3 FragNormal;            // transformed normal\n" +
    	// "out vec4 FragColor;\n" +
    	// "\n" +
    	// "uniform vec3 uViewPos;\n" +
    	// "uniform vec3 uSunPos;\n" +
    	// "uniform float uExposure;\n" +
    	// "\n" +
    	// "const float PI = 3.14159265359;\n" +
    	// "const vec3 betaR = vec3(5.8e-6, 13.5e-6, 33.1e-6);\n" +
    	// "const vec3 betaM = vec3(21e-6);\n" +
    	// "const float Hr = 8000.0; // in meters - scale parameter (we will scale coordinates)\n" +
    	// "const float Hm = 1200.0;\n" +
    	// "const float g = 0.76;\n" +
    	// "\n" +
    	// "float phaseRayleigh(float cosTheta) {\n" +
    	// "  return (4.0/(17.0*PI))*(2.0 + cosTheta*cosTheta);\n" +
    	// "}\n" +
    	// "\n" +
    	// "float phaseMie(float cosTheta) {\n" +
    	// "  float g2 = g*g;\n" +
    	// "  float denom = pow(1.0 + g2 - 2.0*g*cosTheta, 1.5);\n" +
    	// "  return (3.0/(8.0*PI))*((1.0-g2)/(2.0+g2))*(1.0 + cosTheta*cosTheta)/denom;\n" +
    	// "}\n" +
    	// "\n" +
    	// "vec3 computeScattering(vec3 viewDir, vec3 sunDir, float heightKm) {\n" +
    	// "  float cosTheta = dot(viewDir, sunDir);\n" +
    	// "  float opticalDepthR = exp(-heightKm * 1000.0 / Hr); // heightKm -> meters\n" +
    	// "  float opticalDepthM = exp(-heightKm * 1000.0 / Hm);\n" +
    	// "  vec3 rayleigh = betaR * phaseRayleigh(cosTheta) * opticalDepthR;\n" +
    	// "  vec3 mie = betaM * phaseMie(cosTheta) * opticalDepthM;\n" +
    	// "  // simple sun intensity curve: if surface faces sun produce more\n" +
    	// "  float sunDot = clamp(dot(FragNormal, sunDir), 0.5, 1.0);\n" +
    	// "  float sunIntensity = pow(sunDot, 0.5) * 0.5;\n" +
    	// "  return (rayleigh + mie) * sunIntensity * 25000.0; // scale up to visible range\n" +
    	// "}\n" +
    	// "\n" +
    	// "void main() {\n" +
    	// "  vec3 viewDir = normalize(FragPosition - uViewPos);\n" +
    	// "  vec3 sunDir = normalize(uSunPos - FragPosition);\n" +
    	// "  // Height above sea plane assumed at y=0\n" +
    	// "  float height = FragPosition.y; // world units (we will treat units as kilometers)\n" +
    	// "  float heightKm = height; // if you want meters, scale accordingly in computeScattering\n" +
    	// "\n" +
    	// "  vec3 color = computeScattering(viewDir, sunDir, max(0.0, heightKm));\n" +
    	// "\n" +
    	// "  // Calculate sun elevation for color transitions\n" +
    	// "  vec3 sunDirFromView = normalize(uSunPos - uViewPos);\n" +
    	// "  float sunElevation = sunDirFromView.y; // -1 to 1, where 1 is overhead\n" +
    	// "  \n" +
    	// "  // GRADUAL transition from sunrise orange to midday blue\n" +
    	// "  // Extended range for slower, more natural transition\n" +
    	// "  float transitionFactor = smoothstep(-0.2, 0.5, sunElevation);\n" +
    	// "  \n" +
    	// "  // Define color shifts based on sun elevation\n" +
    	// "  vec3 sunriseAtmosTint = vec3(1.8, 0.9, 0.4);   // Warm sunrise\n" +
    	// "  vec3 middayAtmosTint = vec3(0.38, 0.68, 1.4);    // Blue midday sky\n" +
    	// "  \n" +
    	// "  // Apply atmospheric color tint that changes with sun position\n" +
    	// "  vec3 atmosphericTint = mix(sunriseAtmosTint, middayAtmosTint, transitionFactor);\n" +
    	// "  color *= atmosphericTint * 1.3;\n" +
    	// "  \n" +
    	// "  // Horizon glow with color transition\n" +
    	// "  float horizonFactor = pow(1.0 - abs(dot(normalize(FragNormal), vec3(0.0,1.0,0.0))), 2.5) * 0.5;\n" +
    	// "  \n" +
    	// "  // Horizon colors that transition from warm to cool\n" +
    	// "  vec3 horizonSunrise = vec3(1.75, 0.88, 0.32) * 2.3;  // Warm orange\n" +
    	// "  vec3 horizonMidday = vec3(0.6, 0.9, 1.4) * 1.8;      // Light blue\n" +
    	// "  \n" +
    	// "  vec3 horizonColor = mix(horizonSunrise, horizonMidday, transitionFactor);\n" +
    	// "  \n" +
    	// "  // Fade horizon intensity as sun rises\n" +
    	// "  float horizonIntensity = (1.0 - transitionFactor * 0.65);\n" +
    	// "  color += horizonColor * clamp(dot(sunDir, vec3(0.0,1.0,0.0))+0.2, 0.0, 1.0) * horizonIntensity;\n" +
    	// "  \n" +
    	// "  // Add zenith blue enhancement - more blue overhead when sun is high\n" +
    	// "  float zenithFactor = pow(max(viewDir.y, 0.0), 2.0);\n" +
    	// "  vec3 zenithBlue = vec3(0.3, 0.6, 1.8) * zenithFactor * transitionFactor * 2.5;\n" +
    	// "  color += zenithBlue;\n" +
    	// "\n" +
    	// "  // Sun color: orange when low, white-yellow when high\n" +
    	// "  vec3 sunColorLow = vec3(3.0, 1.5, 0.5);      // Orange sunrise\n" +
    	// "  vec3 sunColorHigh = vec3(0.8, 0.5, 0.2);      // White-yellow midday\n" +
    	// "  vec3 sunColor = mix(sunColorLow, sunColorHigh, smoothstep(-0.1, 0.5, sunElevation));\n" +
    	// "  \n" +
    	// "  // Sun disk with color that changes based on elevation\n" +
    	// "  float sunAngle = clamp(dot(viewDir, sunDirFromView), 0.0, 1.0);\n" +
    	// "  float sunCore = smoothstep(0.9997, 1.0, sunAngle);\n" +
    	// "  float sunDisk = smoothstep(0.9998, 1.0, sunAngle);\n" +
    	// "  \n" +
    	// "  float sunBrightness = 1.0 + (transitionFactor * 0.5);\n" +
    	// "  color += sunColor * sunDisk * 150.0 * sunBrightness;\n" +
    	// "  color += sunColor * sunCore * 600.0 * sunBrightness;\n" +
    	// "  \n" +
    	// "  // Add subtle sun glow\n" +
    	// "  float sunGlow = pow(sunAngle, 4.0) * 1.5;\n" +
    	// "  color += sunColor * sunGlow * 0.5;\n" +
    	// "\n" +
    	// "  // HDR exposure tone mapping: simple exposure or Reinhard-like\n" +
    	// "  vec3 mapped = vec3(1.0) - exp(-color * uExposure);\n" +
    	// "  // mapped = mapped/(mapped + vec3(1.0));\n" +
    	// "  mapped = pow(mapped, vec3(1.0/2.2));\n" +
    	// "  FragColor = vec4(mapped, 1.0);\n" +
    	// "}\n";		


        var fragmentShaderObject = gl.createShader(gl.FRAGMENT_SHADER);
        gl.shaderSource(fragmentShaderObject, fragmentShaderSourceCode);
        gl.compileShader(fragmentShaderObject);

        if(gl.getShaderParameter(fragmentShaderObject, gl.COMPILE_STATUS) == false)
        {
            var error = gl.getShaderInfoLog(fragmentShaderObject);
            if(error.length > 0)
            {
                var log = "Fragment Shader Compilation Error : " + error;
                alert(log); 
            }
            this.uninitialize();
        }
        else
        {
            console.log("Fragment Shader Compiled Successfully!\n");
        }

        // Shader Program
        this.shaderProgramObject = gl.createProgram();
        gl.attachShader(this.shaderProgramObject, vertexShaderObject);
        gl.attachShader(this.shaderProgramObject, fragmentShaderObject);

        gl.bindAttribLocation(this.shaderProgramObject, VertexAttributeEnum.AMC_ATTRIBUTE_POSITION, "aPosition");
        gl.bindAttribLocation(this.shaderProgramObject, VertexAttributeEnum.AMC_ATTRIBUTE_NORMAL, "aNormal");

        gl.linkProgram(this.shaderProgramObject);

        if(gl.getProgramParameter(this.shaderProgramObject, gl.LINK_STATUS) == false)
        {
            var error = gl.getProgramInfoLog(this.shaderProgramObject);
            if(error.length > 0)
            {
                var log = "Shader Program Linking Error : " + error;
                alert(log); 
            }
            this.uninitialize();
        }
        else
        {
            console.log("Shader Program Linked Successfully!\n");
        }

        // Uniform 
        this.modelMatrixUniform = gl.getUniformLocation(this.shaderProgramObject, "uModelMatrix");
        this.viewMatrixUniform = gl.getUniformLocation(this.shaderProgramObject, "uViewMatrix");
	    this.projectionMatrixUniform = gl.getUniformLocation(this.shaderProgramObject, "uProjectionMatrix");
	    this.viewPositionUniform = gl.getUniformLocation(this.shaderProgramObject, "uViewPos");
	    this.sunPositionUniform = gl.getUniformLocation(this.shaderProgramObject, "uSunPos");
	    this.exposureUniform = gl.getUniformLocation(this.shaderProgramObject, "uExposure");
	    this.objectTypeUniform = gl.getUniformLocation(this.shaderProgramObject, "uObjectType");

        // Geometry Attribute Declarations
    	this.sphere = new Mesh();
    	makeSphere(this.sphere, 1.0, 30, 30);

    }

    draw(perspectiveProjectionMatrix, camPos)
    {
        gl.useProgram(this.shaderProgramObject);

            // Transformation
            var modelMatrix = mat4.create();
			mat4.scale(modelMatrix, modelMatrix, [500.0, 500.0, 500.0]);

            var viewMatrix = mat4.create();
			mat4.lookAt(viewMatrix, [camPos[0], camPos[1], camPos[2]], [camPos[3], camPos[4], camPos[5]], [0.0, 1.0, 0.0]);

            gl.uniformMatrix4fv(this.modelMatrixUniform, false, modelMatrix);
            gl.uniformMatrix4fv(this.viewMatrixUniform, false, viewMatrix);
            gl.uniformMatrix4fv(this.projectionMatrixUniform, false, perspectiveProjectionMatrix);

			gl.uniform3fv(this.viewPositionUniform, camPos);
			gl.uniform3fv(this.sunPositionUniform, this.sunPosition);

			gl.uniform1f(this.exposureUniform, 2.2); 

			this.sphere.draw();

        gl.useProgram(null);

        this.update();
    }

    update()
    {
		if(start_demo == true)
		{
			this.sunAngle += 0.03;
    		if (this.sunAngle > 360.0)
			{
				this.sunAngle = this.sunAngle - 360.0;
			}

			let radius = 800.0;
    		let rad = (this.sunAngle * 3.141592) / 180.0;

			let y = radius * Math.sin(rad) * 0.5;
			let z = -radius * Math.cos(rad);

    		this.sunPosition[1] = y;
    		this.sunPosition[2] = z;
		}
    }

    uninitialize()
    {
        if(this.shaderProgramObject)
        {
            gl.useProgram(this.shaderProgramObject);
            var shaderObjects = gl.getAttachedShaders(this.shaderProgramObject);
            if(shaderObjects && shaderObjects.length > 0)
            {
                for(let i = 0; i < shaderObjects.length; i++)
                {
                    gl.detachShader(this.shaderProgramObject, shaderObjects[i]);
                    gl.deleteShader(shaderObjects[i]);
                    shaderObjects[i] = null;
                }
            }

            gl.useProgram(null);
            gl.deleteProgram(this.shaderProgramObject);
            this.shaderProgramObject = null;
        }
    }    
};


class Clouds
{
	// Pipeline related variables 
	shaderProgramObject = null; 
	vao = null; 
	vbo = null; 
	
	// Uniforms 
	modelMatrixUniform = null;
    viewMatrixUniform = null;
    projectionMatrixUniform = null;
	timeUniform = null; 

	// Resources
	time = 0.0;
	
	// Methods 
	initialize() 
	{ 
		// Vertex Shader 
		const vertexShaderSourceCode = 
		"#version 300 es" +
        "\n" +
        "precision highp float;" +
        "precision highp int;" +
        "\n" +
		"in vec3 aPosition;" +
		"in vec2 aTexcoord;" +
        "\n" +		
        "uniform mat4 uModelMatrix;" +
        "uniform mat4 uViewMatrix;" +
        "uniform mat4 uProjectionMatrix;" +
        "\n" +
		"out vec2 oTexcoord;" +
        "\n" +
		"void main()" +
		"{" +
        "   oTexcoord = aTexcoord;" +
        "   gl_Position = uProjectionMatrix * uViewMatrix * uModelMatrix * vec4(aPosition, 1.0);" +
		"}";
		
        var vertexShaderObject = gl.createShader(gl.VERTEX_SHADER);
        gl.shaderSource(vertexShaderObject, vertexShaderSourceCode);
        gl.compileShader(vertexShaderObject);

        if(gl.getShaderParameter(vertexShaderObject, gl.COMPILE_STATUS) == false)
        {
            var error = gl.getShaderInfoLog(vertexShaderObject);
            if(error.length > 0)
            {
                var log = "Vertex Shader Compilation Error : " + error;
                alert(log); 
            }
            this.uninitialize();
        }
        else
        {
            console.log("Vertex Shader Compiled Successfully!\n");
        }
		
		// Fragment Shader 
		const fragmentShaderSourceCode = 
		"#version 300 es" +
        "\n" +
        "precision highp float;" +
        "precision highp int;" +
        "\n" +
		"in vec2 oTexcoord;" +
        "\n" +
		"uniform float uTime;" +
        "\n" +
		"out vec4 FragColor; " +
        "\n" +
		"const float cloudscale = 1.1;" +
		"const float speed = 0.02;" +
		"const float clouddark = 0.0;" +
		"const float cloudlight = 5.0;" +
		"const float cloudcover = 0.01;" +
		"const float cloudalpha = 1.0;" +
		"const mat2 m = mat2(1.6, 1.2, -1.2, 1.6);" +
        "\n" +
		"vec2 hash(vec2 p)" +
		"{" +
		"	p = vec2(dot(p, vec2(127.1, 311.7)), dot(p, vec2(269.5,183.3)));" +
		"	return -1.0 + 2.0 * fract(sin(p) * 43758.5453123);" +
		"}" +
        "\n" +
		"float noise(in vec2 p)" +
		"{" +
		"	const float K1 = 0.366025404;" +
		"	const float K2 = 0.211324865;" +
		"	vec2 i = floor(p + (p.x + p.y) * K1);" +
		"	vec2 a = p - i + (i.x + i.y) * K2;" +
		"	vec2 o = (a.x > a.y) ? vec2(1.0,0.0) : vec2(0.0,1.0);" +
		"	vec2 b = a - o + K2;" +
		"	vec2 c = a - 1.0 + 2.0 * K2;" +
		"	vec3 h = max(0.5 - vec3(dot(a,a), dot(b,b), dot(c,c)), 0.0);" +
		"	vec3 n = h*h*h*h*vec3(dot(a,hash(i+0.0)), dot(b,hash(i+o)), dot(c,hash(i+1.0)));" +
		"	return dot(n, vec3(70.0));" +
		"}" +
        "\n" +
		"float fbm(vec2 n)" +
		"{" +
		"	float total = 0.0, amplitude = 0.1;" +
		"	for (int i = 0; i < 7; i++)" +
		"	{" +
		"		total += noise(n) * amplitude; n = m * n;" +
		"		amplitude *= 0.4;" +
		"	}" +
		"	return total;" +
		"}" +
        "\n" +
		"void main()" +
		"{" +
		"	vec2 oTexcoord_coord = oTexcoord * cloudscale;" +
		"	float time = uTime * speed;" +
		"	float q = fbm(oTexcoord_coord * 0.5);" +
		"	float r = 0.0;" +
		"	oTexcoord_coord -= q - time;" +
		"	float weight = 0.8;" +
		"	for (int i = 0; i < 8; i++)" +
		"	{" +
		"		r += abs(weight * noise(oTexcoord_coord));" +
		"		oTexcoord_coord = m * oTexcoord_coord + time;" +
		"		weight *= 0.7;" +
		"	}" +
		"	float f = 0.0;" +
		"	oTexcoord_coord = oTexcoord * cloudscale;" +
		"	oTexcoord_coord -= q - time;" +
		"	weight = 0.7;" +
		"	for (int i = 0; i < 8; i++)" +
		"	{" +
		"		f += weight * noise(oTexcoord_coord);" +
		"		oTexcoord_coord = m * oTexcoord_coord + time;" +
		"		weight *= 0.6;" +
		"	}" +
		"	f *= r + f;" +
		"	float c = 0.0;" +
		"	time = uTime * speed * 2.0;" +
		"	oTexcoord_coord = oTexcoord * cloudscale * 2.0;" +
		"	oTexcoord_coord -= q - time;" +
		"	weight = 0.4;" +
		"	for (int i = 0; i < 7; i++)" +
		"	{" +
		"		c += weight * noise(oTexcoord_coord);" +
		"		oTexcoord_coord = m * oTexcoord_coord + time;" +
		"		weight *= 0.6;" +
		"	}" +
		"	float c1 = 0.0;" +
		"	time = uTime * speed * 3.0;" +
		"	oTexcoord_coord = oTexcoord * cloudscale * 3.0;" +
		"	oTexcoord_coord -= q - time;" +
		"	weight = 0.4;" +
		"	for (int i = 0; i < 7; i++)" +
		"	{" +
		"		c1 += abs(weight * noise(oTexcoord_coord));" +
		"		oTexcoord_coord = m * oTexcoord_coord + time;" +
		"		weight *= 0.6;" +
		"	}" +
		"	c += c1;" +
		"	vec3 cloudcolour = vec3(1.1, 1.1, 1.0) * clamp((clouddark + cloudlight * c), 0.0, 1.0);" +
		"	f = cloudcover + cloudalpha * f * r;" +
		"	float cloudAlpha = clamp(f + c, 0.0, 1.0);" +
		"	FragColor = vec4(cloudcolour, cloudAlpha);" +
		"}";
			
        var fragmentShaderObject = gl.createShader(gl.FRAGMENT_SHADER);
        gl.shaderSource(fragmentShaderObject, fragmentShaderSourceCode);
        gl.compileShader(fragmentShaderObject);

        if(gl.getShaderParameter(fragmentShaderObject, gl.COMPILE_STATUS) == false)
        {
            var error = gl.getShaderInfoLog(fragmentShaderObject);
            if(error.length > 0)
            {
                var log = "Fragment Shader Compilation Error : " + error;
                alert(log); 
            }
            this.uninitialize();
        }
        else
        {
            console.log("Fragment Shader Compiled Successfully!\n");
        }
		
        // Shader Program
        this.shaderProgramObject = gl.createProgram();
        gl.attachShader(this.shaderProgramObject, vertexShaderObject);
        gl.attachShader(this.shaderProgramObject, fragmentShaderObject);

        gl.bindAttribLocation(this.shaderProgramObject, VertexAttributeEnum.AMC_ATTRIBUTE_POSITION, "aPosition");
        gl.bindAttribLocation(this.shaderProgramObject, VertexAttributeEnum.AMC_ATTRIBUTE_TEXCOORD, "aTexcoord");

        gl.linkProgram(this.shaderProgramObject);

        if(gl.getProgramParameter(this.shaderProgramObject, gl.LINK_STATUS) == false)
        {
            var error = gl.getProgramInfoLog(this.shaderProgramObject);
            if(error.length > 0)
            {
                var log = "Shader Program Linking Error : " + error;
                alert(log); 
            }
            this.uninitialize();
        }
        else
        {
            console.log("Shader Program Linked Successfully!\n");
        }

        // Uniform 
        this.modelMatrixUniform = gl.getUniformLocation(this.shaderProgramObject, "uModelMatrix");
        this.viewMatrixUniform = gl.getUniformLocation(this.shaderProgramObject, "uViewMatrix");
	    this.projectionMatrixUniform = gl.getUniformLocation(this.shaderProgramObject, "uProjectionMatrix");
	    this.timeUniform = gl.getUniformLocation(this.shaderProgramObject, "uTime");
		
        // Geometry Attribute Declarations
        var quad = new Float32Array
        ([
	        1.0, 1.0, 0.0,     0.0, 0.0,
	        -1.0, 1.0, 0.0,    1.0, 0.0,
	        -1.0, -1.0, 0.0,   1.0, 1.0,
	        1.0, -1.0, 0.0,    0.0, 1.0
        ]);

        // VAO
        this.vao = gl.createVertexArray();
        gl.bindVertexArray(this.vao);

            this.vbo = gl.createBuffer();
            gl.bindBuffer(gl.ARRAY_BUFFER, this.vbo);

                gl.bufferData(gl.ARRAY_BUFFER, quad, gl.STATIC_DRAW);
                gl.vertexAttribPointer(VertexAttributeEnum.AMC_ATTRIBUTE_POSITION, 3, gl.FLOAT, false, 5 * 4, 0 * 4);
                gl.enableVertexAttribArray(VertexAttributeEnum.AMC_ATTRIBUTE_POSITION);
                gl.vertexAttribPointer(VertexAttributeEnum.AMC_ATTRIBUTE_TEXCOORD, 2, gl.FLOAT, false, 5 * 4, 3 * 4);
                gl.enableVertexAttribArray(VertexAttributeEnum.AMC_ATTRIBUTE_TEXCOORD);

            gl.bindBuffer(gl.ARRAY_BUFFER, null);

        gl.bindVertexArray(null);
		
 		gl.clearColor(0.0, 0.0, 0.0, 1.0); 
	} 
		
	draw(perspectiveProjectionMatrix, camPos) 
	{ 
		this.time += 0.003;

		gl.useProgram(this.shaderProgramObject); 
	
		    // Transformation
            var modelMatrix = mat4.create();
			mat4.translate(modelMatrix, modelMatrix, [0.0, 100.0, 0.0]);
			mat4.rotateX(modelMatrix, modelMatrix, 1.6);
			mat4.scale(modelMatrix, modelMatrix, [500.0, 500.0, 1.0]);

            var viewMatrix = mat4.create();
			mat4.lookAt(viewMatrix, [camPos[0], camPos[1], camPos[2]], [camPos[3], camPos[4], camPos[5]], [0.0, 1.0, 0.0]);

            gl.uniformMatrix4fv(this.modelMatrixUniform, false, modelMatrix);
            gl.uniformMatrix4fv(this.viewMatrixUniform, false, viewMatrix);
            gl.uniformMatrix4fv(this.projectionMatrixUniform, false, perspectiveProjectionMatrix);
		
			gl.uniform1f(this.timeUniform, this.time); 

			gl.bindVertexArray(this.vao); 
			
				gl.drawArrays(gl.TRIANGLE_FAN, 0, 4); 
			
			gl.bindVertexArray(null); 
		
		gl.useProgram(null); 
	} 
		
	uninitialize() 
	{ 
        if(this.shaderProgramObject)
        {
            gl.useProgram(this.shaderProgramObject);
            var shaderObjects = gl.getAttachedShaders(this.shaderProgramObject);
            if(shaderObjects && shaderObjects.length > 0)
            {
                for(let i = 0; i < shaderObjects.length; i++)
                {
                    gl.detachShader(this.shaderProgramObject, shaderObjects[i]);
                    gl.deleteShader(shaderObjects[i]);
                    shaderObjects[i] = null;
                }
            }

            gl.useProgram(null);
            gl.deleteProgram(this.shaderProgramObject);
            this.shaderProgramObject = null;
        }

        if(this.vbo)
        {
            gl.deleteBuffer(this.vbo);
            this.vbo = null;
        }

        if(this.vao)
        {
            gl.deleteVertexArray(this.vao);
            this.vao = null;
        }
	}
};


class ModelLoader
{
	shaderProgramObject = null;
	
	// Uniforms
	modelMatrixUniform = null;
	viewMatrixUniform = null;
	projectionMatrixUniform = null;
	normalMatrixUniform = null;
	boneMatricesUniform = null;
	
	// Lighting uniforms
	lightPosUniform = null;
	lightColorUniform = null;
	viewPosUniform = null;
	
	// Material uniforms
	materialAmbientUniform = null;
	materialDiffuseUniform = null;
	materialSpecularUniform = null;
	materialShininessUniform = null;
	
	// Texture uniforms
	diffuseMapUniform = null;
	normalMapUniform = null;
	specularMapUniform = null;
	
	// Model data
	meshes = [];
	bones = [];
	boneMatrices = [];
	maxBones = 200;
	
	// Animation data
	animations = [];
	currentAnimation = null;
	animationTime = 0.0;
	isAnimating = false;
	animationSpeed = 1.0;
	rootNode = null;
	animationIndex = 0;

	// Textures
	textures = {};
	defaultTexture = null;
	defaultNormalMap = null;
	
	// // Model properties
	position = [0.0, 0.0, 0.0];
	rotation = [0.0, 0.0, 0.0];
	scale = [1.0, 1.0, 1.0];
	viewPos = [0.0, 0.0, 0.0];

	// Lighting
	lightPos = [5.0, 10.0, 5.0];
	lightColor = [1.0, 1.0, 1.0];
	
	// Animation control
	autoPlayAnimation = false;

	deltaSeconds = 0.0;
	lastTime = 0.0;
	camera = 
	{
    	distance: 5.0,
    	angleX: 0.0,
    	angleY: 0.0,
    	targetX: 0.0,
    	targetY: 0.0,
    	targetZ: 0.0
	};
	

	constructor()
	{
		// Initialize bone matrices array
		this.boneMatrices = new Array(this.maxBones);
		for(let i = 0; i < this.maxBones; i++)
		{
			this.boneMatrices[i] = mat4.create();
		}
	}
	
	initialize()
	{
		// Vertex Shader with Skeletal Animation Support
		const vertexShaderSourceCode =
		"#version 300 es\n" +
		"precision highp float;\n" +
		"\n" +
		"in vec3 aPosition;\n" +
		"in vec3 aNormal;\n" +
		"in vec2 aTexCoord;\n" +
		"in vec3 aTangent;\n" +
		"in ivec4 aBoneIds;\n" +
		"in vec4 aBoneWeights;\n" +
		"\n" +
		"uniform mat4 uModelMatrix;\n" +
		"uniform mat4 uViewMatrix;\n" +
		"uniform mat4 uProjectionMatrix;\n" +
		"uniform mat3 uNormalMatrix;\n" +
		"uniform mat4 uBoneMatrices[200];\n" +
		"\n" +
		"out vec3 vFragPos;\n" +
		"out vec3 vNormal;\n" +
		"out vec2 vTexCoord;\n" +
		"out mat3 vTBN;\n" +
		"\n" +
		"void main()\n" +
		"{\n" +
		"    vec4 totalPosition = vec4(0.0);\n" +
		"    vec3 totalNormal = vec3(0.0);\n" +
		"    vec3 totalTangent = vec3(0.0);\n" +
		"    \n" +
		"    float totalWeight = 0.0;\n" +
		"    for(int i = 0; i < 4; i++)\n" +
		"    {\n" +
		"        if(aBoneIds[i] >= 0 && aBoneIds[i] < 200 && aBoneWeights[i] > 0.0)\n" +
		"        {\n" +
		"            mat4 boneTransform = uBoneMatrices[aBoneIds[i]];\n" +
		"            totalPosition += boneTransform * vec4(aPosition, 1.0) * aBoneWeights[i];\n" +
		"            totalNormal += mat3(boneTransform) * aNormal * aBoneWeights[i];\n" +
		"            totalTangent += mat3(boneTransform) * aTangent * aBoneWeights[i];\n" +
		"            totalWeight += aBoneWeights[i];\n" +
		"        }\n" +
		"    }\n" +
		"    \n" +
		"    vec4 finalPosition;\n" +
		"    vec3 finalNormal;\n" +
		"    vec3 finalTangent;\n" +
		"    \n" +
		"    if(totalWeight > 0.01)\n" +
		"    {\n" +
		"        finalPosition = totalPosition;\n" +
		"        finalNormal = totalNormal;\n" +
		"        finalTangent = totalTangent;\n" +
		"    }\n" +
		"    else\n" +
		"    {\n" +
		"        finalPosition = vec4(aPosition, 1.0);\n" +
		"        finalNormal = aNormal;\n" +
		"        finalTangent = aTangent;\n" +
		"    }\n" +
		"    \n" +
		"    vec4 worldPos = uModelMatrix * finalPosition;\n" +
		"    vFragPos = worldPos.xyz;\n" +
		"    \n" +
		"    vNormal = normalize(uNormalMatrix * finalNormal);\n" +
		"    \n" +
		"    vec3 T = normalize(uNormalMatrix * finalTangent);\n" +
		"    vec3 N = vNormal;\n" +
		"    T = normalize(T - dot(T, N) * N);\n" +
		"    vec3 B = cross(N, T);\n" +
		"    vTBN = mat3(T, B, N);\n" +
		"    \n" +
		"    vTexCoord = aTexCoord;\n" +
		"    \n" +
		"    gl_Position = uProjectionMatrix * uViewMatrix * worldPos;\n" +
		"}\n";
		
		var vertexShaderObject = gl.createShader(gl.VERTEX_SHADER);
		gl.shaderSource(vertexShaderObject, vertexShaderSourceCode);
		gl.compileShader(vertexShaderObject);
		
		if(gl.getShaderParameter(vertexShaderObject, gl.COMPILE_STATUS) == false)
		{
			var error = gl.getShaderInfoLog(vertexShaderObject);
			if(error.length > 0)
			{
				alert("Vertex Shader 'Of Model Loader' Compilation Error: " + error);
			}
			this.uninitialize();
		}
		
		// Fragment Shader
		const fragmentShaderSourceCode =
		"#version 300 es\n" +
		"precision highp float;\n" +
		"\n" +
		"in vec3 vFragPos;\n" +
		"in vec3 vNormal;\n" +
		"in vec2 vTexCoord;\n" +
		"in mat3 vTBN;\n" +
		"\n" +
		"uniform vec3 uLightPos;\n" +
		"uniform vec3 uLightColor;\n" +
		"uniform vec3 uViewPos;\n" +
		"\n" +
		"uniform vec3 uMaterialAmbient;\n" +
		"uniform vec3 uMaterialDiffuse;\n" +
		"uniform vec3 uMaterialSpecular;\n" +
		"uniform float uMaterialShininess;\n" +
		"\n" +
		"uniform sampler2D uDiffuseMap;\n" +
		"uniform sampler2D uNormalMap;\n" +
		"uniform sampler2D uSpecularMap;\n" +
		"\n" +
		"out vec4 FragColor;\n" +
		"\n" +
		"void main()\n" +
		"{\n" +
		"    vec3 diffuseColor = texture(uDiffuseMap, vTexCoord).rgb;\n" +
		"    vec3 normalMap = texture(uNormalMap, vTexCoord).rgb;\n" +
		"    vec3 specularColor = texture(uSpecularMap, vTexCoord).rgb;\n" +
		"    \n" +
		"    vec3 normal = normalize(vNormal);\n" +
		"    \n" +
		"    if(length(normalMap) > 0.1)\n" +
		"    {\n" +
		"        normal = normalize(normalMap * 2.0 - 1.0);\n" +
		"        normal = normalize(vTBN * normal);\n" +
		"    }\n" +
		"    \n" +
		"    vec3 ambient = uMaterialAmbient * diffuseColor;\n" +
		"    \n" +
		"    vec3 lightDir = normalize(uLightPos - vFragPos);\n" +
		"    float diff = max(dot(normal, lightDir), 0.0);\n" +
		"    vec3 diffuse = uLightColor * (diff * uMaterialDiffuse * diffuseColor);\n" +
		"    \n" +
		"    vec3 viewDir = normalize(uViewPos - vFragPos);\n" +
		"    vec3 reflectDir = reflect(-lightDir, normal);\n" +
		"    float spec = pow(max(dot(viewDir, reflectDir), 0.0), uMaterialShininess);\n" +
		"    vec3 specular = uLightColor * (spec * uMaterialSpecular * specularColor);\n" +
		"    \n" +
		"    vec3 result = ambient + diffuse;\n" +
		"    \n" +
		"    FragColor = vec4(result, 1.0);\n" +
		"}\n";
		
		var fragmentShaderObject = gl.createShader(gl.FRAGMENT_SHADER);
		gl.shaderSource(fragmentShaderObject, fragmentShaderSourceCode);
		gl.compileShader(fragmentShaderObject);
		
		if(gl.getShaderParameter(fragmentShaderObject, gl.COMPILE_STATUS) == false)
		{
			var error = gl.getShaderInfoLog(fragmentShaderObject);
			if(error.length > 0)
			{
				alert("Fragment Shader 'Of Model Loader' Compilation Error: " + error);
			}
			this.uninitialize();
		}
		
		// Shader Program
		this.shaderProgramObject = gl.createProgram();
		gl.attachShader(this.shaderProgramObject, vertexShaderObject);
		gl.attachShader(this.shaderProgramObject, fragmentShaderObject);
		
		gl.bindAttribLocation(this.shaderProgramObject, 0, "aPosition");
		gl.bindAttribLocation(this.shaderProgramObject, 1, "aNormal");
		gl.bindAttribLocation(this.shaderProgramObject, 2, "aTexCoord");
		gl.bindAttribLocation(this.shaderProgramObject, 3, "aTangent");
		gl.bindAttribLocation(this.shaderProgramObject, 4, "aBoneIds");
		gl.bindAttribLocation(this.shaderProgramObject, 5, "aBoneWeights");
		
		gl.linkProgram(this.shaderProgramObject);
		
		if(gl.getProgramParameter(this.shaderProgramObject, gl.LINK_STATUS) == false)
		{
			var error = gl.getProgramInfoLog(this.shaderProgramObject);
			if(error.length > 0)
			{
				alert("Shader Program 'Of Model Loader' Linking Error: " + error);
			}
			this.uninitialize();
		}
		
		// Get uniform locations
		this.modelMatrixUniform = gl.getUniformLocation(this.shaderProgramObject, "uModelMatrix");
		this.viewMatrixUniform = gl.getUniformLocation(this.shaderProgramObject, "uViewMatrix");
		this.projectionMatrixUniform = gl.getUniformLocation(this.shaderProgramObject, "uProjectionMatrix");
		this.normalMatrixUniform = gl.getUniformLocation(this.shaderProgramObject, "uNormalMatrix");
		this.boneMatricesUniform = gl.getUniformLocation(this.shaderProgramObject, "uBoneMatrices");
		
		this.lightPosUniform = gl.getUniformLocation(this.shaderProgramObject, "uLightPos");
		this.lightColorUniform = gl.getUniformLocation(this.shaderProgramObject, "uLightColor");
		this.viewPosUniform = gl.getUniformLocation(this.shaderProgramObject, "uViewPos");
		
		this.materialAmbientUniform = gl.getUniformLocation(this.shaderProgramObject, "uMaterialAmbient");
		this.materialDiffuseUniform = gl.getUniformLocation(this.shaderProgramObject, "uMaterialDiffuse");
		this.materialSpecularUniform = gl.getUniformLocation(this.shaderProgramObject, "uMaterialSpecular");
		this.materialShininessUniform = gl.getUniformLocation(this.shaderProgramObject, "uMaterialShininess");
		
		this.diffuseMapUniform = gl.getUniformLocation(this.shaderProgramObject, "uDiffuseMap");
		this.normalMapUniform = gl.getUniformLocation(this.shaderProgramObject, "uNormalMap");
		this.specularMapUniform = gl.getUniformLocation(this.shaderProgramObject, "uSpecularMap");
	}
	
	async loadModel(modelPath)
	{
		try
		{
			// console.log("Loading model via AssimpJS:", modelPath);

			if (!this.assimp)
			{
				this.assimp = await assimpjs();
				// console.log("AssimpJS initialized");
			}

			const ajs = this.assimp;
			const response = await fetch(modelPath);
			
			if (!response.ok)
				throw new Error("Failed to fetch model");

			const modelBuffer = new Uint8Array(await response.arrayBuffer());
			const basePath = modelPath.substring(0, modelPath.lastIndexOf("/") + 1);
			const fileName = modelPath.split("/").pop();

			const fileList = new ajs.FileList();
			fileList.AddFile(fileName, modelBuffer);

			const result = ajs.ConvertFileList(fileList, "assjson");

			if (!result.IsSuccess() || result.FileCount() === 0)
				throw new Error(result.GetErrorCode());

			const jsonFile = result.GetFile(0);
			const jsonText = new TextDecoder().decode(jsonFile.GetContent());
			const scene = JSON.parse(jsonText);

			// console.log("Assimp JSON loaded");

			this.lastScene = scene;

			this.processAssimpScene(scene, basePath);
			console.log("Model loaded successfully");
		}
		catch (e)
		{
			console.error("Model load failed:", e);
		}
	}

	processAssimpScene(scene, basePath)
	{
		// console.log("Processing Assimp scene");

		// console.log("Scene keys:", Object.keys(scene));
	    // if(scene.textures) 
		// {
	    //     console.log("Embedded textures found:", scene.textures.length);
	    //     console.log("First texture:", scene.textures[0]);
	    // } 
		// else 
		// {
	    //     console.log("No embedded textures in scene");
	    // }
	
	    // if(scene.materials) 
		// {
	    //     console.log("Material 0 properties:", scene.materials[0].properties);
	    // }

		// Store root node for animation
		if (scene.rootnode)
		{
			// console.log("Root node found");
			this.rootNode = this.processNode(scene.rootnode);

			this.globalInverseTransform = mat4.create();
			const rootTransform = this.arrayToMat4(scene.rootnode.transformation);
			mat4.invert(this.globalInverseTransform, rootTransform);

			this.updateBoneTransforms(this.rootNode, mat4.create());
		}

		// Process meshes
		if (scene.meshes && scene.meshes.length > 0)
		{
			// console.log("Meshes:", scene.meshes.length);
			this.processMeshes(scene.meshes);
		}

		// Load textures
		if (scene.materials && scene.materials.length > 0)
		{
			// console.log("Materials:", scene.materials.length);
			this.loadTextures(scene.materials, basePath);
		}

		// Process animations
		if (scene.animations && scene.animations.length > 0)
		{
			console.log("Animations:", scene.animations.length);
			this.processAnimations(scene.animations);
			
			// Only auto-play if enabled
			if(this.autoPlayAnimation && this.animations.length > 0)
			{
				this.playAnimation(0);
				console.log("Auto-playing animation:", this.animations[0].name);
			}
		}

		// console.log("Bones processed:", this.bones.length);
	}

	processNode(node)
	{
		const processedNode = 
		{
			name: node.name,
			transformation: this.arrayToMat4(node.transformation),
			children: []
		};

		if (node.children)
		{
			for (const child of node.children)
			{
				processedNode.children.push(this.processNode(child));
			}
		}

		return processedNode;
	}

	processMeshes(meshes)
	{
		this.meshes = [];

		for (let m = 0; m < meshes.length; m++)
		{
			const mesh = meshes[m];
			const numVertices = mesh.vertices.length / 3;

			const boneIds = new Array(numVertices * 4).fill(-1);
			const boneWeights = new Array(numVertices * 4).fill(0.0);

			if (mesh.bones && mesh.bones.length > 0)
			{
				// console.log(`Processing ${mesh.bones.length} bones for mesh ${m}`);
				const vertexBoneCounts = new Array(numVertices).fill(0);

				for (const bone of mesh.bones)
				{
					let boneIndex = this.getBoneIndex(bone.name);

					if (boneIndex === -1)
					{
						boneIndex = this.bones.length;
						this.bones.push
						(
							{
								name: bone.name,
								offsetMatrix: this.arrayToMat4(bone.offsetmatrix)
							}
						);
					}

					if (bone.weights)
					{
						for (const weight of bone.weights)
						{
							const vertexId = weight[0];
							const weightValue = weight[1];

							if (vertexId < numVertices)
							{
								const count = vertexBoneCounts[vertexId];
								if (count < 4)
								{
									boneIds[vertexId * 4 + count] = boneIndex;
									boneWeights[vertexId * 4 + count] = weightValue;
									vertexBoneCounts[vertexId]++;
								}
							}
						}
					}
				}

				// Normalize weights
				for (let v = 0; v < numVertices; v++)
				{
					let totalWeight = 0.0;
					for (let i = 0; i < 4; i++)
					{
						totalWeight += boneWeights[v * 4 + i];
					}

					if (totalWeight > 0.0)
					{
						for (let i = 0; i < 4; i++)
						{
							boneWeights[v * 4 + i] /= totalWeight;
						}
					}
				}
			}

			const vao = gl.createVertexArray();
			gl.bindVertexArray(vao);

			// Position
			const vboPosition = gl.createBuffer();
			gl.bindBuffer(gl.ARRAY_BUFFER, vboPosition);
			gl.bufferData(gl.ARRAY_BUFFER, new Float32Array(mesh.vertices), gl.STATIC_DRAW);
			gl.vertexAttribPointer(0, 3, gl.FLOAT, false, 0, 0);
			gl.enableVertexAttribArray(0);

			// Normals
			const vboNormal = gl.createBuffer();
			gl.bindBuffer(gl.ARRAY_BUFFER, vboNormal);
			gl.bufferData(gl.ARRAY_BUFFER, new Float32Array(mesh.normals), gl.STATIC_DRAW);
			gl.vertexAttribPointer(1, 3, gl.FLOAT, false, 0, 0);
			gl.enableVertexAttribArray(1);

			// Texcoords
			const vboTexCoord = gl.createBuffer();
			gl.bindBuffer(gl.ARRAY_BUFFER, vboTexCoord);
			const texCoords = mesh.texturecoords && mesh.texturecoords[0] ? mesh.texturecoords[0] : new Array(numVertices * 2).fill(0);
			gl.bufferData(gl.ARRAY_BUFFER, new Float32Array(texCoords), gl.STATIC_DRAW);
			gl.vertexAttribPointer(2, 2, gl.FLOAT, false, 0, 0);
			gl.enableVertexAttribArray(2);

			// Tangents
			const dummyTangents = new Array(numVertices * 3);
			for (let i = 0; i < numVertices; i++)
			{
				dummyTangents[i * 3] = 1.0;
				dummyTangents[i * 3 + 1] = 0.0;
				dummyTangents[i * 3 + 2] = 0.0;
			}
			const vboTangent = gl.createBuffer();
			gl.bindBuffer(gl.ARRAY_BUFFER, vboTangent);
			gl.bufferData(gl.ARRAY_BUFFER, new Float32Array(mesh.tangents || dummyTangents), gl.STATIC_DRAW);
			gl.vertexAttribPointer(3, 3, gl.FLOAT, false, 0, 0);
			gl.enableVertexAttribArray(3);

			// Bone IDs
			const vboBoneIds = gl.createBuffer();
			gl.bindBuffer(gl.ARRAY_BUFFER, vboBoneIds);
			gl.bufferData(gl.ARRAY_BUFFER, new Int32Array(boneIds), gl.STATIC_DRAW);
			gl.vertexAttribIPointer(4, 4, gl.INT, 0, 0);
			gl.enableVertexAttribArray(4);

			// Bone Weights
			const vboBoneWeights = gl.createBuffer();
			gl.bindBuffer(gl.ARRAY_BUFFER, vboBoneWeights);
			gl.bufferData(gl.ARRAY_BUFFER, new Float32Array(boneWeights), gl.STATIC_DRAW);
			gl.vertexAttribPointer(5, 4, gl.FLOAT, false, 0, 0);
			gl.enableVertexAttribArray(5);

			// Indices
			let vboIndices = null;
			let indexCount = 0;
			if (mesh.faces)
			{
				const indices = [];
				for (const f of mesh.faces)
					indices.push(...f);

				vboIndices = gl.createBuffer();
				gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER, vboIndices);
				gl.bufferData(gl.ELEMENT_ARRAY_BUFFER, new Uint32Array(indices), gl.STATIC_DRAW);
				indexCount = indices.length;
			}

			gl.bindVertexArray(null);

			this.meshes.push
			(
				{
					vao,
					vboPosition,
					vboNormal,
					vboTexCoord,
					vboTangent,
					vboIndices,
					vboBoneIds,
					vboBoneWeights,
					indexCount,
					materialIndex: mesh.materialindex || 0
				}
			);
		}

		// console.log("Meshes processed:", this.meshes.length);
	}

	processAnimations(animations)
	{
		let i = 0;
		this.animations = [];
		for (const anim of animations)
		{
			const channels = [];
			
			if(anim.channels)
			{
				for(const ch of anim.channels)
				{
					channels.push
					(
						{
							boneName: ch.name || ch.nodename,  // Try both formats
							positionKeys: ch.positionkeys || [],
							rotationKeys: ch.rotationkeys || [],
							scalingKeys: ch.scalingkeys || []
						}
					);
				}
			}
			
			this.animations.push
			(
				{
					name: anim.name || "default",
					duration: anim.duration,
					ticksPerSecond: anim.tickspersecond || 25.0,
					channels: channels
				}
			);
			
			console.log(`${i}. Animation "${anim.name}" has ${channels.length} channels`);
			i++;
		}

		console.log("Animations processed:", this.animations.length);
	}

	async loadTextures(materials, basePath)
	{
		if(!materials) 
			return;
		
		// console.log("Loading textures...");
		
		// Step 1: Load embedded textures from GLB (if they exist)
		if(this.lastScene && this.lastScene.textures)
		{
			// console.log("Loading embedded textures:", this.lastScene.textures.length);
			
			for(let i = 0; i < this.lastScene.textures.length; i++)
			{
				const embeddedTex = this.lastScene.textures[i];
				
				if(embeddedTex.data)
				{
					try
					{
						// The data is base64 encoded PNG
						const base64Data = embeddedTex.data;
						
						// Convert base64 to blob
						const byteString = atob(base64Data);
						const arrayBuffer = new ArrayBuffer(byteString.length);
						const uint8Array = new Uint8Array(arrayBuffer);
						
						for(let j = 0; j < byteString.length; j++)
						{
							uint8Array[j] = byteString.charCodeAt(j);
						}
						
						const blob = new Blob([uint8Array], { type: 'image/png' });
						const url = URL.createObjectURL(blob);
						
						// Load texture
						await new Promise
						(
							(resolve, reject) => 
							{
								const texture = gl.createTexture();
								const image = new Image();

								image.onload = () => 
								{
									gl.bindTexture(gl.TEXTURE_2D, texture);
									gl.texImage2D(gl.TEXTURE_2D, 0, gl.RGBA, gl.RGBA, gl.UNSIGNED_BYTE, image);
									gl.generateMipmap(gl.TEXTURE_2D);
									gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_S, gl.REPEAT);
									gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_T, gl.REPEAT);
									gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MIN_FILTER, gl.LINEAR_MIPMAP_LINEAR);
									gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MAG_FILTER, gl.LINEAR);
									gl.bindTexture(gl.TEXTURE_2D, null);

									URL.revokeObjectURL(url);

									// Store texture with embedded index
									this.textures[`embedded_${i}`] = texture;

									// console.log(`Loaded embedded texture ${i}`);
									resolve();
								};

								image.onerror = () => 
								{
									URL.revokeObjectURL(url);
									// console.error(`Failed to load embedded texture ${i}`);
									reject(new Error("Failed to load embedded texture"));
								};

								image.src = url;
							}
						);
					}
					catch(e)
					{
						// console.error(`Error loading embedded texture ${i}:`, e);
					}
				}
			}
		}
		
		// Step 2: Link materials to textures (embedded or external)
		for(let i = 0; i < materials.length; i++)
		{
			const material = materials[i];
			
			// console.log(`\n=== Processing Material ${i} ===`);
			
			if(!material.properties) 
			{
				// console.log(`Material ${i} has no properties, using default texture`);
				this.textures[`diffuse_${i}`] = this.getDefaultTexture();
				continue;
			}
			
			// Debug: Log all properties
			// console.log(`Material ${i} has ${material.properties.length} properties:`);
			material.properties.forEach
			(
				prop => 
				{
					// console.log(`  - ${prop.key}: ${JSON.stringify(prop.value)}`);
				}
			);
			
			let textureFound = false;
			
			// Check all properties for texture references
			for(const prop of material.properties)
			{
				// Check if this property references a texture
				// Check for various texture property keys
				if(prop.key && (prop.key.includes('tex.file') || 
				                prop.key.includes('texture') ||
				                prop.key === '$mat.texture.diffuse,0,0'))
				{
					const texPath = prop.value;
					// console.log(`Found texture property: ${prop.key} = ${texPath}`);
					
					// Embedded textures are referenced as "*0", "*1", etc.
					if(typeof texPath === 'string' && texPath.startsWith('*'))
					{
						const texIndex = parseInt(texPath.substring(1));
						// console.log(`Material ${i} references embedded texture ${texIndex}`);
						
						// Link material to embedded texture
						if(this.textures[`embedded_${texIndex}`])
						{
							this.textures[`diffuse_${i}`] = this.textures[`embedded_${texIndex}`];
							// console.log(`Material ${i} linked to embedded texture ${texIndex}`);
							textureFound = true;
							break;
						}
						else
						{
							// console.warn(`Embedded texture ${texIndex} not found! Available:`, Object.keys(this.textures).filter(k => k.startsWith('embedded')));
						}
					}
					else if(typeof texPath === 'string')
					{
						// External texture file
						const fullPath = basePath + texPath;
						try
						{
							// console.log(`Loading external texture for material ${i}:`, fullPath);
							this.textures[`diffuse_${i}`] = await this.loadTexture(fullPath);
							// console.log(`✓ External texture loaded for material ${i}`);
							textureFound = true;
							break;
						}
						catch(e)
						{
							// console.warn(`Failed to load external texture ${fullPath}:`, e);
						}
					}
				}
			}
			
			// If no texture found, use default
			if(!textureFound)
			{
				// console.warn(`Material ${i} has no valid texture reference`);
				
				// Try to use texture from material 0 if this is not material 0
				if(i > 0 && this.textures['diffuse_0'])
				{
					// console.log(`→ Using texture from Material 0 as fallback for Material ${i}`);
					this.textures[`diffuse_${i}`] = this.textures['diffuse_0'];
				}
				else
				{
					// console.log(`→ Using default white texture for Material ${i}`);
					this.textures[`diffuse_${i}`] = this.getDefaultTexture();
				}
			}
		}
		
		// console.log("All textures loaded:", Object.keys(this.textures));
	}
	
	playAnimation()
	{
		if(this.animationIndex >= 0 && this.animationIndex < this.animations.length)
		{
			this.currentAnimation = this.animations[this.animationIndex];
			this.isAnimating = true;
			this.animationTime = 0.0;
			// console.log("Playing animation:", this.currentAnimation.name);
		}
	}

	update(deltaTime)
	{
		// Reset bone matrices
		for (let i = 0; i < this.maxBones; i++)
		{
			mat4.identity(this.boneMatrices[i]);
		}

		if (this.isAnimating && this.currentAnimation && this.rootNode)
		{
			const tps = (this.currentAnimation.ticksPerSecond && this.currentAnimation.ticksPerSecond > 0) ? this.currentAnimation.ticksPerSecond : 25.0;

			this.animationTime += deltaTime * this.animationSpeed * tps;
			this.animationTime %= this.currentAnimation.duration;

			// console.log("animation time : ", this.animationTime);

			this.updateBoneTransforms(this.rootNode, mat4.create());
		}
	}

	updateBoneTransforms(node, parentTransform)
	{
		const nodeName = node.name;
		let nodeTransform = mat4.clone(node.transformation);

		// Find bone animation data
		let bone = null;
		if (this.currentAnimation)
		{
			for (const channel of this.currentAnimation.channels)
			{
				if (channel.boneName === nodeName)
				{
					bone = channel;
					break;
				}
			}
		}

		// If this node has animation, calculate T * R * S
		if (bone)
		{
			const translationMat = mat4.create();
			const rotationMat = mat4.create();
			const scalingMat = mat4.create();

			// Get interpolated values
			const translation = this.interpolateVec3(bone.positionKeys, this.animationTime, [0, 0, 0]);
			const rotation = this.interpolateQuat(bone.rotationKeys, this.animationTime);
			const scaling = this.interpolateVec3(bone.scalingKeys, this.animationTime, [1, 1, 1]);

			// Build transformation matrices
			mat4.fromTranslation(translationMat, translation);
			mat4.fromQuat(rotationMat, rotation);
			mat4.fromScaling(scalingMat, scaling);

			// Combine: T * R * S
			nodeTransform = mat4.create();
			mat4.multiply(nodeTransform, translationMat, rotationMat);
			mat4.multiply(nodeTransform, nodeTransform, scalingMat);
		}

		// Build global transformation
		const globalTransformation = mat4.create();
		mat4.multiply(globalTransformation, parentTransform, nodeTransform);

		// Apply to bone if this node is a bone
		const boneIndex = this.getBoneIndex(nodeName);
		if (boneIndex !== -1)
		{
			// finalBoneMatrix = globalTransform * offsetMatrix
			mat4.multiply(this.boneMatrices[boneIndex], globalTransformation, this.bones[boneIndex].offsetMatrix);
		}

		// Recurse to children
		for (const child of node.children)
		{
			this.updateBoneTransforms(child, globalTransformation);
		}
	}

	interpolateVec3(keys, time, defaultValue = [0, 0, 0])
	{
		if(!keys || keys.length === 0)
		{
			return defaultValue;
		}
		
		if(keys.length === 1)
		{
			return Array.isArray(keys[0][1]) ? keys[0][1] : defaultValue;
		}	 
		
		for(let i = 0; i < keys.length - 1; i++)
		{
			if(time < keys[i + 1][0])
			{
				const t = (time - keys[i][0]) / (keys[i + 1][0] - keys[i][0]);
				const result = vec3.create();
				vec3.lerp(result, keys[i][1], keys[i + 1][1], t);
				return result;
			}
		}
		
		return keys[keys.length - 1][1];
	}
	
	interpolateQuat(keys, time)
	{
	    if(!keys || keys.length === 0)
	    {
	         return [0, 0, 0, 1];
	    }
	
	    if(keys.length === 1)
	    {
	        // Assimp format: [w, x, y, z] -> gl-matrix format: [x, y, z, w]
	        const assimpQuat = keys[0][1];
	        return [assimpQuat[1], assimpQuat[2], assimpQuat[3], assimpQuat[0]];
	    }
	
	    for(let i = 0; i < keys.length - 1; i++)
	    {
	        if(time < keys[i + 1][0])
	        {
	            const t = (time - keys[i][0]) / (keys[i + 1][0] - keys[i][0]);
			
	            // Convert both quaternions from Assimp to gl-matrix format
	            const q1 = quat.create();
	            const q2 = quat.create();
			
	            const assimpQ1 = keys[i][1];
	            const assimpQ2 = keys[i + 1][1];
			
	            quat.set(q1, assimpQ1[1], assimpQ1[2], assimpQ1[3], assimpQ1[0]);
	            quat.set(q2, assimpQ2[1], assimpQ2[2], assimpQ2[3], assimpQ2[0]);
			
	            const result = quat.create();
	            quat.slerp(result, q1, q2, t);
	            return result;
	        }
	    }
	
	    // Last key - convert format
	    const assimpQuat = keys[keys.length - 1][1];
	    return [assimpQuat[1], assimpQuat[2], assimpQuat[3], assimpQuat[0]];
	}

	getBoneIndex(boneName)
	{
		for(let i = 0; i < this.bones.length; i++)
		{
			if(this.bones[i].name === boneName)
			{
				return i;
			}
		}
		return -1;
	}
	
	arrayToMat4(array)
	{
		return mat4.fromValues(
			array[0], array[4], array[8], array[12],
			array[1], array[5], array[9], array[13],
			array[2], array[6], array[10], array[14],
			array[3], array[7], array[11], array[15]
		);
	}
	
	draw(perspectiveProjectionMatrix, camPos)
	{
		if(this.meshes.length === 0) 
			return;
		
		// gl.enable(gl.DEPTH_TEST);
		// gl.enable(gl.CULL_FACE);
		
		gl.useProgram(this.shaderProgramObject);
		
			var modelMatrix = mat4.create();
			var viewMatrix = mat4.create();

			mat4.translate(modelMatrix, modelMatrix, this.position);
			mat4.scale(modelMatrix, modelMatrix, this.scale);
			mat4.rotateX(modelMatrix, modelMatrix, this.rotation[0]);
			mat4.rotateY(modelMatrix, modelMatrix, this.rotation[1]);
			mat4.rotateZ(modelMatrix, modelMatrix, this.rotation[2]);

			mat4.lookAt(viewMatrix, [camPos[0], camPos[1], camPos[2]], [camPos[3], camPos[4], camPos[5]], [0.0, 1.0, 0.0]);

			var normalMatrix = mat3.create();
			mat3.normalFromMat4(normalMatrix, modelMatrix);

			gl.uniformMatrix4fv(this.modelMatrixUniform, false, modelMatrix);
			gl.uniformMatrix4fv(this.viewMatrixUniform, false, viewMatrix);
			gl.uniformMatrix4fv(this.projectionMatrixUniform, false, perspectiveProjectionMatrix);
			gl.uniformMatrix3fv(this.normalMatrixUniform, false, normalMatrix);

			const boneMatricesFlat = new Float32Array(this.maxBones * 16);
			for(let i = 0; i < this.maxBones; i++)
			{
				boneMatricesFlat.set(this.boneMatrices[i], i * 16);
			}
			gl.uniformMatrix4fv(this.boneMatricesUniform, false, boneMatricesFlat);

			gl.uniform3fv(this.lightPosUniform, this.lightPos);
			gl.uniform3fv(this.lightColorUniform, this.lightColor);
			gl.uniform3fv(this.viewPosUniform, this.viewPos);

			gl.uniform3f(this.materialAmbientUniform, 0.3, 0.3, 0.3);
			gl.uniform3f(this.materialDiffuseUniform, 0.8, 0.8, 0.8);
			gl.uniform3f(this.materialSpecularUniform, 0.5, 0.5, 0.5);
			gl.uniform1f(this.materialShininessUniform, 32.0);

			gl.activeTexture(gl.TEXTURE0);
			gl.bindTexture(gl.TEXTURE_2D, this.getDefaultTexture());
			gl.uniform1i(this.diffuseMapUniform, 0);

			gl.activeTexture(gl.TEXTURE1);
			gl.bindTexture(gl.TEXTURE_2D, this.getDefaultNormalMap());
			gl.uniform1i(this.normalMapUniform, 1);

			gl.activeTexture(gl.TEXTURE2);
			gl.bindTexture(gl.TEXTURE_2D, this.getDefaultTexture());
			gl.uniform1i(this.specularMapUniform, 2);

			for(let i = 0; i < this.meshes.length; i++)
			{
				const mesh = this.meshes[i];

				if(this.textures[`diffuse_${mesh.materialIndex}`])
				{
					gl.activeTexture(gl.TEXTURE0);
					gl.bindTexture(gl.TEXTURE_2D, this.textures[`diffuse_${mesh.materialIndex}`]);
				}

				gl.bindVertexArray(mesh.vao);

				if(mesh.indexCount > 0)
				{
					gl.drawElements(gl.TRIANGLES, mesh.indexCount, gl.UNSIGNED_INT, 0);
				}

				gl.bindVertexArray(null);
			}
					
		gl.useProgram(null);

		// gl.disable(gl.DEPTH_TEST);
		// gl.disable(gl.CULL_FACE);
	}
	
	getDefaultTexture()
	{
		if(!this.defaultTexture)
		{
			this.defaultTexture = gl.createTexture();
			gl.bindTexture(gl.TEXTURE_2D, this.defaultTexture);
			const pixel = new Uint8Array([200, 200, 200, 255]);
			gl.texImage2D(gl.TEXTURE_2D, 0, gl.RGBA, 1, 1, 0, gl.RGBA, gl.UNSIGNED_BYTE, pixel);
			gl.bindTexture(gl.TEXTURE_2D, null);
		}
		return this.defaultTexture;
	}
	
	getDefaultNormalMap()
	{
		if(!this.defaultNormalMap)
		{
			this.defaultNormalMap = gl.createTexture();
			gl.bindTexture(gl.TEXTURE_2D, this.defaultNormalMap);
			const pixel = new Uint8Array([128, 128, 255, 255]);
			gl.texImage2D(gl.TEXTURE_2D, 0, gl.RGBA, 1, 1, 0, gl.RGBA, gl.UNSIGNED_BYTE, pixel);
			gl.bindTexture(gl.TEXTURE_2D, null);
		}
		return this.defaultNormalMap;
	}
	
	uninitialize()
	{
		for(const mesh of this.meshes)
		{
			if(mesh.vboPosition) gl.deleteBuffer(mesh.vboPosition);
			if(mesh.vboNormal) gl.deleteBuffer(mesh.vboNormal);
			if(mesh.vboTexCoord) gl.deleteBuffer(mesh.vboTexCoord);
			if(mesh.vboTangent) gl.deleteBuffer(mesh.vboTangent);
			if(mesh.vboBoneIds) gl.deleteBuffer(mesh.vboBoneIds);
			if(mesh.vboBoneWeights) gl.deleteBuffer(mesh.vboBoneWeights);
			if(mesh.vboIndices) gl.deleteBuffer(mesh.vboIndices);
			if(mesh.vao) gl.deleteVertexArray(mesh.vao);
		}
		
		for(const key in this.textures)
		{
			if(this.textures[key]) gl.deleteTexture(this.textures[key]);
		}
		
		if(this.defaultTexture) 
			gl.deleteTexture(this.defaultTexture);
		
		if(this.defaultNormalMap) 
			gl.deleteTexture(this.defaultNormalMap);
		
		if(this.shaderProgramObject) 
			gl.deleteProgram(this.shaderProgramObject);
		
		this.meshes = [];
		this.bones = [];
		this.animations = [];
	}
};


class Texture
{
    // Pipeline related variables
    shaderProgramObject = null;

    vao = null;
    vbo = null;

    // Uniforms 
    modelMatrixUniform = null;
    viewMatrixUniform = null;
    projectionMatrixUniform = null;

    textureSamplerUniform = null;

    // Resources
    texture = null;
	position = [0.0, 0.0, 0.0];
	rotation = [0.0, 0.0, 0.0];
	scale = [1.0, 1.0, 1.0];

    // Methods
    initialize(textureFilename)
    {
        // Vertex Shader
        var vertexShaderSourceCode = 
        "#version 300 es" +
        "\n" +
        "precision highp float;" +
        "precision highp int;" +
        "\n" +
        "uniform mat4 uModelMatrix;" +
        "uniform mat4 uViewMatrix;" +
        "uniform mat4 uProjectionMatrix;" +
        "\n" +
        "in vec4 aPosition;" +
        "in vec2 aTexCoord;" +
        "out vec2 oTexCoord;" +
        "\n" +
        "void main(void)" +
        "{" +
        "   oTexCoord = aTexCoord;" +
        "   gl_Position = uProjectionMatrix * uViewMatrix * uModelMatrix * aPosition;" +
        "}";

        var vertexShaderObject = gl.createShader(gl.VERTEX_SHADER);
        gl.shaderSource(vertexShaderObject, vertexShaderSourceCode);
        gl.compileShader(vertexShaderObject);

        if(gl.getShaderParameter(vertexShaderObject, gl.COMPILE_STATUS) == false)
        {
            var error = gl.getShaderInfoLog(vertexShaderObject);
            if(error.length > 0)
            {
                var log = "Vertex Shader Compilation Error : " + error;
                alert(log); 
            }
            this.uninitialize();
        }
        else
        {
            console.log("Vartex Shader Compiled Successfully!\n");
        }

        // Fragment Shader
        var fragmentShaderSourceCode = 
        "#version 300 es" +
        "\n" +
        "precision highp float;" +
        "precision highp int;" +
        "\n" +
        "uniform sampler2D uTextureSampler;" +
        "\n" +
        "in vec2 oTexCoord;" +
        "out vec4 FragColor;" +
        "\n" +
        "void main(void)" +
        "{" +
        "	FragColor = texture(uTextureSampler, oTexCoord);" +
        "}";

        var fragmentShaderObject = gl.createShader(gl.FRAGMENT_SHADER);
        gl.shaderSource(fragmentShaderObject, fragmentShaderSourceCode);
        gl.compileShader(fragmentShaderObject);

        if(gl.getShaderParameter(fragmentShaderObject, gl.COMPILE_STATUS) == false)
        {
            var error = gl.getShaderInfoLog(fragmentShaderObject);
            if(error.length > 0)
            {
                var log = "Fragment Shader Compilation Error : " + error;
                alert(log); 
            }
            this.uninitialize();
        }
        else
        {
            console.log("Fragment Shader Compiled Successfully!\n");
        }

        // Shader Program
        this.shaderProgramObject = gl.createProgram();
        gl.attachShader(this.shaderProgramObject, vertexShaderObject);
        gl.attachShader(this.shaderProgramObject, fragmentShaderObject);

        gl.bindAttribLocation(this.shaderProgramObject, VertexAttributeEnum.AMC_ATTRIBUTE_POSITION, "aPosition");
        gl.bindAttribLocation(this.shaderProgramObject, VertexAttributeEnum.AMC_ATTRIBUTE_TEXCOORD, "aTexCoord");

        gl.linkProgram(this.shaderProgramObject);

        if(gl.getProgramParameter(this.shaderProgramObject, gl.LINK_STATUS) == false)
        {
            var error = gl.getProgramInfoLog(this.shaderProgramObject);
            if(error.length > 0)
            {
                var log = "Shader Program Linking Error : " + error;
                alert(log); 
            }
            this.uninitialize();
        }
        else
        {
            console.log("Shader Program Linked Successfully!\n");
        }

        // Uniform 
        this.modelMatrixUniform = gl.getUniformLocation(this.shaderProgramObject, "uModelMatrix");
        this.viewMatrixUniform = gl.getUniformLocation(this.shaderProgramObject, "uViewMatrix");
	    this.projectionMatrixUniform = gl.getUniformLocation(this.shaderProgramObject, "uProjectionMatrix");
	    this.textureSamplerUniform = gl.getUniformLocation(this.shaderProgramObject, "uTextureSampler");


        // Geometry Attribute Declarations
        var quad = new Float32Array
        ([
	        1.0, 1.0, 0.0,     0.0, 0.0,
	        -1.0, 1.0, 0.0,    1.0, 0.0,
	        -1.0, -1.0, 0.0,   1.0, 1.0,
	        1.0, -1.0, 0.0,    0.0, 1.0
        ]);

        // VAO
        this.vao = gl.createVertexArray();
        gl.bindVertexArray(this.vao);

            this.vbo = gl.createBuffer();
            gl.bindBuffer(gl.ARRAY_BUFFER, this.vbo);

                gl.bufferData(gl.ARRAY_BUFFER, quad, gl.STATIC_DRAW);
                gl.vertexAttribPointer(VertexAttributeEnum.AMC_ATTRIBUTE_POSITION, 3, gl.FLOAT, false, 5 * 4, 0 * 4);
                gl.enableVertexAttribArray(VertexAttributeEnum.AMC_ATTRIBUTE_POSITION);
                gl.vertexAttribPointer(VertexAttributeEnum.AMC_ATTRIBUTE_TEXCOORD, 2, gl.FLOAT, false, 5 * 4, 3 * 4);
                gl.enableVertexAttribArray(VertexAttributeEnum.AMC_ATTRIBUTE_TEXCOORD);

            gl.bindBuffer(gl.ARRAY_BUFFER, null);

        gl.bindVertexArray(null);


        this.texture = loadGLTexture(textureFilename);
        if(this.texture == null)
        {
            alert("Loading marble texture failed!");
        }
        else
        {
            console.log("Loading marble texture succeded!");
        }
    }

    draw(perspectiveProjectionMatrix, camPos)
    {
        gl.useProgram(this.shaderProgramObject);

            // Transformation
            var modelMatrix = mat4.create();
            var viewMatrix = mat4.create();

			mat4.translate(modelMatrix, modelMatrix, this.position);
			mat4.scale(modelMatrix, modelMatrix, this.scale);
			mat4.rotateX(modelMatrix, modelMatrix, this.rotation[0]);
			mat4.rotateY(modelMatrix, modelMatrix, this.rotation[1]);
			mat4.rotateZ(modelMatrix, modelMatrix, this.rotation[2]);			

			mat4.lookAt(viewMatrix, [camPos[0], camPos[1], camPos[2]], [camPos[3], camPos[4], camPos[5]], [0.0, 1.0, 0.0]);

            gl.uniformMatrix4fv(this.modelMatrixUniform, false, modelMatrix);
            gl.uniformMatrix4fv(this.viewMatrixUniform, false, viewMatrix);
            gl.uniformMatrix4fv(this.projectionMatrixUniform, false, perspectiveProjectionMatrix);

            gl.activeTexture(gl.TEXTURE0);
            gl.bindTexture(gl.TEXTURE_2D, this.texture);
            gl.uniform1i(this.textureSamplerUniform, 0);

            gl.bindVertexArray(this.vao);

                gl.drawArrays(gl.TRIANGLE_FAN, 0, 4);

            gl.bindVertexArray(null);

            gl.bindTexture(gl.TEXTURE_2D, null);

        gl.useProgram(null);

        this.update();
    }

    update()
    {

    }

    uninitialize()
    {
        if(this.shaderProgramObject)
        {
            gl.useProgram(this.shaderProgramObject);
            var shaderObjects = gl.getAttachedShaders(this.shaderProgramObject);
            if(shaderObjects && shaderObjects.length > 0)
            {
                for(let i = 0; i < shaderObjects.length; i++)
                {
                    gl.detachShader(this.shaderProgramObject, shaderObjects[i]);
                    gl.deleteShader(shaderObjects[i]);
                    shaderObjects[i] = null;
                }
            }

            gl.useProgram(null);
            gl.deleteProgram(this.shaderProgramObject);
            this.shaderProgramObject = null;
        }

        if(this.vbo)
        {
            gl.deleteBuffer(this.vbo);
            this.vbo = null;
        }

        if(this.vao)
        {
            gl.deleteVertexArray(this.vao);
            this.vao = null;
        }

        if(this.texture)
        {
            gl.deleteTexture(this.texture);
            this.texture = null;
        }
    }
};


// class BloodDecal
// {

// 	shaderProgramObject = null;

// 	vao = null;
// 	vbo = null;

// 	modelMatrixUniform = null;
// 	viewMatrixUniform = null;
// 	projectionMatrixUniform = null;
// 	textureSamplerUniform = null;
// 	alphaUniform = null;

// 	texture = null;

// 	decals = [];
// 	maxDecals = 50;
// 	time = 0.0;

// 	position = [0.0, 0.0, 0.0];
// 	rotation = [0.0, 0.0, 0.0];
// 	scale = [1.0, 1.0, 1.0];


// 	initialize()
// 	{
// 		const vertexShaderSourceCode =
// 						"#version 300 es\n" +
// 						"precision highp float;\n" +
// 						"\n" +
// 						"in vec3 aPosition;\n" +
// 						"in vec2 aTexCoord;\n" +
// 						"\n" +
// 						"uniform mat4 uModelMatrix;\n" +
// 						"uniform mat4 uViewMatrix;\n" +
// 						"uniform mat4 uProjectionMatrix;\n" +
// 						"\n" +
// 						"out vec2 vUV;\n" +
// 						"\n" +
// 						"void main()\n" +
// 						"{\n" +
// 						"    vUV = aTexCoord * 2.0 - 1.0;\n" +
// 						"    gl_Position = uProjectionMatrix * uViewMatrix * uModelMatrix * vec4(aPosition, 1.0);\n" +
// 						"}\n";
		
// 		var vertexShaderObject = gl.createShader(gl.VERTEX_SHADER);
// 		gl.shaderSource(vertexShaderObject, vertexShaderSourceCode);
// 		gl.compileShader(vertexShaderObject);
		
// 		if(gl.getShaderParameter(vertexShaderObject, gl.COMPILE_STATUS) == false)
// 		{
// 			var error = gl.getShaderInfoLog(vertexShaderObject);
// 			if(error.length > 0)
// 			{
// 				alert("Vertex Shader 'Of Model Loader' Compilation Error: " + error);
// 			}
// 			this.uninitialize();
// 		}

// 		const fragmentShaderSourceCode =
// 				"#version 300 es\n" +
// 				"precision highp float;\n" +
// 				"\n" +
// 				"in vec2 vUV;\n" +
// 				"\n" +
// 				"uniform float uTime;\n" +
// 				"uniform float uAlpha;\n" +
// 				"\n" +
// 				"out vec4 FragColor;\n" +
// 				"\n" +
// 				"float hash(vec2 p)\n" +
// 				"{\n" +
// 				"    return fract(sin(dot(p, vec2(127.1, 311.7))) * 43758.5453);\n" +
// 				"}\n" +
// 				"\n" +
// 				"float noise(vec2 p)\n" +
// 				"{\n" +
// 				"    vec2 i = floor(p);\n" +
// 				"    vec2 f = fract(p);\n" +
// 				"    f = f * f * (3.0 - 2.0 * f);\n" +
// 				"\n" +
// 				"    float a = hash(i);\n" +
// 				"    float b = hash(i + vec2(1.0, 0.0));\n" +
// 				"    float c = hash(i + vec2(0.0, 1.0));\n" +
// 				"    float d = hash(i + vec2(1.0, 1.0));\n" +
// 				"\n" +
// 				"    return mix(mix(a, b, f.x), mix(c, d, f.x), f.y);\n" +
// 				"}\n" +
// 				"\n" +
// 				"float fbm(vec2 p)\n" +
// 				"{\n" +
// 				"    float value = 0.0;\n" +
// 				"    float amplitude = 0.5;\n" +
// 				"    for(int i = 0; i < 4; i++)\n" +
// 				"    {\n" +
// 				"        value += amplitude * noise(p);\n" +
// 				"        p *= 2.0;\n" +
// 				"        amplitude *= 0.5;\n" +
// 				"    }\n" +
// 				"    return value;\n" +
// 				"}\n" +
// 				"\n" +
// 				"void main()\n" +
// 				"{\n" +
// 				"    // --- RANDOM FLOW DIRECTION (BREAKS CIRCULAR LOOK)\n" +
// 				"    vec2 randDir = normalize(vec2(\n" +
// 				"        fbm(vUV * 4.0 + 10.0) - 0.5,\n" +
// 				"        fbm(vUV * 4.0 + 20.0) - 0.5\n" +
// 				"    ));\n" +
// 				"\n" +
// 				"    float spread = 0.25 + uTime * 0.03;\n" +
// 				"\n" +
// 				"    float flow = fbm(vUV * 3.0 + uTime * 0.25);\n" +
// 				"    vec2 uv = vUV + randDir * flow * 0.35;\n" +
// 				"\n" +
// 				"    float r = length(uv);\n" +
// 				"\n" +
// 				"    // --- BLOOD SHAPE MASK\n" +
// 				"    float base = smoothstep(spread, spread - 0.28, r);\n" +
// 				"\n" +
// 				"    float edgeNoise = fbm(uv * 5.0);\n" +
// 				"    base *= smoothstep(0.25, 0.75, edgeNoise + (spread - r));\n" +
// 				"\n" +
// 				"    if(base < 0.02)\n" +
// 				"        discard;\n" +
// 				"\n" +
// 				"    // --- BLOOD COLOR (NO WHITE)\n" +
// 				"    vec3 deepColor  = vec3(0.12, 0.0, 0.0);\n" +
// 				"    vec3 freshColor = vec3(0.6, 0.04, 0.04);\n" +
// 				"    vec3 color = mix(deepColor, freshColor, base);\n" +
// 				"\n" +
// 				"    // --- FAKE NORMAL FOR WET SHINE\n" +
// 				"    float n1 = fbm(uv * 6.0);\n" +
// 				"    float n2 = fbm(uv * 6.0 + 7.0);\n" +
// 				"    vec3 normal = normalize(vec3(n1 - 0.5, 1.2, n2 - 0.5));\n" +
// 				"\n" +
// 				"    vec3 lightDir = normalize(vec3(0.3, 1.0, 0.25));\n" +
// 				"    vec3 viewDir  = normalize(vec3(0.0, 1.0, 0.0));\n" +
// 				"\n" +
// 				"    // --- DIFFUSE (NO AMBIENT)\n" +
// 				"    float diff = max(dot(normal, lightDir), 0.0);\n" +
// 				"    color *= diff;\n" +
// 				"\n" +
// 				"    // --- RED-TINTED SPECULAR (WET BLOOD)\n" +
// 				"    vec3 halfDir = normalize(lightDir + viewDir);\n" +
// 				"    float spec = pow(max(dot(normal, halfDir), 0.0), 64.0);\n" +
// 				"    color += spec * vec3(0.35, 0.03, 0.03);\n" +
// 				"\n" +
// 				"    // --- EDGE GLOSS (SUBTLE)\n" +
// 				"    float fresnel = pow(1.0 - max(dot(normal, viewDir), 0.0), 3.0);\n" +
// 				"    color += fresnel * vec3(0.12, 0.015, 0.015);\n" +
// 				"\n" +
// 				"    // --- VERY SLOW AGING\n" +
// 				"    float age = clamp(uTime * 0.015, 0.0, 1.0);\n" +
// 				"    color *= mix(1.0, 0.7, age);\n" +
// 				"\n" +
// 				"    // --- FINAL TRANSPARENT DECAL OUTPUT\n" +
// 				"    FragColor = vec4(color, base * uAlpha);\n" +
// 				"}\n";
		
// 		var fragmentShaderObject = gl.createShader(gl.FRAGMENT_SHADER);
// 		gl.shaderSource(fragmentShaderObject, fragmentShaderSourceCode);
// 		gl.compileShader(fragmentShaderObject);
		
// 		if(gl.getShaderParameter(fragmentShaderObject, gl.COMPILE_STATUS) == false)
// 		{
// 			var error = gl.getShaderInfoLog(fragmentShaderObject);
// 			if(error.length > 0)
// 			{
// 				alert("Fragment Shader 'Of Model Loader' Compilation Error: " + error);
// 			}
// 			this.uninitialize();
// 		}
		
// 		this.shaderProgramObject = gl.createProgram();
// 		gl.attachShader(this.shaderProgramObject, vertexShaderObject);
// 		gl.attachShader(this.shaderProgramObject, fragmentShaderObject);
		
// 		gl.bindAttribLocation(this.shaderProgramObject, 0, "aPosition");
// 		gl.bindAttribLocation(this.shaderProgramObject, 1, "aTexCoord");

// 		gl.linkProgram(this.shaderProgramObject);

// 		this.modelMatrixUniform = gl.getUniformLocation(this.shaderProgramObject, "uModelMatrix");
// 		this.viewMatrixUniform = gl.getUniformLocation(this.shaderProgramObject, "uViewMatrix");
// 		this.projectionMatrixUniform = gl.getUniformLocation(this.shaderProgramObject, "uProjectionMatrix");
// 		this.timeUniform = gl.getUniformLocation(this.shaderProgramObject, "uTime");
// 		this.alphaUniform = gl.getUniformLocation(this.shaderProgramObject,"uAlpha");

// 		const quad = new Float32Array([
// 			 -0.5, 0.0, -0.5,   0.0, 0.0,
//              0.5, 0.0, -0.5,   1.0, 0.0,
//              0.5, 0.0,  0.5,   1.0, 1.0,
//             -0.5, 0.0,  0.5,   0.0, 1.0
// 		]);

// 		this.vao = gl.createVertexArray();
// 		gl.bindVertexArray(this.vao);

// 		this.vbo = gl.createBuffer();
// 		gl.bindBuffer(gl.ARRAY_BUFFER, this.vbo);
// 		gl.bufferData(gl.ARRAY_BUFFER, quad, gl.STATIC_DRAW);

// 		gl.vertexAttribPointer(0, 3, gl.FLOAT, false, 20, 0);
// 		gl.enableVertexAttribArray(0);
// 		gl.vertexAttribPointer(1, 2, gl.FLOAT, false, 20, 12);
// 		gl.enableVertexAttribArray(1);

// 		gl.bindVertexArray(null);
// 	}

// 	update()
// 	{
// 		for(let d of this.decals)
// 		{
// 			this.time += 0.001;
// 			d.time += this.time;
// 			// d.life -= this.time * 0.001;
// 			d.life -= this.time;
// 		}

// 		this.decals = this.decals.filter(d => d.life > 0.0);
// 	}

// 	draw(perspectiveProjectionMatrix, camPos)
// 	{
// 		gl.useProgram(this.shaderProgramObject);

//             // Transformation
//             var modelMatrix = mat4.create();
//             var viewMatrix = mat4.create();

// 			mat4.translate(modelMatrix, modelMatrix, this.position);
// 			mat4.scale(modelMatrix, modelMatrix, this.scale);
// 			mat4.rotateX(modelMatrix, modelMatrix, this.rotation[0]);
// 			mat4.rotateY(modelMatrix, modelMatrix, this.rotation[1]);
// 			mat4.rotateZ(modelMatrix, modelMatrix, this.rotation[2]);			

// 			mat4.lookAt(viewMatrix, [camPos[0], camPos[1], camPos[2]], [camPos[3], camPos[4], camPos[5]], [0.0, 1.0, 0.0]);

// 			gl.uniformMatrix4fv(this.viewMatrixUniform, false, viewMatrix);
// 			gl.uniformMatrix4fv(this.projectionMatrixUniform, false, perspectiveProjectionMatrix);

// 		gl.bindVertexArray(this.vao);

// 		for(let d of this.decals)
// 		{
// 			let modelMatrix = mat4.create();

// 			mat4.translate(modelMatrix, modelMatrix, d.pos);
// 			mat4.rotateY(modelMatrix, modelMatrix, d.rot);
// 			mat4.scale(modelMatrix, modelMatrix, [d.scale, 1.0, d.scale]);

// 			gl.uniformMatrix4fv(this.modelMatrixUniform, false, modelMatrix);
// 			gl.uniform1f(this.timeUniform, d.time);
// 			gl.uniform1f(this.alphaUniform, d.life);

// 			gl.drawArrays(gl.TRIANGLE_FAN, 0, 4);
// 		}

// 		gl.bindVertexArray(null);

// 		gl.useProgram(null);




			


//             gl.uniformMatrix4fv(this.modelMatrixUniform, false, modelMatrix);
//             gl.uniformMatrix4fv(this.viewMatrixUniform, false, viewMatrix);
//             gl.uniformMatrix4fv(this.projectionMatrixUniform, false, perspectiveProjectionMatrix);

//             gl.activeTexture(gl.TEXTURE0);
//             gl.bindTexture(gl.TEXTURE_2D, this.texture);
//             gl.uniform1i(this.textureSamplerUniform, 0);

//             gl.bindVertexArray(this.vao);

//                 gl.drawArrays(gl.TRIANGLE_FAN, 0, 4);

//             gl.bindVertexArray(null);

//             gl.bindTexture(gl.TEXTURE_2D, null);

//         gl.useProgram(null);

//         this.update();		
// 	}

// 	uninitialize()
//     {

//     }
// };



