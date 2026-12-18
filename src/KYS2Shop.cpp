#include "KYS2Shop.h"
#include "Engine.h"
#include "Font.h"
#include "PotConv.h"
#include <iostream>
#include <string>
#include "KYS2Button.h"
#include "Save.h"
#include "KYS2TextBox.h"

KYS2Shop::KYS2Shop()
{
//铁剑，布衣，铁甲，飞镖
// 玉真散，九转熊蛇丸，九花玉露丸
// 关外白酒，犀角杯，葡萄酒，夜光杯
//药王神篇，含沙射影，金蛇秘籍
    setPosition(UI_SHOP_RECT_POS_X, UI_SHOP_RECT_POS_Y);

    each_type_start_num[0] = 0;
    each_type_start_num[1] = 4;
    each_type_start_num[2] = 7;
    each_type_start_num[3] = 11;
    each_type_start_num[4] = 14;

    tip_box = std::make_shared<KYS2Tip>(UI_SHOP_NORMAL_TIP_RECT_POS_X,
        UI_SHOP_NORMAL_TIP_RECT_POS_Y, UI_SHOP_NORMAL_TIP_TEXT_POS_X,
        UI_SHOP_NORMAL_TIP_TEXT_POS_Y,
        UI_SHOP_NORMAL_TIP_RECT_W, UI_SHOP_NORMAL_TIP_RECT_H,
        1, UI_SHOP_NORMAL_TIP_TEXT_SIZE);
}

void KYS2Shop::setHeadID(int id) {
    shop_id = id;
    shop_count = each_type_start_num[shop_id + 1] - each_type_start_num[shop_id];
    auto save = Save::getInstance();

    //hehe 这一句会把离开按钮清掉，无语
    if (!childs_.empty())
        clearChilds();

    auto button_exit = std::make_shared<KYS2Button>(UI_SHOP_CANCEL_POS_X,
        UI_SHOP_CANCEL_POS_Y, UI_SHOP_CANCEL_W, UI_SHOP_CANCEL_H,
        -1, UI_SHOP_ITEM_TEX_ID, UI_SHOP_ITEM_TEX_ID);
    button_exit->setText("离开");
    button_exit->setFontSize(UI_SHOP_CANCEL_TEXT_SIZE);
    addChild(button_exit);

    int start_num = each_type_start_num[shop_id];
    std::string name;
    std::string introd;
    int price;
    
    
    for (int i = 0; i < shop_count; i++)
    {
        auto button_item = std::make_shared<KYS2Button>(UI_SHOP_FIRST_ITEM_POS_X,
            UI_SHOP_FIRST_ITEM_POS_Y+i* UI_SHOP_ITEM_STEP_H, 
            UI_SHOP_ITEM_W, UI_SHOP_ITEM_H,
            -1, UI_SHOP_ITEM_TEX_ID, UI_SHOP_ITEM_TEX_ID);

        button_item->setFontSize(UI_SHOP_ITEM_TEXT_SIZE);
        addChild(button_item);
        auto items = save->getKYS2Shop(start_num+i);
        name = items->Name;
        introd = items->intro;
        price = items->price;
        button_item->setText(fmt1::format("{}    {}   {}",
            name, introd, price));
    }
    
}

void KYS2Shop::dealEvent(BP_Event& e)
{
    int active_id = -1;
    auto role = Save::getInstance()->getKYS2Role(0);
    if (e.type == BP_MOUSEBUTTONUP)
    {
        if (active_child_ >= 0 && active_child_ <= shop_count)
        {
            if (active_child_ > 0)
                active_id = each_type_start_num[shop_id] + active_child_ - 1;
            if (getChild(active_child_)->state_ == NodePress)
            {
                //取消按钮被clear，导致这里的逻辑必然出错
                if (active_id == -1)
                {
                    setExit(true);
                }
                else if (active_id >= 0)
                {
                    buyProcess(active_id);
                }
            }
        }
    }
}

void KYS2Shop::buyProcess(int id)
{
    auto item = Save::getInstance()->getKYS2Shop(id);
    auto role = Save::getInstance()->getKYS2Role(0);
    std::string name = item->Name;
    int price = item->price;

    setVisible(false);
    tip_box->setText(fmt1::format("你真的要购买{}吗",name));
    int r=tip_box->run();

    //取消购买则返回，或许直接返回更好
    //这里设置只能从商品主界面退出，与游戏实现略有不同
    if (r == 1)
    {
        setVisible(true);
        return;
    }
    else
    {
        if (role->Y_Z < price)
        {
            tip_box->setText("你所带的银两不足。");
            tip_box->setType(2);
            tip_box->run();
            setVisible(true);
        }
        else
        {
            buyProcess1(id,price);
        }
    }

}

void KYS2Shop::buyProcess1(int id, int price)
{
    auto item = Save::getInstance()->getKYS2Shop(id);
    auto role = Save::getInstance()->getKYS2Role(0);
    std::string name = item->Name;

    //接下来只需处理具体步骤，后设定game_data具体参数，
    //处理kysshop的draw实现
    //设定kys_shop具体数据
    //调整resource资源文件即可
    //铁剑，布衣，铁甲，飞镖
    // 玉真散，九转熊蛇丸，九花玉露丸
    // 关外白酒，犀角杯，葡萄酒，夜光杯
    //药王神篇，含沙射影，金蛇秘籍
    if (id == 0)
    {
        if (role->no_tj == 1)
        {
            tip_box->setText("此物品不可重复购买。");
            tip_box->setType(2);
            tip_box->run();
            
        }
        else
        {
            role->no_tj = 1;
            role->Y_Z -= price;
        }
    }

    else if (id == 1)
    {
        if (role->no_by == 1)
        {
            tip_box->setText("此物品不可重复购买。");
            tip_box->setType(2);
            tip_box->run();

        }
        else
        {
            role->no_by = 1;
            role->Y_Z -= price;
        }
    }

    else if (id == 2)
    {
        if (role->no_tiejia == 1)
        {
            tip_box->setText("此物品不可重复购买。");
            tip_box->setType(2);
            tip_box->run();

        }
        else
        {
            role->no_tiejia = 1;
            role->Y_Z -= price;
        }
    }

    else if (id == 3)
    {
        {
            role->no_fb += 1;
            role->Y_Z -= price;
        }
    }

    else if (id == 4)
    {
        {
            role->no_yzs += 1;
            role->Y_Z -= price;
        }
    }

    else if (id == 5)
    {
        {
            role->no_jzxsw += 1;
            role->Y_Z -= price;
        }
    }

    else if (id == 6)
    {
        {
            role->no_jhylw += 1;
            role->Y_Z -= price;
        }
    }

    else if (id == 7)
    {
        if (role->no_gwbj == 1)
        {
            tip_box->setText("此物品不可重复购买。");
            tip_box->setType(2);
            tip_box->run();

        }
        else
        {
            role->no_gwbj = 1;
            role->Y_Z -= price;
        }
    }

    else if (id == 8)
    {
        if (role->no_xjb == 1)
        {
            tip_box->setText("此物品不可重复购买。");
            tip_box->setType(2);
            tip_box->run();

        }
        else
        {
            role->no_xjb = 1;
            role->Y_Z -= price;
        }
    }

    else if (id == 9)
    {
        if (role->no_ptj == 1)
        {
            tip_box->setText("此物品不可重复购买。");
            tip_box->setType(2);
            tip_box->run();

        }
        else
        {
            role->no_ptj = 1;
            role->Y_Z -= price;
        }
    }

    else if (id == 10)
    {
        if (role->no_ygb == 1)
        {
            tip_box->setText("此物品不可重复购买。");
            tip_box->setType(2);
            tip_box->run();

        }
        else
        {
            role->no_ygb = 1;
            role->Y_Z -= price;
        }
    }

    else if (id == 11)
    {
        if (role->lv_yaowangxf > -1)
        {
            tip_box->setText("此物品不可重复购买。");
            tip_box->setType(2);
            tip_box->run();

        }
        else
        {
            role->lv_yaowangxf = 0;
            role->Y_Z -= price;
        }
    }

    else if (id == 12)
    {
        if (role->lv_hanshaxf >-1)
        {
            tip_box->setText("此物品不可重复购买。");
            tip_box->setType(2);
            tip_box->run();

        }
        else
        {
            role->lv_hanshaxf = 0;
            role->Y_Z -= price;
        }
    }

    else if (id == 13)
    {
        if (role->lv_jinshe >0)
        {
            tip_box->setText("此物品不可重复购买。");
            tip_box->setType(2);
            tip_box->run();

        }
        else
        {
            role->no_jsj = 1;
            role->lv_jinshe = 1;
            role->exp_jinshe = 0;
            role->Y_Z -= price;
        }
    }

    setVisible(true);
}

void KYS2Shop::draw()
{
    //接下来只需处理具体步骤，后设定game_data具体参数，
//处理kysshop的draw实现
//设定kys_shop具体数据
//调整resource资源文件即可
    //画外框
    auto role = Save::getInstance()->getKYS2Role(0);
    TextureManager::getInstance()->renderTexture("title", UI_SHOP_RECT_TEX_ID,
        x_,y_);

    //写本期最新推荐产品
    Font::getInstance()->draw("本期最新推荐产品", UI_SHOP_FIRST_TEXT_SIZE,
        UI_SHOP_FIRST_TEXT_POS_X, UI_SHOP_FIRST_TEXT_POS_Y,
        {255,0,0,255});

    Font::getInstance()->draw("名称    介绍     售价", 
        UI_SHOP_SECOND_TEXT_SIZE,
        UI_SHOP_SECOND_TEXT_POS_X, UI_SHOP_SECOND_TEXT_POS_Y,
        { 0,0,0,255 });

    //所剩银两：
    Font::getInstance()->draw(fmt1::format("所剩银两:{}", role->Y_Z),
        UI_SHOP_YZ_TEXT_SIZE,
        UI_SHOP_YZ_TEXT_POS_X, UI_SHOP_YZ_TEXT_POS_Y,
        { 0,0,0,255 });
}

void KYS2Shop::onPressedOK()
{

}
