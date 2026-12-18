#include "KYS2Effect.h"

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

KYS2Effect::KYS2Effect(KYS2BattleScene* b)
{

    battle_scene_ = b;
    shanhai_text = std::make_shared<KYS2BattleShanhaiText>(battle_scene_);
    shanhai_text->setTextColor({ 255,0,0,255 });
    shanhai_text->setFontSize(20);
    //shanhai_text->setFrame(shanghai_total_frame);
    shanhai_text->setSEPosition(400, 200, 400, 170);
    shanhai_text->setFontSize(40);
    shanhai_text->setVisible(false);

    addChild(shanhai_text);

    magic_name=std::make_shared<KYS2MagicName>();
    magic_name->setPosition(301,63);
    magic_name->setTextPosition(368,86);
    magic_name->setNameRunState(0);
    addChild(magic_name);
}

KYS2Effect::~KYS2Effect()
{
}

void KYS2Effect::setType(int t)
{
    type_ = t;
    if (type_ == 1)
    {
        shanhai_text->setSEPosition(145, 110, 145, 70);
        shanhai_text->setshanhai_type(1);
    }
}


void KYS2Effect::setEffectRunState(int s) {
    effect_run_state =
        static_cast<STATE_EFFECT_IF_RUN>(s);

    magic_name->setNameRunState(s);
}

void KYS2Effect::setTotalFrame(int f) {
    total_frame = f;
    total_frame *= delay;
    magic_name->setTotalFrame(f);
}


void KYS2Effect::setid(int i)
{
    id = i;
    path = fmt1::format("battlescene/effect/effect{:003}", id);

    magic_name->setid(i);

}

int KYS2Effect::computeID()
{
    int id_result;
    id_result = now_frame / delay;

    return id_result;
}


void KYS2Effect::draw()
{
    updateState();
    if (effect_run_state != STOP)
    {
        id = computeID();
        TextureManager::getInstance()->renderTexture(path,
            id, x_, y_);
    }

}

void KYS2Effect::updateState()
{
    if (effect_run_state != STOP)
    {
        if (now_frame == shanghai_start_frame)
        {
            shanhai_text->setVisible(true);

            if (type_ == 0)
                shanhai_text->setshanhai(battle_scene_->get_shanhai());
            else
                shanhai_text->setshanhai(battle_scene_->
                    get_role_magic_shanhai(id));

            shanhai_text->setType(1);

            shanhai_text->setFrame(shanghai_total_frame);
        }
        if (now_frame >= total_frame)
        {
            effect_run_state = STOP;
            now_frame = 0;

            if (type_ == 0)
                battle_scene_->di_qicao->reset();
            else
                battle_scene_->role_qicao->reset();

            return;
        }

        now_frame++;

    }
}


void KYS2Effect::dealEvent(BP_Event& e)
{

    /*
    if (e.type == BP_MOUSEBUTTONUP)
    {

        setExit(true);

    }
    */
}


void KYS2Effect::onEntrance()
{
    //lightScene();
}

void KYS2Effect::onExit()
{
}
