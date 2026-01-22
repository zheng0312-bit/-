#ifndef LEVEL_CONFIG_H
#define LEVEL_CONFIG_H

#include <vector>
#include "game/utils/Types.h"
#include "game/models/CardModel.h"

struct LevelCardConfig
{
    CardFaceType face;
    CardSuitType suit;
    game::Vec2 position;
    
    LevelCardConfig() : face(CardFaceType::CFT_NONE), suit(CardSuitType::CST_NONE)
    {
        position.x = 0.f;
        position.y = 0.f;
    }
};

struct LevelConfig
{
    std::vector<LevelCardConfig> playfieldCards;
    std::vector<LevelCardConfig> stackCards;
};

#endif
