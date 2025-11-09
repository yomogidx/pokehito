//---------------------------------------------------------------------
// 
//  
// 
//
#include "terrain.hpp"

namespace pokehito {

//---------------------------------------------------------------------
// 
//  
// 
//
Terrain::Terrain()
    : mBlocks()
    , mSizeX(0)
    , mSizeY(0)
    , mSizeZ(0)
{

}

//---------------------------------------------------------------------
// 
//  
// 
//
void Terrain::update()
{

}

//---------------------------------------------------------------------
// 
//  
// 
//
void Terrain::load(int aTerrainIndex)
{
    //----- 既存ブロックの消去
    mBlocks.clear();

    //----- マップサイズ
    mSizeX = 16;
    mSizeY = 20;
    mSizeZ = 10;
    mCollision.resize(mSizeX * mSizeY * mSizeZ);

    //----- ブロック生成
    int z = 0;
    for (int y = 0; y < mSizeY; y++) {
        for (int x = 0; x < mSizeX; x++) {
            createBlock(x, y, z, 0);
        }
    }
    /*
    for (int y = 0; y < 10; y++) {
        changeKind(6, y, 0, 2);
        changeKind(7, y, 0, 2);
        changeKind(8, y, 0, 2);
    }
    for (int x = 6; x < 15; x++) {
        changeKind(x, 10, 0, 2);
        changeKind(x, 11, 0, 2);
        changeKind(x, 12, 0, 2);
    }
    for (int y = 12; y < 20; y++) {
        changeKind(12, y, 0, 2);
        changeKind(13, y, 0, 2);
        changeKind(14, y, 0, 2);
    }
    */
    /*
    createBlock(5, 0, 1, 18);
    createBlock(5, 1, 1, 18);
    createBlock(5, 2, 1, 18);
    createBlock(5, 3, 1, 18);
    createBlock(5, 4, 1, 18);
    createBlock(5, 5, 1, 18);
    createBlock(5, 6, 1, 18);
    createBlock(5, 7, 1, 18);
    createBlock(5, 8, 1, 18);
    createBlock(5, 9, 1, 18);
    createBlock(5, 10, 1, 18);
    createBlock(5, 11, 1, 18);
    createBlock(5, 12, 1, 18);

    createBlock(5, 13, 1, 14);
    createBlock(6, 13, 1, 19);
    createBlock(7, 13, 1, 19);
    createBlock(8, 13, 1, 19);
    createBlock(9, 13, 1, 19);
    createBlock(10, 13, 1, 19);
    createBlock(11, 13, 1, 16);


    createBlock(11, 14, 1, 18);
    createBlock(11, 15, 1, 18);
    createBlock(11, 16, 1, 18);
    createBlock(11, 17, 1, 18);
    createBlock(11, 18, 1, 18);
    createBlock(11, 19, 1, 18);
    */
    // みぎがわ
    /*
    createBlock(9, 0, 1, 18);
    createBlock(9, 1, 1, 18);
    createBlock(9, 2, 1, 18);
    createBlock(9, 3, 1, 18);
    createBlock(9, 4, 1, 18);
    createBlock(9, 5, 1, 18);
    createBlock(9, 6, 1, 18);
    createBlock(9, 7, 1, 18);
    createBlock(9, 8, 1, 18);
    createBlock(9, 9, 1, 14);
    createBlock(10, 9, 1, 19);
    createBlock(11, 9, 1, 19);
    createBlock(12, 9, 1, 19);
    createBlock(13, 9, 1, 19);
    createBlock(14, 9, 1, 19);
    createBlock(15, 9, 1, 13);
    */
    /*
    createBlock(15, 9, 1, 16);
    createBlock(15, 10, 1, 18);
    createBlock(15, 11, 1, 18);
    createBlock(15, 12, 1, 18);
    createBlock(15, 13, 1, 18);
    createBlock(15, 14, 1, 18);
    createBlock(15, 15, 1, 18);
    createBlock(15, 16, 1, 18);
    createBlock(15, 17, 1, 18);
    createBlock(15, 18, 1, 18);
    createBlock(15, 19, 1, 18);
    */
    /*
    createBlock(1, 5, 1, 1);
    createBlock(1, 5, 2, 1);
    createBlock(1, 5, 3, 1);
    createBlock(7, 7, 1, 1);
    createBlock(7, 7, 2, 1);
    createBlock(9, 7, 1, 1);
    createBlock(9, 7, 2, 1);
    createBlock(8, 7, 2, 1);
    */
}

//---------------------------------------------------------------------
// 
//  
// 
//
void Terrain::createBlock(int aX, int aY, int aZ, int aKind)
{
    Block block;
    int posX = aX * Block::PIXEL_SIZE;
    int posY = aY * Block::PIXEL_SIZE;
    int posZ = aZ * Block::PIXEL_SIZE;
    int sizeX = Block::PIXEL_SIZE;
    int sizeY = Block::PIXEL_SIZE;
    int sizeZ = Block::PIXEL_SIZE;
    block.setPos(Vector3d(posX, posY, posZ));
    block.setSize(Vector3d(sizeX, sizeY, sizeZ));
    block.setKind(aKind);
    mBlocks.push_back(block);
    // 当たり判定
    int index = aX + aY * mSizeX + aZ * (mSizeX * mSizeY);
    mCollision[index] = 1;
}

//---------------------------------------------------------------------
// 
//  
// 
//
bool Terrain::isCollision(const FieldObject& aObject) const
{
    //----- 
    int posX = (int)aObject.pos().x();
    int posY = (int)aObject.pos().y();
    int posZ = (int)aObject.pos().z();
    int sizeX = (int)aObject.size().x();
    int sizeY = (int)aObject.size().y();
    int sizeZ = (int)aObject.size().z();

    //----- 範囲外の対応

    if (posX < 0) { return true; }
    if (posY < 0) { return true; }
    if (posZ < 0) { return true; }

    if (posX + sizeX - 1 >= mSizeX * Block::PIXEL_SIZE) { return true; }
    if (posY + sizeY - 1 >= mSizeY * Block::PIXEL_SIZE) { return true; }
    if (posZ + sizeZ - 1 >= mSizeZ * Block::PIXEL_SIZE) { return true; }

    //----- 探索範囲
    int rangeXmin = posX / Block::PIXEL_SIZE;
    int rangeYmin = posY / Block::PIXEL_SIZE;
    int rangeZmin = posZ / Block::PIXEL_SIZE;
    int rangeXmax = (posX + sizeX - 1) / Block::PIXEL_SIZE;
    int rangeYmax = (posY + sizeY - 1) / Block::PIXEL_SIZE;
    int rangeZmax = (posZ + sizeZ - 1) / Block::PIXEL_SIZE;

    rangeXmin = (rangeXmin < 0) ? 0 : rangeXmin;
    rangeYmin = (rangeYmin < 0) ? 0 : rangeYmin;
    rangeZmin = (rangeZmin < 0) ? 0 : rangeZmin;
    rangeXmax = (rangeXmax >= mSizeX) ? (int)(mSizeX - 1) : rangeXmax;
    rangeYmax = (rangeYmax >= mSizeY) ? (int)(mSizeY - 1) : rangeYmax;
    rangeZmax = (rangeZmax >= mSizeZ) ? (int)(mSizeZ - 1) : rangeZmax;

    //----- 判定
    for (int z = rangeZmin; z <= rangeZmax; z++) {
        for (int y = rangeYmin; y <= rangeYmax; y++) {
            for (int x = rangeXmin; x <= rangeXmax; x++) {
                int index = x + y * mSizeX + z * (mSizeX * mSizeY);
                if (mCollision[index]) {
                    return true;
                }
            }
        }
    }

    return false;
}

//---------------------------------------------------------------------
// 
//  
// 
//
int Terrain::blockNum() const
{
    return (int)mBlocks.size();
}

//---------------------------------------------------------------------
// 
//  
// 
//
void Terrain::changeKind(int aX, int aY, int aZ, int aKind)
{
    int index = 0;
    int n = blockNum();
    for (int i = 0; i < n; i++) {
        if (mBlocks[i].pos().x() != aX * 32) continue;
        if (mBlocks[i].pos().y() != aY * 32) continue;
        if (mBlocks[i].pos().z() != aZ * 32) continue;
        index = i;
        break;
    }
    mBlocks[index].setKind(aKind);
}

//---------------------------------------------------------------------
// 
//  
// 
//
void Terrain::deleteBlock(int aX, int aY, int aZ)
{
    int index = 0;
    int n = blockNum();
    for (int i = 0; i < n; i++) {
        if (mBlocks[i].pos().x() != aX * 32) continue;
        if (mBlocks[i].pos().y() != aY * 32) continue;
        if (mBlocks[i].pos().z() != aZ * 32) continue;
        index = i;
        break;
    }
    mBlocks.erase(mBlocks.begin() + index);
    int index2 = aX + aY * mSizeX + aZ * (mSizeX * mSizeY);
    mCollision[index2] = 0;
}

//---------------------------------------------------------------------
// 
//  
// 
//
const Block& Terrain::block(int aIndex) const
{
    return mBlocks[aIndex];
}
//---------------------------------------------------------------------
int Terrain::sizeX() const
{
    return mSizeX;
}
//---------------------------------------------------------------------
int Terrain::sizeY() const
{
    return mSizeY;
}


} // namespace pokehito