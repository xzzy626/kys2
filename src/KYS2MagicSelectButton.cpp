#include "KYS2MagicSelectButton.h"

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

KYS2MagicSelectButton::KYS2MagicSelectButton()
{


}

KYS2MagicSelectButton::~KYS2MagicSelectButton()
{
}


void KYS2MagicSelectButton::dealEvent(BP_Event& e)
{

}

void KYS2MagicSelectButton::draw()
{
	if (button_state == NOT_ACTIVATED)
	{
		TextureManager::getInstance()->renderTexture("battlescene",
			normal_id,{x_,y_,w_,h_});
	}
	else
	{
		TextureManager::getInstance()->renderTexture("battlescene",
			unnormal_id, { x_,y_,w_,h_ });
	}
}


void KYS2MagicSelectButton::onEntrance()
{

}

void KYS2MagicSelectButton::onExit()
{
}
