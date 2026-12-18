#include "KYS2MainScene.h"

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

KYS2MainScene::KYS2MainScene()
{
    full_window_ = 1;
    /*   KYS2MSButton(int pos_x, int pos_y, int w, int h, int text_x, int text_y,
    int size, std::string text, int type = 0, int trigger_event =-1); */
    auto HengShanButton = std::make_shared<KYS2MSButton>(MS_HENYANG_POS_X, MS_HENYANG_POS_Y,
        MS_HENYANG_W, MS_HENYANG_H, MS_HENYANG_TEXT_X, MS_HENYANG_TEXT_Y,
        MS_HENYANG_TEXT_SIZE,"衡阳城",0, MS_HENYANG_EVENT);
    addChild(HengShanButton);
    MSButton_arr.push_back(HengShanButton);

    auto WuLiangButton = std::make_shared<KYS2MSButton>(MS_WULIANG_POS_X, MS_WULIANG_POS_Y,
        MS_WULIANG_W, MS_WULIANG_H, MS_WULIANG_TEXT_X, MS_WULIANG_TEXT_Y,
        MS_WULIANG_TEXT_SIZE, "无量山洞", 0, MS_WULIANG_EVENT);
    addChild(WuLiangButton);
    MSButton_arr.push_back(WuLiangButton);

    auto HomeButton = std::make_shared<KYS2MSButton>(MS_HOME_POS_X, MS_HOME_POS_Y,
        MS_HOME_W, MS_HOME_H, MS_HOME_TEXT_X, MS_HOME_TEXT_Y,
        MS_HOME_TEXT_SIZE, "主角家", 0, MS_HOME_EVENT);
    addChild(HomeButton);
    MSButton_arr.push_back(HomeButton);

    auto FWButton = std::make_shared<KYS2MSButton>(MS_FW_POS_X, MS_FW_POS_Y,
        MS_FW_W, MS_FW_H, MS_FW_TEXT_X, MS_FW_TEXT_Y,
        MS_FW_TEXT_SIZE, "福威镖局", 0, MS_FW_EVENT);
    addChild(FWButton);
    MSButton_arr.push_back(FWButton);

    auto PoMiaoButton = std::make_shared<KYS2MSButton>(MS_PoMiao_POS_X, 
        MS_PoMiao_POS_Y,
        MS_PoMiao_W, MS_PoMiao_H, MS_PoMiao_TEXT_X, MS_PoMiao_TEXT_Y,
        MS_PoMiao_TEXT_SIZE, "破庙", 0, MS_PoMiao_EVENT);
    addChild(PoMiaoButton);
    MSButton_arr.push_back(PoMiaoButton);

    auto SHaoLinButton = std::make_shared<KYS2MSButton>(MS_SHaoLin_POS_X,
        MS_SHaoLin_POS_Y,
        MS_SHaoLin_W, MS_SHaoLin_H, MS_SHaoLin_TEXT_X, MS_SHaoLin_TEXT_Y,
        MS_SHaoLin_TEXT_SIZE, "少林寺", 0, MS_SHaoLin_EVENT);
    addChild(SHaoLinButton);
    MSButton_arr.push_back(SHaoLinButton);

    auto wudangButton = std::make_shared<KYS2MSButton>(MS_wudang_POS_X,
        MS_wudang_POS_Y,
        MS_wudang_W, MS_wudang_H, MS_wudang_TEXT_X, MS_wudang_TEXT_Y,
        MS_wudang_TEXT_SIZE, "武当派", 0, MS_wudang_EVENT);
    addChild(wudangButton);
    MSButton_arr.push_back(wudangButton);

    auto huashanButton = std::make_shared<KYS2MSButton>(MS_huashan_POS_X,
        MS_huashan_POS_Y,
        MS_huashan_W, MS_huashan_H, MS_huashan_TEXT_X, MS_huashan_TEXT_Y,
        MS_huashan_TEXT_SIZE, "华山派", 0, MS_huashan_EVENT);
    addChild(huashanButton);
    MSButton_arr.push_back(huashanButton);


    auto mingjiaoButton = std::make_shared<KYS2MSButton>(MS_mingjiao_POS_X,
        MS_mingjiao_POS_Y,
        MS_mingjiao_W, MS_mingjiao_H, MS_mingjiao_TEXT_X, MS_mingjiao_TEXT_Y,
        MS_mingjiao_TEXT_SIZE, "明教总坛", 0, MS_mingjiao_EVENT);
    addChild(mingjiaoButton);
    MSButton_arr.push_back(mingjiaoButton);

}

KYS2MainScene::~KYS2MainScene()
{
}

void KYS2MainScene::draw()
{
    //fmt1::print("center_x is.\n");
    //Engine::getInstance()->setRenderAssistTexture();
    TextureManager::getInstance()->renderTexture("bg", 0, 0, 0, { 255, 255, 255, 255 }, 255);
    //Engine::getInstance()->renderAssistTextureToWindow();
}

void KYS2MainScene::backRun()
{
    rest_time_++;    //只要出现走动，rest_time就会清零
    //云的贴图
}

void KYS2MainScene::dealEvent(BP_Event& e)
{
    //强制进入，通常用于开始
    if (force_submap_ >= 0)
    {
        //setVisible(false);

        auto sub_map = std::make_shared<KYS2SubScene>(force_submap_);
        //sub_map->setManViewPosition(force_submap_x_, force_submap_y_);
        //sub_map->setTowards(towards_);
        sub_map->setForceBeginEvent(force_event_);
        //sub_map->lightScene();
        sub_map->run();
        //towards_ = sub_map->towards_;
        force_submap_ = -1;
        force_event_ = -1;

        //setVisible(true);
    }

    if (begin_event > -1)
    {
        int event_tmp = begin_event;
        begin_event = -1;
        KYS2Event::getInstance()->callKYS2Event(event_tmp,this);
    }

    if (e.type == BP_MOUSEBUTTONUP)
    {
        if (active_child_>=0)
        {
            if (getChild(active_child_)->state_==NodePress)
            {
                int event_id = MSButton_arr[active_child_]->getEvent();
                if (event_id > -1)
                {
                    KYS2Event::getInstance()->callKYS2Event(event_id, this);
                }
                /*
                darkScene();
                auto sub_scene = std::make_shared<KYS2SubScene>(0);
                sub_scene->run();
                */
            }
        }
    }
}

void KYS2MainScene::onEntrance()
{
    //calViewRegion();
    //淡入处理
    //lightScene();
}

void KYS2MainScene::onExit()
{
}

void KYS2MainScene::onPressedCancel()
{
}

bool KYS2MainScene::checkEntrance(int x, int y, bool only_check /*= false*/)
{
    return false;
}

void KYS2MainScene::forceEnterSubScene(int submap_id, int event)
{
    force_submap_ = submap_id;
    force_event_ = event;
    //setVisible(false);

}

void KYS2MainScene::lightScene()
{
    for (int i = 10; i >= 0; i--)
    {
        if (exit_)
        {
            break;
        }
        auto fill = [&](void*) -> void
            {
                uint8_t alpha = GameUtil::limit(i * 25, 0, 255);
                Engine::getInstance()->fillColor({ 0, 0, 0, alpha }, 0, 0, -1, -1);
            };
        drawAndPresent(1, fill);
    }
}

void KYS2MainScene::darkScene()
{
    for (int i = 0; i <= 10; i++)
    {
        if (exit_)
        {
            break;
        }
        auto fill = [&](void*) -> void
            {
                uint8_t alpha = GameUtil::limit(i * 25, 0, 255);
                Engine::getInstance()->fillColor({ 0, 0, 0, alpha }, 0, 0, -1, -1);
            };
        drawAndPresent(1, fill);
    }
}

void KYS2MainScene::setStartEvent(int i)
{
    int tmp;
    tmp = i;
    begin_event = tmp;
}
