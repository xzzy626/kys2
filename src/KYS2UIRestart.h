#pragma once
#include "RunNode.h"
#include <vector>
#include <string>
#include "game_data.h"
#include "strfunc.h"
#include "KYS2Button.h"

class KYS2UIRestart : public RunNode
{
public:
    KYS2UIRestart();

    virtual ~KYS2UIRestart() {}

    virtual void draw() override;
    virtual void dealEvent(BP_Event& e) override;
    //virtual void onPressedOK() override;
    //virtual void onEntrance() override;
protected:
    int text1_x, text2_x, text3_x, text4_x;
    int text1_y, text2_y, text3_y, text4_y;
    int text1_id, text2_id, text3_id, text4_id;

    int pic_id;
    int pic_x, pic_y;
    int basic_x, basic_y;
    int button_x, button_y;
    int button_w, button_h;

    int button_normal_id, button_pass_id, button_press_id;

    int alpha1 = 0, alpha2 = 0, alpha3 = 0, alpha4 = 0;
    int alpha_button = 0;
    int prepared = 0;//是否已经设置好

    std::shared_ptr<KYS2Button> button;

public:
    void reset()
    {
        alpha1 = 0; alpha2 = 0; alpha3 = 0; alpha4 = 0; alpha_button = 0;
        prepared = 0;
    }

    void setTextPosition(int x1, int y1, int x2, int y2, int x3, int y3,
        int x4, int y4) 
    {
        text1_x = x1; text1_y = y1;
        text2_x = x2; text2_y = y2;
        text3_x = x3; text3_y = y3;
        text4_x = x4; text4_y = y4;
    }

    void setPicPosition(int x, int y) { pic_x = x; pic_y = y; }
    void setBasicPosition(int x, int y) { basic_x = x; basic_y = y; }

    void setPicID(int id) { pic_id = id; }
    void setTextID(int id1, int id2, int id3, int id4) {
        text1_id = id1;
        text2_id = id2;
        text3_id = id3;
        text4_id = id4;
    }
    void setButtonID(int normal_id, int pass_id, int press_id) {
        button_normal_id = normal_id;
        button_pass_id = pass_id;
        button_press_id = press_id;
    }

    void setButtonPosition(int x,int y) {
        button_x = x; button_y = y;
    }

    void setButtonSize(int w,int h) {
        button_w = w; button_h = h;
    }

};




