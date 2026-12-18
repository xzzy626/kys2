#pragma once
#include "Object.h"
#include "Scene.h"
#include "Types.h"
#include "KYS2MSButton.h"
#include "KYS2DrawNode.h"


class KYS2AfterBattle : public RunNode
{
public:
    KYS2AfterBattle();
    ~KYS2AfterBattle();

public:

    //todo: 休息未完成
    virtual void draw() override;
    virtual void dealEvent(BP_Event& e) override;
    virtual void onEntrance() override;
    virtual void onExit() override;

    
    void setType(int t) { type = t; }
    

protected:
    int type = 0; //战斗胜利
    int now_frame = 0;


};




