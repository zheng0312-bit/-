#include "game/controllers/GameController.h"

bool GameController::handleStackCardClick(int cardId)
{
    // 需求1：点击手牌区（Stack）的任意牌，让它替换顶部牌
    auto& m = _gameModel;
    auto* clicked = m.getCard(cardId);
    if (!clicked) return false;
    if (clicked->location != CardLocationType::Stack) return false;
    if (clicked->removed) return false;
    
    // 检查这张牌是否在 Stack 中
    auto it_stack = std::find(m.stackOrder.begin(), m.stackOrder.end(), cardId);
    if (it_stack == m.stackOrder.end()) return false;
    
    const int prevTrayId = m.trayCardId;
    
    // 从 stackOrder 中移除这张牌
    m.stackOrder.erase(it_stack);
    
    // 设置新的 Tray 牌
    if (auto* prev = m.getCard(prevTrayId))
    {
        prev->removed = true;
    }
    if (auto* cur = m.getCard(cardId))
    {
        cur->location = CardLocationType::Tray;
        cur->faceUp = true;
        cur->removed = false;
    }
    m.trayCardId = cardId;
    
    // 记录回退操作
    _undoManager.record(UndoService::makeStackDrawAction(cardId, prevTrayId));
    return true;
}
