#include "KYS2MagicButton.h"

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

KYS2MagicButton::KYS2MagicButton()
{


}

KYS2MagicButton::~KYS2MagicButton()
{
}

void KYS2MagicButton::setbyQicao(int qicao)
{
	if (lv_ < 1)
	{
		magic_state = UNLEARNED;
		return;
	}

	auto role = Save::getInstance()->getKYS2Role(0);
	auto role_nl = role->N_L0;
	if (qicao<need_qicao_ || need_mp_ * lv_>role->N_L0)
	{
		magic_state = LIMITED;
		return;
	}

	magic_state = NORMAL;
	return;
}


void KYS2MagicButton::dealEvent(BP_Event& e)
{
	result_ = -1;
	if (e.type == BP_MOUSEBUTTONUP)
	{
		if (state_ == NodePress && magic_state == NORMAL)
		{
			result_ = 0;
		}
	}
}

void KYS2MagicButton::draw()
{
	BP_Rect rect_tmp = { x_,y_,w_,h_ };
	if (magic_state == UNLEARNED)
	{
		TextureManager::getInstance()->renderTexture("magic",
			0, rect_tmp);
	}
	else if (magic_state == LIMITED)
	{
		TextureManager::getInstance()->renderTexture("magic",
			id_, rect_tmp);

		Engine::getInstance()->fillColor
		({80,80,80,125},x_,y_,w_,h_);
	}
	else if (magic_state == NORMAL)
	{
		TextureManager::getInstance()->renderTexture("magic",
			id_, rect_tmp);
	}
}


void KYS2MagicButton::onEntrance()
{

}

void KYS2MagicButton::onExit()
{
}
