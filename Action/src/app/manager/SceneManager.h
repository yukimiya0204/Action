#pragma once

#include <memory>

class BattleScene;
class GameStartScene;
class GameEndScene;
class LoadingScene;
class MenuScene;

class SceneManager
{
private:
	std::unique_ptr<MenuScene> _menuScene;

	bool _isMenuSceneActive = false;

	bool* GetActiveSceneFlag();
	void SwitchScene(bool& nextSceneFlag);

public:
	SceneManager();
	~SceneManager();

	void Init();

	bool IsMenuSceneActive() const { return _isMenuSceneActive; }

	MenuScene* GetMenuScene() { return _menuScene.get(); }

	void Terminate();

};

extern SceneManager* g_sceneManager; //ƒOƒ[ƒoƒ‹•Ï”

