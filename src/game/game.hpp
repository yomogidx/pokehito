//---------------------------------------------------------------------
// 
//  
// 
//
#pragma once
#include "game/terrain.hpp"
#include "game/camera.hpp"
#include "game/character.hpp"
#include "game/item.hpp"
#include "game/effect.hpp"
#include "game/structure.hpp"

namespace pokehito {
//---------------------------------------------------------------------
// 
//  
// 
//
class Game {
public:
    Game();
    // 初期化処理
    void initialize();

    // 更新処理
    void update();
    
    // 数取得
    int countCharacter() const;
    int countItem() const;
    int countEffect() const;
    int countStructure() const;

    // エフェクトの作成
    void createEffect(int aKind, int aDamage, int aX, int aY, int aZ);

    /// getter
    const Camera& camera() const;
    const Terrain& terrain() const;
    const Character& character(int aIndex) const;
    const Item& item(int aIndex) const;
    const Character& player() const;
    const Effect& effect(int aIndex) const;
    const Structure& structure(int aIndex) const;

private:
    // 更新
    void updateCharacter();
    void updateCharacter(int aIndex);
    void updateItem();
    void updateEffect();
    void updateStructure();
    void updateStructure(int aIndex);

    // プレイヤーの移動
    void moveObject(FieldObject& aObject, int aX, int aY, int aZ);

    // 衝突判定
    // 1xxx:地形
    // 2xxx:キャラ
    // 3xxx:アイテム
    int isCollision(const FieldObject& aObject) const;

    // 衝突処理
    void collisionProcess(FieldObject& aObject, int aX, int aY, int aZ);

    /// member
    /// カメラ
    Camera mCamera;
    /// フィールド上のブロック
    Terrain mTerrain;
    /// キャラクター
    std::vector<Character> mCharacters;
    /// アイテム
    std::vector<Item> mItem;
    /// エフェクト
    std::vector<Effect> mEffects;
    /// 構造物
    std::vector<Structure> mStructures;
};

} // namespace pokehito