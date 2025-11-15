#pragma once

#include "pch.h"
#include "SceneManager.h"

template<typename T>
void RenderManager::LaunchScene()
{
	static_assert(std::is_base_of<SceneManager, T>::value, "T must be derived from Scene");
	_ASSERT(mpScene == nullptr);

	T* newScene = new T();
	newScene->SetRenderManager(this);
	newScene->OnInitialize();

	mpScene = newScene;

	Run();
}
