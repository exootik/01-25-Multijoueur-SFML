#include "pch.h"

#include "RenderManager.h"
#include "MenuScene.h"
#include "GameScene.h"

int main()
{
	RenderManager* pInstance = RenderManager::Get();

	pInstance->CreateWindow2(1280, 720, "Jeu Multijoueur2");

	pInstance->LaunchScene<GameScene>();

	return 0;
}