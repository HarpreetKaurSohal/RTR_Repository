#include "Sphere.h"
#import <math.h>

extern "C" void getSphereVertexData(float spherePositionCoords[2883],
                                    float sphereNormalCoords[2883],
                                    float sphereTexCoords[1922],
                                    unsigned short sphereElements[5400]) {
  int i, j;
  int slices = 30;
  int stacks = 30;
  float radius = 1.0f;

  int posCount = 0;
  int texCount = 0;
  for (i = 0; i <= stacks; i++) {
    float lat0 = M_PI * (-0.5 + (float)(i) / stacks);
    float z0 = radius * sin(lat0);
    float r0 = radius * cos(lat0);

    for (j = 0; j <= slices; j++) {
      float lng = 2 * M_PI * (float)(j) / slices;
      float x = r0 * cos(lng);
      float y = r0 * sin(lng);

      if (posCount < 2883) {
        spherePositionCoords[posCount] = x;
        sphereNormalCoords[posCount] = x / radius;
        posCount++;
        spherePositionCoords[posCount] = y;
        sphereNormalCoords[posCount] = y / radius;
        posCount++;
        spherePositionCoords[posCount] = z0;
        sphereNormalCoords[posCount] = z0 / radius;
        posCount++;
      }

      if (texCount < 1922) {
        sphereTexCoords[texCount++] = (float)j / slices;
        sphereTexCoords[texCount++] = (float)i / stacks;
      }
    }
  }

  int elCount = 0;
  for (i = 0; i < stacks; i++) {
    for (j = 0; j < slices; j++) {
      int first = (i * (slices + 1)) + j;
      int second = first + slices + 1;

      if (elCount < 5400) {
        sphereElements[elCount++] = first;
        sphereElements[elCount++] = second;
        sphereElements[elCount++] = first + 1;

        sphereElements[elCount++] = second;
        sphereElements[elCount++] = second + 1;
        sphereElements[elCount++] = first + 1;
      }
    }
  }
}

extern "C" unsigned int getNumberOfSphereVertices(void) {
  return (30 + 1) * (30 + 1);
}

extern "C" unsigned int getNumberOfSphereElements(void) { return 30 * 30 * 6; }
