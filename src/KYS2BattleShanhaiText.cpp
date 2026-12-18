#include "KYS2BattleShanhaiText.h"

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

KYS2BattleShanhaiText::KYS2BattleShanhaiText(class KYS2BattleScene* b)
{

	now_pos_x = 0; now_pos_y = 0;
	s = STOP; now_frame = 0;

	battle_scene_ = b;

}

KYS2BattleShanhaiText::~KYS2BattleShanhaiText()
{
}

void KYS2BattleShanhaiText::updateState()
{
	if (s != STOP)
	{
		if (now_frame == 0)
		{
			if (shanhai_type == 0)
			{
				auto role = Save::getInstance()->getKYS2Role(0);
				role->S_M0 = role->S_M0 - sh_;
			}
			else
			{
				battle_scene_->dec_dsm(sh_);
			}
		}


		now_frame++;
		if (now_frame > total_frame)
		{
			reset();
			return;
		}

		now_pos_x = start_pos_x + (end_pos_x - start_pos_x)
			* now_frame / total_frame;

		now_pos_y = start_pos_y + (end_pos_y - start_pos_y)
			* now_frame / total_frame;

		now_alpha = 255 - 255 * now_frame / total_frame;

	}
}

void KYS2BattleShanhaiText::dealEvent(BP_Event& e)
{

}

void KYS2BattleShanhaiText::draw()
{
	updateState();
	if(s!=STOP)
		Font::getInstance()->draw(show_text,font_size,now_pos_x,
			now_pos_y,text_color);
}


void KYS2BattleShanhaiText::onEntrance()
{

}

void KYS2BattleShanhaiText::onExit()
{
}
