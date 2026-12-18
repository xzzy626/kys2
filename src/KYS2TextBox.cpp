#include "KYS2TextBox.h"
#include "Font.h"

KYS2TextBox::KYS2TextBox(int pos_x, int pos_y, int w, int h, int text_x, int text_y):
    KYS2TextBox()
{
    setPosition(pos_x, pos_y);
    setSize(w,h);
    setTextPosition(text_x, text_y);
}

void KYS2TextBox::setFontSize(int size)
{
    /*
    for (auto c : childs_)
    {
        auto t = std::dynamic_pointer_cast<KYS2TextBox>(c);
        if (t)
        {
            t->setFontSize(size);
        }
    }
    */
    font_size_ = size;
    if (resize_with_text_)
    {
        w_ = font_size_ * text_.length() / 2;
        h_ = font_size_;
    }
}

void KYS2TextBox::setText(std::string text)
{
    text_ = text;
    if (resize_with_text_ && texture_normal_id_ < 0)
    {
        w_ = font_size_ * Font::getTextDrawSize(text_) / 2;
        h_ = font_size_;
    }
}

void KYS2TextBox::setAlphaBox(BP_Color outline_color, BP_Color background_color)
{
    outline_color_ = outline_color;
    background_color_ = background_color;
    have_alpha_box_ = true;
}

void KYS2TextBox::setTexture(const std::string& path, int normal_id, int pass_id /*= -1*/, int press_id /*= -1*/)
{
    if (pass_id < 0) { pass_id = normal_id; }
    if (press_id < 0) { press_id = normal_id; }
    texture_path_ = path;
    texture_normal_id_ = normal_id;
    texture_pass_id_ = pass_id;
    texture_press_id_ = press_id;
}

void KYS2TextBox::setTextColor(BP_Color c1, BP_Color c2, BP_Color c3)
{
    color_normal_ = c1;
    color_pass_ = c2;
    color_press_ = c3;
}

void KYS2TextBox::draw()
{
    if (!texture_path_.empty() && texture_normal_id_!=-1)
    {
        TextureManager::getInstance()->renderTexture(texture_path_, texture_normal_id_, 
            x_, y_, { 255, 255, 255, 255 }, 255);
    }
    //实际上仅用了一个颜色，需要有颜色变化请用button
    if (!text_.empty())
    {
        Font::getInstance()->drawReLine(text_, font_size_, 
            x_ + text_x_, y_ + text_y_, 
            w_,h_,
            color_normal_, 255);
    }
}
