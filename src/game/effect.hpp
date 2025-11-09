//---------------------------------------------------------------------
// 
//  
// 
//
#pragma once
#include <string>
#include "util/vector3d.hpp"
#include "game/field_object.hpp"

namespace pokehito {

//---------------------------------------------------------------------
// 
//  
// 
//
class Effect : public FieldObject {
public:
    Effect();

    /// 更新処理
    void update();

    /// setter
    void setWord(int aWord);
    void setWord(std::string aWord);
    void setKind(int aKind);

    /// getter
    std::string word() const;
    int image() const;
    int alpha() const;
    int kind() const;

private:
    /// 表記文字
    std::string mWord; 
    /// 生存フレーム数
    int mFrame;
    /// 透過率
    int mAlpha;
    /// 種類
    int mKind; // 0:ダメージ、1:回復
};

} // namespace pokehito