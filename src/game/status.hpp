//---------------------------------------------------------------------
// 
//  
// 
//
#pragma once

namespace pokehito {

//---------------------------------------------------------------------
// 
//  
// 
//
class Status {
public:
    /// コンストラクタ
    Status();

    /// setter
    void setLevel(int aLevel);
    void setExp(int aExp);
    void setHp(int aHp);
    void setHpMax(int aHpMax);

    /// getter
    int level() const;
    int exp() const;
    int hp() const;
    int hpMax() const;
    double hpRate() const;

private:
    /// レベル
    int mLevel;
    /// 経験値
    int mExp;
    /// 現在HP
    int mHp;
    /// 最大HP
    int mHpMax;
};

} // namespace pokehito