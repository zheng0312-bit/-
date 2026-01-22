#ifndef UNDO_SERVICE_H
#define UNDO_SERVICE_H

#include "game/models/UndoModel.h"

class UndoService
{
public:
    static UndoAction makeStackDrawAction(int newTrayCardId, int prevTrayCardId)
    {
        UndoAction action;
        action.type = UndoActionType::StackDraw;
        action.sourceCardId = newTrayCardId;
        action.previousTrayCardId = prevTrayCardId;
        return action;
    }

    static UndoAction makePlayFieldMoveAction(int movedCardId, int prevTrayCardId, float prevX, float prevY)
    {
        UndoAction action;
        action.type = UndoActionType::PlayFieldMove;
        action.sourceCardId = movedCardId;
        action.previousTrayCardId = prevTrayCardId;
        action.prevX = prevX;
        action.prevY = prevY;
        return action;
    }
};

#endif
