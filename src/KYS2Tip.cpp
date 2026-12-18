#include "KYS2Tip.h"
#include "Engine.h"
#include "Font.h"
#include "PotConv.h"
#include <iostream>
#include <string>
#include "KYS2Button.h"
#include "Save.h"
#include "KYS2TextBox.h"

KYS2Tip::KYS2Tip()
{
    tex_id = 0;
    result = -1;
    setPosition(103, 160);
    setTextPosition(103, 160);
    font_size = 16;
}

KYS2Tip::KYS2Tip(int x, int y, int text_x, int text_y, int w, int h, int type,
    int font_size) : KYS2Tip() {
    setPosition(x, y);
    setSize(w, h);
    setTextPosition(text_x, text_y);
    setType(type);
    setFontSize(font_size);
}

void KYS2Tip::setMyPos(int x, int y)
{
    setPosition(x, y);
}

void KYS2Tip::setType(int type)
{ 
    type_ = type; 
    int button_y = y_ + h_ - UI_SHOP_NORMAL_DIST_H - UI_SHOP_NORMAL_BUTTON_H;
    int button_x = x_ + w_ / 2 - UI_SHOP_NORMAL_BUTTON_W / 2;
    int button_x1 = x_ + w_ / 2-UI_SHOP_NORMAL_DIST_W - 
        UI_SHOP_NORMAL_BUTTON_W;
    int button_x2 = x_ + w_ / 2 + UI_SHOP_NORMAL_DIST_W;


    if (type_ != 0)
    {
        if (!childs_.empty())
        {
            clearChilds();
        }

        if(type==1)
        { 
            auto button_ok = std::make_shared<KYS2Button>(
            button_x1,button_y, UI_SHOP_NORMAL_BUTTON_W,
            UI_SHOP_NORMAL_BUTTON_H, UI_SHOP_NORMAL_BUTTON_ID);

            auto button_exit = std::make_shared<KYS2Button>(
                button_x2, button_y, UI_SHOP_NORMAL_BUTTON_W,
                UI_SHOP_NORMAL_BUTTON_H, UI_SHOP_NORMAL_BUTTON_ID);

            button_ok->setFontSize(UI_SHOP_NORMAL_TIP_TEXT_SIZE);
            button_exit->setFontSize(UI_SHOP_NORMAL_TIP_TEXT_SIZE);
            button_ok->setText("确定");
            button_exit->setText("取消");

            addChild(button_ok);
            addChild(button_exit);
        }
        else if (type == 2)
        {
            auto button_ok = std::make_shared<KYS2Button>(
                button_x, button_y, UI_SHOP_NORMAL_BUTTON_W,
                UI_SHOP_NORMAL_BUTTON_H, UI_SHOP_NORMAL_BUTTON_ID);

            button_ok->setFontSize(UI_SHOP_NORMAL_TIP_TEXT_SIZE);
            button_ok->setText("确定");
            addChild(button_ok);
        }
    }
}

void KYS2Tip::dealEvent(BP_Event& e)
{
    result = -1;
    if (e.type == BP_MOUSEBUTTONUP)
    {
        if (type_ == 0)
        {
            setExit(true);
        }
        else if(active_child_>=0)
        {
            //这里没有使用括号括起来，也必然会出现问题吧
            if (getChild(active_child_)->state_ == NodePress)
            {
                result = active_child_;
                setExit(true);
            }
        }
    }
}

void KYS2Tip::setText(std::string text)
{ 
    text_ = text; 
    text_line_ = strfunc::splitString(text, "|", false);
}

void KYS2Tip::draw()
{
    //画外框,外框纹理id是2
    TextureManager::getInstance()->renderTexture("title", 
        UI_SHOP_NORMAL_TIP_RECT_TEX_ID, x_, y_);

    //画提示文字
    int num_line = text_line_.size();
    for (int i = 0; i < num_line; i++)
    {
        Font::getInstance()->draw(text_line_[i], font_size, 
            text_x, text_y + i * font_size,
            { 0,0,0,255 });
    }
}

