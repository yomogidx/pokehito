//---------------------------------------------------------------------
// 
//  
// 
//
#include "structure.hpp"
#include "assets/images.hpp"

namespace pokehito {

//---------------------------------------------------------------------
// 
//  
// 
//
Structure::Structure()
{

}

//---------------------------------------------------------------------
// 
//  
// 
//
void Structure::update()
{

}

//---------------------------------------------------------------------
// 
//  
// 
//
void Structure::setKind(int aKind)
{
    mKind = aKind;
}

//---------------------------------------------------------------------
// 
//  
// 
//
int Structure::image() const
{
    return Images::ins().structureHandle(mKind, 0);
}

} // namespace pokehito