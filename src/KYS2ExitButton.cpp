#include "KYS2ExitButton.h"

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

KYS2ExitButton::KYS2ExitButton()
{
	magic_state = LIMITED;

}

KYS2ExitButton::~KYS2ExitButton()
{
}

void KYS2ExitButton::setcanExit(int ifExit)
{
	can_exit = ifExit;

}

void KYS2ExitButton::setbyQicao(int qicao)
{

	magic_state = LIMITED;
	if (qicao < need_qicao_)
	{
		magic_state = LIMITED;
		return;
	}
	else if (can_exit)
	{
		magic_state = NORMAL;
	}
	return;
}

void KYS2ExitButton::draw()
{
	BP_Rect rect_tmp = { x_,y_,w_,h_ };
	if (magic_state == UNLEARNED)
	{
		TextureManager::getInstance()->renderTexture("battlescene",
			id_, rect_tmp);
	}
	else if (magic_state == LIMITED)
	{
		TextureManager::getInstance()->renderTexture("battlescene",
			id_, rect_tmp);
	}
	else if (magic_state == NORMAL)
	{
		TextureManager::getInstance()->renderTexture("battlescene",
			id_ + 1, rect_tmp);
	}
}

