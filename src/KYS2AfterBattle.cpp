#include "KYS2AfterBattle.h"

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

KYS2AfterBattle::KYS2AfterBattle()
{

	now_frame = 0;
	w_ = 315;
	h_ = 165;
}

KYS2AfterBattle::~KYS2AfterBattle()
{
}


void KYS2AfterBattle::dealEvent(BP_Event& e)
{
	if (now_frame <= 6)
	{
		now_frame++;
		return;
	}

	if (e.type == BP_MOUSEBUTTONUP)
	{
		setExit(true);
	}
}

void KYS2AfterBattle::draw()
{
	if (type == 0)
	{
		TextureManager::getInstance()->renderTexture("battlescene",9,
			x_,y_);
	}
	else if (type == 1)
	{
		TextureManager::getInstance()->renderTexture("battlescene", 10,
			x_, y_);
	}
}


void KYS2AfterBattle::onEntrance()
{
	
}

void KYS2AfterBattle::onExit()
{
	//Engine::getInstance()->clearButtonEventState();
}
