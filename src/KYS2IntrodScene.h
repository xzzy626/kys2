#pragma once
#include "Object.h"
#include "Scene.h"
#include "Types.h"
#include "KYS2MSButton.h"
#include "KYS2DrawNode.h"
#include "KYS2Button.h"

class KYS2IntrodScene : public Scene
{
public:
    KYS2IntrodScene();
    ~KYS2IntrodScene();

public:

    virtual void draw() override;
    virtual void dealEvent(BP_Event& e) override;
    virtual void onEntrance() override;


private:
    std::shared_ptr<KYS2Button>button_exit;

private:
    int bg_id = 30;

    int text_x, text_y;

    int font_size;
    std::string button_text = "离开";
    int button_text_x, button_text_y;
    int button_w, button_h;
    int button_x, button_y;
    int button_normal_id, button_pass_id, button_press_id;


};




