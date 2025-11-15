#include "pch.h"
#include "MenuScene.h"
#include "RenderManager.h"
#include "GameScene.h"
#include "InputManager.h"

void MenuScene::OnInitialize()
{
	inputManager = new InputManager;
	std::cout << "Chargement de MenuScene" << std::endl;
	std::cout << "M pour charger la Scene de Jeu ! " << std::endl;

}

MenuScene::~MenuScene()
{
	delete inputManager; // Libère la mémoire allouée
	inputManager = nullptr;
}

void MenuScene::OnUpdate()
{
	inputManager->Update();

	if (inputManager->GetKeyState(0x4D) == PUSH)
	{
		std::cout << "Lancement GameScene" << std::endl;
		RenderManager* pInstance = RenderManager::Get();
		pInstance->LaunchScene<GameScene>();
	}
}