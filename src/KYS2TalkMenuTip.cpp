#include "KYS2TalkMenuTip.h"
#include "Font.h"
KYS2TalkMenuTip::KYS2TalkMenuTip() :KYS2TalkMenu()
{

}

void KYS2TalkMenuTip::setTip(std::string content,std::string content1)
{
    if (!tip_lines_.empty())
    {
        tip_lines_.clear();
    }

    //计算tip_lines_的
    int i = 0;
    
    while (i < content.size())
    {
        int len = 0;
        //计算英文个数
        int eng_count = 0;
        int j = i;
        for (; j < content.size();)
        {
            if (uint8_t(content.at(j)) > 128)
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
        auto line = content.substr(i, j - i);
        tip_lines_.push_back(line);
        i = j;
    }

    int num_tip_lines = tip_lines_.size();
    text_y += num_tip_lines * font_size;

    setContent(content1);
}

void KYS2TalkMenuTip::draw()
{
    int num_tip_lines = tip_lines_.size();
    int tmp_text_y =text_y - num_tip_lines * font_size;

    KYS2TalkMenu::draw();
    for (int i = 0; i < num_tip_lines; i++)
    {
        Font::getInstance()->draw(tip_lines_[i],font_size,
            text_x,tmp_text_y+i*font_size,{0,0,0,255});
    }
}