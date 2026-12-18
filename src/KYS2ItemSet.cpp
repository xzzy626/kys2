#include "KYS2ItemSet.h"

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

KYS2ItemSet::KYS2ItemSet()
{
	auto event = KYS2Event::getInstance();

	//实际最好跟随类型变化
	all_need_qicao = { 2,2,2,2,2,2 };
	all_offset = {584,600,592,596,500,504};
	all_id = { 11,17,15,16,5,6 };

	int now_need_qicao;

	for (int j = 0; j < 6; j++)
	{

		now_need_qicao = all_need_qicao[j];

		auto button = std::make_shared<KYS2ItemButton>();
		button->setPosition(start_pos_x + j * step_w, start_pos_y);
		button->setSize(button_w, button_h);
		button->setid(all_id[j]); 
		
		button->setOffset(all_offset[j]);

		button->setNeedQicao(now_need_qicao);
		button->setbyQicao(0);

		button_arr.push_back(button);
		addChild(button);
	}

}

KYS2ItemSet::~KYS2ItemSet()
{
}


void KYS2ItemSet::UpdatebyQicao(int qicao)
{
	for (auto& button : button_arr)
	{
		button->setbyQicao(qicao);
	}
}

void KYS2ItemSet::dealEvent(BP_Event& e)
{
	result_ = -1;
	int num_child = getChildCount();
	if (e.type == BP_MOUSEBUTTONUP)
	{
		for (int i = 0; i < num_child; i++)
		{
			if (getChild(i)->getResult() == 0)
			{
				result_ = i;
			}
		}
	}

	return;
}

void KYS2ItemSet::draw()
{
	//什么都不做就好，应该吧
}


void KYS2ItemSet::onEntrance()
{

}

void KYS2ItemSet::onExit()
{
}
