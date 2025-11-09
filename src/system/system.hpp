//---------------------------------------------------------------------
// 
//  
// 
//
#pragma once
#include <string>

namespace pokehito {

//---------------------------------------------------------------------
// 
//  
// 
//
class System {
public:
    ///
    static System& ins();
    void load();
    std::string createGameTitle() const;

    /// getter
    int windowSizeX() const;
    int windowSizeY() const;
    int windowDepthColor() const;
    std::string gameTitle() const;
    std::string gameVersion() const;

private:
    /// 
    static const int DefaultWindowSizeX;
    static const int DefaultWindowSizeY;
    static const int DefaultWindowDepthColor;
    static const std::string DefaultGameTitle;
    static const std::string DefaultGameVersion;

    ///
    System();

    /// member
    int mWindowSizeX;
    int mWindowSizeY;
    int mWindowDepthColor;
    std::string mGameTitle;
    std::string mGameVersion;
};

} // namespace qwitch