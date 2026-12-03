#include "ShadowMapping.h"
#include <stdio.h>
#include <stdlib.h>

ShadowMapping::ShadowMapping()
{
	depthShaderProgramObject = 0;
	sceneShaderProgramObject = 0;

	shadowFBO = 0;
	shadowDepthTexture = 0;

	depthModelMatrixUniform = 0;
	depthLightSpaceMatrixUniform = 0;

	sceneModelMatrixUniform = 0;
	sceneViewMatrixUniform = 0;
	sceneProjectionMatrixUniform = 0;
	sceneLightSpaceMatrixUniform = 0;
	sceneLightPositionUniform = 0;
	sceneViewPositionUniform = 0;
	sceneDiffuseColorUniform = 0;
	sceneShadowMapUniform = 0;
	sceneLKeyPressedUniform = 0;
	sceneApplyShadowUniform = 0;

	shadowWidth = 0;
	shadowHeight = 0;

	gpFile = NULL;
	positionAttributeIndex = 0;
	normalAttributeIndex = 1;
}

ShadowMapping::~ShadowMapping()
{
	cleanup();
}

GLuint ShadowMapping::createShaderObject(GLenum shaderType, const GLchar* sourceCode, const char* type)
{
	GLuint shaderObject = glCreateShader(shaderType);
	glShaderSource(shaderObject, 1, (const GLchar**)&sourceCode, NULL);
	glCompileShader(shaderObject);

	GLint status = 0;
	GLint infoLogLength = 0;
	GLchar* szInfoLog = NULL;

	glGetShaderiv(shaderObject, GL_COMPILE_STATUS, &status);
	if (status == GL_FALSE)
	{
		glGetShaderiv(shaderObject, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0)
		{
			szInfoLog = (GLchar*)malloc(infoLogLength * sizeof(GLchar));
			if (szInfoLog != NULL)
			{
				glGetShaderInfoLog(shaderObject, infoLogLength, NULL, szInfoLog);
				if (gpFile)
				{
					fprintf(gpFile, "%s Shader compilation log = %s\n", type, szInfoLog);
				}
				free(szInfoLog);
				szInfoLog = NULL;
			}
		}
		glDeleteShader(shaderObject);
		return 0;
	}

	return shaderObject;
}

GLuint ShadowMapping::linkShaderObject(GLuint vertexShaderObject, GLuint fragmentShaderObject, const char* type)
{
	GLuint shaderProgramObject = glCreateProgram();
	glAttachShader(shaderProgramObject, vertexShaderObject);
	glAttachShader(shaderProgramObject, fragmentShaderObject);
	glBindAttribLocation(shaderProgramObject, positionAttributeIndex, "aPosition");
	glBindAttribLocation(shaderProgramObject, normalAttributeIndex, "aNormal");
	glLinkProgram(shaderProgramObject);

	GLint status = 0;
	GLint infoLogLength = 0;
	GLchar* szInfoLog = NULL;

	glGetProgramiv(shaderProgramObject, GL_LINK_STATUS, &status);
	if (status == GL_FALSE)
	{
		glGetProgramiv(shaderProgramObject, GL_INFO_LOG_LENGTH, &infoLogLength);
		if (infoLogLength > 0)
		{
			szInfoLog = (GLchar*)malloc(infoLogLength * sizeof(GLchar));
			if (szInfoLog != NULL)
			{
				glGetProgramInfoLog(shaderProgramObject, infoLogLength, NULL, szInfoLog);
				if (gpFile)
				{
					fprintf(gpFile, "Shader program for %s link log = %s\n", type, szInfoLog);
				}
				free(szInfoLog);
				szInfoLog = NULL;
			}
		}
		glDeleteProgram(shaderProgramObject);
		return 0;
	}

	glDeleteShader(vertexShaderObject);
	glDeleteShader(fragmentShaderObject);
	return shaderProgramObject;
}

BOOL ShadowMapping::initialize(GLint textureWidth, GLint textureHeight, FILE* logFile, GLuint inPositionAttributeIndex, GLuint inNormalAttributeIndex)
{
	gpFile = logFile;
	positionAttributeIndex = inPositionAttributeIndex;
	normalAttributeIndex = inNormalAttributeIndex;

	const GLchar* depthVertexShaderSourceCode =
		"#version 460 core\n"
		"in vec4 aPosition;\n"
		"uniform mat4 uModelMatrix;\n"
		"uniform mat4 uLightSpaceMatrix;\n"
		"void main(void)\n"
		"{\n"
		"    gl_Position = uLightSpaceMatrix * uModelMatrix * aPosition;\n"
		"}\n";

	const GLchar* depthFragmentShaderSourceCode =
		"#version 460 core\n"
		"void main(void)\n"
		"{\n"
		"}\n";

	GLuint depthVS = createShaderObject(GL_VERTEX_SHADER, depthVertexShaderSourceCode, "Depth Vertex");
	GLuint depthFS = createShaderObject(GL_FRAGMENT_SHADER, depthFragmentShaderSourceCode, "Depth Fragment");
	if (!depthVS || !depthFS) return FALSE;

	depthShaderProgramObject = linkShaderObject(depthVS, depthFS, "depth");
	if (!depthShaderProgramObject) return FALSE;

	depthModelMatrixUniform = glGetUniformLocation(depthShaderProgramObject, "uModelMatrix");
	depthLightSpaceMatrixUniform = glGetUniformLocation(depthShaderProgramObject, "uLightSpaceMatrix");

	const GLchar* sceneVertexShaderSourceCode =
		"#version 460 core\n"
		"in vec4 aPosition;\n"
		"in vec3 aNormal;\n"
		"uniform mat4 uModelMatrix;\n"
		"uniform mat4 uViewMatrix;\n"
		"uniform mat4 uProjectionMatrix;\n"
		"uniform mat4 uLightSpaceMatrix;\n"
		"out vec3 outFragPos;\n"
		"out vec3 outNormal;\n"
		"out vec4 outFragPosLightSpace;\n"
		"void main(void)\n"
		"{\n"
		"    vec4 worldPosition = uModelMatrix * aPosition;\n"
		"    outFragPos = worldPosition.xyz;\n"
		"    outNormal = mat3(transpose(inverse(uModelMatrix))) * aNormal;\n"
		"    outFragPosLightSpace = uLightSpaceMatrix * worldPosition;\n"
		"    gl_Position = uProjectionMatrix * uViewMatrix * worldPosition;\n"
		"}\n";

	const GLchar* sceneFragmentShaderSourceCode =
		"#version 460 core\n"
		"in vec3 outFragPos;\n"
		"in vec3 outNormal;\n"
		"in vec4 outFragPosLightSpace;\n"
		"uniform vec3 uLightPosition;\n"
		"uniform vec3 uViewPosition;\n"
		"uniform vec3 uDiffuseColor;\n"
		"uniform sampler2D uShadowMap;\n"
		"uniform int uLKeyPress;\n"
		"uniform int uApplyShadow;\n"
		"out vec4 FragColor;\n"
		"float calculateShadow(vec4 fragPosLightSpace, vec3 normal, vec3 lightDirection)\n"
		"{\n"
		"    vec3 projCoords = fragPosLightSpace.xyz / fragPosLightSpace.w;\n"
		"    projCoords = projCoords * 0.5 + 0.5;\n"
		"    if (projCoords.z < 0.0 || projCoords.z > 1.0) return 0.0;\n"
		"    if (projCoords.x < 0.0 || projCoords.x > 1.0 || projCoords.y < 0.0 || projCoords.y > 1.0) return 0.0;\n"
		"    float bias = max(0.01 * (1.0 - dot(normal, lightDirection)), 0.0015);\n"
		"    float shadow = 0.0;\n"
		"    vec2 texelSize = 1.0 / textureSize(uShadowMap, 0);\n"
		"    for (int x = -2; x <= 2; x++)\n"
		"    {\n"
		"        for (int y = -2; y <= 2; y++)\n"
		"        {\n"
		"            float closestDepth = texture(uShadowMap, projCoords.xy + vec2(float(x), float(y)) * texelSize).r;\n"
		"            shadow += (projCoords.z - bias > closestDepth) ? 1.0 : 0.0;\n"
		"        }\n"
		"    }\n"
		"    return shadow / 25.0;\n"
		"}\n"
		"void main(void)\n"
		"{\n"
		"    vec3 baseColor = uDiffuseColor;\n"
		"    vec3 lightColor = vec3(1.0);\n"
		"    if (uLKeyPress == 0)\n"
		"    {\n"
		"        FragColor = vec4(baseColor, 1.0);\n"
		"        return;\n"
		"    }\n"
		"    vec3 normal = normalize(outNormal);\n"
		"    vec3 lightDirection = normalize(uLightPosition - outFragPos);\n"
		"    vec3 viewDirection = normalize(uViewPosition - outFragPos);\n"
		"    vec3 reflectDir = reflect(-lightDirection, normal);\n"
		"    float diff = max(dot(lightDirection, normal), 0.0);\n"
		"    vec3 diffuse = diff * lightColor;\n"
		"    vec3 halfwayDir = normalize(lightDirection + viewDirection);\n"
		"    float spec = pow(max(dot(normal, halfwayDir), 0.0), 64.0);\n"
		"    vec3 specular = spec * lightColor;\n"
		"    float shadow = (uApplyShadow == 1) ? calculateShadow(outFragPosLightSpace, normal, lightDirection) : 0.0;\n"
		"    vec3 ambient = 0.3 * lightColor;\n"
		"    vec3 lighting = (ambient + (1.0 - shadow) * (diffuse + specular)) * baseColor;\n"
		"    FragColor = vec4(lighting, 1.0);\n"
		"}\n";

	GLuint sceneVS = createShaderObject(GL_VERTEX_SHADER, sceneVertexShaderSourceCode, "Scene Vertex");
	GLuint sceneFS = createShaderObject(GL_FRAGMENT_SHADER, sceneFragmentShaderSourceCode, "Scene Fragment");
	if (!sceneVS || !sceneFS) return FALSE;

	sceneShaderProgramObject = linkShaderObject(sceneVS, sceneFS, "scene");
	if (!sceneShaderProgramObject) return FALSE;

	sceneModelMatrixUniform = glGetUniformLocation(sceneShaderProgramObject, "uModelMatrix");
	sceneViewMatrixUniform = glGetUniformLocation(sceneShaderProgramObject, "uViewMatrix");
	sceneProjectionMatrixUniform = glGetUniformLocation(sceneShaderProgramObject, "uProjectionMatrix");
	sceneLightSpaceMatrixUniform = glGetUniformLocation(sceneShaderProgramObject, "uLightSpaceMatrix");
	sceneLightPositionUniform = glGetUniformLocation(sceneShaderProgramObject, "uLightPosition");
	sceneViewPositionUniform = glGetUniformLocation(sceneShaderProgramObject, "uViewPosition");
	sceneDiffuseColorUniform = glGetUniformLocation(sceneShaderProgramObject, "uDiffuseColor");
	sceneShadowMapUniform = glGetUniformLocation(sceneShaderProgramObject, "uShadowMap");
	sceneLKeyPressedUniform = glGetUniformLocation(sceneShaderProgramObject, "uLKeyPress");
	sceneApplyShadowUniform = glGetUniformLocation(sceneShaderProgramObject, "uApplyShadow");

	if (createAndPrepareFBOForDrawing(textureWidth, textureHeight) == FALSE)
	{
		return FALSE;
	}

	return TRUE;
}

BOOL ShadowMapping::createAndPrepareFBOForDrawing(GLint textureWidth, GLint textureHeight)
{
	GLint maxTextureSize = 0;
	GLfloat borderColor[] = { 1.0f, 1.0f, 1.0f, 1.0f };

	glGetIntegerv(GL_MAX_TEXTURE_SIZE, &maxTextureSize);
	if (textureWidth > maxTextureSize || textureHeight > maxTextureSize)
	{
		if (gpFile)
		{
			fprintf(gpFile, "Shadow texture size exceeds GL_MAX_TEXTURE_SIZE!\n");
		}
		return FALSE;
	}

	shadowWidth = textureWidth;
	shadowHeight = textureHeight;

	glGenFramebuffers(1, &shadowFBO);
	glBindFramebuffer(GL_FRAMEBUFFER, shadowFBO);

	glGenTextures(1, &shadowDepthTexture);
	glBindTexture(GL_TEXTURE_2D, shadowDepthTexture);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT32F, textureWidth, textureHeight, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
	glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);

	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, shadowDepthTexture, 0);
	glDrawBuffer(GL_NONE);
	glReadBuffer(GL_NONE);

	if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
	{
		if (gpFile)
		{
			fprintf(gpFile, "Shadow framebuffer is incomplete!\n");
		}
		glBindFramebuffer(GL_FRAMEBUFFER, 0);
		return FALSE;
	}

	glBindFramebuffer(GL_FRAMEBUFFER, 0);
	return TRUE;
}

void ShadowMapping::beginDepthPass(const mat4& lightSpaceMatrix, void(*renderSceneCallback)(GLuint, GLuint, GLuint))
{
	glViewport(0, 0, shadowWidth, shadowHeight);
	glBindFramebuffer(GL_FRAMEBUFFER, shadowFBO);
	glClear(GL_DEPTH_BUFFER_BIT);
	glEnable(GL_POLYGON_OFFSET_FILL);
	glPolygonOffset(2.0f, 4.0f);
	glUseProgram(depthShaderProgramObject);
	glUniformMatrix4fv(depthLightSpaceMatrixUniform, 1, GL_FALSE, lightSpaceMatrix);
	renderSceneCallback(depthShaderProgramObject, depthModelMatrixUniform, 0);
	glUseProgram(0);
	glDisable(GL_POLYGON_OFFSET_FILL);
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void ShadowMapping::beginScenePass(const mat4& viewMatrix, const mat4& projectionMatrix, const mat4& lightSpaceMatrix, const GLfloat* lightPosition, const GLfloat* cameraPosition, BOOL bLight, void(*renderSceneCallback)(GLuint, GLuint, GLuint))
{
	glUseProgram(sceneShaderProgramObject);
	glUniformMatrix4fv(sceneViewMatrixUniform, 1, GL_FALSE, viewMatrix);
	glUniformMatrix4fv(sceneProjectionMatrixUniform, 1, GL_FALSE, projectionMatrix);
	glUniformMatrix4fv(sceneLightSpaceMatrixUniform, 1, GL_FALSE, lightSpaceMatrix);
	glUniform3f(sceneLightPositionUniform, lightPosition[0], lightPosition[1], lightPosition[2]);
	glUniform3f(sceneViewPositionUniform, cameraPosition[0], cameraPosition[1], cameraPosition[2]);
	glUniform1i(sceneLKeyPressedUniform, (bLight == TRUE) ? 1 : 0);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, shadowDepthTexture);
	glUniform1i(sceneShadowMapUniform, 0);
	renderSceneCallback(sceneShaderProgramObject, sceneModelMatrixUniform, sceneDiffuseColorUniform);
	glBindTexture(GL_TEXTURE_2D, 0);
}

void ShadowMapping::endPass(void)
{
	glUseProgram(0);
}

void ShadowMapping::cleanup(void)
{
	if (shadowDepthTexture)
	{
		glDeleteTextures(1, &shadowDepthTexture);
		shadowDepthTexture = 0;
	}

	if (shadowFBO)
	{
		glDeleteFramebuffers(1, &shadowFBO);
		shadowFBO = 0;
	}

	if (sceneShaderProgramObject)
	{
		glDeleteProgram(sceneShaderProgramObject);
		sceneShaderProgramObject = 0;
	}

	if (depthShaderProgramObject)
	{
		glDeleteProgram(depthShaderProgramObject);
		depthShaderProgramObject = 0;
	}
}

GLuint ShadowMapping::getDepthShaderProgramObject(void) const { return depthShaderProgramObject; }
GLuint ShadowMapping::getSceneShaderProgramObject(void) const { return sceneShaderProgramObject; }

GLuint ShadowMapping::getDepthModelMatrixUniform(void) const { return depthModelMatrixUniform; }
GLuint ShadowMapping::getDepthLightSpaceMatrixUniform(void) const { return depthLightSpaceMatrixUniform; }

GLuint ShadowMapping::getSceneModelMatrixUniform(void) const { return sceneModelMatrixUniform; }
GLuint ShadowMapping::getSceneViewMatrixUniform(void) const { return sceneViewMatrixUniform; }
GLuint ShadowMapping::getSceneProjectionMatrixUniform(void) const { return sceneProjectionMatrixUniform; }
GLuint ShadowMapping::getSceneLightSpaceMatrixUniform(void) const { return sceneLightSpaceMatrixUniform; }
GLuint ShadowMapping::getSceneLightPositionUniform(void) const { return sceneLightPositionUniform; }
GLuint ShadowMapping::getSceneViewPositionUniform(void) const { return sceneViewPositionUniform; }
GLuint ShadowMapping::getSceneDiffuseColorUniform(void) const { return sceneDiffuseColorUniform; }
GLuint ShadowMapping::getSceneShadowMapUniform(void) const { return sceneShadowMapUniform; }
GLuint ShadowMapping::getSceneLKeyPressedUniform(void) const { return sceneLKeyPressedUniform; }
GLuint ShadowMapping::getSceneApplyShadowUniform(void) const { return sceneApplyShadowUniform; }

GLuint ShadowMapping::getShadowFBO(void) const { return shadowFBO; }
GLuint ShadowMapping::getShadowDepthTexture(void) const { return shadowDepthTexture; }

GLint ShadowMapping::getShadowWidth(void) const { return shadowWidth; }
GLint ShadowMapping::getShadowHeight(void) const { return shadowHeight; }
