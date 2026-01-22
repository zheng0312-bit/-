#ifndef GAME_MODEL_H
#define GAME_MODEL_H

#include <vector>
#include <unordered_map>
#include "game/models/CardModel.h"

struct GameModel
{
    std::unordered_map<int, CardModel> cards;
    int trayCardId;
    std::vector<int> stackOrder;
    std::vector<int> playFieldCardIds;

    GameModel() : trayCardId(0) {}

    CardModel* getCard(int id)
    {
        auto it = cards.find(id);
        return it == cards.end() ? nullptr : &it->second;
    }

    const CardModel* getCard(int id) const
    {
        auto it = cards.find(id);
        return it == cards.end() ? nullptr : &it->second;
    }

    bool hasStackCards() const { return !stackOrder.empty(); }
};

#endif
