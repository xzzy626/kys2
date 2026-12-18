#pragma once
#include "RunNode.h"

class KYS2UICancel : public RunNode
{
public:
    KYS2UICancel();
    KYS2UICancel(int pos_x, int pos_y);

    virtual ~KYS2UICancel();

    //void InitMumber();
    void dealEvent(BP_Event& e) override;
    void draw() override;

};

