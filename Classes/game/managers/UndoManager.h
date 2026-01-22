#ifndef UNDO_MANAGER_H
#define UNDO_MANAGER_H

#include "game/models/UndoModel.h"

struct GameModel;

class UndoManager
{
public:
    void record(const UndoAction& action);
    void reset();
    bool canUndo() const;
    bool undo(GameModel& gameModel, UndoAction& outAction);

private:
    UndoModel _model;
    bool undoStackDraw(GameModel& gameModel, const UndoAction& action);
    bool undoPlayFieldMove(GameModel& gameModel, const UndoAction& action);
};

#endif
