#include "game/managers/UndoManager.h"
#include "game/models/GameModel.h"
#include "game/models/CardModel.h"

void UndoManager::record(const UndoAction& action)
{
    _model.push(action);
}

void UndoManager::reset()
{
    _model.actions.clear();
}

bool UndoManager::canUndo() const
{
    return !_model.empty();
}

bool UndoManager::undo(GameModel& gameModel, UndoAction& outAction)
{
    if (_model.empty()) return false;
    const UndoAction action = _model.pop();
    outAction = action;
    switch (action.type)
    {
    case UndoActionType::StackDraw:
        return undoStackDraw(gameModel, action);
    case UndoActionType::PlayFieldMove:
        return undoPlayFieldMove(gameModel, action);
    default:
        return false;
    }
}

bool UndoManager::undoStackDraw(GameModel& gameModel, const UndoAction& action)
{
    if (gameModel.trayCardId != 0)
    {
        gameModel.stackOrder.push_back(gameModel.trayCardId);
        auto* tray = gameModel.getCard(gameModel.trayCardId);
        if (tray)
        {
            tray->location = CardLocationType::Stack;
            tray->faceUp = false;
        }
    }
    gameModel.trayCardId = action.previousTrayCardId;
    if (gameModel.trayCardId != 0)
    {
        if (auto* prev = gameModel.getCard(gameModel.trayCardId))
        {
            prev->location = CardLocationType::Tray;
            prev->faceUp = true;
            prev->removed = false;
        }
    }
    return true;
}

bool UndoManager::undoPlayFieldMove(GameModel& gameModel, const UndoAction& action)
{
    auto* moved = gameModel.getCard(action.sourceCardId);
    auto* prevTray = gameModel.getCard(action.previousTrayCardId);
    if (!moved || !prevTray) return false;

    if (gameModel.trayCardId == moved->id)
    {
        gameModel.trayCardId = prevTray->id;
    }
    moved->location = CardLocationType::PlayField;
    moved->position.x = action.prevX;
    moved->position.y = action.prevY;
    moved->removed = false;
    moved->faceUp = true;
    prevTray->location = CardLocationType::Tray;
    prevTray->removed = false;
    prevTray->faceUp = true;
    return true;
}
