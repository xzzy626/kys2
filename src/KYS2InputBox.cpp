#include "KYS2InputBox.h"
#include "Engine.h"
#include "Font.h"
#include "OpenCCConverter.h"
#include "PotConv.h"
#include "Save.h"

KYS2InputBox::KYS2InputBox()
{
}

KYS2InputBox::KYS2InputBox(int font_size)
{
    font_size_ = font_size;
}

KYS2InputBox::~KYS2InputBox()
{
}

void KYS2InputBox::dealEvent(BP_Event& e)
{
    int tmp_char;
    switch (e.type)
    {
    case BP_TEXTINPUT:
    {
        if (activated)
        {
            auto converted = OpenCCConverter::getInstance()->UTF8s2t(e.text.text);
            //converted = PotConv::conv(converted, "utf-8", "cp936");
            fmt1::print("input  {}\n", converted);
            
            std::string tmp = converted;
            now_char = getTextCharCount(text_);
            tmp_char = max_char - now_char;
            converted = getSomeCharFromText(tmp, tmp_char);
            text_ += converted;
            composition_ = "";
        }
        break;
    }
    case BP_TEXTEDITING:
    {
        //看起来不太正常，待查
        if (activated)
            composition_ = e.edit.text;
        //auto cursor = e.edit.start;
        //auto selection_len = e.edit.length;
        //fmt1::print("editing %s\n", e.edit.text);
        break;
    }
    case BP_KEYDOWN:
        if (e.key.keysym.sym == BPK_BACKSPACE)
        {
            if (text_.size() >= 1 && uint8_t(text_.back()) < 128)
            {
                text_.pop_back();
            }
            else if (text_.size() >= 1 && uint8_t(text_.back()) >= 128)
            {
                text_.pop_back();
                text_.pop_back();
                text_.pop_back();
            }
        }
        break;
    case BP_KEYUP:
        if (e.key.keysym.sym == BPK_RETURN)
        {
            //if (!text_.empty())
            //{
            // 
            // 不處理這些
            //result_ = 0;
            //exit_ = true;
            //}
        }
        break;
    }
}

//获取实际字符数
int KYS2InputBox::getTextCharCount(std::string s)
{
    if (s.empty())
        return 0;
    int num_char = s.size();
    int index = 0;
    int num_zf = 0;
    

    while (index < num_char)
    {
        auto a = s[index];
        if (uint8_t(a))
        {
            index += 3;
        }
        else
        {
            index += 1;
        }
        num_zf += 1;
    }

    return num_zf;
}

//获取不超过i个字符
std::string KYS2InputBox::getSomeCharFromText(std::string s, int i)
{
    std::string result_char = "";

    int tmp = i;
    int index = 0;
    int num_char = s.size();
    while(index<num_char && tmp!=0)
    {
        auto a = s[index];
        if (uint8_t(a))
        {
            index += 3;
        }
        else
        {
            index += 1;
        }
        tmp--;
    }

    if (index != 0)
    {
        result_char = s.substr(0,index);
    }
    return result_char;
}

void KYS2InputBox::draw()
{
    if (activated)
    {
        Font::getInstance()->draw(text_ + "|", font_size_,
            text_x_, text_y_, color_, 255);
        Engine::getInstance()->setTextInputRect(text_x_, text_y_,
            font_size_ * text_.size(), font_size_);
    }
    else
    {
        Font::getInstance()->draw(text_, font_size_,
            text_x_, text_y_, color_, 255);
    }
}

void KYS2InputBox::setInputPosition(int x, int y)
{
    x_ = x;
    y_ = y;
    text_x_ = x;
    text_y_ = y;
}

//Engine::getInstance()->startTextInput();
//Engine::getInstance()->stopTextInput();

