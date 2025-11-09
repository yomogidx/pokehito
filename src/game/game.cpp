//---------------------------------------------------------------------
// 
//  
// 
//
#include "Game.hpp"
#include "DxLib.h"
#include "system/Input.hpp"

namespace pokehito {

//---------------------------------------------------------------------
// 
//  
// 
//
Game::Game()
    : mTerrain()
    , mCamera()
    , mCharacters()
    , mItem()
    , mEffects()
    , mStructures()
{
}

//---------------------------------------------------------------------
// 
//  
// 
//
void Game::initialize()
{
    mTerrain.load(0);
    mCamera.initialize();
    // 主人公
    Character character;
    character.setPos(Vector3d(224, 96, 32));
    character.setTargetPos(Vector3d(224, 96, 32));
    character.setSize(Vector3d(32, 32, 32));
    character.setKind(0);
    character.loadStatus(0, 1);
    character.setPlayerFlag(true);
    character.setImageSizeX(64);
    character.setImageSizeY(64);
    mCharacters.push_back(character);

    /*
    Structure structure2;
    structure2.setPos(Vector3d(32 * 3, 32 * 2, 32));
    structure2.setSize(Vector3d(32, 32, 64));
    structure2.setMoveFlag(true);
    structure2.setKind(5);
    structure2.setImageSizeX(64);
    structure2.setImageSizeY(96);
    mStructures.push_back(structure2);
    */

    for (int y = 0; y < 5; y++) {
        for (int x = 12; x <= 13; x++) {
            int px = 32 * x;
            int py = 32 * y;
            int pz = 32;

            Character c1;
            c1.setPos(Vector3d(px, py, pz));
            c1.setTargetPos(Vector3d(px, py, pz));
            c1.setSize(Vector3d(16, 16, 16));
            c1.setKind(1);
            c1.setAction(1);
            c1.setImageSizeX(32);
            c1.setImageSizeY(32);
            mCharacters.push_back(c1);
        }
    }
    // NPC
    // アイテム
    Item item;
    item.setPos(Vector3d(32, 160, 128));
    item.setSize(Vector3d(32, 32, 32));
    mItem.push_back(item);
    //Item item2;
    //item2.setPos(Vector3d(128, 128, 32));
    //item2.setSize(Vector3d(32, 32, 32));
    //mItem.push_back(item2);
    //構造物
    /*
    Structure structure1;
    structure1.setPos(Vector3d(32, 256, 32));
    structure1.setSize(Vector3d(32, 32, 32));
    structure1.setMoveFlag(true);
    structure1.setKind(0);
    structure1.setImageSizeX(64);
    structure1.setImageSizeY(64);
    mStructures.push_back(structure1);
    Structure structure2;
    structure2.setPos(Vector3d(160, 320, 32));
    structure2.setSize(Vector3d(32, 32, 64));
    structure2.setMoveFlag(true);
    structure2.setKind(1);
    structure2.setImageSizeX(64);
    structure2.setImageSizeY(96);
    mStructures.push_back(structure2);
    */
    // 箱
    Structure structure1;
    structure1.setPos(Vector3d(0, 32 * 11, 32));
    structure1.setSize(Vector3d(32, 32, 32));
    structure1.setMoveFlag(true);
    structure1.setKind(0);
    structure1.setImageSizeX(64);
    structure1.setImageSizeY(64);
    mStructures.push_back(structure1);
    Structure structure2;
    structure2.setPos(Vector3d(0, 32 * 12, 32));
    structure2.setSize(Vector3d(32, 32, 32));
    structure2.setMoveFlag(true);
    structure2.setKind(0);
    structure2.setImageSizeX(64);
    structure2.setImageSizeY(64);
    mStructures.push_back(structure2);
    // エビ
    Structure structure3;
    structure3.setPos(Vector3d(32 * 4, 32 * 14, 32));
    structure3.setSize(Vector3d(32, 32, 32));
    structure3.setMoveFlag(true);
    structure3.setKind(4);
    structure3.setImageSizeX(64);
    structure3.setImageSizeY(64);
    mStructures.push_back(structure3);
    // 家
    /*
    for (int y = 0; y < 2; y++) {
        Structure structure1;
        structure1.setPos(Vector3d(0, y * 192, 32));
        structure1.setSize(Vector3d(160, 160, 256));
        structure1.setMoveFlag(false);
        structure1.setKind(3);
        structure1.setImageSizeX(320);
        structure1.setImageSizeY(416);
        mStructures.push_back(structure1);
    }
    */
    
}

//---------------------------------------------------------------------
// 
//  
// 
//
void Game::update()
{
    //----- プレイヤーの移動処理
    if (mCharacters[0].deathFlag() == false) {
        int dx = 0;
        int dy = 0;
        if (Input::ins().key(KEY_INPUT_UP) || Input::ins().key(KEY_INPUT_W)) {
            dx += -1;
            dy += -1;
        }
        if (Input::ins().key(KEY_INPUT_RIGHT) || Input::ins().key(KEY_INPUT_D)) {
            dx += +1;
            dy += -1;
            mCharacters[0].setDire(0);
        }
        if (Input::ins().key(KEY_INPUT_DOWN) || Input::ins().key(KEY_INPUT_S)) {
            dx += +1;
            dy += +1;
        }
        if (Input::ins().key(KEY_INPUT_LEFT) || Input::ins().key(KEY_INPUT_A)) {
            dx += -1;
            dy += +1;
            mCharacters[0].setDire(1);
        }
        moveObject(mCharacters[0], dx, dy, 0);
    }

    //----- プレイヤーのジャンプ処理
    if (mCharacters[0].deathFlag() == false) {
        if (Input::ins().key(KEY_INPUT_C) == 1 || Input::ins().key(KEY_INPUT_SPACE) == 1) {
            int jumpPower = 8;
            mCharacters[0].addForce(Vector3d(0, 0, jumpPower));
        }
    }

    //----- プレイヤーのエモート
    if (Input::ins().key(KEY_INPUT_Q) == 1) {
        mCharacters[0].setDire(2);
    }

    //----- アクション
    if (Input::ins().key(KEY_INPUT_E) == 1) {
        // 物を投げる
        if (mStructures[2].followFlag() == true) {
            //mStructures[2].addForceY(-5);
            mStructures[2].addForceZ(5);
            mStructures[2].setFollowFlag(false);
        }
        // 物を拾う
        else if (mStructures[2].followFlag() == false) {
            int x = (int)mCharacters[0].pos().x();
            int y = (int)mCharacters[0].pos().y();
            int z = (int)mCharacters[0].pos().z();
            mStructures[2].setPos(Vector3d(x, y, z + 32));
            mStructures[2].setFollowFlag(true);
        }
    }

    //----- 柵を開ける
    if (Input::ins().key(KEY_INPUT_R) == 1) {
        mTerrain.deleteBlock(10, 9, 1);
        mTerrain.changeKind(9, 9, 1, 18);
        mTerrain.changeKind(11, 9, 1, 15);

        int n = countCharacter();
        for (int i = 0; i < n; i++) {
            mCharacters[i].setAction(2);
        }
    }

    //----- カメラ更新
    mCamera.update(mCharacters[0]);

    //----- 地形状態更新
    mTerrain.update();

    //----- キャラクター更新
    updateCharacter();

    //----- アイテム状態更新
    updateItem();

    //----- エフェクト状態更新
    updateEffect();

    //----- 構造物の更新
    updateStructure();
}

//---------------------------------------------------------------------
// 
//  
// 
//
void Game::updateCharacter()
{
    //----- 更新処理
    int n = countCharacter();
    for (int i = 0; i < n; i++) {
        updateCharacter(i);
    }
    //----- 死亡処理
    for (int i = n - 1; i >= 0; i--) {
        if (mCharacters[i].deathFlag()) {
            mCharacters[i].rotate();
            //mCharacters.erase(mCharacters.begin() + i);
        }
    }
}

//---------------------------------------------------------------------
// 
//  
// 
//
void Game::updateCharacter(int aIndex)
{
    //----- 情報
    Character& chara = mCharacters[aIndex];

    //----- ベース情報の更新
    chara.update();

    //----- 重力
    double gravity = 0.5;
    chara.addForceZ(gravity * -1);
    int forceZ = (int)chara.force().z();
    moveObject(chara, 0, 0, forceZ);

    // 外力更新
    int forceX = (int)chara.force().x();
    moveObject(chara, forceX, 0, 0);

    int forceY = (int)chara.force().y();
    moveObject(chara, 0, forceY, 0);

    // 落下ダメージ
    /*
    if (forceZ <= -10 && chara.force().z() == 0) {
        // ダメージエフェクト
        Effect effect;
        int x = (int)(chara.pos().x());
        int y = (int)(chara.pos().y());
        int z = (int)(chara.pos().z());
        effect.setPos(Vector3d(x, y, z));
        effect.setWord("1000");
        effect.setKind(0);
        mEffects.push_back(effect);
        // ダメージ
        chara.receiveDamage(1000);
    }
    */

    //----- 状態に応じた更新
    if (chara.action() == 1) {
        int movespeed = 1;
        int px = (int)chara.targetPos().x();
        int py = (int)chara.targetPos().y();
        int dx = (int)(px - chara.pos().x());
        int dy = (int)(py - chara.pos().y());
        int fx = (dx > 0) ? min(dx, movespeed) : max(dx, -movespeed);
        int fy = (dy > 0) ? min(dy, movespeed) : max(dy, -movespeed);
        if (fx > 0) chara.setDire(0);
        if (fx < 0) chara.setDire(1);
        moveObject(chara, fx, fy, 0);
    }
    if (chara.action() == 2) {
        chara.setTargetPos(mCharacters[0].pos());
        int movespeed = 1;
        int px = (int)chara.targetPos().x();
        int py = (int)chara.targetPos().y();
        int dx = (int)(px - chara.pos().x());
        int dy = (int)(py - chara.pos().y());
        int fx = (dx > 0) ? min(dx, movespeed) : max(dx, -movespeed);
        int fy = (dy > 0) ? min(dy, movespeed) : max(dy, -movespeed);
        moveObject(chara, fx, fy, 0);
    }
}

//---------------------------------------------------------------------
// 
//  
// 
//
void Game::updateItem()
{
    //----- 更新処理
    int n = countItem();
    for (int i = 0; i < n; i++) {
        mItem[i].update();
    }

    //----- 削除処理
    for (int i = n - 1; i >= 0; i--) {
        if (mItem[i].delFlag()) {
            mItem.erase(mItem.begin() + i);
        }
    }
}

//---------------------------------------------------------------------
// 
//  
// 
//
void Game::updateEffect()
{
    //----- 更新処理
    int n = countEffect();
    for (int i = 0; i < n; i++) {
        mEffects[i].update();
    }

    //----- 削除処理
    for (int i = n - 1; i >= 0; i--) {
        if (mEffects[i].delFlag()) {
            mEffects.erase(mEffects.begin() + i);
        }
    }
}

//---------------------------------------------------------------------
// 
//  
// 
//
void Game::updateStructure()
{
    //----- 更新
    int n = countStructure();
    for (int i = 0; i < n; i++) {
        updateStructure(i);
    }

    //----- ついていく
    /*
    if (mStructures[2].followFlag()) {
        int x = (int)mCharacters[0].pos().x();
        int y = (int)mCharacters[0].pos().y();
        int z = (int)mCharacters[0].pos().z();
        mStructures[2].setPosX(x);
        mStructures[2].setPosY(y);
    }
    */
}

//---------------------------------------------------------------------
// 
//  
// 
//
void Game::updateStructure(int aIndex)
{
    //----- 更新
    mStructures[aIndex].update();

    //----- 落下
    if (mStructures[aIndex].moveFlag()) {
        double gravity = 0.5;
        mStructures[aIndex].addForceZ(gravity * -1);
        int forceZ = (int)mStructures[aIndex].force().z();
        moveObject(mStructures[aIndex], 0, 0, forceZ);
    }
    /*
    //----- x
    if (mStructures[aIndex].moveFlag()) {
        int forceX = (int)mStructures[aIndex].force().x();
        mStructures[aIndex].moveX(forceX);
        double dx = 0.5;
        if (forceX > 0) dx = -0.5;
        mStructures[aIndex].setForceX(forceX + dx);
    }

    //----- y
    if (mStructures[aIndex].moveFlag()) {
        int forceY = (int)mStructures[aIndex].force().y();
        mStructures[aIndex].moveX(forceY);
        double dy = 0.5;
        if (forceY > 0) dy = -0.5;
        mStructures[aIndex].setForceX(forceY + dy);
    }
    */
}

//---------------------------------------------------------------------
// 
//  
// 
//
void Game::moveObject(FieldObject& aObject, int aX, int aY, int aZ)
{
    int absX = (int)abs(aX);
    int absY = (int)abs(aY);
    int absZ = (int)abs(aZ);
    int unitX = (aX >= 0) ? 1 : -1;
    int unitY = (aY >= 0) ? 1 : -1;
    int unitZ = (aZ >= 0) ? 1 : -1;

    //----- X軸の移動
    for (int i = 0; i < absX; i++) {
        aObject.moveX(unitX);
        collisionProcess(aObject, unitX, 0, 0);
    }
    //----- Y軸の移動
    for (int i = 0; i < absY; i++) {
        aObject.moveY(unitY);
        collisionProcess(aObject, 0, unitY, 0);
    }
    //----- Z軸の移動
    for (int i = 0; i < absZ; i++) {
        aObject.moveZ(unitZ);
        collisionProcess(aObject, 0, 0, unitZ);
    }
}

//---------------------------------------------------------------------
// 
//  
// 
//
int Game::isCollision(const FieldObject& aObject) const
{
    //----- 地形との当たり判定
    if (mTerrain.isCollision(aObject)) {
        return 1000;
    }

    //----- キャラとの当たり判定
    int charaNum = countCharacter();
    for (int i = 0; i < charaNum; i++) {
        if (mCharacters[i].id() == aObject.id()) { continue; }
        if (mCharacters[i].isCollision(aObject)) {
            return 2000 + i;
        }
    }

    //----- アイテムとの当たり判定
    int itemNum = countItem();
    for (int i = 0; i < itemNum; i++) {
        if (mItem[i].id() == aObject.id()) { continue; }
        if (mItem[i].isCollision(aObject)) {
            return 3000 + i;
        }
    }

    //----- 構造物との当たり判定
    int objectNum = countStructure();
    for (int i = 0; i < objectNum; i++) {
        if (mStructures[i].id() == aObject.id()) { continue; }
        if (mStructures[i].isCollision(aObject)) {
            return 4000 + i;
        }
    }


    return false;
}

//---------------------------------------------------------------------
// 
//  
// 
//
void Game::collisionProcess(FieldObject& aObject, int aX, int aY, int aZ)
{
    // 当たり判定
    int result = isCollision(aObject);
    int kind = result / 1000;
    int index = result % 1000;
    if (result <= 0) {
        return;
    }

    // キャラとの衝突処理
    if (kind == 2) {
        // 移動可能オブジェクト
        if (mCharacters[index].moveFlag()) {
            moveObject(mCharacters[index], aX, aY, aZ);
        }
        // 衝突ダメージ
        if (aObject.playerFlag()) {
            if (mCharacters[0].isCanDamage()) {
                int damage = 3 + DxLib::GetRand(10);
                int x = (int)mCharacters[0].pos().x();
                int y = (int)mCharacters[0].pos().y();
                int z = (int)mCharacters[0].pos().z();
                createEffect(0, damage, x, y, z);
                mCharacters[0].receiveDamage(damage);

                // 飛ばす
                mCharacters[0].addForceZ(5);
                mCharacters[0].addForceX(-2);
                mCharacters[0].addForceY(2);
            }
        }
        //if (mCharacters[index].playerFlag()) {
        //    mCharacters[0].receiveDamage(10);
        //    createEffect(0, 10, mCharacters[0].pos().x(), mCharacters[0].pos().y(), mCharacters[0].pos().z());
        //}
    }
    // アイテムとの衝突処理
    if (kind == 3) {
        // プレイヤーなら取得処理
        if (aObject.playerFlag()) {
            // アイテム取得処理
            mCharacters[0].recoveryHp(50);
            // アイテム削除処理
            mItem[index].setDelFlag(true);
            // 取得エフェクトの表示
            int x = (int)(mItem[index].pos().x());
            int y = (int)(mItem[index].pos().y());
            int z = (int)(mItem[index].pos().z());
            createEffect(1, 50, x, y, z);
        }
    }

    // オブジェクトとの衝突判定
    if (kind == 4) {
        // 移動可能オブジェクト
        if (mStructures[index].moveFlag()) {
            moveObject(mStructures[index], aX, aY, aZ);
        }

    }

    // 位置を戻す
    aObject.move(Vector3d(-aX, -aY, -aZ));
    if (aX != 0) { aObject.setForceX(0); }
    if (aY != 0) { aObject.setForceY(0); }
    if (aZ != 0) { aObject.setForceZ(0); }
}

//---------------------------------------------------------------------
// 
//  
// 
//
int Game::countCharacter() const
{
    return (int)mCharacters.size();
}
//---------------------------------------------------------------------

int Game::countItem() const
{
    return (int)mItem.size();
}
//---------------------------------------------------------------------
int Game::countEffect() const
{
    return (int)mEffects.size();
}
//---------------------------------------------------------------------
int Game::countStructure() const
{
    return (int)mStructures.size();
}

//---------------------------------------------------------------------
// 
//  
// 
//
void Game::createEffect(int aKind, int aDamage, int aX, int aY, int aZ)
{
    Effect effect;
    effect.setPos(Vector3d(aX, aY, aZ));
    effect.setWord(aDamage);
    effect.setKind(aKind);
    effect.setForceZ(5 + DxLib::GetRand(3));
    effect.setForceX(-3 + DxLib::GetRand(3));
    effect.setForceY(-3 + DxLib::GetRand(3));
    mEffects.push_back(effect);
}

//---------------------------------------------------------------------
// 
//  
// 
//
const Camera& Game::camera() const
{
    return mCamera;
}
//---------------------------------------------------------------------
const Terrain& Game::terrain() const
{
    return mTerrain;
}
//---------------------------------------------------------------------
const Character& Game::character(int aIndex) const
{
    return mCharacters[aIndex];
}
//---------------------------------------------------------------------
const Item& Game::item(int aIndex) const
{
    return mItem[aIndex];
}
//---------------------------------------------------------------------
const Character& Game::player() const
{
    return mCharacters[0];
}
//---------------------------------------------------------------------
const Effect& Game::effect(int aIndex) const
{
    return mEffects[aIndex];
}
//---------------------------------------------------------------------
const Structure& Game::structure(int aIndex) const
{
    return mStructures[aIndex];
}

} // namespace game