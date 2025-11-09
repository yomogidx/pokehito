//---------------------------------------------------------------------
// 
//  
// 
//
#include "effect.hpp"
#include <sstream>

namespace pokehito {

//---------------------------------------------------------------------
// 
//  
// 
//
Effect::Effect()
    : mWord()
    , mFrame(0)
    , mAlpha(255)
    , mKind(0)
{

}

//---------------------------------------------------------------------
// 
//  
// 
//
void Effect::update()
{
    //moveZ(+1);
    
    //----- 存在時間更新
    mFrame++;
    if (mFrame >= 60) {
        setDelFlag(true);
    }

    //----- 透過度更新
    mAlpha -= 2;

    //----- 外力更新
    moveX(force().x());
    moveY(force().y());
    moveZ(force().z());

    //----- 
    addForceZ(-0.3);
}

//---------------------------------------------------------------------
// 
//  
// 
//
void Effect::setWord(int aWord)
{
    std::ostringstream oss;
    oss << aWord;
    mWord = oss.str();
}
//---------------------------------------------------------------------
void Effect::setWord(std::string aWord)
{
    mWord = aWord;
}
//---------------------------------------------------------------------
void Effect::setKind(int aKind)
{
    mKind = aKind;
}

//---------------------------------------------------------------------
// 
//  
// 
//
std::string Effect::word() const
{
    return mWord;
}
//---------------------------------------------------------------------
int Effect::image() const
{
    return 0;
}
//---------------------------------------------------------------------
int Effect::alpha() const
{
    return mAlpha;
}
//---------------------------------------------------------------------
int Effect::kind() const
{
    return mKind;
}


} // namespace pokehito