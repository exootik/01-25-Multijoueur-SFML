#include "pch.h"
#include "RenderManager.h"
#include "Entity.h"
#include "GameScene.h"
#include "ClientUDP.h"

RenderManager::RenderManager()
{
	mpWindow = nullptr;
	mSysTime = 0;
	mElapsedTime = 0.0f;
	mTotalTime = 0.0f;
	mpScene = nullptr;
	mWindowWidth = -1;
	mWindowHeight = -1;
}

RenderManager* RenderManager::Get()
{
	static RenderManager mInstance;

	return &mInstance;
}

RenderManager::~RenderManager()
{
	delete mpWindow;
	delete mpScene;

	for (Entity* entity : mEntities)
	{
		delete entity;
	}
}

void RenderManager::CreateWindow2(unsigned int width, unsigned int height, const char* title, int fpsLimit)
{
	_ASSERT(mpWindow == nullptr);

	mpWindow = new sf::RenderWindow(sf::VideoMode({ width, height }), title);
	mpWindow->setFramerateLimit(fpsLimit);

	mWindowWidth = width;
	mWindowHeight = height;
}

DWORD WINAPI ThreadReceiveMessages(LPVOID lpParam)
{
	// std::cout << "ENTRE DANS THREAD RECEIVE" << std::endl;

	GameScene* Scene = static_cast<GameScene*>(lpParam);
	while (true)
	{
		// std::cout << "BOUCLE THREAD COMMENCE" << std::endl;
		Scene->GetCUDP()->ReceivePlayerPositions();
		// std::cout << "BOUCLE THREAD TERMINE" << std::endl;
	}
	return 0;
}

void RenderManager::Run()
{
	HANDLE recvThread = CreateThread(nullptr, 0, ThreadReceiveMessages, mpScene, 0, nullptr);

	if (mpWindow == nullptr)
	{
		std::cout << "Window not created, creating default window" << std::endl;
		CreateWindow2(1280, 720, "Default window");
	}

	//#TODO : Load somewhere else
	/*bool fontLoaded = mFont.loadFromFile("..\\..\\..\\res\\Hack-Regular.ttf");
	_ASSERT(fontLoaded);*/
	_ASSERT(mpScene != nullptr);

	while (mpWindow->isOpen())
	{
		if (!UpdateTime()) {
			continue; // Si la mise à jour n'est pas nécessaire, on saute cette itération
		}

		Update();

		Draw();

	}
}

void RenderManager::Update()
{
	mpScene->OnUpdate();

	// Update
	for (auto it = mEntities.begin(); it != mEntities.end(); )
	{
		Entity* entity = *it;

		entity->OnUpdate();

		// Destruct entity
		if (entity->ToDestroy() == false)
		{
			++it;
			continue;
		}
		it = mEntities.erase(it);
	}
	//Collision
	for (auto it1 = mEntities.begin(); it1 != mEntities.end(); ++it1)
	{
		auto it2 = it1;
		++it2;
		for (; it2 != mEntities.end(); ++it2)
		{
			Entity* entity = *it1;
			Entity* otherEntity = *it2;

			if (entity->IsColliding(otherEntity))
			{
				entity->OnCollision(otherEntity);
				otherEntity->OnCollision(entity);
			}
		}
	}
}

void RenderManager::Draw()
{
	mpWindow->clear();

	for (Entity* entity : mEntities)
	{
		mpWindow->draw(*entity->GetShape());
	}

	mpWindow->display();
}

bool RenderManager::UpdateTime()
{
	DWORD newSysTime = timeGetTime();

	DWORD elapsedSysTime = newSysTime - mSysTime;

	if (elapsedSysTime < 5) {
		return false;
	}

	mSysTime = newSysTime;

	if (elapsedSysTime > 40) {
		elapsedSysTime = 40;
	}

	// On converti le temps écoulé en secondes
	mElapsedTime = elapsedSysTime / 1000.0f;

	mTotalTime += mElapsedTime;

	return true;
}
