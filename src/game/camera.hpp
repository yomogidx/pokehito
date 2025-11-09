//---------------------------------------------------------------------
// 
//  
// 
//
#pragma once
#include "util/Vector3d.hpp"
#include "game/field_object.hpp"

namespace pokehito {

//---------------------------------------------------------------------
// 
//  
// 
//
class Camera {
public:
    Camera();


    /// 初期化
    void initialize();

    /// 状態更新処理
    void update();
    void update(const FieldObject& aObject);

    /// 状態更新処理
    /// getter
    const Vector3d& windowPos() const;
    const Vector3d& fieldPos() const;

private:
    /// 現在位置の更新
    void updatePos();

    /// フィールド上の座標
    Vector3d mFieldPos;

    /// カメラをスクロールさせる座標
    Vector3d mScrollPos;

    /// カメラの現在ピクセル座標
    Vector3d mWindowPos;

};

} // namespace qwitch