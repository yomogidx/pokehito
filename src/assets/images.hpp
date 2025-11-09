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
class Images {
public:
    static Images& ins();
    void load();

    /// getter
    int blockHandle(int aIndex) const;
    int characterHandle(int aKind, int aAnimeIndex) const;
    int itemHandle(int aIndex) const;
    int uiHandle(int aIndex) const;
    int structureHandle(int aKind, int aAnimeIndex) const;

private:
    Images();

    /// member
    std::vector<int> mBlockHandle;
    std::vector< std::vector<int>> mCharacterHandle;
    std::vector<int> mItemHandle;
    std::vector<int> mUIHandle;
    std::vector < std::vector<int>> mStructureHandle;
};

} // namespace pokehito