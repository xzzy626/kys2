#pragma once
#include "RunNode.h"
#include <vector>
#include <string>
#include "game_data.h"
#include "KYS2Tip.h"

class KYS2Shop : public RunNode
{
public:
    KYS2Shop();
    KYS2Shop(int x, int y) : KYS2Shop() { setPosition(x,y); }
    virtual ~KYS2Shop() {}

    virtual void draw() override;
    virtual void dealEvent(BP_Event& e) override;
    virtual void onPressedOK() override;
private:
    int shop_id = 0;
    int shop_count = 3;
    int each_type_start_num[NUM_OF_SHOP+1];
    std::shared_ptr <KYS2Tip> tip_box;
public:
    void setHeadID(int id); 
    void buyProcess(int id);
    void buyProcess1(int id, int price);

    //virtual void onEntrance() override;

    DEFAULT_CANCEL_EXIT;
};

