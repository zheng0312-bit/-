#ifndef PLAY_FIELD_CONTROLLER_H
#define PLAY_FIELD_CONTROLLER_H

struct GameModel;
class UndoManager;

class PlayFieldController
{
public:
    void init(GameModel* model, UndoManager* undoManager);
    bool onCardClick(int cardId);

private:
    GameModel* _gameModel;
    UndoManager* _undoManager;
};

#endif
