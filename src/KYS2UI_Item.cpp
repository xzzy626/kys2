#include "KYS2UI_Item.h"
#include "Font.h"
#include "PotConv.h"
#include "KYS2Button.h"
#include "game_data.h"
#include "Save.h"


KYS2UI_Item::KYS2UI_Item()
{
    equip_ui = std::make_shared<KYS2UIEquip>(SS_UI_WHOLE_POS_X,SS_UI_WHOLE_POS_Y);
    equip_ui->setVisible(true);
    addChild(equip_ui);

    dan_ui = std::make_shared<KYS2UIDan>(SS_UI_WHOLE_POS_X, SS_UI_WHOLE_POS_Y);
    dan_ui->setVisible(false);

    plot_ui = std::make_shared<KYS2UIPlot>(SS_UI_WHOLE_POS_X, SS_UI_WHOLE_POS_Y);
    plot_ui->setVisible(false);

    auto ui_item_button_equip = std::make_shared<KYS2Button>(SS_UI_ITEM_EQUIP_BUTTON_POS_X,
        SS_UI_ITEM_EQUIP_BUTTON_POS_Y, SS_UI_ITEM_EQUIP_BUTTON_W,
        SS_UI_ITEM_EQUIP_BUTTON_H);
    addChild(ui_item_button_equip);

    auto ui_item_button_dan = std::make_shared<KYS2Button>(SS_UI_ITEM_EQUIP_BUTTON_POS_X+
        SS_UI_ITEM_EQUIP_X_STEP,
        SS_UI_ITEM_EQUIP_BUTTON_POS_Y, SS_UI_ITEM_EQUIP_BUTTON_W,
        SS_UI_ITEM_EQUIP_BUTTON_H);
    addChild(ui_item_button_dan);

    auto ui_item_button_plot = std::make_shared<KYS2Button>(SS_UI_ITEM_EQUIP_BUTTON_POS_X +
        2*SS_UI_ITEM_EQUIP_X_STEP,
        SS_UI_ITEM_EQUIP_BUTTON_POS_Y, SS_UI_ITEM_EQUIP_BUTTON_W,
        SS_UI_ITEM_EQUIP_BUTTON_H);
    addChild(ui_item_button_plot);

    auto ui_item_button_cancel = std::make_shared<KYS2Button>(SS_UI_ITEM_CANCEL_BUTTON_POS_X,
        SS_UI_ITEM_CANCEL_BUTTON_POS_Y, SS_UI_ITEM_CANCEL_BUTTON_W,
        SS_UI_ITEM_CANCEL_BUTTON_H);
    addChild(ui_item_button_cancel);
}

KYS2UI_Item::KYS2UI_Item(int pos_x, int pos_y) : KYS2UI_Item()
{
    setPosition(pos_x, pos_y);
}


KYS2UI_Item::~KYS2UI_Item()
{
}

void KYS2UI_Item::dealEvent(BP_Event& e)
{
    result_ = -1;
    if (e.type == BP_MOUSEBUTTONUP)
    {
        if (getChild(1)->state_ == NodePress)
        {
            equip_ui->setVisible(true);
            childs_[0] = equip_ui;
        }
        else if (getChild(2)->state_ == NodePress)
        {
            dan_ui->setVisible(true);
            childs_[0] = dan_ui;
        }
        else if (getChild(3)->state_ == NodePress)
        {
            plot_ui->setVisible(true);
            childs_[0] = plot_ui;
        }
        else if (getChild(4)->state_ == NodePress)
        {
            setVisible(false);
        }
    }
}


void KYS2UI_Item::draw()
{
    TextureManager::getInstance()->renderTexture("title",
        15,SS_UI_ITEM_RECT_POS_X, SS_UI_ITEM_RECT_POS_Y);
}

void KYS2UI_Item::forceActiveChild()
{
    for (int i = 0; i < childs_.size(); i++)
    {
        childs_[i]->setState(NodeNormal);
        if (i == active_child_)
        {
            childs_[i]->setState(NodePress);
        }
    }
}

int KYS2UI_Item::checkChildState()
{
    int r = -1;
    for (int i = 0; i < getChildCount(); i++)
    {
        if (getChild(i)->getState() == NodePress)
        {
            r = i;
        }
    }
    return r;
}

