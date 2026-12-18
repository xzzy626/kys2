#include "KYS2RoleQicao.h"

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

KYS2RoleQicao::KYS2RoleQicao()
{

	qicao_now_w = 0;

}

KYS2RoleQicao::~KYS2RoleQicao()
{
}

void KYS2RoleQicao::setbySF(int sf)
{
	qicao_total_frame = 150 * delay;
	if (sf >= 0 && sf <= 45)
	{
		qicao_total_frame = 150 * delay;
	}
	else if (sf >= 46 && sf <= 60)
	{
		qicao_total_frame = 110 * delay;
	}
	else if (sf >= 61 && sf <= 80)
	{
		qicao_total_frame = 95 * delay;
	}
	else if (sf >= 81 && sf <= 96)
	{
		qicao_total_frame = 60 * delay;
	}
	else if (sf >= 97 && sf <= 100)
	{
		qicao_total_frame = 45 * delay;
	}
}

int KYS2RoleQicao::getQicaoLevel()
{
	if (qicao_pro < 16)
	{
		return 0;
	}
	else if (qicao_pro < 32)
	{
		return 1;
	}
	else if (qicao_pro < 48)
	{
		return 2;
	}
	else if (qicao_pro < 64)
	{
		return 3;
	}
	else if (qicao_pro < 80)
	{
		return 4;
	}
	else if (qicao_pro < 99)
	{
		return 5;
	}
	else
	{
		return 6;
	}
}


