#ifndef LEVELS_H
#define LEVELS_H

#include "raylib.h"

class Level {
public:
    // Shared progress tracker across all levels
    static int maxUnlockedLevel;

    virtual void Load() = 0;
    virtual void Unload() = 0;
    virtual void Update(float dt) = 0;
    virtual void Draw() = 0;
    virtual ~Level() {}
};

// Factory functions
Level* CreateLevel1();
Level* CreateLevel2();
Level* CreateLevel3();
Level* CreateLevel4();

#endif
