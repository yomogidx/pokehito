//---------------------------------------------------------------------
// 
//  
// 
//
#pragma once
#include "game/block.hpp"
#include "game/camera.hpp"
#include "game/field_object.hpp"
#include <vector>

namespace pokehito {

//---------------------------------------------------------------------
// 
//  
// 
//
class Terrain {
public:
    /// コンストラクタ
    Terrain();

    /// 更新処理
    void update();

    /// 地形データの読込み
    void load(int aTerrainIndex);

    /// ブロック生成
    void createBlock(int aX, int aY, int aZ, int aKind);

    /// 当たり判定
    bool isCollision(const FieldObject& aObject) const;

    /// 描画ブロックの数取得
    int blockNum() const;

    /// 種類変更
    void changeKind(int aX, int aY, int aZ, int aKind);

    /// 要素削除
    void deleteBlock(int aX, int aY, int aZ);

    /// getter
    const Block& block(int aIndex) const;
    int sizeX() const;
    int sizeY() const;

private:
    /// member
    int mSizeX;
    int mSizeY;
    int mSizeZ;
    std::vector<int> mCollision;

    /// カメラ位置周辺のブロック
    std::vector<Block> mBlocks;
};

} // namespace pokehito