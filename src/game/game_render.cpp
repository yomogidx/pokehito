//---------------------------------------------------------------------
// 
//  
// 
//
#include "game_render.hpp"
#include "DxLib.h"
#include "assets/Images.hpp"
#include "system/System.hpp"
#include "game/camera.hpp"
#include<algorithm>

namespace pokehito {

//---------------------------------------------------------------------
// 
//  
// 
//
GameRender::GameRender()
{
}

//---------------------------------------------------------------------
// 
//  
// 
//
void GameRender::render(const Game& aGame) const
{
    //---- 背景の描画
    renderBack(aGame);

    //----- フィールドの描画
    renderField(aGame);

    //----- エフェクトの描画
    renderEffect(aGame);

    //----- UIの描画
    renderUI(aGame);
}

//---------------------------------------------------------------------
// 
//  
// 
//
void GameRender::renderBack(const Game& aGame) const
{
    int sizeX = System::ins().windowSizeX();
    int sizeY = System::ins().windowSizeY();
    int color = DxLib::GetColor(55, 130, 220);
    DxLib::DrawBox(0, 0, sizeX, sizeY, color, TRUE);
}

//---------------------------------------------------------------------
// 
//  
// 
//
void GameRender::renderField(const Game& aGame) const
{
    //----- オブジェクト一覧
    int countObjects = 0;
    std::vector<std::reference_wrapper<const FieldObject>> objects;
    std::vector<__int64> contribution;

    //----- ブロック（低面以外）
    const Terrain& terrain = aGame.terrain();
    int blockNum = terrain.blockNum();
    int surfaceNum = terrain.sizeX() * terrain.sizeY();
    for (int i = surfaceNum; i < blockNum; i++) {
        const Block& block = terrain.block(i);
        if (isRenderRange(aGame, block)) {
            objects.push_back(block);

        }
    }
    //----- キャラクター
    int characterNum = aGame.countCharacter();
    for (int i = 0; i < characterNum; i++) {
        const Character& character = aGame.character(i);
        if (isRenderRange(aGame, character)) {
            objects.push_back(character);
        }
    }
    //----- アイテム
    int itemNum = aGame.countItem();
    for (int i = 0; i < itemNum; i++) {
        const Item& item = aGame.item(i);
        if (isRenderRange(aGame, item)) {
            objects.push_back(item);
        }
    }
    //----- 構造物
    int structureNum = aGame.countStructure();
    for (int i = 0; i < structureNum; i++) {
        const Structure& structure = aGame.structure(i);
        if (isRenderRange(aGame, structure)) {
            objects.push_back(structure);
        }
    }

    //----- 描画順にソート
    // XXYYZZIII
    int num = (int)objects.size();
    for (int i = 0; i < num; i++) {
        const FieldObject& obj = objects[i];
        __int64 x1 = (__int64)(obj.pos().x());
        __int64 y1 = (__int64)(obj.pos().y());
        __int64 z1 = (__int64)(obj.pos().z());
        __int64 x2 = (__int64)(x1 + obj.size().x());
        __int64 y2 = (__int64)(y1 + obj.size().y());
        __int64 z2 = (__int64)(z1 + obj.size().z());
        x1 = (x1 < 0) ? 0 : x1;
        y1 = (y1 < 0) ? 0 : y1;
        z1 = (z1 < 0) ? 0 : z1;
        contribution.push_back((x1 + y1 + x2 + y2 + z1) * 100000 + (z1 + z2) * 1000 + i);
        //contribution.push_back((y1 + z1) * 100000 + (x2 + y2 + z2) * 1000 + i);
        //contribution.push_back(x * 10000 + y * 10000 + z * 10000 + i);
    }
    std::sort(std::begin(contribution), std::end(contribution));

    //----- 描画
    //底面
    for (int i = 0; i < surfaceNum; i++) {
        renderObject(aGame, terrain.block(i));
    }
    //オブジェクト
    for (int i = 0; i < num; i++) {
        int index = contribution[i] % 1000;
        renderObject(aGame, objects[index]);
    }
}

//---------------------------------------------------------------------
// 
//  
// 
//
void GameRender::renderObject(const Game& aGame, const FieldObject& obj) const
{
    int x = calcRenderPosX(aGame, obj);
    int y = calcRenderPosY(aGame, obj);
    int sizeX = obj.imageSizeX() / 2;
    int sizeY = obj.imageSizeY() / 2;
    int image = obj.image();
    double extRate = obj.extRate();
    double angle = obj.angle();
    DxLib::DrawRotaGraph3(x + sizeX, y + sizeY, sizeX, sizeY, extRate, extRate, angle, image, TRUE);
    //DxLib::DrawGraph(x, y, image, TRUE);
    if (obj.playerFlag()) {

    }
}

//---------------------------------------------------------------------
// 
//  
// 
//
void GameRender::renderUI(const Game& aGame) const
{
    //----- 名前
    
    //----- HPバー
    int hp = aGame.player().status().hp();
    int hpMax = aGame.player().status().hpMax();
    double hpRate = aGame.player().status().hpRate();
    int hpbarBasePosX = 10;
    int hpbarBasePosY = 10;
    int hpbarBaseSizeX = 200;
    int hpbarBaseSizeY = 15;
    int hpbarPosX = hpbarBasePosX + 1;
    int hpbarPosY = hpbarBasePosY + 1;
    int hpbarSizeX = (int)(hpbarBaseSizeX * hpRate);
    int hpbarSizeY = hpbarBaseSizeY - 1;

    DxLib::DrawBox(
        hpbarBasePosX,
        hpbarBasePosY,
        hpbarBasePosX + hpbarBaseSizeX,
        hpbarBasePosY + hpbarBaseSizeY,
        DxLib::GetColor(0, 0, 0),
        TRUE);

    DxLib::DrawBox(
        hpbarPosX,
        hpbarPosY,
        hpbarPosX + hpbarSizeX,
        hpbarPosY + hpbarSizeY,
        DxLib::GetColor(255, 0, 0),
        TRUE);

    //DxLib::DrawFormatString(hpPosX, hpPosY, GetColor(0, 0, 0), "HP");
    DxLib::DrawFormatString(hpbarPosX, hpbarPosY, GetColor(255, 255, 255), "%d/%d", hp, hpMax);


    //----- ゲームオーバーロゴ
    static int alpha = 0;
    if (aGame.character(0).deathFlag() && aGame.character(0).deathFrame() >= 50) {
        SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha);
        DxLib::DrawGraph(0, 0, Images::ins().uiHandle(0), TRUE);
        SetDrawBlendMode(DX_BLENDMODE_ALPHA, 255);
        alpha += 2;
    }
}

//---------------------------------------------------------------------
// 
//  
// 
//
void GameRender::renderEffect(const Game& aGame) const
{
    int n = aGame.countEffect();
    for (int i = 0; i < n; i++) {
        const Effect& effect = aGame.effect(i);
        int x = calcRenderPosX(aGame, effect);
        int y = calcRenderPosY(aGame, effect);
        int alpha = effect.alpha();
        int color = DxLib::GetColor(255, 0, 0);
        if (effect.kind() == 1) {
            color = DxLib::GetColor(0, 225, 35);
        }
        DxLib::SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha);
        DxLib::DrawFormatString(x, y, color, "%s", effect.word().c_str());
    }
    SetDrawBlendMode(DX_BLENDMODE_ALPHA, 255);
}

//---------------------------------------------------------------------
// 
//  
// 
//
int GameRender::calcRenderPosX(
    const Game& aGame,
    const FieldObject& aObject) const
{
    int x = 0;
    x += (int)aObject.convertWindowPosX();
    x -= (int)aGame.camera().windowPos().x();
    return x;
}

//---------------------------------------------------------------------
// 
//  
// 
//
int GameRender::calcRenderPosY(
    const Game& aGame,
    const FieldObject& aObject) const
{
    int y = 0;
    y += (int)aObject.convertWindowPosY();
    y -= (int)aGame.camera().windowPos().y();
    return y;
}

//---------------------------------------------------------------------
// 
//  
// 
//
bool GameRender::isRenderRange(const Game& aGame, const FieldObject& aObject) const
{
    return true;
    /*
    const Camera& camera = aGame.camera();
    int cx = (int)camera.fieldPos().x();
    int cy = (int)camera.fieldPos().y();
    int cz = (int)camera.fieldPos().z();
    int px = (int)aObject.pos().x();
    int py = (int)aObject.pos().y();
    int pz = (int)aObject.pos().z();
    int dx = cx - px;
    int dy = cy - py;
    int dz = cz - pz;
    dx = (dx < 0) ? -dx : dx;
    dy = (dy < 0) ? -dy : dy;
    dz = (dz < 0) ? -dz : dz;

    // 描画範囲
    int range = 400;
    if ((dx + dy + dz) < range) {
        return true;
    }
    return false;
    */
}

} // namespace pokehito