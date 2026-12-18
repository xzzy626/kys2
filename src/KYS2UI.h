#pragma once
#include "RunNode.h"
#include "Types.h"
#include "KYS2UIRoleProp.h"
#include "KYS2UIMagic.h"
#include "KYS2UICancel.h"
#include "KYS2UISave.h"
#include "KYS2UI_ITEM.h"
#include "KYS2UINeigong.h"

class KYS2UI : public RunNode
{
public:
    KYS2UI();
    KYS2UI(int pos_x,int pos_y);
    ~KYS2UI();
    
private:
    int current_head_ = 0;
    //int current_button_ = 0;

public:
    virtual void onEntrance() override {};
    virtual void draw() override;
    virtual void dealEvent(BP_Event& e) override;

    virtual void onPressedOK() override {};

private:
    std::shared_ptr<KYS2UIRoleProp> property_ui;
    std::shared_ptr<KYS2UIMagic> magic_ui;
    std::shared_ptr<KYS2UI_Item> item_ui;
    std::shared_ptr<KYS2UINeigong> neigong_ui;
    std::shared_ptr<KYS2UISave> save_ui;
    std::shared_ptr<KYS2UICancel> cancel_ui;
};

