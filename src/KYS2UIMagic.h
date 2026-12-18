#pragma once
#include "RunNode.h"

class KYS2UIMagic : public RunNode
{
public:
    KYS2UIMagic();
    KYS2UIMagic(int pos_x, int pos_y);

    virtual ~KYS2UIMagic();

    //void InitMumber();
    void dealEvent(BP_Event& e) override;
    void draw() override;
    void forceActiveChild() override;
    int checkChildState() override;
    void forceActiveChild(int index) override
    {
        active_child_ = index;
        forceActiveChild();
    }

    void drawMagic(int magic_level[], int magic_icon[], 
        std::string magic_name[]);

};
