#include "KYS2UISave.h"
#include "Font.h"
#include "PotConv.h"
#include "KYS2Button.h"
#include "game_data.h"
#include "Save.h"
#include "filefunc.h"
#include "strfunc.h"

KYS2UISave::KYS2UISave()
{
    auto button_cancel = std::make_shared<KYS2Button>(SS_UI_SAVE_CANCEL_BUTTON_POS_X,
        SS_UI_SAVE_CANCEL_BUTTON_POS_Y,
        SS_UI_SAVE_CANCEL_TEXT_POS_X, SS_UI_SAVE_CANCEL_TEXT_POS_Y,
        SS_UI_CANCEL_BUTTON_OK_W, SS_UI_CANCEL_BUTTON_OK_H,
        "title", 10, 11, 12);
    button_cancel->setText("取消");
    addChild(button_cancel);

    auto button_record1 = std::make_shared<KYS2Button>(SS_UI_SAVE_RECORD1_BUTTON_POS_X,
        SS_UI_SAVE_RECORD1_BUTTON_POS_Y,
        SS_UI_SAVE_RECORD1_BUTTON_W, SS_UI_SAVE_RECORD1_BUTTON_H,
        -1, 14, 14);
    addChild(button_record1);

    auto button_record2 = std::make_shared<KYS2Button>(SS_UI_SAVE_RECORD1_BUTTON_POS_X,
        SS_UI_SAVE_RECORD1_BUTTON_POS_Y + SS_UI_SAVE_STEP_Y,
        SS_UI_SAVE_RECORD1_BUTTON_W, SS_UI_SAVE_RECORD1_BUTTON_H,
        -1, 14, 14);
    addChild(button_record2);

    auto button_record3 = std::make_shared<KYS2Button>(SS_UI_SAVE_RECORD1_BUTTON_POS_X,
        SS_UI_SAVE_RECORD1_BUTTON_POS_Y + 2*SS_UI_SAVE_STEP_Y,
        SS_UI_SAVE_RECORD1_BUTTON_W, SS_UI_SAVE_RECORD1_BUTTON_H,
        -1, 14, 14);
    addChild(button_record3);

    type = 0;
}

KYS2UISave::KYS2UISave(int pos_x, int pos_y) : KYS2UISave()
{
    setPosition(pos_x, pos_y);
}


KYS2UISave::~KYS2UISave()
{

}

void KYS2UISave::dealEvent(BP_Event& e)
{
    result_ = -1;
    if (e.type == BP_MOUSEBUTTONUP)
    {
        if (active_child_ >= 0)
        {
            if (getChild(0)->state_ == NodePress)
            {
                if(type==0)
                    setVisible(false);
                else
                    exitWithResult(0);
            }
            else if(getChild(1)->state_ == NodePress)
            { 
                if (type == 0)
                    Save::getInstance()->saveRToDB(0);
                else
                    exitWithResult(1);
            }
            else if(getChild(2)->state_ == NodePress)
            {
                if (type == 0)
                    Save::getInstance()->saveRToDB(1);
                else
                    exitWithResult(2);
            }
            else if(getChild(3)->state_ == NodePress)
            {
                if (type == 0)
                    Save::getInstance()->saveRToDB(2);
                else
                    exitWithResult(3);
            }
        }
    }
}

void KYS2UISave::getSaveInfo()
{
    auto save = Save::getInstance();
    std::string filename = GameUtil::PATH() + "save/0.db";

    ifExist1 = filefunc::fileExist(filename);
    if (ifExist1)
    {
        save->getLvMenpai(0, &lv1, &menpai1);
    }
    else
    {
        lv1 = 0;
        menpai1 = "无门派";
    }

    filename = GameUtil::PATH() + "save/1.db";
    ifExist2 = filefunc::fileExist(filename);
    if (ifExist2)
    {
        save->getLvMenpai(0, &lv2, &menpai2);
    }
    else
    {
        lv2 = 0;
        menpai2 = "无门派";
    }


    filename = GameUtil::PATH() + "save/2.db";
    ifExist3 = filefunc::fileExist(filename);
    if (ifExist3)
    {
        save->getLvMenpai(0, &lv3, &menpai3);
    }
    else
    {
        lv3 = 0;
        menpai3 = "无门派";
    }
}

void KYS2UISave::draw()
{
    TextureManager::getInstance()->renderTexture("title", 13,
        SS_UI_SAVE_RECT_POS_X, SS_UI_SAVE_RECT_POS_Y,
        { 255,255,255,255 }, 255);

    auto font = Font::getInstance();
    getSaveInfo();
    std::string filename = GameUtil::PATH() + "save/0.db";
    std::string time;

    if(type==0)
        font->draw("保存记录", SS_UI_SAVE_TEXT_SIZE,
            SS_UI_SAVE_TEXT_POS_X, SS_UI_SAVE_TEXT_POS_Y, { 0,0,0,255 });
    else
        font->draw("读取记录", SS_UI_SAVE_TEXT_SIZE,
            SS_UI_SAVE_TEXT_POS_X, SS_UI_SAVE_TEXT_POS_Y, { 0,0,0,255 });

    font->draw("记录一", SS_UI_SAVE_RECORD1_TEXT_SIZE,
        SS_UI_SAVE_RECORD1_TEXT_POS_X, SS_UI_SAVE_RECORD1_TEXT_POS_Y, { 0,0,0,255 });

    font->draw("记录二", SS_UI_SAVE_RECORD1_TEXT_SIZE,
        SS_UI_SAVE_RECORD1_TEXT_POS_X, 
        SS_UI_SAVE_RECORD1_TEXT_POS_Y+ SS_UI_SAVE_STEP_Y,
        { 0,0,0,255 });

    font->draw("记录三", SS_UI_SAVE_RECORD1_TEXT_SIZE,
        SS_UI_SAVE_RECORD1_TEXT_POS_X, 
        SS_UI_SAVE_RECORD1_TEXT_POS_Y+ 2*SS_UI_SAVE_STEP_Y,
        { 0,0,0,255 });


    //画等级
    font->draw(fmt1::format("{} 级",lv1),
        SS_UI_SAVE_RECORD1_TEXT_SIZE, SS_UI_SAVE_RECORD1_LV_POS_X,
        SS_UI_SAVE_RECORD1_LV_POS_Y, { 0,0,0,255 });

    font->draw(menpai1,
        SS_UI_SAVE_RECORD1_TEXT_SIZE, SS_UI_SAVE_RECORD1_MENPAI_POS_X,
        SS_UI_SAVE_RECORD1_MENPAI_POS_Y, { 0,0,0,255 });

    font->draw(fmt1::format("{} 级", lv2),
        SS_UI_SAVE_RECORD1_TEXT_SIZE, SS_UI_SAVE_RECORD1_LV_POS_X,
        SS_UI_SAVE_RECORD1_LV_POS_Y+ SS_UI_SAVE_STEP_Y, { 0,0,0,255 });

    font->draw(menpai2,
        SS_UI_SAVE_RECORD1_TEXT_SIZE, SS_UI_SAVE_RECORD1_MENPAI_POS_X,
        SS_UI_SAVE_RECORD1_MENPAI_POS_Y+ SS_UI_SAVE_STEP_Y, { 0,0,0,255 });

    font->draw(fmt1::format("{} 级", lv3),
        SS_UI_SAVE_RECORD1_TEXT_SIZE, SS_UI_SAVE_RECORD1_LV_POS_X,
        SS_UI_SAVE_RECORD1_LV_POS_Y + 2*SS_UI_SAVE_STEP_Y, { 0,0,0,255 });

    font->draw(menpai3,
        SS_UI_SAVE_RECORD1_TEXT_SIZE, SS_UI_SAVE_RECORD1_MENPAI_POS_X,
        SS_UI_SAVE_RECORD1_MENPAI_POS_Y + 2*SS_UI_SAVE_STEP_Y, { 0,0,0,255 });
   
    if (ifExist1)
    {
        time = filefunc::getFileTime(filename);

        font->draw(time,
            SS_UI_SAVE_RECORD1_TEXT_SIZE, SS_UI_SAVE_RECORD1_NYR_POS_X,
            SS_UI_SAVE_RECORD1_NYR_POS_Y, { 0,0,0,255 });
    }

    if (ifExist2)
    {
        filename = GameUtil::PATH() + "save/1.db";
        time = filefunc::getFileTime(filename);

        font->draw(time,
            SS_UI_SAVE_RECORD1_TEXT_SIZE, SS_UI_SAVE_RECORD1_NYR_POS_X,
            SS_UI_SAVE_RECORD1_NYR_POS_Y + SS_UI_SAVE_STEP_Y, { 0,0,0,255 });
    }

    if (ifExist3)
    {
        filename = GameUtil::PATH() + "save/2.db";
        time = filefunc::getFileTime(filename);
        font->draw(time,
            SS_UI_SAVE_RECORD1_TEXT_SIZE, SS_UI_SAVE_RECORD1_NYR_POS_X,
            SS_UI_SAVE_RECORD1_NYR_POS_Y + 2 * SS_UI_SAVE_STEP_Y, { 0,0,0,255 });
    }

}

