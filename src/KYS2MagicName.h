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


class KYS2MagicName : public RunNode
{
public:
    KYS2MagicName();
    ~KYS2MagicName();

public:

    enum STATE_NAME_IF_RUN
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

    void setTotalFrame(int f) {
        total_frame = f;
        total_frame *= delay;
    }

    void setNameRunState(int s) {
        name_run_state =
            static_cast<STATE_NAME_IF_RUN>(s);
    }

    void setNowFrame(int f) {
        now_frame = f;
    }

    void setTextPosition(int x,int y) {
        text_x = x;
        text_y = y;
    }


protected:
    STATE_NAME_IF_RUN name_run_state = STOP;

    int text_x, text_y;

    int font_size = 25;
    BP_Color text_color = {255, 0, 0, 255};

    int id;
    std::string path = "";
    std::string name = "";

    int delay = 4;
    int now_frame = 0;
    int total_frame = 0;


};







