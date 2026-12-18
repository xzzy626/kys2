#pragma once
#include "Object.h"
#include "Scene.h"
#include "Types.h"
#include "KYS2MSButton.h"
#include "KYS2DrawNode.h"

class KYS2BattleSceneTBG : public Scene
{
public:
    KYS2BattleSceneTBG();
    ~KYS2BattleSceneTBG();

public:
    /*
    static std::shared_ptr<KYS2BattleSceneTBG> getInstance()
    {
        static std::shared_ptr<KYS2BattleSceneTBG> ms = std::make_shared<KYS2BattleSceneTBG>();
        return ms;
    }
    */
    enum BattleTBG_STATE
    {
        ROLE_START,
        TBG_KFDF,
        TBG_EXIT,
        ROLE_EXIT
    };

    //todo: 休息未完成
    virtual void draw() override;
    virtual void dealEvent(BP_Event& e) override;
    virtual void onEntrance() override;
    virtual void onExit() override;
    virtual void onPressedCancel() override;

    void updateRoleFrame();
    void updateTBGFrame();
    void setRoleFrame(int i) { now_role_frame = i; true_role_frame = i; }
    void setTBGFrame(int i){ now_tbg_frame = i; true_tbg_frame = i; }

    void setRolePos(int x, int y) { role_x = x; role_y = y; }
    void setTBGPos(int x, int y) { tbg_x = x; tbg_y = y; }

    void setstate(BattleTBG_STATE s) { state_ = s; }

private:
    int now_frame = 0;
    int tirgger_event = -1;  //此处为与田伯光战斗中触发的事件
    BattleTBG_STATE state_ = ROLE_START;

    int delay = 3;

    int now_role_frame = 0;
    int role_pre_frame = 12;
    int role_gg_frame = 22;

    int true_role_frame = 0;


    int now_tbg_frame = 23;
    int true_tbg_frame = 23;

    int tbg_total_frame = 44;
    int tbg_start_frame = 23;

    //还需黑屏么，应该不需要
    int bg_x, bg_y; //战斗地图位置
    
    int tbg_x, tbg_y;
    int role_x, role_y;

};


