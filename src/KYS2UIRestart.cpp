#include "KYS2UIRestart.h"
#include "Engine.h"
#include "Font.h"
#include "PotConv.h"
#include <iostream>
#include <string>
#include "Save.h"
#include "KYS2Button.h"
#include "game_data.h"

/*
KYS2UIRestart(std::string c, int text_x, int text_y,
    int text_w, int text_h,
    int name_x, int name_y, int head_x, int head_y, int icon_x, int icon_y,
    int h = 0, int type = 0, int size = 19, int name_size = 19,
    int head_w = 83, int head_h = 99);
*/


KYS2UIRestart::KYS2UIRestart()
{
    full_window_ = 1;
    //setHeadID(0);
    //setPosition(x, y); 
    setBasicPosition(UI_RESTART_BASIC_POS_X, UI_RESTART_BASIC_POS_Y);
    setTextPosition(UI_RESTART_TEXT1_POS_X, UI_RESTART_TEXT1_POS_Y,
        UI_RESTART_TEXT2_POS_X, UI_RESTART_TEXT2_POS_Y,
        UI_RESTART_TEXT3_POS_X, UI_RESTART_TEXT3_POS_Y,
        UI_RESTART_TEXT4_POS_X, UI_RESTART_TEXT4_POS_Y);

    setPicPosition(UI_RESTART_ROLE_POS_X, UI_RESTART_ROLE_POS_Y);
    setPicID(UI_RESTART_ROLE_ID);
    setTextID(UI_RESTART_TEXT1_ID, UI_RESTART_TEXT2_ID, 
        UI_RESTART_TEXT3_ID, UI_RESTART_TEXT4_ID);
    setButtonID(UI_RESTART_BUTTON_NORAML_ID, UI_RESTART_BUTTON_PASS_ID, 
        UI_RESTART_BUTTON_PRESS_ID);

    setButtonPosition(UI_RESTART_BUTTON_POS_X, UI_RESTART_BUTTON_POS_Y);
    setButtonSize(UI_RESTART_BUTTON_W, UI_RESTART_BUTTON_H);

    button = std::make_shared<KYS2Button>(basic_x+button_x,basic_y+button_y,
        button_w,button_h,button_normal_id,button_pass_id,button_press_id);
    addChild(button);
    button->setDealEvent(false);
    button->setAlpha(0);
}

void KYS2UIRestart::dealEvent(BP_Event& e)
{
    if (prepared != 1)
    {
        prepared = 1;
        int delay = 5;
        int total_frame = 10;
      
        for (int i = 0; i < total_frame; i++)
        {
            auto showtext1 = [&](void*)->void
                {
                    alpha1 = 255 * i / (total_frame - 1);
                };

            drawAndPresent(delay,showtext1);
        }

        for (int i = 0; i < total_frame; i++)
        {
            auto showtext2 = [&](void*)->void
                {
                    alpha2 = 255 * i / (total_frame - 1);
                };

            drawAndPresent(delay, showtext2);
        }

        for (int i = 0; i < total_frame; i++)
        {
            auto showtext3 = [&](void*)->void
                {
                    alpha3 = 255 * i / (total_frame - 1);
                };

            drawAndPresent(delay, showtext3);
        }

        for (int i = 0; i < total_frame; i++)
        {
            auto showtext4 = [&](void*)->void
                {
                    alpha4 = 255 * i / (total_frame - 1);
                };

            drawAndPresent(delay, showtext4);
        }

        for (int i = 0; i < total_frame; i++)
        {
            auto showtext5 = [&](void*)->void
                {
                    alpha_button = 255 * i / (total_frame - 1);
                    button->setAlpha(alpha_button);
                };

            drawAndPresent(delay, showtext5);
        }

        button->setDealEvent(true);
    }

    if (e.type == BP_MOUSEBUTTONUP)
    {
        if (active_child_ >= 0)
        {
            if (getChild(active_child_)->state_ == NodePress)
            {
                //退回到第一个run的地方
                exitAll(1);
            }
        }
    }
}


void KYS2UIRestart::draw()
{
    BP_Color white = { 255,255,255,255 };
    BP_Color black = { 0,0,0,255 };

    TextureManager::getInstance()->renderTexture("title", BLACK_BG_ID,
        0, 0, white, 255);

    TextureManager::getInstance()->renderTexture("title", pic_id,
        basic_x+pic_x, basic_y + pic_y, white, 255);

    TextureManager::getInstance()->renderTexture("title",text1_id,
        basic_x+text1_x,basic_y+text1_y,white,alpha1);

    TextureManager::getInstance()->renderTexture("title", text2_id,
        basic_x + text2_x, basic_y+text2_y, white, alpha2);

    TextureManager::getInstance()->renderTexture("title", text3_id,
        basic_x + text3_x, basic_y+text3_y, white, alpha3);

    TextureManager::getInstance()->renderTexture("title", text4_id,
        basic_x + text4_x, basic_y+text4_y, white, alpha4);


}

