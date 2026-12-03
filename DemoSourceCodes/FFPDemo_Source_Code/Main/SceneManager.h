// SceneManager.h - Header file for scene management
#ifndef SCENE_MANAGER_H
#define SCENE_MANAGER_H

#include <windows.h>

// Scene function pointers
typedef void (*SceneInitFunc)(void);
typedef void (*SceneDisplayFunc)(void);
typedef void (*SceneUpdateFunc)(void);
typedef void (*SceneCleanupFunc)(void);

// Scene structure
typedef struct Scene {
    int id;
    char name[50];
    DWORD duration;
    SceneInitFunc init;
    SceneDisplayFunc display;
    SceneUpdateFunc update;
    SceneCleanupFunc cleanup;
    struct Scene* next;
} Scene;

// Scene manager structure
typedef struct {
    Scene* head;
    Scene* current;
    int sceneCount;
    DWORD sceneStartTime;
} SceneManager;

// Function declarations
void InitSceneManager(void);
void AddScene(int id, const char* name, DWORD duration, SceneInitFunc init, SceneDisplayFunc display,
    SceneUpdateFunc update, SceneCleanupFunc cleanup);
void SwitchToScene(int sceneId);
void SwitchToNextScene(void);
void DisplayCurrentScene(void);
void UpdateCurrentScene(void);
void CleanupSceneManager(void);
Scene* FindSceneById(int id);

// Global scene manager
extern SceneManager gSceneManager;

DWORD GetCurrentSceneStartTime(void);
DWORD GetCurrentSceneElapsedTime(void);

#endif 