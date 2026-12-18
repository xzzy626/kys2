#include "KYS2Talk.h"
#include "Engine.h"
#include "Font.h"
#include "PotConv.h"
#include <iostream>
#include <string>
#include "Save.h"

KYS2Talk::KYS2Talk(std::string c, int text_x, int text_y,
    int text_w, int text_h,
    int name_x, int name_y, int head_x, int head_y, int icon_x, int icon_y,
    int h, int type , int size, int name_size,
    int head_w, int head_h) : KYS2Talk()
{
    setContent(c); setHeadID(h);
    //setPosition(x, y); 
    setTextPosition(text_x, text_y);
    setTextSize(text_w, text_h); setNamePosition(name_x, name_y);
    setHeadPosition(head_x, head_y); setHeadSize(head_w, head_h);
    setIconPosition(icon_x, icon_y); setTalkStyle(type);
    setNameSize(name_size);
    setFontSize(size); setHeadSize(head_w, head_h);
    //icon_first_frame = 0;

}

void KYS2Talk::draw()
{
    
    if (!content_.empty())
    {
        //Engine::getInstance()->fillColor({ 0, 0, 0, 128 }, x_ + 225, y_ + 65, 530, 150);

        
        if(type==0)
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

        Font::getInstance()->draw(head_name,name_size,name_x,name_y);

        int end_line_ = current_line_ + height_;
        if (end_line_ > content_lines_.size()) 
        { end_line_ = content_lines_.size(); }
        for (int i = current_line_; i < end_line_; i++)
        {
            Font::getInstance()->draw(content_lines_[i], font_size, text_x,
                text_y+(i- current_line_)* font_size,
                { 0,0,0,255 });
        }
     
        TextureManager::getInstance()->renderTexture("title", 
            icon_first_frame/2+ SS_TALK_ICON_START_FRAME,
            icon_x,icon_y);
    }

    if (cur_frame < 2)
    {
        cur_frame++;
    }
    
}

void KYS2Talk::dealEvent(BP_Event& e)
{
    //if(e.type== BP_MOUSEBUTTONUP)
      //setExit(true);
    icon_first_frame = (icon_first_frame + 1) % (2*SS_TALK_ICON_TOTAL_FRAME);
}

void KYS2Talk::onPressedOK()
{
    if (current_line_ + height_ >= content_lines_.size())
    {
        setExit(true);
    }
    else
    {
        current_line_ += height_;
    }
    //e.type = BP_FIRSTEVENT;
    result_ = 0;
}

void KYS2Talk::onEntrance()
{
    content_lines_.clear();
    current_line_ = 0;
    int i = 0;
    while (i < content_.size())
    {
        int len = 0;
        //计算英文个数
        int eng_count = 0;
        int j = i;
        for (; j < content_.size();)
        {
            if (uint8_t(content_.at(j)) > 128)
            {
                j += 3;
                len += font_size;
            }
            else
            {
                eng_count++;
                j++;
                len += (font_size/2);
            }
            if (len >= text_w)
            {
                break;
            }
        }
        auto line = content_.substr(i, j - i);
        content_lines_.push_back(line);
        i = j;
    }
}

void KYS2Talk::setHeadID(int h)
{
    if (h < 0)
        return;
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