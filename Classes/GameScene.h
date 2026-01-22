#ifndef __GAME_SCENE_H__
#define __GAME_SCENE_H__

#include "cocos2d.h"
#include "ui/CocosGUI.h"
#include "game/controllers/GameController.h"
#include <unordered_map>

class GameScene : public cocos2d::Scene
{
public:
    static cocos2d::Scene* createScene();
    virtual bool init() override;
    CREATE_FUNC(GameScene);

private:
    void buildUi();
    void buildCards();
    void refreshTrayVisual();
    void refreshCardVisual(int cardId);
    void onStackClicked();
    void onUndoClicked();
    void onPlayFieldCardClicked(int cardId);
    void onStackCardClicked(int cardId);
    void refreshAllCards();
    cocos2d::Vec2 stackPos() const;
    float kMoveDuration() const { return 0.25f; }
    cocos2d::Sprite* createCardSprite(const CardModel& model);
    std::string cardTexturePath(const CardModel& model) const;

private:
    GameController _controller;
    cocos2d::Vec2 _trayPos;
    cocos2d::ui::Button* _stackBtn;
    cocos2d::ui::Button* _undoBtn;
    cocos2d::Node* _playFieldNode;
    cocos2d::Node* _stackNode;
    cocos2d::Sprite* _traySprite;
    std::unordered_map<int, cocos2d::Sprite*> _cardSprites;
};

#endif
