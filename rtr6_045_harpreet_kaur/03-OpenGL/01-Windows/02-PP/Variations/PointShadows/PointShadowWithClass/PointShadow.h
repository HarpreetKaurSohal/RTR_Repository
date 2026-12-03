#pragma once

#include <windows.h>
#include <stdio.h>
#include <GL/glew.h>
#include "vmath.h"

using namespace vmath;

class PointShadow
{
private:
	GLuint depthShaderProgramObject;
	GLuint sceneShaderProgramObject;

	GLuint shadowFBO;
	GLuint depthCubemap;

	GLuint depthModelMatrixUniform;
	GLuint depthShadowMatricesUniform[6];
	GLuint depthLightPosUniform;
	GLuint depthFarPlaneUniform;

	GLuint sceneModelMatrixUniform;
	GLuint sceneViewMatrixUniform;
	GLuint sceneProjectionMatrixUniform;
	GLuint sceneLightPositionUniform;
	GLuint sceneViewPositionUniform;
	GLuint sceneDiffuseColorUniform;
	GLuint sceneDepthMapUniform;
	GLuint sceneLKeyPressedUniform;
	GLuint sceneFarPlaneUniform;
	GLuint sceneReverseNormalsUniform;
	GLuint sceneShadowsEnabledUniform;

	GLint shadowWidth;
	GLint shadowHeight;

	FILE* gpFile;
	GLuint positionAttributeIndex;
	GLuint normalAttributeIndex;

	GLuint createShaderObject(GLenum shaderType, const GLchar* sourceCode, const char* type);
	GLuint linkShaderObject(GLuint vertexShaderObject, GLuint fragmentShaderObject, const char* type);
	GLuint linkShaderObjectWithGS(GLuint vertexShaderObject, GLuint geometryShaderObject, GLuint fragmentShaderObject, const char* type);

public:
	PointShadow();
	~PointShadow();

	BOOL initialize(GLint textureWidth, GLint textureHeight, FILE* logFile, GLuint inPositionAttributeIndex, GLuint inNormalAttributeIndex);
	BOOL createAndPrepareFBOForDrawing(GLint textureWidth, GLint textureHeight);

	void beginDepthPass(const mat4 shadowTransforms[6], const GLfloat* lightPosition, GLfloat farPlane, void(*renderSceneCallback)(GLuint, GLuint, GLuint));
	void beginScenePass(const mat4& viewMatrix, const mat4& projectionMatrix, const GLfloat* lightPosition, const GLfloat* cameraPosition, GLfloat farPlane, BOOL bLight, void(*renderSceneCallback)(GLuint, GLuint, GLuint));
	void endPass(void);

	void cleanup(void);

	GLuint getDepthShaderProgramObject(void) const;
	GLuint getSceneShaderProgramObject(void) const;

	GLuint getDepthModelMatrixUniform(void) const;
	GLuint getDepthShadowMatricesUniform(GLuint index) const;
	GLuint getDepthLightPosUniform(void) const;
	GLuint getDepthFarPlaneUniform(void) const;

	GLuint getSceneModelMatrixUniform(void) const;
	GLuint getSceneViewMatrixUniform(void) const;
	GLuint getSceneProjectionMatrixUniform(void) const;
	GLuint getSceneLightPositionUniform(void) const;
	GLuint getSceneViewPositionUniform(void) const;
	GLuint getSceneDiffuseColorUniform(void) const;
	GLuint getSceneDepthMapUniform(void) const;
	GLuint getSceneLKeyPressedUniform(void) const;
	GLuint getSceneFarPlaneUniform(void) const;
	GLuint getSceneReverseNormalsUniform(void) const;
	GLuint getSceneShadowsEnabledUniform(void) const;

	GLuint getShadowFBO(void) const;
	GLuint getDepthCubemap(void) const;

	GLint getShadowWidth(void) const;
	GLint getShadowHeight(void) const;
};
