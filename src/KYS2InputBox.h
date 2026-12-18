#pragma once

#include "TextBox.h"
#include <string>
#include "fmt1.h"


class KYS2InputBox : public TextBox
{
public:
    KYS2InputBox();
    KYS2InputBox(int font_size);
    virtual ~KYS2InputBox();

    void dealEvent(BP_Event& e) override;

    virtual void draw() override;
    std::string  getText() { return text_; };
    virtual void setInputPosition(int x, int y);
    void setTextColor(BP_Color c) { color_ = c; }

    virtual void onPressedCancel() override {}
    virtual void onPressedOK() override { }
    
    int getTextCharCount(std::string s);
    std::string getSomeCharFromText(std::string s,int i);

    void setActivated(int a) { activated = a; }

protected:

    std::string composition_;
    std::string true_text;
    int activated = 0;
    int max_char = 2;//默认最大字符为2
    int now_char;
    int text_x_ = 0, text_y_ = 0;
    BP_Color color_ = { 0, 0, 0, 255 };
};

