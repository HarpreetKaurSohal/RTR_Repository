#pragma once

extern "C" void getSphereVertexData(float spherePositionCoords[2883], float sphereNormalCoords[2883], float sphereTexCoords[1922], unsigned short sphereElements[5400]);

extern "C" unsigned int getNumberOfSphereVertices(void);

extern "C" unsigned int getNumberOfSphereElements(void);
