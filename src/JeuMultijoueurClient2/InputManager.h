#pragma once

enum State {
    NONE,
    PUSH,
    DOWN,
    UP,
};

class InputManager {
private:
    State keyStates[256] = { NONE };

public:
    void Update();
    State GetKeyState(int virtualKey);
};