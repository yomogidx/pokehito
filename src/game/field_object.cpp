//---------------------------------------------------------------------
// 
//  
// 
//
#include "field_object.hpp"
#include <stdio.h>

namespace pokehito {

//---------------------------------------------------------------------
// 
//  
// 
//
FieldObject::FieldObject()
    : mId()
    , mPos()
    , mSize()
    , mForce()
    , mMoveFlag(false)
    , mDelFlag(false)
    , mPlayerFlag(false)
    , mRotateFlag(false)
    , mAngle(0)
    , mExtRate(1)
    , mImageSizeX(0)
    , mImageSizeY(0)
    , mFollowFlag(false)
{
    static int idIndex = 0;
    mId = idIndex++;
}

//---------------------------------------------------------------------
// 
//  
// 
//
bool FieldObject::isCollision(const FieldObject& aObject) const
{
    int x11 = (int)mPos.x();
    int y11 = (int)mPos.y();
    int z11 = (int)mPos.z();
    int x12 = x11 + (int)mSize.x() - 1;
    int y12 = y11 + (int)mSize.y() - 1;
    int z12 = z11 + (int)mSize.z() - 1;
    int x21 = (int)aObject.pos().x();
    int y21 = (int)aObject.pos().y();
    int z21 = (int)aObject.pos().z();
    int x22 = x21 + (int)aObject.size().x() - 1;
    int y22 = y21 + (int)aObject.size().y() - 1;
    int z22 = z21 + (int)aObject.size().z() - 1;
    return x12 >= x21 && x11 <= x22 && y12 >= y21 && y11 <= y22 && z12 >= z21 && z11 <= z22;
}

//---------------------------------------------------------------------
// 
//  
// 
//
void FieldObject::move(const Vector3d& aPos)
{
    mPos += aPos;
}
//---------------------------------------------------------------------
void FieldObject::moveX(double aX)
{
    mPos.moveX(aX);
}
//---------------------------------------------------------------------
void FieldObject::moveY(double aY)
{
    mPos.moveY(aY);
}
//---------------------------------------------------------------------
void FieldObject::moveZ(double aZ)
{
    mPos.moveZ(aZ);
}

//---------------------------------------------------------------------
// 
//  
// 
//
void FieldObject::addForce(const Vector3d& aForce)
{
    mForce += aForce;
}
//---------------------------------------------------------------------
void FieldObject::addForceX(double aX)
{
    mForce.move(aX, 0, 0);
}
//---------------------------------------------------------------------
void FieldObject::addForceY(double aY)
{
    mForce.move(0, aY, 0);
}
//---------------------------------------------------------------------
void FieldObject::addForceZ(double aZ)
{
    mForce.move(0, 0, aZ);
}

//---------------------------------------------------------------------
// 
//  
// 
//
double FieldObject::convertWindowPosX() const
{
    double posX = 0;
    posX += mPos.x();
    posX -= mPos.y();
    posX -= mSize.x();
    return posX;
}
//---------------------------------------------------------------------
double FieldObject::convertWindowPosY() const
{
    double posY = 0;
    posY += mPos.x() / 2;
    posY += mPos.y() / 2;
    posY -= mPos.z();
    posY -= mSize.z();
    return posY;
}

//---------------------------------------------------------------------
// 
//  
// 
//
void FieldObject::rotate()
{
    static float PI = 3.1415926535897932384626433832795f;
    if (mAngle <= PI) {
        mAngle += 0.1;
    }
}

//---------------------------------------------------------------------
// 
//  
// 
//
void FieldObject::setPos(const Vector3d& aPos)
{
    mPos = aPos;
}
//---------------------------------------------------------------------
void FieldObject::setPosX(double aX)
{
    mPos.setX(aX);
}
//---------------------------------------------------------------------
void FieldObject::setPosY(double aY)
{
    mPos.setY(aY);
}
//---------------------------------------------------------------------
void FieldObject::setPosZ(double aZ)
{
    mPos.setZ(aZ);
}
//---------------------------------------------------------------------
void FieldObject::setSize(const Vector3d& aSize)
{
    mSize = aSize;
}
//---------------------------------------------------------------------
void FieldObject::setForce(const Vector3d& aForce)
{
    mForce = aForce;
}
//---------------------------------------------------------------------
void FieldObject::setForceX(double aX)
{
    mForce.setX(aX);
}
//---------------------------------------------------------------------
void FieldObject::setForceY(double aY)
{
    mForce.setY(aY);
}
//---------------------------------------------------------------------
void FieldObject::setForceZ(double aZ)
{
    mForce.setZ(aZ);
}
//---------------------------------------------------------------------
void FieldObject::setMoveFlag(bool aFlag)
{
    mMoveFlag = aFlag;
}
//---------------------------------------------------------------------
void FieldObject::setDelFlag(bool aFlag)
{
    mDelFlag = aFlag;
}
//---------------------------------------------------------------------
void FieldObject::setPlayerFlag(bool aFlag)
{
    mPlayerFlag = aFlag;
}
//---------------------------------------------------------------------
void FieldObject::setRotateFlag(bool aFlag)
{
    mRotateFlag = aFlag;
}
//---------------------------------------------------------------------
void FieldObject::setAngle(double aAngle)
{
    mAngle = aAngle;
}
//---------------------------------------------------------------------
void FieldObject::setExtRate(double aExtRate)
{
    mExtRate = aExtRate;
}
//---------------------------------------------------------------------
void FieldObject::setImageSizeX(int aX)
{
    mImageSizeX = aX;
}
//---------------------------------------------------------------------
void FieldObject::setImageSizeY(int aY)
{
    mImageSizeY = aY;
}
//---------------------------------------------------------------------
void FieldObject::setFollowFlag(bool aFlag)
{
    mFollowFlag = aFlag;
}

//---------------------------------------------------------------------
// 
//  
// 
//
int FieldObject::id() const
{
    return mId;
}
//---------------------------------------------------------------------
const Vector3d& FieldObject::pos() const
{
    return mPos;
}
//---------------------------------------------------------------------
const Vector3d& FieldObject::size() const
{
    return mSize;
}
//---------------------------------------------------------------------
const Vector3d& FieldObject::force() const
{
    return mForce;
}
//---------------------------------------------------------------------
bool FieldObject::moveFlag() const
{
    return mMoveFlag;
}
//---------------------------------------------------------------------
bool FieldObject::delFlag() const
{
    return mDelFlag;
}
//---------------------------------------------------------------------
bool FieldObject::playerFlag() const
{
    return mPlayerFlag;
}
//---------------------------------------------------------------------
bool FieldObject::rotateFlag() const
{
    return mRotateFlag;
}
//---------------------------------------------------------------------
double FieldObject::angle() const
{
    return mAngle;
}
//---------------------------------------------------------------------
double FieldObject::extRate() const
{
    return mExtRate;
}
//---------------------------------------------------------------------
int FieldObject::imageSizeX() const
{
    return mImageSizeX;
}
//---------------------------------------------------------------------
int FieldObject::imageSizeY() const
{
    return mImageSizeY;
}
//---------------------------------------------------------------------
bool FieldObject::followFlag() const
{
    return mFollowFlag;
}

} // namespace qwitch