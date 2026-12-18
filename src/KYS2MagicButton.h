#pragma once
#include "Object.h"
#include "Scene.h"
#include "Types.h"
#include "KYS2MSButton.h"
#include "KYS2DrawNode.h"


class KYS2MagicButton : public RunNode
{
public:
    KYS2MagicButton();
    ~KYS2MagicButton();

public:
    enum MAGIC_BUTTON_STATE
    {
        UNLEARNED,
        LIMITED,
        NORMAL
    };

    //todo: 休息未完成
    virtual void draw() override;
    virtual void dealEvent(BP_Event& e) override;
    virtual void onEntrance() override;
    virtual void onExit() override;

 
    void setButtonState(int s) {
        magic_state =
            static_cast<MAGIC_BUTTON_STATE>(s);
    }

    void setid(int id) { id_ = id; }
    void setlv(int lv) {
        lv_ = lv;
        //if (lv_ > 0) setButtonState(1);
        //else setButtonState(0);
    }
    void setNeedQicao(int qicao) { need_qicao_ = qicao; }
    void setNeedMp(int mp) { need_mp_=mp; }

    virtual void setbyQicao(int qicao);

protected:
    MAGIC_BUTTON_STATE magic_state;

    int id_;   //图标的id
    int lv_;  //武功等级
    int need_qicao_;
    int need_mp_;



};




