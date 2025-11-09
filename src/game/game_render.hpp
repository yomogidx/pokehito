//---------------------------------------------------------------------
// 
//  
// 
//
#pragma once
#include "game/Game.hpp"
#include "game/field_object.hpp"
#include "game/block.hpp"

namespace pokehito {

//---------------------------------------------------------------------
// 
//  
// 
//
class GameRender {
public:
    GameRender();
    void render(const Game& aGame) const;

private:
    void renderBack(const Game& aGame) const;
    void renderField(const Game& aGame) const;
    void renderEffect(const Game& aGame) const;
    void renderUI(const Game& aGame) const;
    void renderObject(const Game& aGame, const FieldObject& aObject) const;

    ///•`‰æˆÊ’u‚ÌŒvŽZ
    int calcRenderPosX(const Game& aGame, const FieldObject& aObject) const;
    int calcRenderPosY(const Game& aGame, const FieldObject& aObject) const;
    ///•`‰æ”ÍˆÍ‚©
    bool isRenderRange(const Game& aGame, const FieldObject& aObject) const;
};

} // namespace pokehito