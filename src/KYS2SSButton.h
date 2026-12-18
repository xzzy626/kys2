#pragma once
#include "TextBox.h"

class KYS2SSButton : public TextBox
{
public:
    KYS2SSButton() { resize_with_text_ = false;}
    KYS2SSButton(std::string path, int pos_x, int pos_y,
        int w, int h, int text_x, int text_y, int size, std::string text,
        int normal_id, int pass_id = -1, int press_id = -1, int trigger_event = -1,
        int head_id=-1);

    virtual ~KYS2SSButton();

    //void InitMumber();
    void dealEvent(BP_Event& e) override;
    void draw() override;
    int getTexutreID() { return texture_normal_id_; }
    int getEvent() { return trigger_event_; }
    void setEvent(int e) { trigger_event_=e; }

private:
    int trigger_event_;
    int head_id_;
};
