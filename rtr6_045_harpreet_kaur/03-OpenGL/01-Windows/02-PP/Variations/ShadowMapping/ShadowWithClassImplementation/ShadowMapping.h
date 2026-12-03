#pragma once

#include <windows.h>
#include <stdio.h>
#include <GL/glew.h>
#include "vmath.h"

using namespace vmath;

class ShadowMapping
{
private:
	GLuint depthShaderProgramObject;
	GLuint sceneShaderProgramObject;

	GLuint shadowFBO;
	GLuint shadowDepthTexture;

	GLuint depthModelMatrixUniform;
	GLuint depthLightSpaceMatrixUniform;

	GLuint sceneModelMatrixUniform;
	GLuint sceneViewMatrixUniform;
	GLuint sceneProjectionMatrixUniform;
	GLuint sceneLightSpaceMatrixUniform;
	GLuint sceneLightPositionUniform;
	GLuint sceneViewPositionUniform;
	GLuint sceneDiffuseColorUniform;
	GLuint sceneShadowMapUniform;
	GLuint sceneLKeyPressedUniform;
	GLuint sceneApplyShadowUniform;

	GLint shadowWidth;
	GLint shadowHeight;

	FILE* gpFile;
	GLuint positionAttributeIndex;
	GLuint normalAttributeIndex;

	GLuint createShaderObject(GLenum shaderType, const GLchar* sourceCode, const char* type);
	GLuint linkShaderObject(GLuint vertexShaderObject, GLuint fragmentShaderObject, const char* type);

public:
	ShadowMapping();
	~ShadowMapping();

	BOOL initialize(GLint textureWidth, GLint textureHeight, FILE* logFile, GLuint inPositionAttributeIndex, GLuint inNormalAttributeIndex);
	BOOL createAndPrepareFBOForDrawing(GLint textureWidth, GLint textureHeight);

	void beginDepthPass(const mat4& lightSpaceMatrix, void(*renderSceneCallback)(GLuint, GLuint, GLuint));
	void beginScenePass(const mat4& viewMatrix, const mat4& projectionMatrix, const mat4& lightSpaceMatrix, const GLfloat* lightPosition, const GLfloat* cameraPosition, BOOL bLight, void(*renderSceneCallback)(GLuint, GLuint, GLuint));
	void endPass(void);

	void cleanup(void);

	GLuint getDepthShaderProgramObject(void) const;
	GLuint getSceneShaderProgramObject(void) const;

	GLuint getDepthModelMatrixUniform(void) const;
	GLuint getDepthLightSpaceMatrixUniform(void) const;

	GLuint getSceneModelMatrixUniform(void) const;
	GLuint getSceneViewMatrixUniform(void) const;
	GLuint getSceneProjectionMatrixUniform(void) const;
	GLuint getSceneLightSpaceMatrixUniform(void) const;
	GLuint getSceneLightPositionUniform(void) const;
	GLuint getSceneViewPositionUniform(void) const;
	GLuint getSceneDiffuseColorUniform(void) const;
	GLuint getSceneShadowMapUniform(void) const;
	GLuint getSceneLKeyPressedUniform(void) const;
	GLuint getSceneApplyShadowUniform(void) const;

	GLuint getShadowFBO(void) const;
	GLuint getShadowDepthTexture(void) const;

	GLint getShadowWidth(void) const;
	GLint getShadowHeight(void) const;
};
