#include "KYS2UINeigong.h"
#include "Font.h"
#include "PotConv.h"
#include "Save.h"


KYS2UINeigong::KYS2UINeigong()
{
    int row, clo;

    //添加内功的按钮
    for (int i = 0; i < NUM_ITEM_Neigong; i++)
    {
        row = i / 4;
        clo = i % 4;

        auto button_neigong = std::make_shared<KYS2Button>(
            SS_UI_Neigong_First_POS_X + clo * SS_UI_Neigong_STEP_W,
            SS_UI_Neigong_First_POS_Y + row * SS_UI_Neigong_STEP_H,
            SS_UI_Neigong_Name_POS_X,
            SS_UI_Neigong_Name_POS_Y,
            SS_UI_Neigong_ICON_W, SS_UI_Neigong_ICON_H,
            "item", -1, -1, -1);

        button_neigong->setFontSize(SS_UI_Neigong_Name_TEXT_SIZE);
        button_arr.push_back(button_neigong);
        addChild(button_neigong);
    }

    //增加退出按钮
    auto button_cancel = std::make_shared<KYS2Button>(
        SS_UI_Neigong_Cancel_BUTTON_POS_X,
        SS_UI_Neigong_Cancel_BUTTON_POS_Y,
        SS_UI_Neigong_Cancel_BUTTON_W,
        SS_UI_Neigong_Cancel_BUTTON_H);

    addChild(button_cancel);
    /*
    SS_UI_SPEC_DAN_TEXT_SIZE,
        x + SS_UI_SPEC_DAN_REL_X, y + SS_UI_SPEC_DAN_REL_Y,
        SS_UI_SPEC_DAN_RECT_W,
        SS_UI_SPEC_DAN_RECT_H,
    */

    item_neigong_name[0] = "吐纳心法";
    item_neigong_name[1] = "华山心法";
    item_neigong_name[2] = "紫霞心法";
    item_neigong_name[3] = "武当心法";

    item_neigong_name[4] = "含沙射影";
    item_neigong_name[5] = "凌波微步";
    item_neigong_name[6] = "药王神篇";
    item_neigong_name[7] = "梯云纵";

    item_neigong_name[8] = "九阳心法";
    item_neigong_name[9] = "葵花宝典";
    item_neigong_name[10] = "九阴神篇";
    item_neigong_name[11] = "辟邪心法";

    item_neigong_name[12] = "北冥神功";
    item_neigong_name[13] = "乾坤大挪移";
    item_neigong_name[14] = "六脉神篇";
    item_neigong_name[15] = "易筋经";
}

KYS2UINeigong::KYS2UINeigong(int pos_x, int pos_y) : KYS2UINeigong()
{
    setPosition(pos_x, pos_y);
}


KYS2UINeigong::~KYS2UINeigong()
{
}

void KYS2UINeigong::dealEvent(BP_Event& e)
{
    auto role = Save::getInstance()->getKYS2Role(0);
    int* neigong_item1 = &role->lv_tnxf;
    int* now_neigong;
    //int numofsize = sizeof(int);
    int x, y;

    for (int i = 0; i < NUM_ITEM_Neigong; i++)
    {
        lv_neigong_item[i] = *(neigong_item1 + i);
    }

    for (int i = 0; i < NUM_ITEM_Neigong; i++)
    {
        if (lv_neigong_item[i] > -1)
        {
            button_arr[i]->setTexture("item", 
                NEIGONG_FIRST_NUM + i);
            button_arr[i]->setText(item_neigong_name[i]);
        }
        else
        {
            button_arr[i]->setTexture("item", -1);
            button_arr[i]->setText("");
        }

    }

    if (e.type == BP_MOUSEBUTTONUP)
    {
        //选中剑且没有装备则进行装备。
        if (active_child_ >= 0 && active_child_<16)
        {
            if (lv_neigong_item[active_child_] > -1 && lv_neigong_item[active_child_]<5)
            {
                if (role->XXD > 0)
                {
                    if (getChild(active_child_)->state_ == NodePress)
                    {
                        now_neigong = neigong_item1 + active_child_;
                        (*now_neigong)++;
                        lv_neigong_item[active_child_]++;
                        (role->XXD)--;
                        ItemNeigong_Adv(active_child_, *now_neigong);
                    }
                }

            }
        }
        else if (active_child_ == 16)
        {
            setVisible(false);
        }
    }

}

void KYS2UINeigong::ItemNeigong_Adv(int i,int level)
{
    //1,9,11,12,13,15
    //吐纳术，九阳神功，九阴白骨爪，辟邪剑法，北冥神功
    //六脉神剑
    auto role = Save::getInstance()->getKYS2Role(0);
    auto save =  Save::getInstance();
    int frame = 10;
    int delay = 2;

    //播放动画并习得各种武功

    std::pair<int,int> start_pos = { SS_UI_Neigong_SHOW_ABS_X + SS_UI_Neigong_SHOW_POS_X,
        SS_UI_Neigong_SHOW_ABS_Y + SS_UI_Neigong_SHOW_POS_Y };

    std::pair<int, int> final_pos = { SS_UI_Neigong_SHOW_ABS_X + SS_UI_Neigong_SHOW_FINAL_POS_X,
        SS_UI_Neigong_SHOW_ABS_Y + SS_UI_Neigong_SHOW_FINAL_POS_Y };

    showTextAnimation("属性提升", delay, frame,
        start_pos, final_pos, SS_UI_Neigong_SHOW_TEXT_SIZE);

    if (level == 5)
    {
        if (i == 0)
        {
            showTextAnimation("习得吐纳术", delay, frame,
                start_pos, final_pos, SS_UI_Neigong_SHOW_TEXT_SIZE);
            if (role->lv_jinzhong < 1)
            {
                role->lv_jinzhong = 1;
                role->exp_jinzhong = 0;
            }
        }

        if (i == 8)
        {
            showTextAnimation("习得九阳神功", delay, frame,
                start_pos, final_pos, SS_UI_Neigong_SHOW_TEXT_SIZE);
            if (role->lv_jiuyang < 1)
            {
                role->lv_jiuyang = 1;
                role->exp_jiuyang = 0;
            }
        }

        if (i == 10)
        {
            showTextAnimation("习得辟邪剑法", delay, frame,
                start_pos, final_pos, SS_UI_Neigong_SHOW_TEXT_SIZE);
            if (save-> hhh< 1)
            {
                save->hhh = 1;
                save->iii = 0;
            }
        }

        if (i == 11)
        {
            showTextAnimation("习得辟邪剑法", delay, frame,
                start_pos, final_pos, SS_UI_Neigong_SHOW_TEXT_SIZE);
            if (role->lv_pixie<1)
            {
                role->lv_pixie = 1;
                role->exp_pixie = 0;
            }
        }

        if (i == 12)
        {
            showTextAnimation("习得北冥神功", delay, frame,
                start_pos, final_pos, SS_UI_Neigong_SHOW_TEXT_SIZE);
            if (role->lv_beiming < 1)
            {
                role->lv_beiming = 1;
                role->exp_beiming = 0;
            }
        }

        if (i == 14)
        {
            showTextAnimation("习得六脉神剑", delay, frame,
                start_pos, final_pos, SS_UI_Neigong_SHOW_TEXT_SIZE);
            if (role->lv_liumai < 1)
            {
                role->lv_liumai = 1;
                role->exp_liumai = 0;
            }
        }
    }
}

void KYS2UINeigong::onEntrance()
{

}

void KYS2UINeigong::draw()
{

    BP_Color color_blue = {0,0,255,255};
    auto role = Save::getInstance()->getKYS2Role(0);
    TextureManager::getInstance()->renderTexture(
        "title",18, SS_UI_Neigong_RECT_POS_X,
        SS_UI_Neigong_RECT_POS_Y,{255,255,255,255}
    );

    Font::getInstance()->draw(fmt1::format("{}", role->XXD),
        SS_UI_Neigong_XXD_SIZE,
        SS_UI_Neigong_XXD_POS_X, SS_UI_Neigong_XXD_POS_Y,
        {0,0,0,255});
    

    int row, clo;
    for (int i = 0; i < NUM_ITEM_Neigong; i++)
    {
        {
            row = i / 4;
            clo = i % 4;

            if (lv_neigong_item[i] > -1)
            {
                TextureManager::getInstance()->renderTexture(
                    "title", NUM_NEIGONG_LV_FIRST_TITLE+ lv_neigong_item[i],
            SS_UI_Neigong_First_POS_X + clo * SS_UI_Neigong_STEP_W+ 
                    SS_UI_Neigong_LV_ICON_X,
            SS_UI_Neigong_First_POS_Y + row * SS_UI_Neigong_STEP_H+ 
                    SS_UI_Neigong_LV_ICON_Y,
                    { 255,255,255,255 }
                );
            }
        }
    }
}

void KYS2UINeigong::showTextAnimation(std::string text,
    int delay, int total_frame,
    const std::pair<int, int>& start_pos,
    const std::pair<int, int>& final_pos,
    int font_size,
    BP_Color color_text)
{
    int single_loop_frames = total_frame;
    for (int i_frame = 0; i_frame <= single_loop_frames; i_frame++)
    {
        if (exit_)
        {
            break;
        }
        auto drawNumber = [&](void*) -> void
        {
            int x = start_pos.first+(final_pos.first-start_pos.first)* 
                i_frame / single_loop_frames;

            int y = start_pos.second + (final_pos.second - start_pos.second) *
                i_frame / single_loop_frames;

            Font::getInstance()->draw(text, font_size,
                x, y, color_text, 255 - 255 / single_loop_frames * i_frame);
        };
        drawAndPresent(delay, drawNumber);
    }

}
