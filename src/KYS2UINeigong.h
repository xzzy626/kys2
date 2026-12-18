#pragma once
#include "RunNode.h"
#include "game_data.h"
#include "KYS2Button.h"
//#include "KYS2TextBox.h"

class KYS2UINeigong : public RunNode
{
public:
    KYS2UINeigong();
    KYS2UINeigong(int pos_x, int pos_y);

    virtual ~KYS2UINeigong();

    //void InitMumber();
    void ItemNeigong_Adv(int i,int level);

    void onEntrance() override;
    void dealEvent(BP_Event& e) override;
    void draw() override;

    void showTextAnimation(std::string text,
        int delay, int total_frame,
        const std::pair<int, int>& start,
        const std::pair<int, int> & final,
        int font_size = 20,
        BP_Color color_text={255,0,0,255});

private:
    int lv_neigong_item[NUM_ITEM_Neigong];
    std::string item_neigong_name[NUM_ITEM_Neigong];
    std::vector <std::shared_ptr<KYS2Button>> button_arr;
    //std::shared_ptr <KYS2TextBox> kys2_textbox;
};




