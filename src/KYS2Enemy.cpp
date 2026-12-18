#include "KYS2Enemy.h"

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

KYS2Enemy::KYS2Enemy(KYS2BattleScene* b)
{
    
    battle_scene_ = b;
    shanhai_text = std::make_shared<KYS2BattleShanhaiText>(battle_scene_);
    shanhai_text->setTextColor({255,0,0,255});
    shanhai_text->setFontSize(20);
    //shanhai_text->setFrame(shanghai_total_frame);
    shanhai_text->setSEPosition(400,200,400,170);
    shanhai_text->setFontSize(40);
    shanhai_text->setVisible(false);
    
    addChild(shanhai_text);
}

KYS2Enemy::~KYS2Enemy()
{
}

void KYS2Enemy::setType(int t)
{
    type_ = t;
    if (type_ == 1)
    {
        shanhai_text->setSEPosition(145,110, 145, 70);
        shanhai_text->setshanhai_type(1);
    }
}

void KYS2Enemy::setid(int i)
{ 
    id = i; 
    path = fmt1::format("battlescene/fight/fight{:003}", id);

}

int KYS2Enemy::computeID()
{
    int id_result;
    if (enemy_state == WAIT)
    {
        id_result = now_frame / delay + wait_start_id;
    }
    else if (enemy_state == NORMAL_ATTACK)
    {
        id_result = now_frame / delay + attack_start_id;
    }
    else if (enemy_state == MAGIC_ATTACK)
    {
        id_result = now_frame / delay + magic_start_id;
    }
    else if (enemy_state == DEAD)
    {
        id_result = now_frame / delay + dead_start_id;
    }

    return id_result;
}

//0，8，8，17，0，0，25，5
void KYS2Enemy::setEachCond(int x1, int y1, int x2, int y2, int x3, int y3,
    int x4, int y4)
{
    wait_start_id = x1;
    wait_frame = y1*delay;

    attack_start_id = x2;
    attack_frame = y2 * delay;

    magic_start_id = x3;
    magic_frame = y3 * delay;

    dead_start_id = x4;
    dead_frame = y4 * delay;
}

void KYS2Enemy::draw()
{
    updateState();
    id = computeID();
    TextureManager::getInstance()->renderTexture(path,
        id,x_,y_);

}


void KYS2Enemy::updateState()
{
    if (enemy_run_state != STOP)
    {
        now_frame++;
        if (enemy_state == WAIT)
        {
            if (now_frame >= wait_frame)
                now_frame = 0;

            if (type_ == 0)//type为0则自动行动
            {
                if (battle_scene_->di_qicao->getQicaoLevel() == 1)
                {
                    int i = rand_.rand_int(10);
                    if (i > 6 && magic_frame > 0)
                    {
                        now_frame = 0;
                        enemy_state = MAGIC_ATTACK;
                    }
                    else
                    {
                        now_frame = 0;
                        enemy_state = NORMAL_ATTACK;
                    }
                }
            }
        }

        else if (enemy_state == NORMAL_ATTACK)
        {
            if (now_frame == shanghai_start_frame)
            {
                shanhai_text->setVisible(true);

                if (type_ == 0)
                    shanhai_text->setshanhai(battle_scene_->get_shanhai());
                else
                    shanhai_text->setshanhai(battle_scene_->
                        get_role_attack_shanhai());

                shanhai_text->setType(1);

                shanhai_text->setFrame(shanghai_total_frame);
            }
            if (now_frame >= attack_frame)
            {
                enemy_state = WAIT;
                now_frame = 0;

                if (type_ == 0)
                    battle_scene_->di_qicao->reset();
                else
                    battle_scene_->role_qicao->reset();
            }
        }

        else if (enemy_state == MAGIC_ATTACK)
        {
            if (now_frame >= magic_frame)
            {
                enemy_state = WAIT;
                now_frame = 0;

                //无需重置，由effect层进行重置
                //battle_scene_->di_qicao->reset();
            }
        }

        else if (enemy_state == DEAD)
        {
            if (now_frame >= dead_frame)
            {
                now_frame = dead_frame-1;
                //这里无需重置，只需stop
                //battle_scene_->di_qicao->reset();
            }
        }
    }
}

void KYS2Enemy::dealEvent(BP_Event& e)
{
    /*
    if (e.type == BP_MOUSEBUTTONUP)
    {

        setExit(true);

    }
    */
}

void KYS2Enemy::sub_dsm(int sh)
{ 
    battle_scene_->dec_dsm(sh); 
}


void KYS2Enemy::sub_dnl(int sh)
{ 
    battle_scene_->dec_dnl(sh); 
}

void KYS2Enemy::onEntrance()
{
    //lightScene();
}

void KYS2Enemy::onExit()
{
}
