//---------------------------------------------------------------------
// 
//  
// 
//
#pragma once
#include "DxLib.h"
#include "system/fps_manager.hpp"
#include "game/game_render.hpp"

namespace pokehito {

//---------------------------------------------------------------------
// 
//  
// 
//
class SystemManager {
public:
    SystemManager();
    int run();            // ゲームを実行します。
private:
    int initialize();     // ゲーム情報を初期化します。
    int update();         // ゲーム情報を更新します。
    int render();         // ゲーム情報を更新します。

    FpsManager mFpsManager;
    GameRender mGameRender;
    Game mGame;
};

} // namespace qwitch