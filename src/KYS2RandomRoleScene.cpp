#include "KYS2RandomRoleScene.h"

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
#include "KYS2Button.h"
#include "KYS2IntrodScene.h"
#include "KYS2UISave.h"
#include "KYS2MainScene.h"
#include "KYS2Tip.h"

KYS2RandomRoleScene::KYS2RandomRoleScene()
{
    full_window_ = 1;

    random_role = Save::getInstance()->getKYS2Role(0);
    setRoleProp(random_role);

    button_random_x = 225;
    button_random_y = 399;
    button_random_normal_id = 22;

    button_ok_x = 441;
    button_ok_y = 415;
    button_ok_normal_id = 19;

    button_select_x = 273;
    button_select_y = 141;
    button_select_normal_id = 25;

    prop_introd_x = 400;
    prop_introd_y = 83;

    first_prop_x = 210;
    first_prop_y = 235;

    prop_step_x = 112;
    prop_step_y = 25;

    name1_x = 286;
    name1_y = 78;

    name2_x = 286;
    name2_y = 108;

    auto button_select = std::make_shared<KYS2Button>(button_select_x, button_select_y,
        0,0,87,31,"titlescene", button_select_normal_id, button_select_normal_id+1,
        button_select_normal_id + 2);
    addChild(button_select);

    auto button_random = std::make_shared<KYS2Button>(button_random_x, button_random_y,
        0,0,66, 31, "titlescene", button_random_normal_id, button_random_normal_id + 1,
        button_random_normal_id + 2);
    addChild(button_random);

    auto button_ok = std::make_shared<KYS2Button>(button_ok_x, button_ok_y,
        0,0,106,40, "titlescene", button_ok_normal_id, button_ok_normal_id + 1,
        button_ok_normal_id + 2);
    addChild(button_ok);

    name1_box = std::make_shared<KYS2InputBox>();
    name1_box->setActivated(0);
    name1_box->setSize(74,30);
    name1_box->setInputPosition(name1_x,name1_y);
    addChild(name1_box);

    name2_box = std::make_shared<KYS2InputBox>();
    name2_box->setActivated(0);
    name2_box->setSize(74, 30);
    name2_box->setInputPosition(name2_x, name2_y);
    addChild(name2_box);

}

KYS2RandomRoleScene::~KYS2RandomRoleScene()
{
}


void KYS2RandomRoleScene::setRoleProp(KYS2_Role* r)
{
    r->N_L = rand_.rand_int(45) + 10;
    r->S_M = rand_.rand_int(30) + 30;
    r->L_D0 = rand_.rand_int(25) + 5;
    r->S_F = rand_.rand_int(25) + 5;
    r->H_T0 = rand_.rand_int(25) + 5;
    r->Y_L = rand_.rand_int(25) + 5;
    r->Y_D = rand_.rand_int(25) + 5;
    r->J_D = rand_.rand_int(25) + 5;
    r->Q_Z = rand_.rand_int(25) + 5;
    r->Y_J = rand_.rand_int(25) + 5;
    r->A_Q = rand_.rand_int(25) + 5;
    r->W_X = rand_.rand_int(90) + 10;
    r->F_Y = rand_.rand_int(90) + 10;

    r->N_L0 = r->N_L;
    r->S_M0 = r->S_M;
}

void KYS2RandomRoleScene::dealEvent(BP_Event& e)
{
    if (e.type == BP_MOUSEBUTTONUP)
    {
        if (active_child_ >= 0)
        {
            if (getChild(3)->state_ == NodePress || getChild(4)->state_ == NodePress)
            {
                Engine::getInstance()->startTextInput();
                if (getChild(3)->state_ == NodePress)
                {
                    name1_box->setActivated(1);
                    name2_box->setActivated(0);
                }
                else
                {
                    name2_box->setActivated(1);
                    name1_box->setActivated(0);
                }
            }
            else
            {
                Engine::getInstance()->stopTextInput();
                name1_box->setActivated(0);
                name2_box->setActivated(0);

                //处理随机按钮
                if (getChild(1)->state_ == NodePress)
                {
                    setRoleProp(random_role);
                }
                //处理确定按钮
                else if (getChild(2)->state_ == NodePress)
                {
                    if (!name1_box->getText().empty() && !name2_box->getText().empty())
                    {
                        std::string name1, name2;
                        name1 = name1_box->getText();
                        name2= name2_box->getText();
                        auto name = name1 + name2;
                        strncpy(random_role->Name1, name1.c_str(), 9);
                        strncpy(random_role->Name2, name2.c_str(), 9);
                        strncpy(random_role->Name, name.c_str(), 19);

                        setExit(true);

                    }
                    else
                    {
                        auto tip = std::make_shared<KYS2Tip>();
                        tip->setType(2);
                        tip->setText("提示|姓名不能为空");
                        tip->run();
                    }
                }
                

            }
        }
        else
        {
            Engine::getInstance()->stopTextInput();
            name1_box->setActivated(0);
            name2_box->setActivated(0);
        }
    }

}

void KYS2RandomRoleScene::draw()
{
    //画背景  画文字
    TextureManager::getInstance()->renderTexture("titlescene",29,0,0);
    TextureManager::getInstance()->renderTexture("titlescene", 28,prop_introd_x,
        prop_introd_y);

    //画各种属性
    int font_size = 16;
    Font::getInstance()->draw(fmt1::format("{}",random_role->S_M), 
        font_size, first_prop_x,first_prop_y);

    Font::getInstance()->draw(fmt1::format("{}", random_role->N_L),
        font_size, first_prop_x+prop_step_x, first_prop_y);

    Font::getInstance()->draw(fmt1::format("{}", random_role->L_D0),
        font_size, first_prop_x, first_prop_y+prop_step_y);

    Font::getInstance()->draw(fmt1::format("{}", random_role->H_T0),
        font_size, first_prop_x + prop_step_x, first_prop_y + prop_step_y);

    Font::getInstance()->draw(fmt1::format("{}", random_role->S_F),
        font_size, first_prop_x, first_prop_y + 2*prop_step_y);

    Font::getInstance()->draw(fmt1::format("{}", random_role->Y_L),
        font_size, first_prop_x + prop_step_x, first_prop_y + 2*prop_step_y);

    Font::getInstance()->draw(fmt1::format("{}", random_role->Y_D),
        font_size, first_prop_x, first_prop_y + 3*prop_step_y);

    Font::getInstance()->draw(fmt1::format("{}", random_role->J_D),
        font_size, first_prop_x + prop_step_x, first_prop_y + 3*prop_step_y);

    Font::getInstance()->draw(fmt1::format("{}", random_role->Q_Z),
        font_size, first_prop_x, first_prop_y + 4 * prop_step_y);

    Font::getInstance()->draw(fmt1::format("{}", random_role->Y_J),
        font_size, first_prop_x + prop_step_x, first_prop_y + 4 * prop_step_y);

    Font::getInstance()->draw(fmt1::format("{}", random_role->A_Q),
        font_size, first_prop_x, first_prop_y + 5 * prop_step_y);

    Font::getInstance()->draw(fmt1::format("{}", random_role->W_X),
        font_size, first_prop_x + prop_step_x, first_prop_y + 5 * prop_step_y);
}


void KYS2RandomRoleScene::onEntrance()
{
}

void KYS2RandomRoleScene::onExit()
{
}

void KYS2RandomRoleScene::onPressedCancel()
{
}
