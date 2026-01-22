#include "game/controllers/PlayFieldController.h"
#include "game/models/GameModel.h"
#include "game/models/CardModel.h"
#include "game/managers/UndoManager.h"
#include "game/services/UndoService.h"

void PlayFieldController::init(GameModel* model, UndoManager* undoManager)
{
    _gameModel = model;
    _undoManager = undoManager;
}

bool PlayFieldController::onCardClick(int cardId)
{
    if (!_gameModel || !_undoManager) return false;
    auto* clicked = _gameModel->getCard(cardId);
    auto* tray = _gameModel->getCard(_gameModel->trayCardId);
    if (!clicked || !tray) return false;
    if (!clicked->faceUp || clicked->removed) return false;
    if (!clicked->canChainWith(*tray)) return false;

    _undoManager->record(UndoService::makePlayFieldMoveAction(
        clicked->id, tray->id, clicked->position.x, clicked->position.y));
    tray->location = CardLocationType::Stack;
    tray->removed = true;
    clicked->location = CardLocationType::Tray;
    clicked->removed = false;
    clicked->faceUp = true;
    _gameModel->trayCardId = clicked->id;

    return true;
}

