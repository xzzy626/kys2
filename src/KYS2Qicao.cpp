#include "KYS2Qicao.h"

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

KYS2Qicao::KYS2Qicao()
{


	qicao_now_w = 0;

}

KYS2Qicao::~KYS2Qicao()
{
}

void KYS2Qicao::setbySF(int sf)
{
	qicao_total_frame = 100 * delay;
	if (sf >= 0 && sf <= 30)
	{
		qicao_total_frame = 100 * delay;
	}
	else if (sf >= 31 && sf <= 65)
	{
		qicao_total_frame = 80 * delay;
	}
	else if (sf >= 66 && sf <= 75)
	{
		qicao_total_frame = 75 * delay;
	}
	else if (sf >= 76 && sf <= 90)
	{
		qicao_total_frame = 51 * delay;
	}
	else if (sf >= 91 && sf <= 96)
	{
		qicao_total_frame = 34 * delay;
	}
	else if (sf >= 97 && sf <= 100)
	{
		qicao_total_frame = 18 * delay;
	}
}


void KYS2Qicao::dealEvent(BP_Event& e)
{
	if(qicao_state!=STOP)
	{
		qicao_now_frame += 1;
		qicao_now_w = (qicao_max_w* qicao_now_frame / qicao_total_frame);
		qicao_pro = 100 * qicao_now_frame / qicao_total_frame;

		if (qicao_now_w >= qicao_max_w)
		{
			qicao_now_w = qicao_max_w;
			qicao_now_frame = 0;
			qicao_state = STOP;
			qicao_pro = 100;
		}
	}
}

void KYS2Qicao::draw()
{
	Engine::getInstance()->fillColor(qicao_color, qicao_start_pos_x,
		qicao_start_pos_y, qicao_now_w, qicao_h);
}


void KYS2Qicao::onEntrance()
{

}

void KYS2Qicao::onExit()
{
}
