#pragma once
#include "RunNode.h"
#include "game_data.h"

class KYS2UIPlot : public RunNode
{
public:
    KYS2UIPlot();
    KYS2UIPlot(int pos_x, int pos_y);

    virtual ~KYS2UIPlot();

    //void InitMumber();
    void onEntrance() override;
    void dealEvent(BP_Event& e) override;
    void draw() override;

private:
    int no_plot_item[NUM_ITEM_PLOT];
    std::string item_plot_name[NUM_ITEM_PLOT];
};


