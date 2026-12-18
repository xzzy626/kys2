#pragma once
#include "RunNode.h"

class KYS2UISave : public RunNode
{
public:
    KYS2UISave();
    KYS2UISave(int pos_x, int pos_y);
    void getSaveInfo();

    virtual ~KYS2UISave();

    //void InitMumber();
    void dealEvent(BP_Event& e) override;
    void draw() override;
    void setType(int s) { type = s; }

    bool ifFileExist(int i) { if (i == 1) return ifExist1;
    if (i == 2) return ifExist2;
    if (i == 3) return ifExist3;}

private:
    int type = 0;//0代表保存，1代表讀取。
    //三个存档等级的信息
    int lv1, lv2, lv3;

    //三个存档门派的信息
    std::string menpai1, menpai2, menpai3;

    //三个存档是否存在
    bool ifExist1, ifExist2, ifExist3;
};
