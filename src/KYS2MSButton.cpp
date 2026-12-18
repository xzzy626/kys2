#include "KYS2MSButton.h"
#include "Font.h"
#include "PotConv.h"

KYS2MSButton::KYS2MSButton(int pos_x,int pos_y, int w,int h, int text_x,int text_y,
        int size,std::string text, int type, int trigger_event) : KYS2MSButton()
{
    setPosition(pos_x,pos_y);//need pos_x,pos_y
    setSize(w,h);// need w and h
    setTextPosition(text_x,text_y); //相对位置,text相对于 pos_x和pos_y的位置
    setFontSize(size); //文字的大小
    setText(text); //文字是什么
    type_ = type; //0 地点按钮；战斗1按钮；战斗2按钮
    trigger_event_ = trigger_event;
}

KYS2MSButton::~KYS2MSButton()
{
}

void KYS2MSButton::dealEvent(BP_Event& e)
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

void KYS2MSButton::draw()
{
    //视情况重新计算尺寸
    BP_Color color_out_rect = { 255, 255, 0, 255 };
    BP_Color color_inner_rect = { 255, 255, 255, 125 };
    uint8_t alpha = 125;
    //画边框矩形转化为画四条线
    //if (state_ == NodeNormal)
    if (type_ == 0)
    {
        //画四边
        if (state_ != NodeNormal)
        {
            color_out_rect = { 0, 255, 0, 255 };
        }
        int w_line = w_+2*rect_line_size;
        int h_line = h_+2*rect_line_size;
        //画上面
        Engine::getInstance()->fillColor(color_out_rect,x_-rect_line_size,y_-rect_line_size,
            w_line,rect_line_size);
        //画下面
        Engine::getInstance()->fillColor(color_out_rect,x_ - rect_line_size,y_+h_,
            w_line, rect_line_size);
        Engine::getInstance()->fillColor(color_out_rect, x_ - rect_line_size, y_,
            rect_line_size, h_);
        Engine::getInstance()->fillColor(color_out_rect, x_ + w_, y_, 
            rect_line_size, h_);
        //画中间
        if (state_ == NodePress)
        {
            color_inner_rect = { 255, 255, 255, 255 };
        }
        Engine::getInstance()->fillColor(color_inner_rect, x_, y_, w_, h_);

    }

    if (!text_.empty())
    {
        BP_Color color_text = {255,0,0,255};
        Font::getInstance()->draw(text_, font_size_, x_ + text_x_, y_ + text_y_, color_text, 255);
    }
}
