#pragma once

class Entity;
class SceneManager;
class GameScene;

namespace sf
{
	class RenderWindow;
}

class RenderManager
{
	std::list<Entity*> mEntities;

	sf::RenderWindow* mpWindow;
	// sf::Font mFont;

	SceneManager* mpScene;

	// float mDeltaTime;

	int mWindowWidth;
	int mWindowHeight;

private:
	RenderManager();

	void Run();

	void Update();
	void Draw();

	// void SetDeltaTime(float deltaTime) { mDeltaTime = deltaTime; }

	DWORD mSysTime;
	float mElapsedTime; // Temps écoulé entre deux frames en secondes
	float mTotalTime;

public:
	~RenderManager();
	static RenderManager* Get();

	void CreateWindow2(unsigned int width, unsigned int height, const char* title, int fpsLimit = 60);

	template<typename T>
	void LaunchScene();

	sf::RenderWindow* GetWindow2() const { return mpWindow; }
	// float GetDeltaTime() const { return mDeltaTime; }
	float GetElapsedTime() const { return mElapsedTime; }
	float GetTotalTime() const { return mTotalTime; }
	SceneManager* GetScene() const { return mpScene; }
	// sf::Font& GetFont() { return mFont; };

	bool UpdateTime();

	friend SceneManager;
};
#include "RenderManager.inl"
