#include "PointShadow.h"
#include <stdio.h>
#include <stdlib.h>

PointShadow::PointShadow()
{
	depthShaderProgramObject = 0;
	sceneShaderProgramObject = 0;

	shadowFBO = 0;
	depthCubemap = 0;

	depthModelMatrixUniform = 0;
	for (int i = 0; i < 6; i++)
	{
		depthShadowMatricesUniform[i] = 0;
	}
	depthLightPosUniform = 0;
	depthFarPlaneUniform = 0;

	sceneModelMatrixUniform = 0;
	sceneViewMatrixUniform = 0;
	sceneProjectionMatrixUniform = 0;
	sceneLightPositionUniform = 0;
	sceneViewPositionUniform = 0;
	sceneDiffuseColorUniform = 0;
	sceneDepthMapUniform = 0;
	sceneLKeyPressedUniform = 0;
	sceneFarPlaneUniform = 0;
	sceneReverseNormalsUniform = 0;
	sceneShadowsEnabledUniform = 0;

	shadowWidth = 0;
	shadowHeight = 0;

	gpFile = NULL;
	positionAttributeIndex = 0;
	normalAttributeIndex = 1;
}

PointShadow::~PointShadow()
{
	cleanup();
}

GLuint PointShadow::createShaderObject(GLenum shaderType, const GLchar* sourceCode, const char* type)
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

GLuint PointShadow::linkShaderObject(GLuint vertexShaderObject, GLuint fragmentShaderObject, const char* type)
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

GLuint PointShadow::linkShaderObjectWithGS(GLuint vertexShaderObject, GLuint geometryShaderObject, GLuint fragmentShaderObject, const char* type)
{
	GLuint shaderProgramObject = glCreateProgram();
	glAttachShader(shaderProgramObject, vertexShaderObject);
	glAttachShader(shaderProgramObject, geometryShaderObject);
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
	glDeleteShader(geometryShaderObject);
	glDeleteShader(fragmentShaderObject);
	return shaderProgramObject;
}

BOOL PointShadow::initialize(GLint textureWidth, GLint textureHeight, FILE* logFile, GLuint inPositionAttributeIndex, GLuint inNormalAttributeIndex)
{
	gpFile = logFile;
	positionAttributeIndex = inPositionAttributeIndex;
	normalAttributeIndex = inNormalAttributeIndex;

	const GLchar* depthVertexShaderSourceCode =
		"#version 460 core\n"
		"in vec4 aPosition;\n"
		"uniform mat4 uModelMatrix;\n"
		"out vec4 outWorldPosition;\n"
		"void main(void)\n"
		"{\n"
		"    outWorldPosition = uModelMatrix * aPosition;\n"
		"    gl_Position = outWorldPosition;\n"
		"}\n";

	const GLchar* depthGeometryShaderSourceCode =
		"#version 460 core\n"
		"layout (triangles) in;\n"
		"layout (triangle_strip, max_vertices=18) out;\n"
		"uniform mat4 shadowMatrices[6];\n"
		"in vec4 outWorldPosition[];\n"
		"out vec4 FragPos;\n"
		"void main()\n"
		"{\n"
		"    for(int face = 0; face < 6; ++face)\n"
		"    {\n"
		"        gl_Layer = face;\n"
		"        for(int i = 0; i < 3; ++i)\n"
		"        {\n"
		"            FragPos = outWorldPosition[i];\n"
		"            gl_Position = shadowMatrices[face] * FragPos;\n"
		"            EmitVertex();\n"
		"        }\n"
		"        EndPrimitive();\n"
		"    }\n"
		"}\n";

	const GLchar* depthFragmentShaderSourceCode =
		"#version 460 core\n"
		"in vec4 FragPos;\n"
		"uniform vec3 lightPos;\n"
		"uniform float far_plane;\n"
		"void main()\n"
		"{\n"
		"    float lightDistance = length(FragPos.xyz - lightPos);\n"
		"    lightDistance = lightDistance / far_plane;\n"
		"    gl_FragDepth = lightDistance;\n"
		"}\n";

	GLuint depthVS = createShaderObject(GL_VERTEX_SHADER, depthVertexShaderSourceCode, "Depth Vertex");
	GLuint depthGS = createShaderObject(GL_GEOMETRY_SHADER, depthGeometryShaderSourceCode, "Depth Geometry");
	GLuint depthFS = createShaderObject(GL_FRAGMENT_SHADER, depthFragmentShaderSourceCode, "Depth Fragment");
	if (!depthVS || !depthGS || !depthFS) return FALSE;

	depthShaderProgramObject = linkShaderObjectWithGS(depthVS, depthGS, depthFS, "depth");
	if (!depthShaderProgramObject) return FALSE;

	depthModelMatrixUniform = glGetUniformLocation(depthShaderProgramObject, "uModelMatrix");
	depthLightPosUniform = glGetUniformLocation(depthShaderProgramObject, "lightPos");
	depthFarPlaneUniform = glGetUniformLocation(depthShaderProgramObject, "far_plane");
	{
		char uname[64];
		for (int i = 0; i < 6; i++)
		{
			sprintf(uname, "shadowMatrices[%d]", i);
			depthShadowMatricesUniform[i] = glGetUniformLocation(depthShaderProgramObject, uname);
		}
	}

	const GLchar* sceneVertexShaderSourceCode =
		"#version 460 core\n"
		"in vec4 aPosition;\n"
		"in vec3 aNormal;\n"
		"uniform mat4 uModelMatrix;\n"
		"uniform mat4 uViewMatrix;\n"
		"uniform mat4 uProjectionMatrix;\n"
		"uniform int uReverseNormals;\n"
		"out vec3 outFragPos;\n"
		"out vec3 outNormal;\n"
		"void main(void)\n"
		"{\n"
		"    vec4 worldPosition = uModelMatrix * aPosition;\n"
		"    outFragPos = worldPosition.xyz;\n"
		"    if(uReverseNormals == 1)\n"
		"        outNormal = transpose(inverse(mat3(uModelMatrix))) * (-1.0 * aNormal);\n"
		"    else\n"
		"        outNormal = transpose(inverse(mat3(uModelMatrix))) * aNormal;\n"
		"    gl_Position = uProjectionMatrix * uViewMatrix * worldPosition;\n"
		"}\n";

	const GLchar* sceneFragmentShaderSourceCode =
		"#version 460 core\n"
		"in vec3 outFragPos;\n"
		"in vec3 outNormal;\n"
		"uniform vec3 uLightPosition;\n"
		"uniform vec3 uViewPosition;\n"
		"uniform vec3 uDiffuseColor;\n"
		"uniform samplerCube uDepthMap;\n"
		"uniform int uLKeyPress;\n"
		"uniform float uFarPlane;\n"
		"uniform int uShadowsEnabled;\n"
		"out vec4 FragColor;\n"
		"vec3 gridSamplingDisk[20] = vec3[](\n"
		"   vec3(1, 1,  1), vec3( 1, -1,  1), vec3(-1, -1,  1), vec3(-1, 1,  1),\n"
		"   vec3(1, 1, -1), vec3( 1, -1, -1), vec3(-1, -1, -1), vec3(-1, 1, -1),\n"
		"   vec3(1, 1,  0), vec3( 1, -1,  0), vec3(-1, -1,  0), vec3(-1, 1,  0),\n"
		"   vec3(1, 0,  1), vec3(-1,  0,  1), vec3( 1,  0, -1), vec3(-1, 0, -1),\n"
		"   vec3(0, 1,  1), vec3( 0, -1,  1), vec3( 0, -1, -1), vec3( 0, 1, -1)\n"
		");\n"
		"float ShadowCalculation(vec3 fragPos, vec3 normal, vec3 lightDirection)\n"
		"{\n"
		"    vec3 fragToLight = fragPos - uLightPosition;\n"
		"    float currentDepth = length(fragToLight);\n"
		"    if(currentDepth >= uFarPlane)\n"
		"        return 0.0;\n"
		"    float shadow = 0.0;\n"
		"    float ndotl = max(dot(normal, lightDirection), 0.0);\n"
		"    float bias = max(0.04 * (1.0 - ndotl), 0.010);\n"
		"    int samples = 20;\n"
		"    float viewDistance = length(uViewPosition - fragPos);\n"
		"    float diskRadius = (0.5 + (viewDistance / uFarPlane)) / 90.0;\n"
		"    for(int i = 0; i < samples; ++i)\n"
		"    {\n"
		"        float closestDepth = texture(uDepthMap, fragToLight + gridSamplingDisk[i] * diskRadius).r;\n"
		"        if(closestDepth <= 0.0001)\n"
		"            continue;\n"
		"        closestDepth *= uFarPlane;\n"
		"        if(currentDepth - bias > closestDepth)\n"
		"            shadow += 1.0;\n"
		"    }\n"
		"    shadow /= float(samples);\n"
		"    return shadow;\n"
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
		"    float diff = max(dot(lightDirection, normal), 0.0);\n"
		"    vec3 diffuse = diff * lightColor;\n"
		"    vec3 halfwayDir = normalize(lightDirection + viewDirection);\n"
		"    float spec = pow(max(dot(normal, halfwayDir), 0.0), 64.0);\n"
		"    vec3 specular = spec * lightColor;\n"
		"    float shadow = (uShadowsEnabled == 1) ? ShadowCalculation(outFragPos, normal, lightDirection) : 0.0;\n"
		"    vec3 ambient = vec3(0.28);\n"
		"    vec3 lighting = (ambient + (1.0 - shadow) * (diffuse + specular)) * baseColor;\n"
		"    lighting = max(lighting, baseColor * 0.18);\n"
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
	sceneLightPositionUniform = glGetUniformLocation(sceneShaderProgramObject, "uLightPosition");
	sceneViewPositionUniform = glGetUniformLocation(sceneShaderProgramObject, "uViewPosition");
	sceneDiffuseColorUniform = glGetUniformLocation(sceneShaderProgramObject, "uDiffuseColor");
	sceneDepthMapUniform = glGetUniformLocation(sceneShaderProgramObject, "uDepthMap");
	sceneLKeyPressedUniform = glGetUniformLocation(sceneShaderProgramObject, "uLKeyPress");
	sceneFarPlaneUniform = glGetUniformLocation(sceneShaderProgramObject, "uFarPlane");
	sceneReverseNormalsUniform = glGetUniformLocation(sceneShaderProgramObject, "uReverseNormals");
	sceneShadowsEnabledUniform = glGetUniformLocation(sceneShaderProgramObject, "uShadowsEnabled");

	if (createAndPrepareFBOForDrawing(textureWidth, textureHeight) == FALSE)
	{
		return FALSE;
	}

	return TRUE;
}

BOOL PointShadow::createAndPrepareFBOForDrawing(GLint textureWidth, GLint textureHeight)
{
	GLint maxTextureSize = 0;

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

	glGenTextures(1, &depthCubemap);
	glBindTexture(GL_TEXTURE_CUBE_MAP, depthCubemap);
	for (GLuint i = 0; i < 6; ++i)
	{
		glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_DEPTH_COMPONENT32F, textureWidth, textureHeight, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
	}

	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

	glFramebufferTexture(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, depthCubemap, 0);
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

void PointShadow::beginDepthPass(const mat4 shadowTransforms[6], const GLfloat* lightPosition, GLfloat farPlane, void(*renderSceneCallback)(GLuint, GLuint, GLuint))
{
	glViewport(0, 0, shadowWidth, shadowHeight);
	glBindFramebuffer(GL_FRAMEBUFFER, shadowFBO);
	glClear(GL_DEPTH_BUFFER_BIT);
	glEnable(GL_POLYGON_OFFSET_FILL);
	glPolygonOffset(4.0f, 8.0f);

	glUseProgram(depthShaderProgramObject);
	for (unsigned int i = 0; i < 6; ++i)
	{
		glUniformMatrix4fv(depthShadowMatricesUniform[i], 1, GL_FALSE, shadowTransforms[i]);
	}
	glUniform1f(depthFarPlaneUniform, farPlane);
	glUniform3f(depthLightPosUniform, lightPosition[0], lightPosition[1], lightPosition[2]);
	renderSceneCallback(depthShaderProgramObject, depthModelMatrixUniform, 0);
	glUseProgram(0);

	glDisable(GL_POLYGON_OFFSET_FILL);
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void PointShadow::beginScenePass(const mat4& viewMatrix, const mat4& projectionMatrix, const GLfloat* lightPosition, const GLfloat* cameraPosition, GLfloat farPlane, BOOL bLight, void(*renderSceneCallback)(GLuint, GLuint, GLuint))
{
	glUseProgram(sceneShaderProgramObject);
	glUniformMatrix4fv(sceneViewMatrixUniform, 1, GL_FALSE, viewMatrix);
	glUniformMatrix4fv(sceneProjectionMatrixUniform, 1, GL_FALSE, projectionMatrix);
	glUniform3f(sceneLightPositionUniform, lightPosition[0], lightPosition[1], lightPosition[2]);
	glUniform3f(sceneViewPositionUniform, cameraPosition[0], cameraPosition[1], cameraPosition[2]);
	glUniform1i(sceneLKeyPressedUniform, (bLight == TRUE) ? 1 : 0);
	glUniform1f(sceneFarPlaneUniform, farPlane);
	glUniform1i(sceneShadowsEnabledUniform, 0);

	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_CUBE_MAP, depthCubemap);
	glUniform1i(sceneDepthMapUniform, 1);

	renderSceneCallback(sceneShaderProgramObject, sceneModelMatrixUniform, sceneDiffuseColorUniform);

	glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
}

void PointShadow::endPass(void)
{
	glUseProgram(0);
}

void PointShadow::cleanup(void)
{
	if (depthCubemap)
	{
		glDeleteTextures(1, &depthCubemap);
		depthCubemap = 0;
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

GLuint PointShadow::getDepthShaderProgramObject(void) const { return depthShaderProgramObject; }
GLuint PointShadow::getSceneShaderProgramObject(void) const { return sceneShaderProgramObject; }

GLuint PointShadow::getDepthModelMatrixUniform(void) const { return depthModelMatrixUniform; }
GLuint PointShadow::getDepthShadowMatricesUniform(GLuint index) const
{
	if (index < 6)
	{
		return depthShadowMatricesUniform[index];
	}
	return 0;
}
GLuint PointShadow::getDepthLightPosUniform(void) const { return depthLightPosUniform; }
GLuint PointShadow::getDepthFarPlaneUniform(void) const { return depthFarPlaneUniform; }

GLuint PointShadow::getSceneModelMatrixUniform(void) const { return sceneModelMatrixUniform; }
GLuint PointShadow::getSceneViewMatrixUniform(void) const { return sceneViewMatrixUniform; }
GLuint PointShadow::getSceneProjectionMatrixUniform(void) const { return sceneProjectionMatrixUniform; }
GLuint PointShadow::getSceneLightPositionUniform(void) const { return sceneLightPositionUniform; }
GLuint PointShadow::getSceneViewPositionUniform(void) const { return sceneViewPositionUniform; }
GLuint PointShadow::getSceneDiffuseColorUniform(void) const { return sceneDiffuseColorUniform; }
GLuint PointShadow::getSceneDepthMapUniform(void) const { return sceneDepthMapUniform; }
GLuint PointShadow::getSceneLKeyPressedUniform(void) const { return sceneLKeyPressedUniform; }
GLuint PointShadow::getSceneFarPlaneUniform(void) const { return sceneFarPlaneUniform; }
GLuint PointShadow::getSceneReverseNormalsUniform(void) const { return sceneReverseNormalsUniform; }
GLuint PointShadow::getSceneShadowsEnabledUniform(void) const { return sceneShadowsEnabledUniform; }

GLuint PointShadow::getShadowFBO(void) const { return shadowFBO; }
GLuint PointShadow::getDepthCubemap(void) const { return depthCubemap; }

GLint PointShadow::getShadowWidth(void) const { return shadowWidth; }
GLint PointShadow::getShadowHeight(void) const { return shadowHeight; }
