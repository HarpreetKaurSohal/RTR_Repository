#pragma once

#ifdef __cplusplus
extern "C" {
#endif

void getSphereVertexData(float spherePositionCoords[2883], float sphereNormalCoords[2883], float sphereTexCoords[1922], unsigned short sphereElements[5400]);

unsigned int getNumberOfSphereVertices(void);

unsigned int getNumberOfSphereElements(void);

#ifdef __cplusplus
}
#endif
