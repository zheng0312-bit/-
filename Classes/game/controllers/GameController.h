#ifndef GAME_CONTROLLER_H
#define GAME_CONTROLLER_H

#include "game/models/GameModel.h"
#include "game/models/CardModel.h"
#include "game/models/UndoModel.h"
#include "game/configs/loaders/LevelConfigLoader.h"
#include "game/services/GameModelFromLevelGenerator.h"
#include "game/services/UndoService.h"
#include "game/managers/UndoManager.h"
#include "StackController.h"
#include "PlayFieldController.h"
#include <algorithm>

class GameController
{
public:
    void startGame(int levelId)
    {
        _undoManager.reset();
        _gameModel = GameModelFromLevelGenerator::generateGameModel(LevelConfigLoader::loadLevelConfig(levelId));
        _playFieldController.init(&_gameModel, &_undoManager);
        _stackController.init(&_gameModel, &_undoManager);
    }

    bool handleStackClick()
    {
        return _stackController.onStackClick();
    }

    bool handleStackCardClick(int cardId);

    bool handlePlayFieldCardClick(int cardId)
    {
        return _playFieldController.onCardClick(cardId);
    }

    bool undo(UndoAction& outAction)
    {
        if (!_undoManager.canUndo()) return false;
        return _undoManager.undo(_gameModel, outAction);
    }

    GameModel& model() { return _gameModel; }

private:
    GameModel _gameModel;
    UndoManager _undoManager;
    StackController _stackController;
    PlayFieldController _playFieldController;
};

#endif
