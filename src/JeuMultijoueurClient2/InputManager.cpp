#include "pch.h"
#include "InputManager.h"

void InputManager::Update() {
    for (int i = 0; i < 256; ++i) {
        short keyState = GetAsyncKeyState(i);

        if (keyState & 0x8000) { // Touche pressé
            if (keyStates[i] == NONE || keyStates[i] == UP) {
                keyStates[i] = PUSH;
            }
            else {
                keyStates[i] = DOWN;
            }
        }
        else { // Touche non pressé
            if (keyStates[i] == DOWN || keyStates[i] == PUSH) {
                keyStates[i] = UP;
            }
            else {
                keyStates[i] = NONE;
            }
        }
    }
}

State InputManager::GetKeyState(int virtualKey) {
    return keyStates[virtualKey];
}