#include "KYS2SubScene.h"
#include "Audio.h"
#include "BattleScene.h"
#include "Console.h"
#include "Event.h"
#include "KYS2MainScene.h"
#include "ParticleExample.h"
#include "PotConv.h"
#include "Random.h"
#include "Timer.h"
#include "UI.h"
#include "KYS2SSButton.h"
#include "KYS2UI.h"

KYS2SubScene::KYS2SubScene()
{
    full_window_ = 1;
}

KYS2SubScene::KYS2SubScene(int id) : KYS2SubScene()
{
    setID(id);
    /*
    KYS2SSButton::KYS2SSButton(const std::string & path, int pos_x, int pos_y,
        int w, int h, int text_x, int text_y, int size, std::string text,
        int normal_id, int pass_id, int press_id, int trigger_event)
    */

    /*
    auto button_exit = std::make_shared<KYS2SSButton>("title",475,415,
        119,40,24,6,30,"离开",0,1,2);
    addChild(button_exit);
    
    auto subscene_ui = std::make_shared<KYS2UI>(-1, 0);
    addChild(subscene_ui);
    
    */
}

KYS2SubScene::~KYS2SubScene()
{
}

void KYS2SubScene::setID(int id)
{
    submap_id_ = id;
    submap_info_ = Save::getInstance()->getKYS2SubMapInfo(submap_id_);

    button_num = submap_info_->buttonCount;
    has_ui = submap_info_->hasUI;
    scene_begin_event_ =submap_info_->enter_event;

    if (!childs_.empty())
    {
        clearChilds();
        button_arr.clear();
    }

    for (int i = 0; i < button_num; i++)
    {
        /*
            475, 415,
            119, 40, 24, 6, 30,
        */

        auto button = std::make_shared<KYS2SSButton>("title",
            submap_info_->tex_x[i], submap_info_->tex_y[i],
            0,0,
            submap_info_->text_x[i], submap_info_->text_y[i],
            submap_info_->text_size[i],
            submap_info_->getChildText(i),
            submap_info_->normal_tex_id[i], 
            submap_info_->unnormal_tex_id[i], 
            submap_info_->unnormal_tex_id[i]+1,
            submap_info_->trigger_event[i],
            submap_info_->head_id[i]);

        button_arr.push_back(button);
        addChild(button);
    }

    if (has_ui)
    {
        auto subscene_ui = std::make_shared<KYS2UI>(SS_UI_WHOLE_POS_X, 
            SS_UI_WHOLE_POS_Y);

        addChild(subscene_ui);
    }

    setAllChildVisible(false);
}

void KYS2SubScene::draw()
{
    //Engine::getInstance()->setRenderAssistTexture();
    //Engine::getInstance()->fillColor({ 0, 0, 0, 255 }, 0, 0, render_center_x_ * 2, render_center_y_ * 2);
    TextureManager::getInstance()->renderTexture("bg", submap_id_+1, 
        0, 0, { 255, 255, 255, 255 }, 255);
    //Engine::getInstance()->renderAssistTextureToWindow();
    //fmt1::print("%g\n", t0.getElapsedTime());
}

void KYS2SubScene::dealEvent(BP_Event& e)
{
    //if ();
    //此处while用于不断跳转场景，且事件在不断切换的情况
    while (force_begin_event_ >= 0)
    {
        int event_tmp = force_begin_event_;
        force_begin_event_ = -1;

        KYS2Event::getInstance()->callKYS2Event(event_tmp, this);
    }

    if (scene_begin_event_ >= 0)
    {
        int event_tmp = scene_begin_event_;
        scene_begin_event_ = -1;

        KYS2Event::getInstance()->callKYS2Event(event_tmp, this);
    }

    if (e.type == BP_MOUSEBUTTONUP)
    {
        //检测激活结果，为什么需要这一步
        //直接用active_child_会有问题
        //child变为pass状态，然后即是active_child_
        //再移开按钮范围，再点击鼠标左键一样能触发
        //根源在于textbox的onPressedOK函数

        //checkActiveToResult();
        if (active_child_>=0)
        {
            //fmt1::print("now the motionx is {},motiony is {}\n",e.motion.x,
                //e.motion.y);
            if (getChild(active_child_)->state_ == NodePress)
            {
                if 
                (
                    (has_ui && active_child_ + 1 != getChildCount())
                    ||!has_ui
                )
                {
                    auto button = dynamic_pointer_cast<KYS2SSButton>(getChild(active_child_));
                    if (button)
                    {
                        int event_id = button->getEvent();
                        fmt1::print("now call the button event {}\n",event_id);
                        if (event_id > -1)
                        {
                                KYS2Event::getInstance()->
                                    callKYS2Event(event_id, this);
                        }
                    }
                }
            }
        }
    }
    //淡入处理
    //lightScene();
}


void KYS2SubScene::backRun()
{
    rest_time_++;
}

void KYS2SubScene::onEntrance()
{
    //calViewRegion();
    //淡入处理
    lightScene();
    //if (force_begin_event_ >= 0)
    //{
    //    Event::getInstance()->callEvent(force_begin_event_, this);
    //}

}


void KYS2SubScene::onPressedCancel()
{
}

bool KYS2SubScene::checkEvent(int x, int y, int tw /*= None*/, int item_id /*= -1*/)
{
    return false;
}


bool KYS2SubScene::isExit(int x, int y)
{
    setExit(true);
    //Save::getInstance()->InSubMap = 1;
    return true;
}


void KYS2SubScene::forceExit()
{
    setVisible(false);
    setExit(true);
}

void KYS2SubScene::forceJumpKYS2SubScene(int submap_id)
{
    setID(submap_id);
}

void KYS2SubScene::lightScene()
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

void KYS2SubScene::darkScene()
{
    //fmt1::print("subsecne darkscene\n");
    for (int i = 0; i <= 10; i++)
    {
        //这里到底需不需要break
        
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

void KYS2SubScene::setAChildEvent(int i, int e)
{
    button_arr[i]->setEvent(e);
}

void KYS2SubScene::setAChildText(int i, std::string text)
{
    button_arr[i]->setText(text);
}

void KYS2SubScene::onExit()
{
    //KYS2MainScene::getInstance()->setStartEvent(-1);
}