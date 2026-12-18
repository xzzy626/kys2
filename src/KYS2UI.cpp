#include "KYS2UI.h"
#include "Font.h"
#include "GameUtil.h"
#include "Save.h"
#include "game_data.h"
#include "KYS2Button.h"
//#include "KYS2UIRoleProp.h"
//#include "KYS2UIMagic.h"

KYS2UI::KYS2UI()
{
    property_ui = std::make_shared<KYS2UIRoleProp>(SS_UI_WHOLE_POS_X, SS_UI_WHOLE_POS_Y);
    property_ui->setVisible(false);
    addChild(property_ui);

    magic_ui = std::make_shared<KYS2UIMagic>(SS_UI_WHOLE_POS_X, SS_UI_WHOLE_POS_Y);
    magic_ui->setVisible(false);
    magic_ui->forceActiveChild(0);

    item_ui = std::make_shared<KYS2UI_Item>(SS_UI_WHOLE_POS_X, SS_UI_WHOLE_POS_Y);
    item_ui->setVisible(false);
    item_ui->forceActiveChild(0);

    neigong_ui = std::make_shared<KYS2UINeigong>(SS_UI_WHOLE_POS_X, SS_UI_WHOLE_POS_Y);
    neigong_ui->setVisible(false);

    cancel_ui = std::make_shared<KYS2UICancel>(SS_UI_WHOLE_POS_X, SS_UI_WHOLE_POS_Y);
    cancel_ui->setVisible(false);

    save_ui = std::make_shared<KYS2UISave>(SS_UI_WHOLE_POS_X, SS_UI_WHOLE_POS_Y);
    save_ui->setVisible(false);

    auto property_button = std::make_shared<KYS2Button>(x_+SS_UI_NEXT_LEVEL_POS_X,
        y_+SS_UI_NEXT_LEVEL_POS_Y, SS_UI_NEXT_LEVEL_W,SS_UI_NEXT_LEVEL_H);
    addChild(property_button);

    auto magic_button = std::make_shared<KYS2Button>(x_ + SS_UI_NEXT_LEVEL_POS_X+
        NEXT_LEVEL_STEP_X,
        y_ + SS_UI_NEXT_LEVEL_POS_Y, SS_UI_NEXT_LEVEL_W, SS_UI_NEXT_LEVEL_H);
    addChild(magic_button);

    auto item_button = std::make_shared<KYS2Button>(x_ + SS_UI_NEXT_LEVEL_POS_X +
        2*NEXT_LEVEL_STEP_X,
        y_ + SS_UI_NEXT_LEVEL_POS_Y, SS_UI_NEXT_LEVEL_W, SS_UI_NEXT_LEVEL_H);
    addChild(item_button);

    auto neigong_button = std::make_shared<KYS2Button>(x_ + SS_UI_NEXT_LEVEL_POS_X +
        3 * NEXT_LEVEL_STEP_X,
        y_ + SS_UI_NEXT_LEVEL_POS_Y, SS_UI_NEXT_LEVEL_W, SS_UI_NEXT_LEVEL_H);
    addChild(neigong_button);

    auto save_button = std::make_shared<KYS2Button>(x_ + SS_UI_NEXT_LEVEL_POS_X +
        4 * NEXT_LEVEL_STEP_X,
        y_ + SS_UI_NEXT_LEVEL_POS_Y, SS_UI_NEXT_LEVEL_W, SS_UI_NEXT_LEVEL_H);
    addChild(save_button);

    auto cancel_button = std::make_shared<KYS2Button>(x_ + SS_UI_NEXT_LEVEL_POS_X +
        5 * NEXT_LEVEL_STEP_X,
        y_ + SS_UI_NEXT_LEVEL_POS_Y, SS_UI_NEXT_LEVEL_W, SS_UI_NEXT_LEVEL_H);
    addChild(cancel_button);
}

KYS2UI::KYS2UI(int pos_x, int pos_y) :KYS2UI()
{
    setPosition(pos_x,pos_y);
}

KYS2UI::~KYS2UI()
{
}

/*
void KYS2UI::onEntrance()
{
}
*/

void KYS2UI::dealEvent(BP_Event& e)
{

    if (e.type == BP_MOUSEBUTTONUP)
    {
        if (getChild(1)->state_ == NodePress)
        {
            property_ui->setVisible(true);
            childs_[0] = property_ui;
        }
        else if (getChild(2)->state_ == NodePress)
        {
            magic_ui->setVisible(true);
            magic_ui->forceActiveChild(0);
            childs_[0] = magic_ui;
        }
        else if (getChild(3)->state_ == NodePress)
        {
            item_ui->setVisible(true);
            item_ui->forceActiveChild(0);
            childs_[0] = item_ui;
        }
        else if (getChild(4)->state_ == NodePress)
        {
            neigong_ui->setVisible(true);
            childs_[0] = neigong_ui;
        }
        else if (getChild(5)->state_ == NodePress)
        {
            save_ui->setVisible(true);
            childs_[0] = save_ui;
        }
        else if (getChild(6)->state_ == NodePress)
        {
            cancel_ui->setVisible(true);
            //magic_ui->forceActiveChild(0);
            childs_[0] = cancel_ui;
        }
    }
    
}

void KYS2UI::draw()
{
    TextureManager::getInstance()->renderTexture("title", 3, x_+ SS_UI_POS_X,
        y_+ SS_UI_POS_Y, { 255, 255, 255, 255 }, 255);

    TextureManager::getInstance()->renderTexture("title", 4, x_ + SS_UI_HEAD_POS_X,
        y_ + SS_UI_HEAD_POS_Y, { 255, 255, 255, 255 }, 255);

    //姓名
    Font::getInstance()->draw(Save::getInstance()->getKYS2Role(0)->Name,
        SS_UI_NAME_SIZE,x_+ SS_UI_NAME_POS_X,y_+ SS_UI_NAME_POS_Y,
        {0,0,0,255},255);

    //称号
    Font::getInstance()->draw(Save::getInstance()->getKYS2Role(0)->Chenhao,
        SS_UI_CHENHAO_SIZE, x_ + SS_UI_CHENHAO_POS_X, y_ + SS_UI_CHENHAO_POS_Y,
        { 0,0,0,255 }, 255);

    //生命
    Font::getInstance()->draw("生命",
        SS_UI_HP_SIZE, x_ + SS_UI_HP_POS_X, y_ + SS_UI_HP_POS_Y,
        { 0,0,0,255 }, 255);

    //内力
    Font::getInstance()->draw("内力",
        SS_UI_HP_SIZE, x_ + SS_UI_MP_POS_X, y_ + SS_UI_MP_POS_Y,
        { 0,0,0,255 }, 255);

    //经验值
    Font::getInstance()->draw("经验",
        SS_UI_HP_SIZE, x_ + SS_UI_JYZ_POS_X, y_ + SS_UI_JYZ_POS_Y,
        { 0,0,0,255 }, 255);

    //画出三个长条
    TextureManager::getInstance()->renderTexture("title", 5, x_ + SS_UI_HP_LINE_POS_X,
        y_ + SS_UI_HP_LINE_POS_Y, { 255, 255, 255, 255 }, 255);

    TextureManager::getInstance()->renderTexture("title", 5, x_ + SS_UI_MP_LINE_POS_X,
        y_ + SS_UI_MP_LINE_POS_Y, { 255, 255, 255, 255 }, 255);

    TextureManager::getInstance()->renderTexture("title", 5, x_ + SS_UI_JYZ_LINE_POS_X,
        y_ + SS_UI_JYZ_LINE_POS_Y, { 255, 255, 255, 255 }, 255);

    TextureManager::getInstance()->renderTexture("title", 6, x_ + SS_UI_NEXT_LEVEL_POS_X,
        y_ + SS_UI_NEXT_LEVEL_POS_Y, { 255, 255, 255, 255 }, 255);
}

/*
static const int SS_UI_POS_X = 4;
static const int SS_UI_POS_Y = 3;
static const int SS_UI_NAME_POS_X = 57;
static const int SS_UI_NAME_POS_Y = 14;
static const int SS_UI_NAME_SIZE = 23;
static const int SS_UI_CHENHAO_POS_X = 115;
static const int SS_UI_CHENHAO_POS_Y = 13;
static const int SS_UI_CHENHAO_SIZE = 13;

static const int SS_UI_HEAD_POS_X = 16;
static const int SS_UI_HEAD_POS_Y = 17;

static const int SS_UI_HP_POS_X = 55;
static const int SS_UI_HP_POS_Y = 34;
static const int SS_UI_HP_LINE_POS_X = 90;
static const int SS_UI_HP_LINE_POS_Y = 38;

static const int SS_UI_MP_POS_X = 55;
static const int SS_UI_MP_POS_Y = 46;
static const int SS_UI_MP_LINE_POS_X = 90;
static const int SS_UI_MP_LINE_POS_Y = 49;

static const int SS_UI_JYZ_POS_X = 55;
static const int SS_UI_JYZ_POS_Y = 58;
static const int SS_UI_JYZ_LINE_POS_X = 90;
static const int SS_UI_JYZ_LINE_POS_Y = 61;

static const int SS_UI_HP_SIZE = 11;

static const int SS_UI_NEXT_LEVEL_POS_X = 7;
static const int SS_UI_NEXT_LEVEL_POS_Y = 80;

static const int SS_UI_NEXT_LEVEL_W = 27;
static const int SS_UI_NEXT_LEVEL_H = 31;
*/