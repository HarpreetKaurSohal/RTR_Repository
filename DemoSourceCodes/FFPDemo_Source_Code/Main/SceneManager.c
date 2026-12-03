#include "SceneManager.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Global scene manager instance
SceneManager gSceneManager = { NULL, NULL, 0, 0 };

void InitSceneManager(void) {
    gSceneManager.head = NULL;
    gSceneManager.current = NULL;
    gSceneManager.sceneCount = 0;
    gSceneManager.sceneStartTime = GetTickCount();
}

void AddScene(int id, const char* name, DWORD duration, SceneInitFunc init, SceneDisplayFunc display,
    SceneUpdateFunc update, SceneCleanupFunc cleanup) {
    // Allocate memory for new scene
    Scene* newScene = (Scene*)malloc(sizeof(Scene));
    if (!newScene) {
        fprintf(stderr, "Failed to allocate memory for scene\n");
        return;
    }

    // Initialize scene data
    newScene->id = id;
    strncpy(newScene->name, name, sizeof(newScene->name) - 1);
    newScene->name[sizeof(newScene->name) - 1] = '\0';
    newScene->duration = duration;  
    newScene->init = init;
    newScene->display = display;
    newScene->update = update;
    newScene->cleanup = cleanup;
    newScene->next = NULL;

    // Add to linked list
    if (gSceneManager.head == NULL) {
        gSceneManager.head = newScene;
        gSceneManager.current = newScene;
    }
    else {
        Scene* temp = gSceneManager.head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newScene;
    }

    gSceneManager.sceneCount++;
}

Scene* FindSceneById(int id) {
    Scene* current = gSceneManager.head;
    while (current != NULL) {
        if (current->id == id) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

void SwitchToScene(int sceneId) {
    Scene* targetScene = FindSceneById(sceneId);
    if (!targetScene) {
        fprintf(stderr, "Scene with ID %d not found\n", sceneId);
        return;
    }

    // Cleanup current scene
    if (gSceneManager.current && gSceneManager.current->cleanup) {
        gSceneManager.current->cleanup();
    }

    // Switch to new scene
    gSceneManager.current = targetScene;
    gSceneManager.sceneStartTime = GetTickCount();

    // Initialize new scene
    if (gSceneManager.current->init) {
        gSceneManager.current->init();
    }

    printf("Switched to scene: %s (ID: %d)\n", gSceneManager.current->name, gSceneManager.current->id);
}

void SwitchToNextScene(void) {
    if (!gSceneManager.current) return;

    Scene* nextScene = gSceneManager.current->next;
    if (nextScene) {
        SwitchToScene(nextScene->id);
    }
    else {
        // Loop back to first scene
        if (gSceneManager.head) {
            SwitchToScene(gSceneManager.head->id);
        }
    }
}

void DisplayCurrentScene(void) {
    if (gSceneManager.current && gSceneManager.current->display) {
        gSceneManager.current->display();
    }
}

void UpdateCurrentScene(void) {
    if (gSceneManager.current && gSceneManager.current->update) {
        gSceneManager.current->update();
    }
}

void CleanupSceneManager(void) {
    // Cleanup current scene
    if (gSceneManager.current && gSceneManager.current->cleanup) {
        gSceneManager.current->cleanup();
    }

    // Free all scenes in the linked list
    Scene* current = gSceneManager.head;
    while (current != NULL) {
        Scene* next = current->next;
        free(current);
        current = next;
    }

    gSceneManager.head = NULL;
    gSceneManager.current = NULL;
    gSceneManager.sceneCount = 0;
}