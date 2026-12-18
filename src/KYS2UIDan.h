#pragma once
#include "RunNode.h"
#include "game_data.h"
#include "KYS2Button.h"
#include "KYS2TextBox.h"

class KYS2UIDan : public RunNode
{
public:
    KYS2UIDan();
    KYS2UIDan(int pos_x, int pos_y);

    virtual ~KYS2UIDan();

    //void InitMumber();
    void ItemDan_Adv(int i);

    void onEntrance() override;
    void dealEvent(BP_Event& e) override;
    void draw() override;

private:
    int no_dan_item[NUM_ITEM_DAN];
    std::string item_dan_name[NUM_ITEM_DAN];
    std::vector <std::shared_ptr<KYS2Button>> button_arr;
    std::shared_ptr <KYS2TextBox> kys2_textbox;
};



