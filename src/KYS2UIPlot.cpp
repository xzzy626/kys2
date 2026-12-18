#include "KYS2UIPlot.h"
#include "Font.h"
#include "PotConv.h"
#include "KYS2Button.h"
#include "Save.h"


KYS2UIPlot::KYS2UIPlot()
{
    item_plot_name[0] = "金盆洗手帖";
    item_plot_name[1] = "笑傲江湖谱";
    item_plot_name[2] = "赏善罚恶令";
    item_plot_name[3] = "五岳令牌";

    item_plot_name[4] = "瑶琴";
    item_plot_name[5] = "打狗棒";
    item_plot_name[6] = "关外白酒";
    item_plot_name[7] = "犀角杯";

    item_plot_name[8] = "葡萄酒";
    item_plot_name[9] = "夜光杯";
    item_plot_name[10] = "黑木令";
    item_plot_name[11] = "聚贤庄请帖";

    item_plot_name[12] = "擂鼓山请帖";
    item_plot_name[13] = "华山论剑帖";
}

KYS2UIPlot::KYS2UIPlot(int pos_x, int pos_y) : KYS2UIPlot()
{
    setPosition(pos_x, pos_y);
}


KYS2UIPlot::~KYS2UIPlot()
{
}

void KYS2UIPlot::dealEvent(BP_Event& e)
{
    auto role = Save::getInstance()->getKYS2Role(0);
    int* plot_item1 = &role->no_jpxst;
    //int numofsize = sizeof(int);
    for (int i = 0; i < NUM_ITEM_PLOT; i++)
    {
        no_plot_item[i] = *(plot_item1+ i);
    }
}

void KYS2UIPlot::onEntrance()
{

}

void KYS2UIPlot::draw()
{
    TextureManager::getInstance()->renderTexture("title",
        15, SS_UI_ITEM_RECT_POS_X, SS_UI_ITEM_RECT_POS_Y);
    
    int row, clo;
    for (int i = 0; i < NUM_ITEM_PLOT; i++)
    {
        if (no_plot_item[i] > 0)
        {
            row = i / 4;
            clo = i % 4;
            TextureManager::getInstance()->renderTexture("item",
                24+i,
                SS_UI_ITEM_FIRST_POS_X + clo * SS_UI_ITEM_BUTTON_STEP_W,
                SS_UI_ITEM_FIRST_POS_Y + row * SS_UI_ITEM_BUTTON_STEP_H
            );

            Font::getInstance()->draw(item_plot_name[i],
                SS_UI_ITEM_NAME_TEXT_SIZE,
                SS_UI_ITEM_FIRST_POS_X+ clo* SS_UI_ITEM_BUTTON_STEP_W +SS_UI_ITEM_NAME_POS_X,
                SS_UI_ITEM_FIRST_POS_Y+ row* SS_UI_ITEM_BUTTON_STEP_H +SS_UI_ITEM_NAME_POS_Y,
                {0,0,0,255});
        }
    }
}


