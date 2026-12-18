#pragma once
#include "Object.h"
#include "Scene.h"
#include "Types.h"
#include "KYS2MSButton.h"
#include "KYS2DrawNode.h"


class KYS2Qicao : public RunNode
{
public:
    KYS2Qicao();
    ~KYS2Qicao();

public:
    enum QICAO_STATE
    {
        STOP,
        RUNNING
    };

    //todo: ÐÝÏ¢Î´Íê³É
    virtual void draw() override;
    virtual void dealEvent(BP_Event& e) override;
    virtual void onEntrance() override;
    virtual void onExit() override;

    virtual void setbySF(int sf);
    virtual void setQicaoState(int s) { qicao_state = 
        static_cast<QICAO_STATE>(s); }
    virtual int getQicaoLevel() { return qicao_now_w >= qicao_max_w ? 1 : 0;
    }

    void setQicaoColor(BP_Color c) { qicao_color = c; }
    void setQicaoPos(int x, int y) {
        qicao_start_pos_x = x;
        qicao_start_pos_y = y;
    }
    void setQicaoSize(int x, int y) { qicao_max_w = x; qicao_h = y; }

    void reset() { qicao_level=0; qicao_pro=0; 
    qicao_now_w = 0; qicao_now_frame = 0;
    qicao_state = RUNNING;
    }


protected:
    QICAO_STATE qicao_state = RUNNING;
    BP_Color qicao_color = {255,0,0,255};

    int qicao_level = 0;
    int qicao_pro = 0;   //0-100
    int qicao_total_frame = 0;
    
    int qicao_now_frame = 0;

    int qicao_start_pos_x;
    int qicao_start_pos_y;
    int qicao_max_w;
    int qicao_h;

    int qicao_now_w = 0;
    int delay = 2;


};



