#pragma once
#include "RunNode.h"
#include <vector>
#include <string>
#include "game_data.h"

class KYS2Tip : public RunNode
{
public:
    KYS2Tip();
    KYS2Tip(int x, int y, int text_x, int text_y, int w, int h, int type = 0,
        int font_size = 8);
    virtual ~KYS2Tip() {}

    virtual void draw() override;
    virtual void dealEvent(BP_Event& e) override;
    //virtual void onPressedOK() override;
private:
    int type_;
    int tex_id = 0;
    int result = -1;
    int text_x, text_y;
    int font_size = 8;
    std::string text_ = "";
    std::vector<std::string> text_line_;
public:
    void setMyPos(int x, int y);
    void setType(int type);
    void setFontSize(int size) { font_size = size; }
    void setText(std::string text);
    void setTextPosition(int x, int y) { text_x = x; text_y = y; }

    //virtual void onEntrance() override;

    DEFAULT_CANCEL_EXIT;
};


