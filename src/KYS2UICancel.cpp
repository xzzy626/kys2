#include "KYS2UICancel.h"
#include "Font.h"
#include "PotConv.h"
#include "KYS2Button.h"
#include "game_data.h"
#include "Save.h"


KYS2UICancel::KYS2UICancel()
{
    auto button_ok = std::make_shared<KYS2Button>(SS_UI_CANCEL_BUTTON_OK_POS_X,
        SS_UI_CANCEL_BUTTON_OK_POS_Y, 
        SS_UI_CANCEL_BUTTON_TEXT_X, SS_UI_CANCEL_BUTTON_TEXT_Y,
        SS_UI_CANCEL_BUTTON_OK_W,SS_UI_CANCEL_BUTTON_OK_H,
        "title",10,11,12);
    button_ok->setText("确定");
    addChild(button_ok);

    auto button_cancel = std::make_shared<KYS2Button>(SS_UI_CANCEL_BUTTON_CANCEL_POS_X,
        SS_UI_CANCEL_BUTTON_CANCEL_POS_Y, 
        SS_UI_CANCEL_BUTTON_TEXT_X, SS_UI_CANCEL_BUTTON_TEXT_Y,
        SS_UI_CANCEL_BUTTON_OK_W,SS_UI_CANCEL_BUTTON_OK_H,
        "title", 10, 11, 12);
    button_cancel->setText("取消");
    addChild(button_cancel);
}

KYS2UICancel::KYS2UICancel(int pos_x, int pos_y) : KYS2UICancel()
{
    setPosition(pos_x, pos_y);
}


KYS2UICancel::~KYS2UICancel()
{
}

void KYS2UICancel::dealEvent(BP_Event& e)
{
    result_ = -1;
    if (e.type == BP_MOUSEBUTTONUP)
    {
        if (active_child_ >=0)
        {
            if (getChild(0)->state_ == NodePress)
            {
                exitAll(1);
            }
            else if (getChild(1)->state_ == NodePress)
            {
                setVisible(false);
            }
        }
    }
}

void KYS2UICancel::draw()
{
    TextureManager::getInstance()->renderTexture("title", 9,
        SS_UI_CANCEL_RECT_POS_X, SS_UI_CANCEL_RECT_POS_Y,
        { 255,255,255,255 }, 255);

    Font::getInstance()->draw("你真的决定要退出江湖吗？", SS_UI_CANCEL_TEXT_SIZE,
        SS_UI_CANCEL_TEXT_POS_X, SS_UI_CANCEL_TEXT_POS_Y,{0,0,0,255});
}

