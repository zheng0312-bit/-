#include "GameScene.h"
#include "game/models/CardModel.h"
#include "game/models/UndoModel.h"
#include "2d/CCDrawNode.h"
#include "2d/CCLabel.h"

USING_NS_CC;
using namespace ui;

Scene* GameScene::createScene()
{
    return GameScene::create();
}

bool GameScene::init()
{
    if (!Scene::init()) return false;

    _stackBtn = nullptr;
    _undoBtn = nullptr;
    _playFieldNode = nullptr;
    _stackNode = nullptr;
    _traySprite = nullptr;

    _controller.startGame(1);
    buildUi();
    buildCards();
    refreshAllCards();
    return true;
}

void GameScene::buildUi()
{
    const auto vs = Director::getInstance()->getVisibleSize();

    _playFieldNode = Node::create();
    _playFieldNode->setPosition(cocos2d::Vec2::ZERO);
    addChild(_playFieldNode, 1);

    _stackNode = Node::create();
    _stackNode->setPosition(cocos2d::Vec2::ZERO);
    addChild(_stackNode, 2);

    _trayPos = cocos2d::Vec2(vs.width * 0.5f, 220.f);

    _stackBtn = Button::create();
    _stackBtn->setTitleText("Stack");
    _stackBtn->setTitleFontSize(28);
    _stackBtn->setPosition(cocos2d::Vec2(vs.width * 0.25f, 220.f));
    _stackBtn->addClickEventListener([this](Ref*) { onStackClicked(); });
    addChild(_stackBtn, 10);

    _undoBtn = Button::create();
    _undoBtn->setTitleText("Undo");
    _undoBtn->setTitleFontSize(28);
    _undoBtn->setPosition(cocos2d::Vec2(vs.width * 0.75f, 220.f));
    _undoBtn->addClickEventListener([this](Ref*) { onUndoClicked(); });
    addChild(_undoBtn, 10);
}

void GameScene::buildCards()
{
    auto& model = _controller.model();
    CCLOG("Building cards, total cards: %d", (int)model.cards.size());

    for (auto it = model.cards.begin(); it != model.cards.end(); ++it)
    {
        const int id = it->first;
        const auto* card = model.getCard(id);
        if (!card) 
        {
            CCLOG("Card %d not found in model", id);
            continue;
        }

        auto* sp = createCardSprite(*card);
        if (!sp) 
        {
            CCLOG("Failed to create sprite for card %d", id);
            continue;
        }
        addChild(sp, 5);
        _cardSprites[id] = sp;
        CCLOG("Added card sprite %d to scene", id);

        auto listener = EventListenerTouchOneByOne::create();
        listener->setSwallowTouches(false);
        listener->onTouchBegan = [this, sp, id](Touch* t, Event*) {
            if (!sp->isVisible()) return false;
            cocos2d::Vec2 p = sp->convertToNodeSpace(t->getLocation());
            Rect r(0, 0, sp->getContentSize().width, sp->getContentSize().height);
            return r.containsPoint(p);
        };
        listener->onTouchEnded = [this, id](Touch*, Event*) { 
            // Check if this is a Stack card or PlayField card
            auto& model = _controller.model();
            const auto* card = model.getCard(id);
            if (card && card->location == CardLocationType::Stack) {
                onStackCardClicked(id);
            } else {
                onPlayFieldCardClicked(id);
            }
        };
        _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, sp);
    }
}

Sprite* GameScene::createCardSprite(const CardModel& model)
{
    std::string path = cardTexturePath(model);
    
    // Try multiple possible paths
    auto fileUtils = FileUtils::getInstance();
    std::vector<std::string> searchPaths = fileUtils->getSearchPaths();
    
    Sprite* sp = nullptr;
    for (const auto& searchPath : searchPaths)
    {
        std::string fullPath = searchPath.empty() ? path : searchPath + "/" + path;
        CCLOG("Trying to load: %s", fullPath.c_str());
        
        if (fileUtils->isFileExist(fullPath))
        {
            CCLOG("File exists: %s", fullPath.c_str());
            sp = Sprite::create(fullPath);
            if (sp != nullptr)
            {
                CCLOG("Successfully loaded card image: %s", fullPath.c_str());
                sp->setPosition(cocos2d::Vec2(model.position.x, model.position.y));
                return sp;
            }
        }
    }
    
    // Try direct path
    sp = Sprite::create(path);
    if (sp != nullptr)
    {
        CCLOG("Successfully loaded card image (direct): %s", path.c_str());
        sp->setPosition(cocos2d::Vec2(model.position.x, model.position.y));
        return sp;
    }
    
    CCLOG("Card image not found: %s, using placeholder", path.c_str());
    
    sp = Sprite::create();
    if (!sp) return nullptr;
    
    auto drawNode = DrawNode::create();
    
    const float cardWidth = 70.0f;
    const float cardHeight = 100.0f;
    
    Color4F cardBgColor = Color4F(1.0f, 1.0f, 1.0f, 1.0f);
    drawNode->drawSolidRect(Vec2(-cardWidth/2.0f, -cardHeight/2.0f), Vec2(cardWidth/2.0f, cardHeight/2.0f), cardBgColor);
    
    drawNode->drawRect(Vec2(-cardWidth/2.0f, -cardHeight/2.0f), Vec2(cardWidth/2.0f, cardHeight/2.0f), Color4F(0.0f, 0.0f, 0.0f, 1.0f));
    
    Color4B textColor;
    bool isRed = (model.suit == CardSuitType::CST_HEARTS || model.suit == CardSuitType::CST_DIAMONDS);
    textColor = isRed ? Color4B(220, 20, 60, 255) : Color4B(0, 0, 0, 255);
    
    std::string faceText = "?";
    switch (model.face)
    {
    case CardFaceType::CFT_ACE: faceText = "A"; break;
    case CardFaceType::CFT_TWO: faceText = "2"; break;
    case CardFaceType::CFT_THREE: faceText = "3"; break;
    case CardFaceType::CFT_FOUR: faceText = "4"; break;
    case CardFaceType::CFT_FIVE: faceText = "5"; break;
    case CardFaceType::CFT_SIX: faceText = "6"; break;
    case CardFaceType::CFT_SEVEN: faceText = "7"; break;
    case CardFaceType::CFT_EIGHT: faceText = "8"; break;
    case CardFaceType::CFT_NINE: faceText = "9"; break;
    case CardFaceType::CFT_TEN: faceText = "10"; break;
    case CardFaceType::CFT_JACK: faceText = "J"; break;
    case CardFaceType::CFT_QUEEN: faceText = "Q"; break;
    case CardFaceType::CFT_KING: faceText = "K"; break;
    default: faceText = "?"; break;
    }
    
    std::string suitText = "?";
    switch (model.suit)
    {
    case CardSuitType::CST_CLUBS: suitText = "C"; break;
    case CardSuitType::CST_DIAMONDS: suitText = "D"; break;
    case CardSuitType::CST_HEARTS: suitText = "H"; break;
    case CardSuitType::CST_SPADES: suitText = "S"; break;
    default: suitText = "?"; break;
    }
    
    auto topLeftFaceLabel = Label::createWithTTF(faceText, "fonts/arial.ttf", 20);
    topLeftFaceLabel->setTextColor(textColor);
    topLeftFaceLabel->setPosition(Vec2(-cardWidth/2.0f + 8.0f, cardHeight/2.0f - 8.0f));
    topLeftFaceLabel->setAnchorPoint(Vec2(0.0f, 1.0f));
    drawNode->addChild(topLeftFaceLabel);
    
    auto topLeftSuitLabel = Label::createWithTTF(suitText, "fonts/arial.ttf", 16);
    topLeftSuitLabel->setTextColor(textColor);
    topLeftSuitLabel->setPosition(Vec2(-cardWidth/2.0f + 8.0f, cardHeight/2.0f - 24.0f));
    topLeftSuitLabel->setAnchorPoint(Vec2(0.0f, 1.0f));
    drawNode->addChild(topLeftSuitLabel);
    
    auto bottomRightFaceLabel = Label::createWithTTF(faceText, "fonts/arial.ttf", 20);
    bottomRightFaceLabel->setTextColor(textColor);
    bottomRightFaceLabel->setPosition(Vec2(cardWidth/2.0f - 8.0f, -cardHeight/2.0f + 8.0f));
    bottomRightFaceLabel->setAnchorPoint(Vec2(1.0f, 0.0f));
    bottomRightFaceLabel->setRotation(180.0f);
    drawNode->addChild(bottomRightFaceLabel);
    
    auto bottomRightSuitLabel = Label::createWithTTF(suitText, "fonts/arial.ttf", 16);
    bottomRightSuitLabel->setTextColor(textColor);
    bottomRightSuitLabel->setPosition(Vec2(cardWidth/2.0f - 8.0f, -cardHeight/2.0f + 24.0f));
    bottomRightSuitLabel->setAnchorPoint(Vec2(1.0f, 0.0f));
    bottomRightSuitLabel->setRotation(180.0f);
    drawNode->addChild(bottomRightSuitLabel);
    
    auto centerSuitLabel = Label::createWithTTF(suitText, "fonts/arial.ttf", 44);
    centerSuitLabel->setTextColor(textColor);
    centerSuitLabel->setPosition(Vec2(0.0f, 0.0f));
    drawNode->addChild(centerSuitLabel);
    
    sp->addChild(drawNode);
    sp->setContentSize(Size(cardWidth, cardHeight));
    sp->setPosition(cocos2d::Vec2(model.position.x, model.position.y));
    
    CCLOG("Created card placeholder at position: (%.1f, %.1f) with suit=%s, face=%s", 
          model.position.x, model.position.y, suitText.c_str(), faceText.c_str());
    
    return sp;
}

std::string GameScene::cardTexturePath(const CardModel& model) const
{
    return StringUtils::format("card_%d_%d.png", (int)model.suit, (int)model.face);
}

void GameScene::refreshTrayVisual()
{
    refreshAllCards();
}

void GameScene::refreshCardVisual(int cardId)
{
    auto& model = _controller.model();
    const auto* card = model.getCard(cardId);
    auto it = _cardSprites.find(cardId);
    if (!card || it == _cardSprites.end()) return;
    auto* sp = it->second;
    sp->setVisible(!card->removed);
    sp->setPosition(cocos2d::Vec2(card->position.x, card->position.y));
}

cocos2d::Vec2 GameScene::stackPos() const
{
    const auto vs = Director::getInstance()->getVisibleSize();
    return cocos2d::Vec2(vs.width * 0.25f, 220.f);
}

void GameScene::refreshAllCards()
{
    auto& m = _controller.model();
    for (auto it_map = m.cards.begin(); it_map != m.cards.end(); ++it_map)
    {
        const int id = it_map->first;
        const auto* card = m.getCard(id);
        auto it = _cardSprites.find(id);
        if (!card || it == _cardSprites.end()) continue;
        auto* sp = it->second;

        if (card->removed)
        {
            sp->setVisible(false);
            continue;
        }

        sp->setVisible(true);
        switch (card->location)
        {
        case CardLocationType::PlayField:
            sp->setPosition(cocos2d::Vec2(card->position.x, card->position.y));
            break;
        case CardLocationType::Tray:
            sp->setPosition(_trayPos);
            break;
        case CardLocationType::Stack:
            sp->setPosition(stackPos());
            break;
        }
    }
}

void GameScene::onStackClicked()
{
    auto& m = _controller.model();
    if (m.stackOrder.empty()) return;

    const int willDrawId = m.stackOrder.back();
    const int prevTrayId = m.trayCardId;

    if (!_controller.handleStackClick()) return;

    auto it = _cardSprites.find(willDrawId);
    if (it != _cardSprites.end())
    {
        auto* sp = it->second;
        sp->stopAllActions();
        sp->setVisible(true);
        sp->setPosition(stackPos());
        sp->runAction(MoveTo::create(kMoveDuration(), _trayPos));
    }

    if (prevTrayId != 0)
    {
        auto it2 = _cardSprites.find(prevTrayId);
        if (it2 != _cardSprites.end())
        {
            it2->second->setVisible(false);
        }
    }
}

void GameScene::onStackCardClicked(int cardId)
{
    // 需求1：点击手牌区（Stack）的任意牌，让该牌平移到手牌区顶部（Tray）并替换
    auto& m = _controller.model();
    const int prevTrayId = m.trayCardId;
    const cocos2d::Vec2 fromPos = stackPos();
    
    // 使用 GameController 的方法处理点击 Stack 中的任意牌
    if (!_controller.handleStackCardClick(cardId)) return;
    
    // 动画：被点击的牌从 Stack 位置平移到 Tray 位置
    auto it = _cardSprites.find(cardId);
    if (it != _cardSprites.end())
    {
        auto* sp = it->second;
        sp->stopAllActions();
        sp->setVisible(true);
        sp->setPosition(fromPos);
        sp->runAction(MoveTo::create(kMoveDuration(), _trayPos));
    }
    
    // 隐藏之前的 Tray 牌
    if (prevTrayId != 0)
    {
        auto it2 = _cardSprites.find(prevTrayId);
        if (it2 != _cardSprites.end())
        {
            it2->second->setVisible(false);
        }
    }
}

void GameScene::onPlayFieldCardClicked(int cardId)
{
    auto& m = _controller.model();
    auto* clicked = m.getCard(cardId);
    auto* tray = m.getCard(m.trayCardId);
    if (!clicked || !tray) return;
    if (clicked->removed || !clicked->faceUp) return;
    if (!clicked->canChainWith(*tray)) return;

    const int prevTrayId = tray->id;
    const cocos2d::Vec2 fromPos(clicked->position.x, clicked->position.y);

    if (!_controller.handlePlayFieldCardClick(cardId)) return;

    auto it = _cardSprites.find(cardId);
    if (it != _cardSprites.end())
    {
        auto* sp = it->second;
        sp->stopAllActions();
        sp->setVisible(true);
        sp->setPosition(fromPos);
        sp->runAction(MoveTo::create(kMoveDuration(), _trayPos));
    }

    auto it2 = _cardSprites.find(prevTrayId);
    if (it2 != _cardSprites.end())
    {
        it2->second->setVisible(false);
    }
}

void GameScene::onUndoClicked()
{
    UndoAction action;
    if (!_controller.undo(action)) return;

    auto& m = _controller.model();

    if (action.type == UndoActionType::StackDraw)
    {
        // 需求3：回退 Stack 抽取操作 - 卡牌反着平移到原位置
        // 1. 当前 Tray 牌（sourceCardId）应该反着平移到 Stack 位置
        auto it = _cardSprites.find(action.sourceCardId);
        if (it != _cardSprites.end())
        {
            auto* sp = it->second;
            sp->setVisible(true);
            sp->stopAllActions();
            // 从当前位置（Tray）反着平移到 Stack 位置
            sp->runAction(MoveTo::create(kMoveDuration(), stackPos()));
        }
        
        // 2. 之前的 Tray 牌（previousTrayCardId）应该恢复并平移到 Tray 位置
        if (action.previousTrayCardId != 0)
        {
            auto it2 = _cardSprites.find(action.previousTrayCardId);
            if (it2 != _cardSprites.end())
            {
                auto* sp2 = it2->second;
                sp2->setVisible(true);
                sp2->stopAllActions();
                // 从隐藏状态恢复，平移到 Tray 位置
                sp2->setPosition(stackPos()); // 先设置到 Stack 位置，然后动画到 Tray
                sp2->runAction(MoveTo::create(kMoveDuration(), _trayPos));
            }
        }
    }
    else if (action.type == UndoActionType::PlayFieldMove)
    {
        // 需求3：回退 PlayField 移动操作 - 卡牌反着平移到原位置
        // 1. 被移动的牌（sourceCardId）应该反着平移到原来的 PlayField 位置
        auto it = _cardSprites.find(action.sourceCardId);
        if (it != _cardSprites.end())
        {
            auto* sp = it->second;
            sp->setVisible(true);
            sp->stopAllActions();
            // 从当前位置（Tray）反着平移到原来的 PlayField 位置
            sp->runAction(MoveTo::create(kMoveDuration(), cocos2d::Vec2(action.prevX, action.prevY)));
        }
        
        // 2. 之前的 Tray 牌（previousTrayCardId）应该恢复并平移到 Tray 位置
        if (action.previousTrayCardId != 0)
        {
            auto it2 = _cardSprites.find(action.previousTrayCardId);
            if (it2 != _cardSprites.end())
            {
                auto* sp2 = it2->second;
                sp2->setVisible(true);
                sp2->stopAllActions();
                // 从隐藏状态恢复，平移到 Tray 位置
                const auto* prevCard = m.getCard(action.previousTrayCardId);
                if (prevCard)
                {
                    // 如果之前的牌在 Stack，从 Stack 位置动画到 Tray
                    if (prevCard->location == CardLocationType::Stack)
                    {
                        sp2->setPosition(stackPos());
                    }
                    else
                    {
                        // 如果之前的牌在 PlayField，从 PlayField 位置动画到 Tray
                        sp2->setPosition(cocos2d::Vec2(prevCard->position.x, prevCard->position.y));
                    }
                }
                sp2->runAction(MoveTo::create(kMoveDuration(), _trayPos));
            }
        }
    }

    runAction(Sequence::create(DelayTime::create(kMoveDuration()), CallFunc::create([this]() { refreshAllCards(); }), nullptr));
}
