#ifndef LEVEL_CONFIG_LOADER_H
#define LEVEL_CONFIG_LOADER_H

#include "game/configs/models/LevelConfig.h"

class LevelConfigLoader
{
public:
    static LevelConfig loadLevelConfig(int levelId)
    {
        LevelConfig config;
        LevelCardConfig card;
        
        // 调整卡牌位置到可见区域（设计分辨率 1080x2080，实际窗口约 540x1040）
        // y 坐标从底部开始，所以需要调整到可见区域（大约 300-900 之间）
        card.face = CardFaceType::CFT_QUEEN;
        card.suit = CardSuitType::CST_CLUBS;
        card.position.x = 250.f;
        card.position.y = 800.f;  // 从 1000 调整到 800
        config.playfieldCards.push_back(card);
        
        card.face = CardFaceType::CFT_TWO;
        card.suit = CardSuitType::CST_CLUBS;
        card.position.x = 300.f;
        card.position.y = 700.f;  // 从 800 调整到 700
        config.playfieldCards.push_back(card);
        
        card.face = CardFaceType::CFT_TWO;
        card.suit = CardSuitType::CST_DIAMONDS;
        card.position.x = 350.f;
        card.position.y = 600.f;  // 保持 600
        config.playfieldCards.push_back(card);
        
        card.face = CardFaceType::CFT_TWO;
        card.suit = CardSuitType::CST_CLUBS;
        card.position.x = 850.f;
        card.position.y = 800.f;  // 从 1000 调整到 800
        config.playfieldCards.push_back(card);
        
        card.face = CardFaceType::CFT_TWO;
        card.suit = CardSuitType::CST_CLUBS;
        card.position.x = 800.f;
        card.position.y = 700.f;  // 从 800 调整到 700
        config.playfieldCards.push_back(card);
        
        card.face = CardFaceType::CFT_ACE;
        card.suit = CardSuitType::CST_SPADES;
        card.position.x = 750.f;
        card.position.y = 600.f;  // 保持 600
        config.playfieldCards.push_back(card);
        
        card.face = CardFaceType::CFT_TWO;
        card.suit = CardSuitType::CST_CLUBS;
        card.position.x = 0.f;
        card.position.y = 0.f;
        config.stackCards.push_back(card);
        
        card.face = CardFaceType::CFT_ACE;
        card.suit = CardSuitType::CST_HEARTS;
        card.position.x = 0.f;
        card.position.y = 0.f;
        config.stackCards.push_back(card);
        
        card.face = CardFaceType::CFT_THREE;
        card.suit = CardSuitType::CST_CLUBS;
        card.position.x = 0.f;
        card.position.y = 0.f;
        config.stackCards.push_back(card);
        
        return config;
    }
};

#endif
