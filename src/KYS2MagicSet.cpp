#include "KYS2MagicSet.h"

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

KYS2MagicSet::KYS2MagicSet(int i)
{
	type_ = i;
	int* p_first_lv;
	int lv_button;
	auto save = Save::getInstance();
	auto role = Save::getInstance()->getKYS2Role(0);

	//实际最好跟随类型变化
	all_need_qicao = { 1,2,3,5,3,5 };
	int now_need_qicao;
	
	switch (type_)
	{
	case 0:
		p_first_lv = &role->lv_xingyi;
		break;
	case 1:
		p_first_lv = &role->lv_tiezhang;
		break;
	case 2:
		p_first_lv = &role->lv_tanzhi;
		break;
	case 3:
		p_first_lv = &role->lv_wuyue;
		break;
	case 4:
		p_first_lv = &role->lv_jinzhong;
		break;
	}

	for (int j = 0; j < 6; j++)
	{
		if (type_ == 0 && j == 5)
		{
			lv_button = save->kkk;
		}
		else if (type_ == 2 && j == 4)
		{
			lv_button = save->hhh;
		}
		else
		{
			lv_button = *(p_first_lv + 2*j);
		}
		
		now_need_qicao = all_need_qicao[j];

		auto button = std::make_shared<KYS2MagicButton>();
		button->setPosition(start_pos_x+j*step_w, start_pos_y);
		button->setSize(button_w, button_h);
		button->setid(type_*6+j+1); //6为每种武功类型有多少种
		button->setlv(lv_button);
		button->setNeedMp(0);
		button->setNeedQicao(now_need_qicao);
		button->setbyQicao(0);

		button_arr.push_back(button);
		addChild(button);
	}

}

KYS2MagicSet::~KYS2MagicSet()
{
}


void KYS2MagicSet::UpdatebyQicao(int qicao)
{
	for (auto& button : button_arr)
	{
		button->setbyQicao(qicao);
	}
}

void KYS2MagicSet::dealEvent(BP_Event& e)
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

void KYS2MagicSet::draw()
{
	//什么都不做就好，应该吧
}


void KYS2MagicSet::onEntrance()
{

}

void KYS2MagicSet::onExit()
{
}
