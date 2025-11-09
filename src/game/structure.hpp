//---------------------------------------------------------------------
// 
//  
// 
//
#pragma once
#include "game/field_object.hpp"

namespace pokehito {
//---------------------------------------------------------------------
// 
//  
// 
//
class Structure : public FieldObject {
public:
    /// コンストラクタ
    Structure();

    /// 更新処理
    void update();

    /// setter
    void setKind(int aKind);

    /// getter
    int image() const;
private:
    int mKind;
};

} // namespace pokehito