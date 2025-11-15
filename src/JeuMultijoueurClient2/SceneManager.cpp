#include "pch.h"
#include "SceneManager.h"
#include "RenderManager.h"

int SceneManager::GetWindowWidth() const
{
	return mpRenderManager->mWindowWidth;
}

int SceneManager::GetWindowHeight() const
{
	return mpRenderManager->mWindowHeight;
}

float SceneManager::GetTotalTime() const
{
	return mpRenderManager->mTotalTime;
}

