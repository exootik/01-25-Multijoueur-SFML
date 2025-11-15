#pragma once

class RenderManager;

class SceneManager
{
private:
	RenderManager* mpRenderManager;

private:
	void SetRenderManager(RenderManager* pRenderManager) { mpRenderManager = pRenderManager; }

protected:
	SceneManager() = default;

	virtual void OnInitialize() = 0;
	virtual void OnUpdate() = 0;

public:
	template<typename T>
	T* CreateEntity();
	const char* IPentered;
	int portentered;
	const char* pseudoentered;
	int GetWindowWidth() const;
	int GetWindowHeight() const;

	float GetTotalTime() const;

	friend RenderManager;
};
#include "SceneManager.inl"