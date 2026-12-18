#include "KYS2UIEquip.h"
#include "Font.h"
#include "PotConv.h"
#include "KYS2Button.h"
#include "Save.h"


KYS2UIEquip::KYS2UIEquip()
{
    int row, clo;

    //添加装备的按钮
    for (int i = 0; i < NUM_ITEM_ATTACK; i++)
    {
        row = i / 4;
        clo = i % 4;
        
        auto button_equip = std::make_shared<KYS2Button>(SS_UI_ITEM_FIRST_POS_X+
        clo* SS_UI_ITEM_BUTTON_STEP_W,
        SS_UI_ITEM_FIRST_POS_Y +row * SS_UI_ITEM_BUTTON_STEP_H, SS_UI_ITEM_NAME_POS_X,
        SS_UI_ITEM_NAME_POS_Y,
        SS_UI_ITEM_BUTTON_W, SS_UI_ITEM_BUTTON_H,
        "item",-1,-1,-1);

        button_equip->setFontSize(SS_UI_ITEM_NAME_TEXT_SIZE);
        button_arr.push_back(button_equip);
        addChild(button_equip);
    }

    //添加护甲的按钮
    for (int i = 0; i < NUM_ITEM_DEFEND; i++)
    {
        int actual = i + 8;
        row = actual / 4;
        clo = actual % 4;

        auto button_equip = std::make_shared<KYS2Button>(SS_UI_ITEM_FIRST_POS_X +
            clo * SS_UI_ITEM_BUTTON_STEP_W,
            SS_UI_ITEM_FIRST_POS_Y + row * SS_UI_ITEM_BUTTON_STEP_H, 
            SS_UI_ITEM_NAME_POS_X,
            SS_UI_ITEM_NAME_POS_Y, 
            SS_UI_ITEM_BUTTON_W, SS_UI_ITEM_BUTTON_H,
            "item", -1, -1, -1);

        button_equip->setFontSize(SS_UI_ITEM_NAME_TEXT_SIZE);
        button_arr.push_back(button_equip);
        addChild(button_equip);
    }

    auto button_xb = std::make_shared<KYS2Button>(SS_UI_ITEM_EQUIP_XB_POS_X,
        SS_UI_ITEM_EQUIP_XB_POS_Y, SS_UI_ITEM_EQUIP_XB_W,
        SS_UI_ITEM_EQUIP_XB_H);
    addChild(button_xb);
    button_xb->setText("卸兵");

    auto button_xj = std::make_shared<KYS2Button>(SS_UI_ITEM_EQUIP_XJ_POS_X,
        SS_UI_ITEM_EQUIP_XJ_POS_Y, SS_UI_ITEM_EQUIP_XB_W,
        SS_UI_ITEM_EQUIP_XB_H);
    addChild(button_xj);
    button_xj->setText("卸甲");

    kys2_textbox = std::make_shared<KYS2TextBox>(0, 0, SS_UI_SPEC_EQUIP_RECT_W,
        SS_UI_SPEC_EQUIP_RECT_H);
    kys2_textbox->setFontSize(SS_UI_SPEC_DAN_TEXT_SIZE);
    kys2_textbox->setText("在战斗中使用不可装备");
    kys2_textbox->setTexture("title", 16);
    kys2_textbox->setVisible(false);
    addChild(kys2_textbox);
    /*
   int x, y;
    //选中飞镖以及生死符
    if ((active_child_ == 5 || active_child_ == 6)&&
        getChild(active_child_)->state_ == NodePass)
    {
        if (no_equip_item[active_child_] > 0)
        {
            //if (getChild(active_child_)->state_ == NodePass)
            {
                //获取child的位置，显示可在战斗中使用文本框

                getChild(active_child_)->getPosition(x, y);

                //显示框以及文字
                TextureManager::getInstance()->renderTexture("title",
                    16, x + SS_UI_SPEC_EQUIP_REL_X, y + SS_UI_SPEC_EQUIP_REL_Y);
                Font::getInstance()->drawReLine("在战斗中使用不可装备",
                    SS_UI_SPEC_EQUIP_TEXT_SIZE,
                    x + SS_UI_SPEC_EQUIP_REL_X, y + SS_UI_SPEC_EQUIP_REL_Y,
                    SS_UI_SPEC_EQUIP_RECT_W,
                    SS_UI_SPEC_EQUIP_RECT_H,
                    { 0,0,0,255 });

            }
        }
    }
    */


    //赋值名字数组
    item_equip_name[0] = "铁剑";
    item_equip_name[1] = "金蛇剑";
    item_equip_name[2] = "真武剑";
    item_equip_name[3] = "倚天剑";

    item_equip_name[4] = "玄铁剑";
    item_equip_name[5] = "飞镖";
    item_equip_name[6] = "生死符";

    item_equip_name[7] = "布衣";
    item_equip_name[8] = "铁甲";
    item_equip_name[9] = "金丝甲";
    item_equip_name[10] = "乌蝉衣";
}

KYS2UIEquip::KYS2UIEquip(int pos_x, int pos_y) : KYS2UIEquip()
{
    setPosition(pos_x, pos_y);
}


KYS2UIEquip::~KYS2UIEquip()
{
}

void KYS2UIEquip::dealEvent(BP_Event& e)
{
    auto role = Save::getInstance()->getKYS2Role(0);
    auto save = Save::getInstance();
    int* equip_item1 = &role->no_tj;
    int x, y;
    //int numofsize = sizeof(int);
    int i = 0;
    for (i = 0; i < NUM_ITEM_EQUIP; i++)
    {
        no_equip_item[i] = *(equip_item1 + i);
        //金丝甲等于金蛇剑
        if(i==9)
            no_equip_item[i] = *(equip_item1 + 1);
        //no_equip_item[i] = 1;
    }

    for (i = 0; i < NUM_ITEM_ATTACK + NUM_ITEM_DEFEND; i++)
    {
        if (no_equip_item[i] > 0)
        {
            button_arr[i]->setTexture("item", i);
            button_arr[i]->setText(item_equip_name[i]);
        }
        else
        {
            button_arr[i]->setTexture("item", -1, -1, -1);
            button_arr[i]->setText("");
        }

    }

    //剩下的是按键处理
    if (e.type == BP_MOUSEBUTTONUP)
    {
        //选中剑且没有装备则进行装备。
        if (active_child_ >= 0 && active_child_ < 5)
        {
            if (no_equip_item[active_child_] > 0)
            {
                if (getChild(active_child_)->state_ == NodePress)
                {
                    if (role->BQL_D == 0)
                    {
                        //待完善
                        role->BQL_D = save->getKYS2Item(0)->addLD;
                    }
                }
            }
        }

        //选中剑且没有装备则进行装备。
        if (active_child_ >= 7 && active_child_ < 11)
        {
            if (no_equip_item[active_child_] > 0)
            {
                if (getChild(active_child_)->state_ == NodePress)
                {
                    if (role->HJH_T == 0)
                    {
                        role->HJH_T = save->getKYS2Item(0)->addHT;
                    }
                }
            }
        }

        //点中卸兵
        if (active_child_ == 11)
        {
            if (getChild(active_child_)->state_ == NodePress)
            {
                    role->BQL_D = 0;
            }
        }

        //点中卸甲
        else if (active_child_ == 12)
        {
            if (getChild(active_child_)->state_ == NodePress)
            {
                role->HJH_T = 0;
            }
        }

    }

    //选中飞镖以及生死符

    if ((active_child_ == 5 || active_child_ == 6) &&
        getChild(active_child_)->state_==NodePass)
    {
        if (no_equip_item[active_child_] > 0)
        {
            //if (getChild(active_child_)->state_ == NodePass)
            {
                getChild(active_child_)->getPosition(x, y);

                //显示框以及文字
                kys2_textbox->setPosition(x + SS_UI_SPEC_EQUIP_REL_X, 
                    y + SS_UI_SPEC_EQUIP_REL_Y);
                kys2_textbox->setVisible(true);

            }
        }
    }
    else
    {
        kys2_textbox->setVisible(false);
    }
    
}

void KYS2UIEquip::onEntrance()
{

}

void KYS2UIEquip::draw()
{
    //写点击图片进行装备文字
    BP_Color color_blue = {0,0,255,255};
    BP_Color color_red = { 255,0,0,255 };
    Font::getInstance()->draw("点击图片进行装备",
        SS_UI_ITEM_EQUIP_TEXT_SIZE,
        SS_UI_ITEM_EQUIP_TEXT_POS_X, SS_UI_ITEM_EQUIP_TEXT_POS_Y,
        color_blue);
    
    int x, y;
    //写两个装字
    auto role = Save::getInstance()->getKYS2Role(0);
    //int x, y;
    int now_equip = -1;
    int now_swear = -1;
    switch (role->BQL_D)
    {
    case 0:
        break;

    case 25:
        now_equip = 0;
        break;

    case 85:
        now_equip = 1;
        break;

    case 145:
        now_equip = 2;
        break;

    case 200:
        now_equip = 3;
        break;

    case 180:
        now_equip = 4;
        break;
    }

    if (now_equip > -1)
    {
        getChild(now_equip)->getPosition(x,y);
        Font::getInstance()->draw("装",
            SS_UI_ITEM_ZHUANG_TEXT_SIZE,
            x+ SS_UI_ITEM_ZHUANG_TEXT_POS_X, 
            y+ SS_UI_ITEM_ZHUANG_TEXT_POS_Y,
            color_red);
    }

    switch (role->HJH_T)
    {
    case 0:
        break;
    case 30:
        now_swear = 7;
        break;
    case 75:
        now_swear = 8;
        break;
    case 145:
        now_swear = 9;
        break;
    case 200:
        now_swear = 10;
        break;
    }

    if (now_swear > -1)
    {
        getChild(now_swear)->getPosition(x, y);
        Font::getInstance()->draw("装",
            SS_UI_ITEM_ZHUANG_TEXT_SIZE,
            x + SS_UI_ITEM_ZHUANG_TEXT_POS_X,
            y + SS_UI_ITEM_ZHUANG_TEXT_POS_Y,
            color_red);
    }
}


