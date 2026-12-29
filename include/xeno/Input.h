#pragma once
// Input stub (C++). v0.1 has no real window yet, so input is a state
// snapshot the platform layer (Android/Windows later) will fill each frame.
namespace xeno {

enum class Key { None, W, A, S, D, Space, Shift, Escape };

struct InputState {
    bool keyDown[8] = {};
    float mouseDeltaX = 0, mouseDeltaY = 0;
    float touchX = 0, touchY = 0;   // Android touch, filled by platform layer later
    bool touchActive = false;
    bool isDown(Key k) const { return keyDown[static_cast<int>(k)]; }
    void set(Key k, bool down) { keyDown[static_cast<int>(k)] = down; }
};

}  // namespace xeno
