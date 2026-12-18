#include "KYS2IntrodScene.h"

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

KYS2IntrodScene::KYS2IntrodScene()
{
    bg_id = 30;

    //属性介绍文字位置
    text_x = 240;
    text_y = 52;

    button_x = 450;
    button_y = 413;

    button_text_x = 13;
    button_text_y = 2;

    button_text = "离开";

    button_w = 76;
    button_h = 35;

    button_normal_id = 10;
    button_pass_id = 11;
    button_press_id = 12;

    font_size = 16;

    auto button = std::make_shared<KYS2Button>(button_x,button_y,
        button_text_x, button_text_y,button_w,button_h,
        "title", button_normal_id,button_pass_id,
        button_press_id);

    button->setText(button_text);
    button->setFontSize(font_size);
    addChild(button);

}

KYS2IntrodScene::~KYS2IntrodScene()
{
}




void KYS2IntrodScene::dealEvent(BP_Event& e)
{
    if (e.type == BP_MOUSEBUTTONUP)
    {
        if (active_child_ == 0)
        {
            if (getChild(0)->state_ == NodePress)
            {
                setExit(true);
            }
        }
    }
}

void KYS2IntrodScene::draw()
{
    //画战斗地图位置
    TextureManager::getInstance()->renderTexture("titlescene",
        bg_id, 0, 0, { 255,255,255,255 });

    TextureManager::getInstance()->renderTexture("titlescene",
        31, text_x,text_y);

}


void KYS2IntrodScene::onEntrance()
{

}

