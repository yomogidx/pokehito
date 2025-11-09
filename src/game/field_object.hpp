//---------------------------------------------------------------------
// 
//  
// 
//
#pragma once
#include "util/vector3d.hpp"

namespace pokehito {
//---------------------------------------------------------------------
// 
//  
// 
//
class FieldObject {
public:
    FieldObject();

    /// 描画に使用する画像ハンドルを返却
    virtual int image() const = 0;

    /// 当たり判定
    bool isCollision(const FieldObject& aObject) const;

    /// 座標を移動
    void move(const Vector3d& aPos);
    void moveX(double aX);
    void moveY(double aY);
    void moveZ(double aZ);

    /// 力を加える
    void addForce(const Vector3d& aForce);
    void addForceX(double aX);
    void addForceY(double aY);
    void addForceZ(double aZ);

    /// field座標をwindow座標に変換
    double convertWindowPosX() const;
    double convertWindowPosY() const;

    /// 回転
    void rotate();

    /// @name setter
    //@{
    void setPos(const Vector3d& aPos);
    void setPosX(double aX);
    void setPosY(double aY);
    void setPosZ(double aZ);

    void setSize(const Vector3d& aSize);
    void setForce(const Vector3d& aForce);
    void setForceX(double aX);
    void setForceY(double aY);
    void setForceZ(double aZ);
    void setMoveFlag(bool aFlag);
    void setDelFlag(bool aFlag);
    void setPlayerFlag(bool aFlag);
    void setRotateFlag(bool aFlag);
    void setAngle(double aAngle);
    void setExtRate(double aExtRate);
    void setImageSizeX(int aX);
    void setImageSizeY(int aY);
    void setFollowFlag(bool aFlag);
    //@}

    /// @name getter
    //@{
    int id() const;
    const Vector3d& pos() const;
    const Vector3d& size() const;
    const Vector3d& force() const;
    bool moveFlag() const;
    bool delFlag() const;
    bool playerFlag() const;
    bool rotateFlag() const;
    double angle() const;
    double extRate() const;
    int imageSizeX() const;
    int imageSizeY() const;
    bool followFlag() const;
    //@}

private:
    /// member
    /// オブジェクトID
    int mId;
    /// オブジェクトの現在座標
    Vector3d mPos;
    /// オブジェクトの大きさ
    Vector3d mSize;
    /// オブジェクトに加わる力
    Vector3d mForce;
    /// 移動可能オブジェクトか
    bool mMoveFlag;
    /// 削除フラグ
    bool mDelFlag;
    /// プレイヤーフラグ
    bool mPlayerFlag;
    /// 回転フラグ
    bool mRotateFlag;
    /// 回転率
    double mAngle;
    /// 拡大率
    double mExtRate;
    /// 画像サイズ
    int mImageSizeX;
    int mImageSizeY;
    /// 追従フラグ
    bool mFollowFlag;
};

} // namespace qwitch