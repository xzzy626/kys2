#pragma once
#include "Object.h"
#include "Scene.h"
#include "Types.h"
#include "KYS2MSButton.h"
#include "KYS2DrawNode.h"
#include "KYS2MagicButton.h"


class KYS2ExitButton : public KYS2MagicButton
{
public:
    KYS2ExitButton();
    ~KYS2ExitButton();

public:

    //todo: 休息未完成
    virtual void draw() override;
    //virtual void dealEvent(BP_Event& e) override;
    //virtual void onEntrance() override;
    //virtual void onExit() override;

    virtual void setbyQicao(int qicao) override;

    void setcanExit(int ifExit);

protected:
    int can_exit = 0;//0代表不可以逃跑，1代表可以



};





