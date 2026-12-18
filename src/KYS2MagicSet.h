#pragma once
#include "Object.h"
#include "Scene.h"
#include "Types.h"
#include "KYS2MSButton.h"
#include "KYS2DrawNode.h"
#include "KYS2MagicButton.h"


class KYS2MagicSet : public RunNode
{
public:
    KYS2MagicSet(int t);
    ~KYS2MagicSet();

public:

    //todo: ÐÝÏ¢Î´Íê³É
    virtual void draw() override;
    virtual void dealEvent(BP_Event& e) override;
    virtual void onEntrance() override;
    virtual void onExit() override;


    void setType(int t) { type_=t; }
    void UpdatebyQicao(int qicao);

protected:
    int type_;
    std::vector <std::shared_ptr<KYS2MagicButton>> button_arr;

    std::vector <int> all_need_qicao;

    int start_pos_x=52, start_pos_y=426;
    int step_w=44;
    int button_w=36, button_h=36;

};





