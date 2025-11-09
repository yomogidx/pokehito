//---------------------------------------------------------------------
// 
//  
// 
//
#include "images.hpp"
#include "DxLib.h"

namespace pokehito {

//---------------------------------------------------------------------
// 
//  
// 
//
Images::Images()
    : mBlockHandle()
    , mCharacterHandle()
    , mItemHandle()
    , mUIHandle()
    , mStructureHandle()
{
}

//---------------------------------------------------------------------
// 
//  
// 
//
Images& Images::ins()
{
    static Images instance;
    return instance;
}

//---------------------------------------------------------------------
// 
//  
// 
//
void Images::load()
{
    //-----
    char url[100];

    //----- ブロック
    int blockNum = 20;
    mBlockHandle.resize(blockNum);
    //for (int i = 0; i < blockNum; i++) {
    sprintf_s(url, "assets/images/block.png");
    DxLib::LoadDivGraph(url, 20, 10, 2, 64, 64, mBlockHandle.data());
    //}

    //----キャラクター
    int charaNum = 2;
    mCharacterHandle.resize(charaNum);
    mCharacterHandle[0].resize(12);
    sprintf_s(url, "assets/images/character/%d.png", 0);
    DxLib::LoadDivGraph(url, 12, 4, 3, 64, 64, mCharacterHandle[0].data());
    mCharacterHandle[1].resize(8);
    sprintf_s(url, "assets/images/character/%d.png", 1);
    DxLib::LoadDivGraph(url, 8, 4, 2, 32, 32, mCharacterHandle[1].data());

    //for (int i = 0; i < charaNum; i++) {
    //    mCharacterHandle[i].resize(8);
    //    sprintf_s(url, "assets/images/character/%d.png", i);
    //    DxLib::LoadDivGraph(url, 8, 4, 2, 64, 64, mCharacterHandle[i].data());
    //}

    //----- アイテム
    int itemNum = 1;
    mItemHandle.resize(itemNum);
    for (int i = 0; i < itemNum; i++) {
        sprintf_s(url, "assets/images/item.png");
        mItemHandle[i] = DxLib::LoadGraph(url);
    }

    //----- UI
    int uiNum = 1;
    mUIHandle.resize(uiNum);
    for (int i = 0; i < uiNum; i++) {
        sprintf_s(url, "assets/images/gameover.png");
        mUIHandle[i] = DxLib::LoadGraph(url);
    }

    //----- 構造物
    int structureNum = 6;
    mStructureHandle.resize(structureNum);
    mStructureHandle[0].resize(1);
    mStructureHandle[1].resize(1);
    mStructureHandle[2].resize(1);
    mStructureHandle[3].resize(1);
    mStructureHandle[4].resize(1);
    mStructureHandle[5].resize(1);
    sprintf_s(url, "assets/images/structure/%d.png", 0);
    DxLib::LoadDivGraph(url, 1, 1, 1, 64, 64, mStructureHandle[0].data());
    sprintf_s(url, "assets/images/structure/%d.png", 1);
    DxLib::LoadDivGraph(url, 1, 1, 1, 64, 96, mStructureHandle[1].data());
    sprintf_s(url, "assets/images/structure/%d.png", 2);
    DxLib::LoadDivGraph(url, 1, 1, 1, 64, 96, mStructureHandle[2].data());
    sprintf_s(url, "assets/images/structure/%d.png", 3);
    DxLib::LoadDivGraph(url, 1, 1, 1, 320, 416, mStructureHandle[3].data());
    sprintf_s(url, "assets/images/structure/%d.png", 4);
    DxLib::LoadDivGraph(url, 1, 1, 1, 64, 64, mStructureHandle[4].data());
    sprintf_s(url, "assets/images/structure/%d.png", 5);
    DxLib::LoadDivGraph(url, 1, 1, 1, 64, 96, mStructureHandle[5].data());
}

//---------------------------------------------------------------------
// 
//  
// 
//
int Images::blockHandle(int aIndex) const
{
    return mBlockHandle[aIndex];
}
//---------------------------------------------------------------------
int Images::characterHandle(int aKind, int aAnimeIndex) const
{
    return mCharacterHandle[aKind][aAnimeIndex];
}
//---------------------------------------------------------------------
int Images::itemHandle(int aIndex) const
{
    return mItemHandle[aIndex];
}
//---------------------------------------------------------------------
int Images::uiHandle(int aIndex) const
{
    return mUIHandle[aIndex];
}
//---------------------------------------------------------------------
int Images::structureHandle(int aKind, int aAnimeIndex) const
{
    return mStructureHandle[aKind][aAnimeIndex];
}

/*
//---------------------------------------------------------------------
int Images::titleBack() const
{
    return mTitleBack;
}
*/
} // namespace pokehito