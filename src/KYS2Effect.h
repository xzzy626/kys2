#pragma once
#include "Object.h"
#include "Scene.h"
#include "Types.h"
#include "KYS2MSButton.h"
#include "KYS2DrawNode.h"
#include "KYS2Qicao.h"
#include "KYS2BattleScene.h"
#include "Random.h"
#include "KYS2BattleShanhaiText.h"

#include "KYS2MagicName.h"


class KYS2Effect : public RunNode
{
public:
    KYS2Effect(class KYS2BattleScene* b);
    ~KYS2Effect();

public:

    enum STATE_EFFECT_IF_RUN
    {
        STOP,
        RUNNING
    };

    virtual void draw() override;
    virtual void dealEvent(BP_Event& e) override;
    virtual void onEntrance() override;
    virtual void onExit() override;

    void updateState();

    void setid(int i);

    void setshFrame(int x, int y) {
        shanghai_start_frame = x * delay;
        shanghai_total_frame = y * delay;
    }

    void setTotalFrame(int f);

    void setEffectRunState(int s);

    void setNowFrame(int f) {
        now_frame = f;
    }

    void setType(int t);

    int computeID();

protected:
    int type_ = 1;//role or enemy,1 for role

    std::shared_ptr<class KYS2BattleShanhaiText> shanhai_text;

    std::shared_ptr<class KYS2MagicName> magic_name;


    class KYS2BattleScene* battle_scene_;

    STATE_EFFECT_IF_RUN effect_run_state = STOP;

    int id;

    int shanghai_start_frame, shanghai_total_frame;

    std::string path = "";

    int delay = 4;
    int now_frame = 0;
    int total_frame = 0;


};






