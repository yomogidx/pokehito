//---------------------------------------------------------------------
// 
//  
// 
//
#include "system_manager.hpp"
#include "DxLib.h"
#include "system/input.hpp"
//#include "assets/AssetsManager.hpp"
#include "system/System.hpp"
#include "assets/assets_manager.hpp"
#include "assets/images.hpp"

namespace pokehito {

//---------------------------------------------------------------------
// 
//  
// 
//
SystemManager::SystemManager()
    : mFpsManager()
    , mGame()
    , mGameRender()
{

}

//---------------------------------------------------------------------
// 
//  
// 
//
int SystemManager::run()
{
    //----- 初期処理
    if (initialize() != 0) {
        return -1;
    }
    mGame.initialize();

    //----- 更新処理
    while (1) {
        if (DxLib::ProcessMessage() != 0) { return -1; }
        if (DxLib::ClearDrawScreen() != 0) { return -1; }
        if (update() != 0) { return -1; }
    }

    //----- 終了処理
    return 0;
}

//---------------------------------------------------------------------
// 
//  
// 
//
int SystemManager::initialize()
{
    //----- システム初期化
    System::ins().load();
    if (DxLib::SetGraphMode(
        System::ins().windowSizeX(),
        System::ins().windowSizeY(),
        System::ins().windowDepthColor()) ||
        DxLib::SetWindowSizeChangeEnableFlag(TRUE) ||
        //DxLib::SetWindowSizeExtendRate(0.3) ||
        DxLib::ChangeWindowMode(TRUE) ||
        DxLib::SetWindowText(
            System::ins().createGameTitle().c_str()) ||
        DxLib::SetOutApplicationLogValidFlag(FALSE) ||
        DxLib::DxLib_Init() ||
        DxLib::SetDrawScreen(DX_SCREEN_BACK) ||
        DxLib::SetAlwaysRunFlag(TRUE)) {
        return -1;
    }

    //----- アセット読み込み
    AssetsManager::ins().load();

    //----- デバッグ処理

    return 0;
}

//---------------------------------------------------------------------
// 
//  
// 
//
int SystemManager::update()
{
    //----- FPS調整
    mFpsManager.wait();
    mFpsManager.update();

    //----- 更新処理
    Input::ins().update();
    mGame.update();

    //----- 描画処理
    render();
    //DxLib::DrawFormatString(0, 0, GetColor(255, 0, 0), "FPS【%lf】", mFpsManager.fps());
    DxLib::ScreenFlip();
    return 0;
}

//---------------------------------------------------------------------
// 
//  
// 
//
int SystemManager::render()
{
    mGameRender.render(mGame);
    return 0;
}
} // namespace qwitch