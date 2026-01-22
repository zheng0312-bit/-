#ifndef UNDO_MODEL_H
#define UNDO_MODEL_H

#include <vector>

enum class UndoActionType
{
    None,
    StackDraw,
    PlayFieldMove
};

struct UndoAction
{
    UndoActionType type;
    int sourceCardId;
    int previousTrayCardId;
    float prevX;
    float prevY;
    
    UndoAction() : type(UndoActionType::None), sourceCardId(0), previousTrayCardId(0), prevX(0.f), prevY(0.f) {}
};

struct UndoModel
{
    std::vector<UndoAction> actions;

    void push(const UndoAction& action)
    {
        actions.push_back(action);
    }

    bool empty() const
    {
        return actions.empty();
    }

    UndoAction pop()
    {
        UndoAction action;
        if (!actions.empty())
        {
            action = actions.back();
            actions.pop_back();
        }
        return action;
    }
};

#endif
