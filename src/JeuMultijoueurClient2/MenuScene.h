#pragma once
#include "SceneManager.h"

class InputManager;

class MenuScene : public SceneManager
{
public:
	~MenuScene();
	void OnInitialize() override;
	void OnUpdate() override;
private:
	InputManager* inputManager;
};