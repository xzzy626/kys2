#include "KYS2TalkMenu.h"
#include "Engine.h"
#include "Font.h"
#include "PotConv.h"
#include <iostream>
#include <string>
#include "Save.h"
#include "KYS2Button.h"

/*
KYS2TalkMenu(std::string c, int text_x, int text_y,
    int text_w, int text_h,
    int name_x, int name_y, int head_x, int head_y, int icon_x, int icon_y,
    int h = 0, int type = 0, int size = 19, int name_size = 19,
    int head_w = 83, int head_h = 99);
*/


KYS2TalkMenu::KYS2TalkMenu()
{
    //setHeadID(0);
    //setPosition(x, y); 
    setTextPosition(SS_TALK_RIGHT_TEXT_POS_X, SS_TALK_RIGHT_TEXT_POS_Y);
    setTextSize(SS_TALK_TEXT_W, SS_TALK_TEXT_H);
    setNamePosition(SS_TALK_RIGHT_NAME_POS_X, SS_TALK_RIGHT_NAME_POS_Y);
    setHeadPosition(SS_TALK_RIGHT_HEAD_POS_X, SS_TALK_RIGHT_HEAD_POS_Y);
    setHeadSize(SS_TALK_HEAD_W, SS_TALK_HEAD_H);
    setIconPosition(SS_TALK_RIGHT_ICON_POS_X, SS_TALK_RIGHT_ICON_POS_Y);
    setTalkStyle(0);
    setNameSize(SS_TALK_NAME_SIZE);
    setFontSize(SS_TALK_TEXT_SIZE); setHeadSize(SS_TALK_HEAD_W, SS_TALK_HEAD_H);
}


KYS2TalkMenu::KYS2TalkMenu(std::string c, int text_x, int text_y,
    int text_w, int text_h,
    int name_x, int name_y, int head_x, int head_y,
    int h, int type, int size, int name_size,
    int head_w, int head_h) 
{
    setContent(c); setHeadID(h);
    //setPosition(x, y); 
    setTextPosition(text_x, text_y);
    setTextSize(text_w, text_h); setNamePosition(name_x, name_y);
    setHeadPosition(head_x, head_y); setHeadSize(head_w, head_h);
    setTalkStyle(type);
    setNameSize(name_size);
    setFontSize(size); setHeadSize(head_w, head_h);
    //icon_first_frame = 0;

}

void KYS2TalkMenu::setTalkStyle(int s)
{
    if (s == 0)
    {
        setTextPosition(SS_TALK_RIGHT_TEXT_POS_X, SS_TALK_RIGHT_TEXT_POS_Y);
        setTextSize(SS_TALK_TEXT_W, SS_TALK_TEXT_H);
        setNamePosition(SS_TALK_RIGHT_NAME_POS_X, SS_TALK_RIGHT_NAME_POS_Y);
        setHeadPosition(SS_TALK_RIGHT_HEAD_POS_X, SS_TALK_RIGHT_HEAD_POS_Y);
        setHeadSize(SS_TALK_HEAD_W, SS_TALK_HEAD_H);
        setIconPosition(SS_TALK_RIGHT_ICON_POS_X, SS_TALK_RIGHT_ICON_POS_Y);
        type = 0;
        setNameSize(SS_TALK_NAME_SIZE);
        setFontSize(SS_TALK_TEXT_SIZE); setHeadSize(SS_TALK_HEAD_W, SS_TALK_HEAD_H);
    }
    else
    {
        setTextPosition(SS_TALK_LEFT_TEXT_POS_X, SS_TALK_LEFT_TEXT_POS_Y);
        setTextSize(SS_TALK_TEXT_W, SS_TALK_TEXT_H);
        setNamePosition(SS_TALK_LEFT_NAME_POS_X, SS_TALK_LEFT_NAME_POS_Y);
        setHeadPosition(SS_TALK_LEFT_HEAD_POS_X, SS_TALK_LEFT_HEAD_POS_Y);
        setHeadSize(SS_TALK_HEAD_W, SS_TALK_HEAD_H);
        setIconPosition(SS_TALK_LEFT_ICON_POS_X, SS_TALK_LEFT_ICON_POS_Y);
        type = 1;
        setNameSize(SS_TALK_NAME_SIZE);
        setFontSize(SS_TALK_TEXT_SIZE); setHeadSize(SS_TALK_HEAD_W, SS_TALK_HEAD_H);
    }
}

void KYS2TalkMenu::draw()
{

    if (!content_.empty())
    {
        //Engine::getInstance()->fillColor({ 0, 0, 0, 128 }, x_ + 225, y_ + 65, 530, 150);


        if (type == 0)
        {
            TextureManager::getInstance()->renderTexture("title", TALK_BOX_RIGHT_NUM,
                SS_TALK_LEFT_RECT_POS_X, SS_TALK_LEFT_RECT_POS_Y);
        }
        else
        {
            TextureManager::getInstance()->renderTexture("title", TALK_BOX_LEFT_NUM,
                SS_TALK_LEFT_RECT_POS_X, SS_TALK_LEFT_RECT_POS_Y);
        }

        TextureManager::getInstance()->renderTexture("head", head_id_,
            { head_x,head_y,head_w,head_h });

        Font::getInstance()->draw(head_name, name_size, name_x, name_y);

    }


}

void KYS2TalkMenu::dealEvent(BP_Event& e)
{
    result_ = -1;
    if (e.type == BP_MOUSEBUTTONUP)
    {
        if (active_child_ >= 0)
        {
            if (getChild(active_child_)->state_ == NodePress)
            {
                exitWithResult(active_child_);
            }
        }
    }
    
}

void KYS2TalkMenu::onPressedOK()
{

}

//增加对text的处理，以|作为区分
void KYS2TalkMenu::setContent(std::string c)
{
    if (!content_line_.empty())
    {
        content_line_.clear();
    }

    content_ = c;
    content_line_ = strfunc::splitString(c,"|",false);
    int font_size;
    int num_line = content_line_.size();
    if (num_line < 4)
    {
        step_h = 20;
        button_h = 18;
    }
    else
    {
        step_h = text_h/num_line;
        button_h = step_h - 2;
    }

    if (!childs_.empty())
    {
        clearChilds();
    }

    for (int i = 0; i < num_line; i++)
    {
        auto button_select = std::make_shared<KYS2Button>(text_x,text_y+i*step_h,
            text_w,button_h, -1, UI_SHOP_ITEM_TEX_ID, UI_SHOP_ITEM_TEX_ID);

        button_select->setFontSize(button_h);
        button_select->setText(fmt1::format("{}.{}", i+1,content_line_[i]));
        addChild(button_select);
    }

}

void KYS2TalkMenu::onEntrance()
{
    auto head = Save::getInstance()->getKYS2Head(head_id_);
    auto role = Save::getInstance()->getKYS2Role(0);
    std::string name1 = head->Name1;
    std::string name2 = head->Name2;
    if (head_id_ == 0)
    {
        name1 = role->Name1;
        name2 = role->Name2;
    }
    else if (head_id_ == 1)
    {
        name1 = role->Name1;
    }

    head_name = name1 + name2;
}

void KYS2TalkMenu::setHeadID(int h)
{
    head_id_ = h;

    auto head = Save::getInstance()->getKYS2Head(head_id_);
    auto role = Save::getInstance()->getKYS2Role(0);
    std::string name1 = head->Name1;
    std::string name2 = head->Name2;
    if (head_id_ == 0)
    {
        name1 = role->Name1;
        name2 = role->Name2;
    }
    else if (head_id_ == 1)
    {
        name1 = role->Name1;
    }

    head_name = name1 + name2;
}