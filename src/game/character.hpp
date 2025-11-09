//---------------------------------------------------------------------
// 
//  
// 
//
#pragma once
#include "game/field_object.hpp"
#include "game/status.hpp"

namespace pokehito {

//---------------------------------------------------------------------
// 
//  
// 
//
class Character : public FieldObject {
public:
    Character();

    /// 更新処理
    void update();

    /// ステータス情報読込み
    void loadStatus(int aKind, int aLevel);

    /// ダメージを受ける
    void receiveDamage(int aValue);

    /// 回復する
    void recoveryHp(int aValue);

    /// ダメージを受けられるか
    bool isCanDamage() const;

    /// setter
    void setDire(int aDire);
    void setKind(int aKind);
    void setAction(int aAction);
    void setTargetPos(const Vector3d& aTargetPos);

    /// getter
    int image() const;
    const Vector3d& targetPos() const;
    int action() const;
    const Status& status() const;
    bool deathFlag() const;
    int deathFrame() const;

private:
    int mKind;        // 種族
    int mAnimeKind;   // アニメ種類
    int mAnimeIndex;  // アニメindex
    int mAnimeFrame;  // アニメフレーム
    int mDire;        // 向き
    Vector3d mTargetPos; // 目的位置
    int mAction;      // アクション(0:待機、1:徘徊、2:追尾)
    int mActionFrame; // アクションフレーム
    int mNextActionFrame; // 次のアクションまでのフレーム
    /// ステータス
    Status mStatus;
    /// 死亡フラグ
    bool mDeathFlag;
    /// 死亡後フレーム
    int mDeathFrame;
    /// ダメージ後フレーム
    int mDamageFrame;
    /// ダメージ間隔
    int mDamageNextFrame;
};

} // namespace pokehito