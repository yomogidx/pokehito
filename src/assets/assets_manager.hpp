//---------------------------------------------------------------------
// 
//  
// 
//
#pragma once

namespace pokehito {

//---------------------------------------------------------------------
// 
//  
// 
//
class AssetsManager {
public:
    static AssetsManager& ins();
    void load();
private:
    AssetsManager();
};

} // namespace qwitch