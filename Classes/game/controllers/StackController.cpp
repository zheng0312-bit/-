#include "game/controllers/StackController.h"
#include "game/models/GameModel.h"
#include "game/models/CardModel.h"
#include "game/managers/UndoManager.h"
#include "game/services/UndoService.h"

void StackController::init(GameModel* model, UndoManager* undoManager)
{
    _gameModel = model;
    _undoManager = undoManager;
}

bool StackController::onStackClick()
{
    if (!_gameModel || !_undoManager) return false;
    if (!_gameModel->hasStackCards()) return false;

    const int prevTray = _gameModel->trayCardId;
    const int newTray = _gameModel->stackOrder.back();
    _gameModel->stackOrder.pop_back();
    _gameModel->trayCardId = newTray;

    if (auto* prev = _gameModel->getCard(prevTray))
    {
        prev->removed = true;
    }
    if (auto* cur = _gameModel->getCard(newTray))
    {
        cur->location = CardLocationType::Tray;
        cur->faceUp = true;
        cur->removed = false;
    }

    _undoManager->record(UndoService::makeStackDrawAction(newTray, prevTray));
    return true;
}

