#include "SceneManager.h"


SceneManager* g_sceneManager = nullptr;

SceneManager::SceneManager() {
}

SceneManager::~SceneManager() {
}

void SceneManager::Init() {
    _isMenuSceneActive = true;


}

bool* SceneManager::GetActiveSceneFlag() {
    if (_isMenuSceneActive) return &_isMenuSceneActive;
    return nullptr;
}

void SceneManager::SwitchScene(bool& nextSceneFlag) {
    if (bool* activeSceneFlag = GetActiveSceneFlag()) {
        *activeSceneFlag = false;
    }
    nextSceneFlag = true;
}


void SceneManager::Terminate() {
}