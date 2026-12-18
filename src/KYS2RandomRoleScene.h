#pragma once
#include "Object.h"
#include "Scene.h"
#include "Types.h"
#include "KYS2MSButton.h"
#include "KYS2DrawNode.h"
#include "KYS2Button.h"
#include "Types.h"
#include "KYS2InputBox.h"
#include "Random.h"

class KYS2RandomRoleScene : public Scene
{
public:
    KYS2RandomRoleScene();
    ~KYS2RandomRoleScene();

public:
    void setRoleProp(KYS2_Role*r);

    virtual void draw() override;
    virtual void dealEvent(BP_Event& e) override;
    virtual void onEntrance() override;
    virtual void onExit() override;
    virtual void onPressedCancel() override;

private:
    RandomDouble rand_;

    KYS2_Role* random_role;
    std::shared_ptr<KYS2InputBox> name1_box;
    std::shared_ptr<KYS2InputBox> name2_box;

private:
    int button_random_x, button_random_y;
    int button_random_normal_id;

    int button_ok_x, button_ok_y;
    int button_ok_normal_id;

    int button_select_x, button_select_y;
    int button_select_normal_id;

    int prop_introd_x, prop_introd_y;
    int first_prop_x, first_prop_y;
    int prop_step_x, prop_step_y;

    int name1_x, name1_y;
    int name2_x, name2_y;
};




