#pragma once
#include "TextBox.h"

class KYS2Button : public TextBox
{
public:
    KYS2Button() { resize_with_text_ = false; }
    KYS2Button(const std::string& path, int normal_id, int pass_id = -1, int press_id = -1);
    KYS2Button(int pos_x, int pos_y, int size_w, int size_h,
        int normal_id = -1, int pass_id = -1, int press_id = -1);
    KYS2Button(int pos_x, int pos_y, int text_x, int text_y, 
        int size_w, int size_h,const std::string& path,
        int normal_id = -1, int pass_id = -1, int press_id = -1);

    virtual ~KYS2Button();

    //void InitMumber();
    void dealEvent(BP_Event& e) override;
    void draw() override;
    int getTexutreID() { return texture_normal_id_; }
    void setAlpha(int alpha) { button_alpha_ = alpha; }

private:
    int button_alpha_ = -1;
};


