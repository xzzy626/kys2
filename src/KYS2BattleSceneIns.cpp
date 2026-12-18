#include "KYS2BattleSceneIns.h"

#include <Timer.h>
#include <ctime>

#include "Console.h"
#include "GameUtil.h"
#include "Random.h"
#include "Save.h"
#include "SubScene.h"
#include "TextureManager.h"
#include "UI.h"
#include "UISave.h"
#include "filefunc.h"
#include "Engine.h"
//#include "KYS2MSButton.h"
#include "game_data.h"
#include "KYS2SubScene.h"
#include "KYS2Event.h"
#include "KYS2DrawNode.h"

KYS2BattleSceneIns::KYS2BattleSceneIns()
{
    full_window_ = 1;

    now_frame = 0;
    
    bg_x = UI_BATTLEINS_BG_POS_X;
    bg_y = UI_BATTLEINS_BG_POS_Y;

    tulv_x = UI_BATTLEINS_TULV_POS_X;
    tulv_y = UI_BATTLEINS_TULV_POS_Y;

    tulv_tx_x = UI_BATTLEINS_TULV_TX_POS_X;
    tulv_tx_y = UI_BATTLEINS_TULV_TX_POS_Y;

    tulv_hp_x = UI_BATTLEINS_TULV_HP_POS_X;
    tulv_hp_y = UI_BATTLEINS_TULV_HP_POS_Y;

    tulv_mp_x = UI_BATTLEINS_TULV_MP_POS_X;
    tulv_mp_y = UI_BATTLEINS_TULV_MP_POS_Y;

    tulv_qicao_x= UI_BATTLEINS_TULV_QICAO_POS_X;
    tulv_qicao_y= UI_BATTLEINS_TULV_QICAO_POS_Y;

    tx_w = UI_BATTLEINS_TX_W;
    tx_h = UI_BATTLEINS_TX_H;

    role_x = UI_BATTLEINS_ROLE_POS_X;
    role_y = UI_BATTLEINS_ROLE_POS_Y;

    role_tx_x = UI_BATTLEINS_ROLE_TX_POS_X;
    role_tx_y = UI_BATTLEINS_ROLE_TX_POS_Y;

    role_hp_x = UI_BATTLEINS_ROLE_HP_POS_X;
    role_hp_y = UI_BATTLEINS_ROLE_HP_POS_Y;

    role_mp_x = UI_BATTLEINS_ROLE_MP_POS_X;
    role_mp_y = UI_BATTLEINS_ROLE_MP_POS_Y;

    top_ui_x = UI_BATTLEINS_TOPUI_POS_X;
    top_ui_y = UI_BATTLEINS_TOPUI_POS_Y;

    down_ui_x = UI_BATTLEINS_DOWNUI_POS_X;
    down_ui_y = UI_BATTLEINS_DOWNUI_POS_Y;

    magic_icon_x = UI_BATTLEINS_MICON_POS_X;
    magic_icon_y = UI_BATTLEINS_MICON_POS_Y;

    tip_icon_x = {124,324,126,66,12,250,310,120,49,89};
    tip_icon_y = {21,21,82,343,408,379,429,380,424,463 };
    tip_icon_id = {46,47,48,49,50,51,52,53,54,55};

    tip_text_x = {26,19,20,20,18,20,24,20,20,20};
    tip_text_y = {105,103,103,103,102,103,104,103,104,100};

    tip_text_w = { 106,110,110,123,132,110,110,123,128,128 };
    tip_text_h = { 26,19,20,20,18,20,24,20,20,20 };

    tip_text = {"敌人的血量和内力.",
        " 主角的血量和内力.血量变空时,战斗失败.",
        "敌人的时间槽.槽满时,敌人即开始发动攻击.",
        "显示主角属性的按钮.",
        "在大地图遇敌战斗时,可用来逃跑.但是有可能失败.",
        "道具/招式切换按钮.",
        "普通攻击按钮,普通攻击亦可威力升级.",
        "招式类别选择按钮.",
        "招式按钮.未学到招式时,图标显示为封",
        "主角的气槽.发招时的必要条件是要先攒满一定长度的气槽"
    };

    tip_rect_x = { 4,4,4,4,4,4,4,4,4,4 };
    tip_rect_y = { 97,97,97,97,97,97,97,97,97,97 };

    tip_text_size = { 17,17,17,17,17,17,17,17,17,15 };
    
    tip_rect_id = 45;
    now_tip = 0;

    battle_tip = std::make_shared<KYS2DrawNode>();
    battle_tip->addPicInfo(tip_rect_id,tip_rect_x[now_tip],
        tip_rect_y[now_tip]);
    battle_tip->setAinfoPath(0,"title");
   
    battle_tip->addPicInfo(tip_icon_id[now_tip],
        tip_icon_x[now_tip],tip_icon_y[now_tip]);
    battle_tip->setAinfoPath(1, "title");

    battle_tip->addPicInfo(0,
        tip_text_x[now_tip], tip_text_y[now_tip]);
    battle_tip->setAinfoType(2,0);
    battle_tip->setAinfoText(2, tip_text[now_tip]);
    battle_tip->setAinfoTextWH(2, 
        tip_text_w[now_tip], tip_text_h[now_tip]);
    battle_tip->setAinfoColor(2,{255,0,0,255});

    addChild(battle_tip);

}

KYS2BattleSceneIns::~KYS2BattleSceneIns()
{
}

void KYS2BattleSceneIns::setDrawNode(int now_tip)
{
    battle_tip->setNumPicPosition(0, tip_rect_x[now_tip],
        tip_rect_y[now_tip]);

    battle_tip->setNumPicPosition(1, tip_icon_x[now_tip],
        tip_icon_y[now_tip]);
    battle_tip->setAinfoID(1, tip_icon_id[now_tip]);


    battle_tip->setAinfoText(2, tip_text[now_tip]);
    battle_tip->setAinfoTextWH(2, tip_text_w[now_tip], tip_text_h[now_tip]);
    battle_tip->setNumPicPosition(2, tip_text_x[now_tip], tip_text_y[now_tip]);
}

void KYS2BattleSceneIns::reset()
{
    now_tip = 0;
    setDrawNode(0);

}

void KYS2BattleSceneIns::draw()
{
    //画战斗地图位置
    Engine::getInstance()->fillColor({0,0,0,255},0,0,600,480);

    TextureManager::getInstance()->renderTexture("battle_ins", 
        0, bg_x, bg_y);

    //画秃驴
    TextureManager::getInstance()->renderTexture("battle_ins",
        1, tulv_x, tulv_y);

    //画主角
    TextureManager::getInstance()->renderTexture("battle_ins",
        2, role_x, role_y);

    //画顶部ui
    TextureManager::getInstance()->renderTexture("battle_ins",
        3, top_ui_x, top_ui_y);

    //画两人头像
    TextureManager::getInstance()->renderTexture("head",
        23, { tulv_tx_x, tulv_tx_y ,tx_w,tx_h});

    TextureManager::getInstance()->renderTexture("head",
        0, { role_tx_x, role_tx_y ,tx_w,tx_h });

    //画两人血条蓝条
    TextureManager::getInstance()->renderTexture("battle_ins",
        4, tulv_hp_x, tulv_hp_y);

    TextureManager::getInstance()->renderTexture("battle_ins",
        5, tulv_mp_x, tulv_mp_y);

    TextureManager::getInstance()->renderTexture("battle_ins",
        4, role_hp_x, role_hp_y);

    TextureManager::getInstance()->renderTexture("battle_ins",
        5, role_mp_x, role_mp_y);

    //画秃驴气槽
    TextureManager::getInstance()->renderTexture("battle_ins",
        6, tulv_qicao_x, tulv_qicao_y);

    //画底层ui
    TextureManager::getInstance()->renderTexture("battle_ins",
        7, down_ui_x, down_ui_y);

    TextureManager::getInstance()->renderTexture("battle_ins",
        8, magic_icon_x, magic_icon_y);
}


void KYS2BattleSceneIns::dealEvent(BP_Event& e)
{

    if (now_frame < 3)
    {
        now_frame++;
        return;
    }
    if (e.type == BP_MOUSEBUTTONUP)
    {
        if (now_tip < 9)
        {
            now_tip += 1;
            int tmp = now_tip;
            setDrawNode(tmp);
            drawAndPresent(3);
            now_frame = 0;
        }
        else
        {
            battle_tip->setVisible(false);
            setExit(true);
        }
    }
}

void KYS2BattleSceneIns::onEntrance()
{
    lightScene();
}

void KYS2BattleSceneIns::onExit()
{
}

void KYS2BattleSceneIns::onPressedCancel()
{
}
