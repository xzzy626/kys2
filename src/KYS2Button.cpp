#include "KYS2Button.h"
#include "Font.h"
#include "PotConv.h"

KYS2Button::KYS2Button(const std::string& path, int normal_id, int pass_id /*= -1*/, int press_id /*= -1*/) : KYS2Button()
{
    setTexture(path, normal_id, pass_id, press_id);
}

KYS2Button::KYS2Button(int pos_x,int pos_y, int size_w, int size_h, int normal_id, int pass_id, int press_id) : KYS2Button()
{
    if (normal_id != -1)
    {
        setTexture("title", normal_id, pass_id, press_id);
    }
    else if (pass_id != -1)
    {
        texture_path_ = "title";
        texture_normal_id_ = -1;
        texture_pass_id_ = pass_id;
        texture_press_id_ = press_id;
    }
    setPosition(pos_x,pos_y);
    setSize(size_w,size_h);
}

KYS2Button::KYS2Button(int pos_x, int pos_y, int text_x,int text_y, int size_w, int size_h, 
    const std::string& path, int normal_id, int pass_id, int press_id) : KYS2Button()
{
    if (normal_id != -1)
    {
        setTexture(path, normal_id, pass_id, press_id);
    }
    else
    {
        texture_path_ = path;
    }
    setPosition(pos_x, pos_y);
    setSize(size_w, size_h);
    setTextPosition(text_x,text_y);
}

KYS2Button::~KYS2Button()
{
}

void KYS2Button::dealEvent(BP_Event& e)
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

void KYS2Button::draw()
{
    //视情况重新计算尺寸
    if (w_ * h_ == 0)
    {
        auto tex = TextureManager::getInstance()->getTexture(texture_path_, texture_normal_id_);
        if (tex)
        {
            tex->load();
            w_ = tex->w;
            h_ = tex->h;
        }
    }
    int x = x_;
    int y = y_;
    auto id = texture_normal_id_;
    BP_Color color = { 255, 255, 255, 255 };
    uint8_t alpha = 225;
    uint8_t alpha_text = 255;
    if (state_ == NodeNormal)
    {

    }
    if (state_ == NodePass)
    {
        id = texture_pass_id_;
    }
    else if (state_ == NodePress)
    {
        id = texture_press_id_;
    }
    if (id != -1)
    {
        if (button_alpha_ != -1)
        {
            alpha = button_alpha_;
        }
        TextureManager::getInstance()->renderTexture(texture_path_, id, {x,y,w_,h_}, 
            color, alpha);
    }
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

        if (button_alpha_ != -1)
        {
            alpha_text = button_alpha_;
        }
        Font::getInstance()->draw(text_, font_size_, x + text_x_, y + text_y_, 
            color_text, alpha_text);
    }
}

