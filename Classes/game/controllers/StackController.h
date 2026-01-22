#ifndef STACK_CONTROLLER_H
#define STACK_CONTROLLER_H

struct GameModel;
class UndoManager;

class StackController
{
public:
    void init(GameModel* model, UndoManager* undoManager);
    bool onStackClick();

private:
    GameModel* _gameModel;
    UndoManager* _undoManager;
};

#endif
