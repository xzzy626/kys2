#pragma once
#include "Object.h"
#include "Scene.h"
#include "Types.h"
#include "KYS2MSButton.h"
#include "KYS2DrawNode.h"
#include "KYS2ItemButton.h"


class KYS2ItemSet : public RunNode
{
public:
    KYS2ItemSet();
    ~KYS2ItemSet();

public:

    //todo: ÐÝÏ¢Î´Íê³É
    virtual void draw() override;
    virtual void dealEvent(BP_Event& e) override;
    virtual void onEntrance() override;
    virtual void onExit() override;

    void UpdatebyQicao(int qicao);

protected:
    std::vector <std::shared_ptr<KYS2ItemButton>> button_arr;

    std::vector <int> all_need_qicao;
    std::vector <int> all_offset;
    std::vector <int> all_id;

    int start_pos_x = 50, start_pos_y = 426;
    int step_w = 44;
    int button_w = 36, button_h = 36;

};






