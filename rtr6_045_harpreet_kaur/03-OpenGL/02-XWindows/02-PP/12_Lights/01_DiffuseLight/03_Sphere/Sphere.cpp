#include "Sphere.h"
#include <cmath>

#define PI 3.14159265358979323846f

void getSphereVertexData(float* vertices_out, float* normals_out, float* texcoords_out, unsigned short* elements_out)
{
    const int stacks = 50;
    const int slices = 50;
    const float radius = 1.0f;
    
    int vertexIndex = 0;
    int normalIndex = 0;
    int texIndex = 0;
    
    // Generate vertices, normals, and texture coordinates
    for (int stack = 0; stack <= stacks; ++stack)
    {
        float phi = PI * float(stack) / float(stacks);
        float sinPhi = sinf(phi);
        float cosPhi = cosf(phi);
        
        for (int slice = 0; slice <= slices; ++slice)
        {
            float theta = 2.0f * PI * float(slice) / float(slices);
            float sinTheta = sinf(theta);
            float cosTheta = cosf(theta);
            
            // Vertex position
            float x = radius * sinPhi * cosTheta;
            float y = radius * cosPhi;
            float z = radius * sinPhi * sinTheta;
            
            vertices_out[vertexIndex++] = x;
            vertices_out[vertexIndex++] = y;
            vertices_out[vertexIndex++] = z;
            
            // Normal (normalized position for a unit sphere)
            normals_out[normalIndex++] = x;
            normals_out[normalIndex++] = y;
            normals_out[normalIndex++] = z;
            
            // Texture coordinates
            texcoords_out[texIndex++] = float(slice) / float(slices);
            texcoords_out[texIndex++] = float(stack) / float(stacks);
        }
    }
    
    // Generate indices
    int elementIndex = 0;
    for (int stack = 0; stack < stacks; ++stack)
    {
        for (int slice = 0; slice < slices; ++slice)
        {
            int first = stack * (slices + 1) + slice;
            int second = first + slices + 1;
            
            // First triangle
            elements_out[elementIndex++] = first;
            elements_out[elementIndex++] = second;
            elements_out[elementIndex++] = first + 1;
            
            // Second triangle
            elements_out[elementIndex++] = second;
            elements_out[elementIndex++] = second + 1;
            elements_out[elementIndex++] = first + 1;
        }
    }
}

unsigned int getNumberOfSphereVertices()
{
    return (51 * 51); // (stacks + 1) * (slices + 1) = 51 * 51 = 2601
}

unsigned int getNumberOfSphereElements()
{
    return (50 * 50 * 6); // stacks * slices * 6 = 15000
}