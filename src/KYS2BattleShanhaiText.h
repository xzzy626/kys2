#pragma once
#include "Object.h"
#include "Scene.h"
#include "Types.h"
#include "KYS2MSButton.h"
#include "KYS2DrawNode.h"
#include "KYS2Enemy.h"


class KYS2BattleShanhaiText : public RunNode
{
public:
    KYS2BattleShanhaiText(class KYS2BattleScene* battle_scene_);
    KYS2BattleShanhaiText() { battle_scene_ = nullptr; };
    ~KYS2BattleShanhaiText();

public:
    enum SHANHAI_TEXT_STATE
    {
        STOP,
        RUNNING
    };

    //todo: 休息未完成
    virtual void draw() override;
    virtual void dealEvent(BP_Event& e) override;
    virtual void onEntrance() override;
    virtual void onExit() override;

    void updateState();

    void setTextColor(BP_Color c) { text_color = c; }

    void setFontSize(int size) { font_size = size; }

    void reset() {
        now_pos_x = 0; now_pos_y = 0;
        s = STOP; now_frame = 0;
    }

    void setType(int s_) {
        s = static_cast<SHANHAI_TEXT_STATE>(s_);
    }

    void setSEPosition(int x1,int y1,int x2, int y2) {
        start_pos_x = x1; start_pos_y = y1;
        end_pos_x = x2; end_pos_y = y2;
    }

    void setFrame(int frame, int delay_=2) {
        total_frame = frame;  //比如说是20,则now_frame不能超过19
    }

    void setshanhai(int sh) {
        show_text = fmt1::format("{}",sh);
        sh_ = sh;
    }

    void setshanhai_type(int t) {
        shanhai_type = t;
    }

protected:
    class KYS2BattleScene* battle_scene_;

    int shanhai_type = 0;

    int sh_;

    BP_Color text_color = {255,0,0,255};
    SHANHAI_TEXT_STATE s = STOP;

    std::string show_text="";
    int now_alpha = 255;
    int font_size=20;
    int total_frame=0;
    int start_pos_x=0, start_pos_y=0;
    int end_pos_x = 0, end_pos_y = 0;

    int now_pos_x = 0;
    int now_pos_y = 0;


    int delay = 4;
    int now_frame = 0;

};




