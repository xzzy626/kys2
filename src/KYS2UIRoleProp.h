#pragma once
#include "RunNode.h"

class KYS2UIRoleProp : public RunNode
{
public:
    KYS2UIRoleProp();
    KYS2UIRoleProp(int pos_x,int pos_y);

    virtual ~KYS2UIRoleProp();

    //void InitMumber();
    void dealEvent(BP_Event& e) override;
    void draw() override;
};



