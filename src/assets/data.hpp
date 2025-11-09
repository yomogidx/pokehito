//---------------------------------------------------------------------
// 
//  
// 
//
#pragma once
#include <vector>

namespace pokehito {

//---------------------------------------------------------------------
// 
//  
// 
//
class Data {
public:
    /// シングルトン
    static Data& ins();

    /// ロード
    void load();

    /// getter


private:
    /// コンストラクタ
    Data();

};

} // namespace pokehito