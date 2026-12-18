#include "KYS2BattleSceneTBG.h"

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

KYS2BattleSceneTBG::KYS2BattleSceneTBG()
{
    full_window_ = 1;
    tirgger_event = 65;  //战斗中触发的事件
    state_ = ROLE_START;

    bg_x = UI_BATTLEINS_BG_POS_X;
    bg_y = UI_BATTLEINS_BG_POS_Y;
    tbg_x = UI_BATTLE_TBG_POS_X;
    tbg_y = UI_BATTLE_TBG_POS_Y;
    role_x = UI_BATTLE_ROLE_POS_X;
    role_y = UI_BATTLE_ROLE_POS_Y;

}

KYS2BattleSceneTBG::~KYS2BattleSceneTBG()
{
}

void KYS2BattleSceneTBG::updateRoleFrame()
{
    int tmp_frame;

    if (state_ == ROLE_START)
    {
        if (true_role_frame < role_pre_frame)
        {
            now_role_frame += 1;
            tmp_frame = now_role_frame / delay;
            true_role_frame = tmp_frame;
            
            if (true_role_frame > role_pre_frame - 1)
            {
                true_role_frame = 0;
                now_role_frame = 0;
            }
        }
    }
    else if (state_ == TBG_KFDF)
    {
        if (true_role_frame < role_pre_frame)
        {
            now_role_frame += 1;
            tmp_frame = now_role_frame / delay;
            true_role_frame = tmp_frame;

            if (true_role_frame > role_pre_frame - 1)
            {
                true_role_frame = 0;
                now_role_frame = 0;
            }
        }

        else if (true_role_frame < role_gg_frame)
        {
            now_role_frame += 1;
            tmp_frame = now_role_frame - role_pre_frame;
            tmp_frame = tmp_frame / delay;
            true_role_frame = role_pre_frame+tmp_frame;
            if (true_role_frame > role_gg_frame - 1)
            {
                true_role_frame = role_gg_frame;
                now_role_frame = role_gg_frame;
            }
        }
    }

    else if (state_ == TBG_EXIT)
    {
        if (true_role_frame < role_gg_frame)
        {
            now_role_frame += 1;
            tmp_frame = now_role_frame - role_pre_frame;
            tmp_frame = tmp_frame / delay;
            true_role_frame = role_pre_frame+tmp_frame;
            if (true_role_frame > role_gg_frame - 1)
            {
                true_role_frame = role_gg_frame;
                now_role_frame = role_gg_frame;
            }
        }
    }

    //由事件更新
    else if (state_ == ROLE_EXIT)
    {

    }
}

void KYS2BattleSceneTBG::updateTBGFrame()
{

    int tmp_frame;
    if (state_ == ROLE_START)
    {
        if (true_tbg_frame < tbg_total_frame)
        {
            now_tbg_frame = (now_tbg_frame + 1);
            tmp_frame = now_tbg_frame - tbg_start_frame;
            tmp_frame = tmp_frame / delay;
            true_tbg_frame = tbg_start_frame + tmp_frame;

            if (true_tbg_frame > tbg_total_frame - 1)
            {
                true_tbg_frame = tbg_start_frame;
                now_tbg_frame = tbg_start_frame;
            }
        }
    }
    else if (state_ == TBG_KFDF)
    {
        if (true_tbg_frame < tbg_total_frame)
        {
            now_tbg_frame = (now_tbg_frame + 1);
            tmp_frame = now_tbg_frame - tbg_start_frame;
            tmp_frame = tmp_frame / delay;
            true_tbg_frame = tbg_start_frame + tmp_frame;

            if (true_tbg_frame > tbg_total_frame - 1)
            {
                true_tbg_frame = tbg_start_frame;
                now_tbg_frame = tbg_start_frame;
            }
        }
    }

    //不更新
    else if (state_ == TBG_EXIT)
    {

    }

    else if (state_ == ROLE_EXIT)
    {

    }
}


void KYS2BattleSceneTBG::draw()
{
    //画战斗地图位置
    Engine::getInstance()->fillColor({ 0,0,0,255 }, 0, 0, 600, 480);

    //
    TextureManager::getInstance()->renderTexture("battle_ins",
        0, bg_x,bg_y);

    updateRoleFrame();
    updateTBGFrame();
    //画田伯光位置
    TextureManager::getInstance()->renderTexture("battle_tbg",
        true_tbg_frame, tbg_x, tbg_y);

    //画主角
    TextureManager::getInstance()->renderTexture("battle_tbg",
        true_role_frame, role_x, role_y);

}


void KYS2BattleSceneTBG::dealEvent(BP_Event& e)
{

    if (now_frame < 3)
    {
        now_frame++;
        return;
    }
    
    if (tirgger_event != -1)
    {
        KYS2Event::getInstance()->callKYS2Event(tirgger_event,this);
        tirgger_event = -1;
    }

    setExit(true);
}

void KYS2BattleSceneTBG::onEntrance()
{
    lightScene();
}

void KYS2BattleSceneTBG::onExit()
{
}

void KYS2BattleSceneTBG::onPressedCancel()
{
}
