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


class KYS2Enemy : public RunNode
{
public:
    KYS2Enemy(class KYS2BattleScene* b);
    ~KYS2Enemy();

public:
    enum STATE_ENEMY
    {
        WAIT,
        NORMAL_ATTACK,
        MAGIC_ATTACK,
        DEAD
    };

    enum STATE_ENEMY_IF_RUN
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
    void setEachCond(int x1,int y1,int x2,int y2,int x3,int y3,
                     int x4,int y4);

    int computeID();

    void setshFrame(int x, int y) {
        shanghai_start_frame = x*delay;
        shanghai_total_frame = y*delay;
    }

    void setEnemyState(int s) {
        enemy_state =
            static_cast<STATE_ENEMY>(s);
    }

    void setEnemyRunState(int s) {
        enemy_run_state =
            static_cast<STATE_ENEMY_IF_RUN>(s);
    }

    void setNowFrame(int f) {
        now_frame = f;
    }

    void setType(int t);

public:
    void sub_dsm(int sh); 
    void sub_dnl(int sh); 

protected:
    int type_ = 0;

    std::shared_ptr<class KYS2BattleShanhaiText> shanhai_text;

    RandomDouble rand_;

    class KYS2BattleScene* battle_scene_;

    STATE_ENEMY enemy_state = WAIT;
    STATE_ENEMY_IF_RUN enemy_run_state = RUNNING;

    int id;

    int shanghai_start_frame, shanghai_total_frame;

    int pic_id = 0;
    int wait_start_id = 0;
    int wait_frame = 0;

    int attack_start_id = 0;
    int attack_frame = 0;

    int magic_start_id = 0;
    int magic_frame = 0;

    int dead_start_id = 0;
    int dead_frame = 0;

    std::string path="";

    int delay = 4;
    int now_frame=0;
    

};





