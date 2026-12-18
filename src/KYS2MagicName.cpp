#include "KYS2MagicName.h"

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

KYS2MagicName::KYS2MagicName()
{

}

KYS2MagicName::~KYS2MagicName()
{
}

void KYS2MagicName::setid(int i)
{
    id = i;
    if (id == 0)
    {
        name = "形意拳";
    }
    else
    {
        name = "普通武功";
    }

}



void KYS2MagicName::draw()
{
    updateState();
    if (name_run_state != STOP)
    {
        TextureManager::getInstance()->renderTexture("battlescene", 31,
            x_, y_);

        Font::getInstance()->draw(name,
            font_size, text_x, text_y, text_color);
    }

}


void KYS2MagicName::updateState()
{
    if (name_run_state != STOP)
    {
        if (now_frame >= total_frame)
        {
            name_run_state = STOP;
            now_frame = 0;

            return;

        }

        now_frame++;

    }
}

void KYS2MagicName::dealEvent(BP_Event& e)
{

}


void KYS2MagicName::onEntrance()
{
    //lightScene();
}

void KYS2MagicName::onExit()
{
}
