#include "UISystem.h"
#include "UISave.h"
#include "Event.h"
#include "Script.h"
#include "Engine.h"
#include "GameUtil.h"
#include "UIKeyConfig.h"

UISystem::UISystem()
{
    title_ = std::make_shared<MenuText>();
    title_->setStrings({ "讀取進度", "保存進度", "我的代碼","鍵位配置", "離開遊戲" });
    title_->setFontSize(24);
    title_->arrange(100, 50, 120, 0);
    title_->setLRStyle(1);
    addChild(title_);
}

UISystem::~UISystem()
{
}

void UISystem::onPressedOK()
{
    result_ = -1;
    if (title_->getResult() == 0)
    {
        //读档
        auto UI_load = std::make_shared<UISave>();
        UI_load->setMode(0);
        UI_load->setFontSize(22);
        result_ = UI_load->runAtPosition(400, 100);
    }
    else if (title_->getResult() == 1)
    {
        //存档
        auto UI_save = std::make_shared<UISave>();
        UI_save->setMode(1);
        UI_save->setFontSize(22);
        result_ = UI_save->runAtPosition(520, 100);
    }
    else if (title_->getResult() == 2)
    {
        Script::getInstance()->runScript(GameUtil::PATH() + "script/1.lua");
    }
    else if (title_->getResult() == 3)
    {
        auto menu = std::make_shared<UIKeyConfig>();
        menu->setPosition(200, 200);
        menu->run();
    }
    else if (title_->getResult() == title_->getChildCount() - 1)
    {
        result_ = askExit();
    }
    title_->setResult(-1);
}

int UISystem::askExit(int mode)
{
    static bool asking = false;
    int ret = -1;
    if (!asking)
    {
        asking = true;
		//只會顯示一次麽，asking是靜態變量，menu字符的背景在哪
        auto menu = std::make_shared<MenuText>();
        menu->setStrings({ "離開遊戲", "去你媽的", "我點錯了" });
        menu->setFontSize(24);
        menu->arrange(0, 0, 0, 40);
        int x = 880, y = 100;
        if (mode == 1)
        {
            x = Engine::getInstance()->getWindowWidth() - 150;
            y = 20;
        }
        int r = menu->runAtPosition(x, y);
		fmt1::print("the result runatpos is {} gg.\n",r);
        if (r == 0)
        {
            //exitAll();
            //Event::getInstance()->forceExit();
            //ret = 0;
            
            //退出此菜單顯示
            exit(0);    //爱咋咋地
        }
        else if (r == 1)
        {
			fmt1::print("root size is {}.\n",RunNode::root_.size());
			exitAll(1);
            Event::getInstance()->forceExit();
            ret = 0;
        }
        asking = false;
    }
    return ret;
}
