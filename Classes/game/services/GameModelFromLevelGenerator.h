#ifndef GAME_MODEL_FROM_LEVEL_GENERATOR_H
#define GAME_MODEL_FROM_LEVEL_GENERATOR_H

#include "game/configs/models/LevelConfig.h"
#include "game/models/GameModel.h"
#include "game/models/CardModel.h"
#include "game/utils/IdGenerator.h"

class GameModelFromLevelGenerator
{
public:
    static GameModel generateGameModel(const LevelConfig& config)
    {
        GameModel model;
        for (const auto& cardCfg : config.playfieldCards)
        {
            CardModel card;
            card.id = IdGenerator::next();
            card.face = cardCfg.face;
            card.suit = cardCfg.suit;
            card.position = cardCfg.position;
            card.faceUp = true;
            card.location = CardLocationType::PlayField;
            model.playFieldCardIds.push_back(card.id);
            model.cards[card.id] = card;
        }
        for (const auto& cardCfg : config.stackCards)
        {
            CardModel card;
            card.id = IdGenerator::next();
            card.face = cardCfg.face;
            card.suit = cardCfg.suit;
            card.position = cardCfg.position;
            card.faceUp = false;
            card.location = CardLocationType::Stack;
            model.stackOrder.push_back(card.id);
            model.cards[card.id] = card;
        }
        if (!model.stackOrder.empty())
        {
            model.trayCardId = model.stackOrder.back();
            model.stackOrder.pop_back();
            auto* trayCard = model.getCard(model.trayCardId);
            if (trayCard)
            {
                trayCard->faceUp = true;
                trayCard->location = CardLocationType::Tray;
            }
        }
        return model;
    }
};

#endif
