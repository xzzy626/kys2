#include "KYS2UIDan.h"
#include "Font.h"
#include "PotConv.h"
#include "Save.h"


KYS2UIDan::KYS2UIDan()
{
    int row, clo;

    //添加丹药的按钮
    for (int i = 0; i < NUM_ITEM_DAN; i++)
    {
        row = i / 4;
        clo = i % 4;

        auto button_dan = std::make_shared<KYS2Button>(SS_UI_ITEM_FIRST_POS_X +
            clo * SS_UI_ITEM_BUTTON_STEP_W,
            SS_UI_ITEM_FIRST_POS_Y + row * SS_UI_ITEM_BUTTON_STEP_H, 
            SS_UI_ITEM_NAME_POS_X,
            SS_UI_ITEM_NAME_POS_Y, 
            SS_UI_ITEM_BUTTON_W, SS_UI_ITEM_BUTTON_H,
            "item", -1, -1, -1);

        button_dan->setFontSize(SS_UI_ITEM_NAME_TEXT_SIZE);
        button_arr.push_back(button_dan);
        addChild(button_dan);
    }


    /*
    SS_UI_SPEC_DAN_TEXT_SIZE,
        x + SS_UI_SPEC_DAN_REL_X, y + SS_UI_SPEC_DAN_REL_Y,
        SS_UI_SPEC_DAN_RECT_W,
        SS_UI_SPEC_DAN_RECT_H,
    */

    kys2_textbox = std::make_shared<KYS2TextBox>(0,0, SS_UI_SPEC_DAN_RECT_W,
        SS_UI_SPEC_DAN_RECT_H);
    kys2_textbox->setFontSize(SS_UI_SPEC_DAN_TEXT_SIZE);
    kys2_textbox->setText("战斗中可使用");
    kys2_textbox->setTexture("title",17);
    kys2_textbox->setVisible(false);
    addChild(kys2_textbox);

    item_dan_name[0] = "金疮药";
    item_dan_name[1] = "小还丹";
    item_dan_name[2] = "玉真散";
    item_dan_name[3] = "大还丹";

    item_dan_name[4] = "九转熊蛇丸";
    item_dan_name[5] = "九花玉露丸";
    item_dan_name[6] = "黑玉断续膏";

    item_dan_name[7] = "腊八粥";
    item_dan_name[8] = "豹胎易筋丸";
    item_dan_name[9] = "莽牯朱蛤";
    item_dan_name[10] = "天山雪莲";

    item_dan_name[11] = "大蟠桃";
    item_dan_name[12] = "玄冰碧火酒";
}

KYS2UIDan::KYS2UIDan(int pos_x, int pos_y) : KYS2UIDan()
{
    setPosition(pos_x, pos_y);
}


KYS2UIDan::~KYS2UIDan()
{
}

void KYS2UIDan::dealEvent(BP_Event& e)
{
    auto role = Save::getInstance()->getKYS2Role(0);
    int* dan_item1 = &role->no_jcy;
    int* now_item;
    int numofsize = sizeof(int);
    int x, y;

    for (int i = 0; i < NUM_ITEM_DAN; i++)
    {
        no_dan_item[i] = *(dan_item1 + i);
    }

    for (int i = 0; i < NUM_ITEM_DAN; i++)
    {
        if (no_dan_item[i] > 0)
        {
            button_arr[i]->setTexture("item", NUM_ITEM_EQUIP+i, 
                NUM_ITEM_EQUIP+i, NUM_ITEM_EQUIP+i);
            button_arr[i]->setText(item_dan_name[i]);
        }
        else
        {
            button_arr[i]->setTexture("item", -1, -1, -1);
            button_arr[i]->setText("");
        }

    }

    if (e.type == BP_MOUSEBUTTONUP)
    {
        //选中剑且没有装备则进行装备。
        if (active_child_ >= 0)
        {
            if (no_dan_item[active_child_] > 0)
            {
                if (getChild(active_child_)->state_ == NodePress)
                {
                    now_item = dan_item1 + active_child_;
                    (*now_item)--;
                    ItemDan_Adv(active_child_+NUM_ITEM_EQUIP);
                }
                
            }
        }
    }

    //int x, y;
    {
        if ((active_child_ == 2 ||
            (active_child_ > 3 && active_child_ < 7))&&
            getChild(active_child_)->state_==NodePass)
        {
            if (no_dan_item[active_child_] > 0)
            {
                getChild(active_child_)->getPosition(x, y);

                //显示框以及文字
                kys2_textbox->setPosition(x + SS_UI_SPEC_DAN_REL_X, 
                    y + SS_UI_SPEC_DAN_REL_Y);
                kys2_textbox->setVisible(true);

                /*
                TextureManager::getInstance()->renderTexture("title",
                    17, x + SS_UI_SPEC_DAN_REL_X, y + SS_UI_SPEC_DAN_REL_Y);
                Font::getInstance()->drawReLine("战斗中可使用",
                    SS_UI_SPEC_DAN_TEXT_SIZE,
                    x + SS_UI_SPEC_DAN_REL_X, y + SS_UI_SPEC_DAN_REL_Y,
                    SS_UI_SPEC_DAN_RECT_W,
                    SS_UI_SPEC_DAN_RECT_H,
                    { 0,0,0,255 });
                */
            }
        }
        else
        {
            kys2_textbox->setVisible(false);
        }
    }
}

void KYS2UIDan::ItemDan_Adv(int i)
{

}

void KYS2UIDan::onEntrance()
{

}

void KYS2UIDan::draw()
{
    BP_Color color_blue = { 0,0,255,255 };
    BP_Color color_red = { 255,0,0,255 };
    Font::getInstance()->draw("点击图片服用丹药",
        SS_UI_ITEM_EQUIP_TEXT_SIZE,
        SS_UI_ITEM_EQUIP_TEXT_POS_X, SS_UI_ITEM_EQUIP_TEXT_POS_Y,
        color_blue);

    int row, clo;
    for (int i = 0; i < NUM_ITEM_DAN; i++)
    {
        {
            row = i / 4;
            clo = i % 4;

            Font::getInstance()->draw(fmt1::format("{}",no_dan_item[i]),
                SS_UI_ITEM_NAME_TEXT_SIZE,
                SS_UI_ITEM_FIRST_POS_X + clo * SS_UI_ITEM_BUTTON_STEP_W + SS_UI_ITEM_ZHUANG_TEXT_POS_X,
                SS_UI_ITEM_FIRST_POS_Y + row * SS_UI_ITEM_BUTTON_STEP_H + SS_UI_ITEM_ZHUANG_TEXT_POS_Y,
                {255,0,0,255});
        }
    }
}


