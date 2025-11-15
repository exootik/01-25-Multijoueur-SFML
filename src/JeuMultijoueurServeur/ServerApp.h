#pragma once

#include "Player.h"
#include "ServerUDP.h"
struct ServUDP
{
    ServerUDP _SUDP;
};
class ServerApp
{
public:
    ServerApp();
    void Run();
    static ServerApp* Get();

    float GetElapsedTime() const { return mElapsedTime; }
    float GetTotalTime() const { return mTotalTime; }
    void AddEntity(Entity* entity) { entities.push_back(entity); }

private:
    void Update();
    void ProcessInputs();
    void SyncEntities();
    bool UpdateTime();

    std::vector<Entity*> entities;
    ServerUDP* SUDP;
    DWORD mSysTime;
    float mElapsedTime; // Temps écoulé entre deux frames en secondes
    float mTotalTime;
};