#pragma once
#include "TextBox.h"

class KYS2MSButton : public TextBox
{
public:
    KYS2MSButton() { resize_with_text_ = false; rect_line_size = 1; }
    KYS2MSButton(int pos_x, int pos_y, int w, int h, int text_x, int text_y,
        int size, std::string text, int type=0, int trigger_event= -1);

    virtual ~KYS2MSButton();

    //void InitMumber();
    void dealEvent(BP_Event& e) override;
    void draw() override;
    int getTexutreID() { return texture_normal_id_; }
    int getEvent() { return trigger_event_; }

private:
    int type_;
    int rect_line_size;
    int trigger_event_;
};



