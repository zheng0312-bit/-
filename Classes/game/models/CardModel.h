#ifndef CARD_MODEL_H
#define CARD_MODEL_H

#include "game/utils/Types.h"

enum class CardSuitType
{
    CST_NONE = -1,
    CST_CLUBS,
    CST_DIAMONDS,
    CST_HEARTS,
    CST_SPADES,
    CST_NUM_CARD_SUIT_TYPES
};

enum class CardFaceType
{
    CFT_NONE = -1,
    CFT_ACE,
    CFT_TWO,
    CFT_THREE,
    CFT_FOUR,
    CFT_FIVE,
    CFT_SIX,
    CFT_SEVEN,
    CFT_EIGHT,
    CFT_NINE,
    CFT_TEN,
    CFT_JACK,
    CFT_QUEEN,
    CFT_KING,
    CFT_NUM_CARD_FACE_TYPES
};

enum class CardLocationType
{
    PlayField,
    Stack,
    Tray
};

struct CardModel
{
    int id;
    CardFaceType face;
    CardSuitType suit;
    game::Vec2 position;
    bool faceUp;
    bool removed;
    CardLocationType location;
    
    CardModel() : id(0), face(CardFaceType::CFT_NONE), suit(CardSuitType::CST_NONE), 
                  faceUp(false), removed(false), location(CardLocationType::PlayField)
    {
        position.x = 0.f;
        position.y = 0.f;
    }

    bool canChainWith(const CardModel& other) const
    {
        if (removed) return false;
        const int selfVal = static_cast<int>(face);
        const int otherVal = static_cast<int>(other.face);
        return (selfVal == otherVal + 1) || (selfVal + 1 == otherVal);
    }
};

#endif
