#pragma once
#include "RunNode.h"
#include "game_data.h"
#include "KYS2Button.h"
#include "KYS2TextBox.h"

class KYS2UIEquip : public RunNode
{
public:
    KYS2UIEquip();
    KYS2UIEquip(int pos_x, int pos_y);

    virtual ~KYS2UIEquip();

    //void InitMumber();
    void onEntrance() override;
    void dealEvent(BP_Event& e) override;
    void draw() override;

private:
    int no_equip_item[NUM_ITEM_ATTACK+NUM_ITEM_DEFEND];
    std::string item_equip_name[NUM_ITEM_ATTACK + NUM_ITEM_DEFEND];
    std::vector <std::shared_ptr<KYS2Button>> button_arr;
    std::shared_ptr <KYS2TextBox> kys2_textbox;
};



