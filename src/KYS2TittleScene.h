#pragma once
#include "Object.h"
#include "Scene.h"
#include "Types.h"
#include "KYS2MSButton.h"
#include "KYS2DrawNode.h"
#include "KYS2Button.h"

class KYS2TittleScene : public Scene
{
public:
    KYS2TittleScene();
    ~KYS2TittleScene();

public:

    virtual void draw() override;
    virtual void dealEvent(BP_Event& e) override;
    virtual void onEntrance() override;
    virtual void onExit() override;
    virtual void onPressedCancel() override;

    void updateInfo();
    void reset();

private:
    Texture* paper_tex;
    std::shared_ptr<KYS2Button>button_crjh;
    std::shared_ptr<KYS2Button>button_fyzq;
    std::shared_ptr<KYS2Button>button_qyhc;
    std::shared_ptr<KYS2Button>button_fjgy;

private:
    int now_frame = 0;
    int bg_id = 0;
    int bg_start_frame, bg_final_frame;
    int bg_start_alpha = 25, bg_step_alpha = 12,bg_alpha;

    int title_start_frame, title_final_frame;
    int title_start_id, title_final_id;
    int title_now_id;
    int title_x, title_y;

    int paper_start_frame, paper_final_frame;
    int paper_id;
    int paper_rel_pos_x;
    int paper_start_pos_x, paper_start_pos_y;
    int paper_final_pos_x, paper_final_pos_y;

    int paper_now_pos_x, paper_now_pos_y;

    int ts_total_frame = 100;
    
    int delay = 2;

    int button_w, button_h;
    int button1_x, button1_y;
    int button_step_x;
    int button1_normal_id, button1_pass_id, button1_press_id;

    int button2_normal_id, button2_pass_id, button2_press_id;
    int button3_normal_id, button3_pass_id, button3_press_id;
    int button4_normal_id, button4_pass_id, button4_press_id;

};



