#include "UI.h"
#include "Font.h"
#include "GameUtil.h"
#include "Save.h"

UI::UI()
{
    //注意，此处约定childs_[0]为子UI，创建好对应的指针，需要显示哪个赋值到childs_[0]即可
    UI_status_ = std::make_shared<UIStatus>();
    UI_item_ = std::make_shared<UIItem>();
    UI_system_ = std::make_shared<UISystem>();
    UI_status_->setPosition(300, 0);
    UI_item_->setPosition(300, 0);
    UI_system_->setPosition(300, 0);
	//这里只选择其中一个UI作为child，根据按键不停地切换childs[0]
    addChild(UI_status_);

    //貌似这里不能直接调用其他单例，静态量的创建顺序不确定
    button_status_ = std::make_shared<Button>();
    button_status_->setTexture("title", 122);
    button_item_ = std::make_shared<Button>();
    button_item_->setTexture("title", 124);
    button_system_ = std::make_shared<Button>();
    button_system_->setTexture("title", 125);
    addChild(button_status_, 10, 10);
    addChild(button_item_, 90, 10);
    addChild(button_system_, 170, 10);
    heads_ = std::make_shared<Menu>();
    addChild(heads_);
    for (int i = 0; i < TEAMMATE_COUNT; i++)
    {
        heads_->addChild(std::make_shared<Head>(), 20, 60 + i * 90);
    }
    heads_->getChild(0)->setState(NodePass);
    //addChild(heads_);
    result_ = -1;    //非负：物品id，负数：其他情况，再定
}

UI::~UI()
{
}

void UI::onEntrance()
{
}

void UI::draw()
{
    Engine::getInstance()->fillColor({ 0, 0, 0, 128 }, 0, 0, -1, -1);
}

void UI::dealEvent(BP_Event& e)
{
    for (int i = 0; i < TEAMMATE_COUNT; i++)
    {
    	//对heads的child设置对应的role
        std::shared_ptr<Head> head = std::dynamic_pointer_cast<Head>(heads_->getChild(i));
        auto role = Save::getInstance()->getTeamMate(i);
        head->setRole(role);
        if (role == nullptr)
        {
            continue;
        }
        if (head->getState() == NodePass)
        {
            UI_status_->setRole(role);
            current_head_ = i;
        }
        head->setText("");
        //如在物品栏则判断是否在使用，或者可以使用，设置对应的头像状态
        if (childs_[0] == UI_item_)
        {
            Item* item = UI_item_->getCurrentItem();
            if (item)
            {
                if (role->EqUIp0 == item->ID || role->EqUIp1 == item->ID || role->PracticeItem == item->ID)
                {
                    head->setText("使用中");
                    //Font::getInstance()->draw("使用中", 25, x + 5, y + 60, { 255,255,255,255 });
                }
                if (role->canUseItem(item))
                {
                    head->setState(NodePass);
                }
            }
        }
    }

    //这里设定当前头像为Pass，令其不变暗，因为检测事件是先检测子节点，所以这里可以生效
    if (childs_[0] == UI_status_)
    {
        heads_->getChild(current_head_)->setState(NodePass);
    }
    childs_[current_button_]->setState(NodePass);

    //快捷键切换
    //用123来切换状态，物品，系统
    {
        int cb = current_button_;
        if (e.type == BP_KEYUP)
        {
            switch (e.key.keysym.sym)
            {
            case BPK_1:
                cb = 0;
                break;
            case BPK_2:
                cb = 1;
                break;
            case BPK_3:
                cb = 2;
                break;
            default:
                break;
            }
        }

        if (e.type == BP_CONTROLLERAXISMOTION)
        {
            if (e.caxis.axis == BP_CONTROLLER_AXIS_TRIGGERLEFT && e.caxis.value == 0)
            {
                cb = GameUtil::limit(cb - 1, 0, 3);
            }
            if (e.caxis.axis == BP_CONTROLLER_AXIS_TRIGGERRIGHT && e.caxis.value == 0)
            {
                cb = GameUtil::limit(cb + 1, 0, 3);
            }
        }

		//如果cb和当前的current_button不一样，则改变childs[0]
        if (cb != current_button_)
        {
            current_button_ = cb;
            switch (current_button_)
            {
            case 0:
                childs_[0] = UI_status_;
                setAllChildState(NodeNormal);
                button_status_->setState(NodePress);
                break;
            case 1:
                childs_[0] = UI_item_;
                setAllChildState(NodeNormal);
                button_item_->setState(NodePress);
                break;
            case 2:
                childs_[0] = UI_system_;
                setAllChildState(NodeNormal);
                button_system_->setState(NodePress);
                break;
            default:
                break;
            }
        }
    }

    //仅在状态部分，左侧头像才接收事件
    if (childs_[0] == UI_status_)
    {
        heads_->setDealEvent(1);
    }
    else
    {
        heads_->setDealEvent(0);
    }
}

void UI::onPressedOK()
{
    //这里检测是否使用了物品，返回物品的id
    if (childs_[0] == UI_item_)
    {
    	//如果使用了剧情类物品，则直接退出UI显示
        auto item = UI_item_->getCurrentItem();
        if (item && item->ItemType == 0)
        {
            setExit(true);
            return;
        }
    }

	
	//UI系统的结果为0，则退出显示，result为0是什么情况
    if (childs_[0] == UI_system_)
    {
        if (UI_system_->getResult() == 0)
        {
            setExit(true);
            return;
        }
    }

    //按钮的响应
    //根据按钮进行childs[0]的切换，gettag是什么
    if (button_status_->getState() == NodePress)
    {
        childs_[0] = UI_status_;
        current_button_ = button_status_->getTag();
    }
    if (button_item_->getState() == NodePress)
    {
        childs_[0] = UI_item_;
        current_button_ = button_item_->getTag();
    }
    if (button_system_->getState() == NodePress)
    {
        childs_[0] = UI_system_;
        current_button_ = button_system_->getTag();
    }
    //current_button_ = childs_[0]->getTag();
}
