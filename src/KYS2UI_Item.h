#pragma once
#include "RunNode.h"
#include "KYS2UIDan.h"
#include "KYS2UIEquip.h"
#include "KYS2UIPlot.h"

class KYS2UI_Item : public RunNode
{
public:
    KYS2UI_Item();
    KYS2UI_Item(int pos_x, int pos_y);

    virtual ~KYS2UI_Item();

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

private:
    std::shared_ptr <KYS2UIEquip> equip_ui;
    std::shared_ptr <KYS2UIDan> dan_ui;
    std::shared_ptr <KYS2UIPlot> plot_ui;

};

