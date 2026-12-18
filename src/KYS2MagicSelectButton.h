#pragma once
#include "Object.h"
#include "Scene.h"
#include "Types.h"
#include "KYS2MSButton.h"
#include "KYS2DrawNode.h"


class KYS2MagicSelectButton : public RunNode
{
public:
    KYS2MagicSelectButton();
    ~KYS2MagicSelectButton();

public:
    enum MAGIC_SELECT_BUTTON_STATE
    {
        NOT_ACTIVATED,
        ACTIVATED
    };

    //todo: ÐÝÏ¢Î´Íê³É
    virtual void draw() override;
    virtual void dealEvent(BP_Event& e) override;
    virtual void onEntrance() override;
    virtual void onExit() override;


    void setButtonState(int s) {
        button_state =
            static_cast<MAGIC_SELECT_BUTTON_STATE>(s);
    }

    void setid(int id1, int id2) {
        normal_id = id1;
        unnormal_id = id2;
    }

protected:
    MAGIC_SELECT_BUTTON_STATE button_state= NOT_ACTIVATED;

    int normal_id,unnormal_id;
};





