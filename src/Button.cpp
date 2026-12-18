#include "Button.h"
#include "Font.h"
#include "PotConv.h"

Button::Button(const std::string& path, int normal_id, int pass_id /*= -1*/, int press_id /*= -1*/) : Button()
{
    setTexture(path, normal_id, pass_id, press_id);
}

Button::~Button()
{
}

void Button::dealEvent(BP_Event& e)
{
    result_ = -1;
    if (e.type == BP_MOUSEBUTTONUP)
    {
        if (inSide(e.motion.x, e.motion.y))
        {
            result_ = 0;
        }
    }
}

void Button::draw()
{
    //视情况重新计算尺寸
    if (w_ * h_ == 0)
    {
        auto tex = TextureManager::getInstance()->getTexture(texture_path_, texture_normal_id_);
        if (tex)
        {
            w_ = tex->w;
            h_ = tex->h;
        }
    }
    int x = x_;
    int y = y_;
    auto id = texture_normal_id_;
    BP_Color color = { 255, 255, 255, 255 };
    uint8_t alpha = 225;
    if (state_ == NodeNormal)
    {
        if (texture_normal_id_ == texture_pass_id_)
        {
            color = { 224, 224, 224, 255 };
        }
    }
    if (state_ == NodePass)
    {
        id = texture_pass_id_;
        alpha = 240;
        x += 2;
    }
    else if (state_ == NodePress)
    {
        id = texture_press_id_;
        alpha = 255;
        x += 2;
        y += 2;
    }
    TextureManager::getInstance()->renderTexture(texture_path_, id, x, y, color, alpha);

    if (!text_.empty())
    {
        BP_Color color_text = color_normal_;
        if (state_ == NodePass)
        {
            color_text = color_pass_;
        }
        else if (state_ == NodePress)
        {
            color_text = color_press_;
        }
        Font::getInstance()->drawWithBox(text_, font_size_, x + text_x_, y + text_y_, color_text, 255, alpha);
    }
}

ButtonGetKey::~ButtonGetKey()
{
}

void ButtonGetKey::dealEvent(BP_Event& e)
{
    if (e.type == BP_KEYUP)
    {
        result_ = e.key.keysym.sym;
        setExit(true);
    }
}


MyButton::MyButton(const std::string& path, int normal_id, int pass_id /*= -1*/, int press_id /*= -1*/) : MyButton()
{
    setTexture(path, normal_id, pass_id, press_id);
}

MyButton::~MyButton()
{
}

void MyButton::dealEvent(BP_Event& e)
{
    result_ = -1;
    if (e.type == BP_MOUSEBUTTONUP)
    {
        if (inSide(e.motion.x, e.motion.y))
        {
            result_ = 0;
        }
    }
}

void MyButton::draw()
{
    BP_Color color = { 20, 20, 255, 80 };
    uint8_t alpha = 255;

    if (!text_.empty())
    {
        BP_Color color_text = color_normal_;
        Font::getInstance()->draw(text_, font_size_, x_ + text_x_, y_ + text_y_, color_text, alpha);
    }

    //在文字的周边绘制矩形
    auto rect = Font::getBoxSize(Font::getTextDrawSize(text_), font_size_, x_ + text_x_, y_ + text_y_);
    if (state_ == NodeNormal)
    {
    }
    else
    {
        Engine::getInstance()->fillColor(color, rect.x,rect.y,rect.w,rect.h);
    }
}
