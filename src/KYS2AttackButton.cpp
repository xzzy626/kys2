#include "KYS2AttackButton.h"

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

KYS2AttackButton::KYS2AttackButton()
{


}

KYS2AttackButton::~KYS2AttackButton()
{
}

void KYS2AttackButton::setbyQicao(int qicao)
{

	if (qicao<need_qicao_)
	{
		magic_state = LIMITED;
		return;
	}

	magic_state = NORMAL;
	return;
}

void KYS2AttackButton::draw()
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
			id_+1, rect_tmp);
	}
}

