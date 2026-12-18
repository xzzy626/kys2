#include "KYS2SSButton.h"
#include "Font.h"
#include "PotConv.h"

/*
Button::Button(const std::string& path, int normal_id, int pass_id , int press_id) : Button()
setTexture(path, normal_id, pass_id, press_id);
*/

KYS2SSButton::KYS2SSButton(std::string path, int pos_x, int pos_y, 
    int w, int h, int text_x, int text_y, int size, std::string text,
    int normal_id, int pass_id, int press_id, int trigger_event,
    int head_id) : KYS2SSButton()
{
    setPosition(pos_x, pos_y);//need pos_x,pos_y
    setSize(w, h);// need w and h
    setTextPosition(text_x, text_y); //相对位置,text相对于 pos_x和pos_y的位置
    setFontSize(size); //文字的大小
    setText(text); //文字是什么
    setTexture(path, normal_id, pass_id, press_id);

    if (w_ * h_ == 0)
    {
        auto tex = TextureManager::getInstance()->
            getTexture(texture_path_, texture_normal_id_);
        if (tex)
        {
            tex->load();
            w_ = tex->w;
            h_ = tex->h;
        }
    }

    trigger_event_ = trigger_event;
    head_id_ = head_id;
}

KYS2SSButton::~KYS2SSButton()
{
}

void KYS2SSButton::dealEvent(BP_Event& e)
{
    result_ = -1;
    if (e.type == BP_MOUSEBUTTONUP)
    {
        if (inSide(e.motion.x, e.motion.y))
        {   
            fmt1::print("now the x is {},the y is {}\n", e.motion.x, e.motion.y);
            fmt1::print("now the x_ is {},w_ is {}\n", x_, w_);
            fmt1::print("now the y_ is {},h_ is {}\n", y_, h_);
            result_ = 0;
        }
    }
}

void KYS2SSButton::draw()
{
    //视情况重新计算尺寸
    BP_Color color_tex = { 255, 255, 255, 255 };
    //BP_Color color_inner_rect = { 255, 255, 255, 125 };
    uint8_t alpha = 255;
    int x, y;
    int w, h;
    auto id = texture_normal_id_;
    if (state_ == NodePass)
    {
        id = texture_pass_id_;
    }
    //此处用于等于号，赋值不等同于关系运算符，是致命错误
    //else if (state_ = texture_press_id_)
    else if (state_ == NodePress)
    {
        id = texture_press_id_;
    }
    
    /*
    if (head_id_ != -1)
    {
        TextureManager::getInstance()->renderTexture("head", head_id_, 
            { x_, y_ ,68,83},
            {255,255,255,255});
    }
    */
    TextureManager::getInstance()->renderTexture(texture_path_, id, x_, y_, color_tex, alpha );

    if (head_id_ != -1)
    {
        //懒得想了，用个笨方法区分
        if (head_id_ > 80)
        {
            x = x_ + 25;
            y = y_;
            w = 28;
            h = 29;
        }
        else
        {
            x = x_;
            y = y_;
            w = 65;
            h = 83;
        }
        TextureManager::getInstance()->renderTexture("head", head_id_,
            { x,y,w,h },
            { 255,255,255,255 });
    }

    if (!text_.empty())
    {
        BP_Color color_text = { 0,0,0,255 };
        Font::getInstance()->draw(text_, font_size_, x_ + text_x_, y_ + text_y_, color_text, 255);
    }
}
