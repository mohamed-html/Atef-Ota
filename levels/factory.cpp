#include "levels.h"

// Proper static initialization (fixes LNK2001)
int Level::maxUnlockedLevel = 1;

Level* CreateLevel(int index) {
    if (index == 1) return CreateLevel1();
    if (index == 2) return CreateLevel2();
    if (index == 3) return CreateLevel3();
    if (index == 4) return CreateLevel4();
    return nullptr;
}
