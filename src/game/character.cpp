//---------------------------------------------------------------------
// 
//  
// 
//
#include "game/Character.hpp"
#include "assets/images.hpp"
#include "DxLib.h"

namespace pokehito {

//---------------------------------------------------------------------
// 
//  
// 
//
Character::Character()
    : mKind(0)
    , mAnimeKind(0)
    , mAnimeIndex(0)
    , mAnimeFrame(0)
    , mTargetPos()
    , mDire(0)
    , mAction(0)
    , mActionFrame(0)
    , mStatus()
    , mDeathFlag(false)
    , mDeathFrame(0)
    , mNextActionFrame(0)
    , mDamageFrame(0)
    , mDamageNextFrame(10)
{
}

//---------------------------------------------------------------------
// 
//  
// 
//
void Character::update()
{
    //----- アニメーションの更新
    if (deathFlag() == false) {
        mAnimeFrame++;
        if (mAnimeFrame >= 10) {
            mAnimeFrame = 0;
            mAnimeIndex = (mAnimeIndex + 1) % 4;
        }
    }
    if (deathFlag() == true) {
        mDeathFrame++;
    }

    //----- アクションの更新
    mActionFrame++;
    if (mAction == 1) {
        if (mActionFrame >= mNextActionFrame) {
            int dx = 100 - DxLib::GetRand(200);
            int dy = 100 - DxLib::GetRand(200);
            int px = (int)pos().x() + dx;
            int py = (int)pos().y() + dy;
            mTargetPos.setX(px);
            mTargetPos.setY(py);
            mActionFrame = 0;
            mNextActionFrame = 30 + DxLib::GetRand(150);
        }
    }

    //----- ダメージ後フレーム
    if (mDamageFrame > 0) {
        mDamageFrame++;
        if (mDamageFrame >= mDamageNextFrame) {
            mDamageFrame = 0;
        }
    }
}

//---------------------------------------------------------------------
// 
//  
// 
//
void Character::loadStatus(int aKind, int aLevel)
{
    mStatus.setHp(100);
    mStatus.setHpMax(100);
}

//---------------------------------------------------------------------
// 
//  
// 
//
void Character::receiveDamage(int aValue)
{
    int hp = mStatus.hp();
    hp -= aValue;
    if (hp <= 0) {
        mDeathFlag = 1;
        hp = 0;
    }
    mStatus.setHp(hp);

    mDamageFrame++;
}

//---------------------------------------------------------------------
// 
//  
// 
//
void Character::recoveryHp(int aValue)
{
    int hp = mStatus.hp();
    int hpMax = mStatus.hpMax();

    hp += aValue;
    if (hp >= hpMax) {
        hp = hpMax;
    }
    mStatus.setHp(hp);
}

//---------------------------------------------------------------------
// 
//  
// 
//
bool Character::isCanDamage() const
{
    if (mDamageFrame == 0 && mDeathFlag == false) {
        return true;
    }
    return false;
}

//---------------------------------------------------------------------
// 
//  
// 
//
void Character::setDire(int aDire)
{
    mDire = aDire;
}
//---------------------------------------------------------------------
void Character::setKind(int aKind)
{
    mKind = aKind;
}
//---------------------------------------------------------------------
void Character::setAction(int aAction)
{
    mAction = aAction;
}
//---------------------------------------------------------------------
void Character::setTargetPos(const Vector3d& aTargetPos)
{
    mTargetPos = aTargetPos;
}
//---------------------------------------------------------------------
// 
//  
// 
//
int Character::image() const
{
    return Images::ins().characterHandle(mKind, mAnimeIndex + mDire * 4);
}
//---------------------------------------------------------------------
const Vector3d& Character::targetPos() const
{
    return mTargetPos;
}
//---------------------------------------------------------------------
int Character::action() const
{
    return mAction;
}
//---------------------------------------------------------------------
const Status& Character::status() const
{
    return mStatus;
}
//---------------------------------------------------------------------
bool Character::deathFlag() const
{
    return mDeathFlag;
}
//---------------------------------------------------------------------
int Character::deathFrame() const
{
    return mDeathFrame;
}

} // namespace pokehito