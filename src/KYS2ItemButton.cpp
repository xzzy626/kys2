#include "KYS2ItemButton.h"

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

KYS2ItemButton::KYS2ItemButton()
{


}

KYS2ItemButton::~KYS2ItemButton()
{
}

void KYS2ItemButton::setbyQicao(int qicao)
{
	int num = KYS2Event::getInstance()->getRoleProp(offset);
	if (num < 1)
	{
		magic_state = UNLEARNED;
		return;
	}

	if (qicao<need_qicao_)
	{
		magic_state = LIMITED;
		return;
	}

	magic_state = NORMAL;
	return;
}


void KYS2ItemButton::dealEvent(BP_Event& e)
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

void KYS2ItemButton::draw()
{
	int num = KYS2Event::getInstance()->getRoleProp(offset);

	BP_Rect rect_tmp = { x_,y_,w_,h_ };
	if (magic_state == UNLEARNED)
	{
		//Ö»Ð´ÊýÁ¿
		//TextureManager::getInstance()->renderTexture("item",
			//id_, rect_tmp);

		Font::getInstance()->draw("0", 12, x_ + 28, y_ + 24);
	}
	else if (magic_state == LIMITED)
	{
		TextureManager::getInstance()->renderTexture("item",
			id_, rect_tmp);
		Font::getInstance()->draw(fmt1::format("{}",num)
			, 12, x_ + 28, y_ + 24);

		Engine::getInstance()->fillColor
		({ 80,80,80,125 }, x_, y_, w_, h_);
	}
	else if (magic_state == NORMAL)
	{
		TextureManager::getInstance()->renderTexture("item",
			id_, rect_tmp);
		Font::getInstance()->draw(fmt1::format("{}", num)
			, 12, x_ + 28, y_ + 24);
	}
}


void KYS2ItemButton::onEntrance()
{

}

void KYS2ItemButton::onExit()
{
}
