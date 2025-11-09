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
class Item : public FieldObject {
public:
    Item();
    void update();

    // ステータス

    /// setter

    /// getter
    int image() const;

private:
    int mKind;        // 種類
};

} // namespace pokehito