#pragma once

#include "pch.h"
#include "SceneManager.h"
#include "RenderManager.h"

template<typename T>
T* SceneManager::CreateEntity()
{
	static_assert(std::is_base_of<Entity, T>::value, "T must be derived from Entity");

	T* newEntity = new T();

	// On ajoute la nouvelle entité a la liste des entités pour pouvoir tous les dessiner dans GameManager
	mpRenderManager->mEntities.push_back(newEntity);

	return newEntity;
}
