#pragma once
#include "RunNode.h"
#include <vector>
#include <string>
#include "game_data.h"

class KYS2Talk : public RunNode
{
public:
    KYS2Talk() { icon_first_frame = 0; }
    KYS2Talk(std::string c, int text_x, int text_y,
        int text_w, int text_h,
        int name_x, int name_y, int head_x, int head_y, int icon_x, int icon_y,
        int h = -1, int type = 0, int size = 19, int name_size = 19,
        int head_w = 83, int head_h = 99);

    virtual ~KYS2Talk() {}

    virtual void draw() override;
    virtual void dealEvent(BP_Event& e) override;
    virtual void onPressedOK() override;
    virtual void onEntrance() override;
private:
    std::vector<std::string> content_lines_;
    int current_line_ = 0;
    //每次最多只显示四行字
    int height_ = 4;
    std::string content_;
    int icon_first_frame = 0;
    int text_x, text_y;
    int text_w, text_h;
    int name_x, name_y;
    int head_x, head_y;
    int head_w, head_h;
    int icon_x, icon_y;
    int head_id_ = -1;
    int font_size = 19;
    int name_size = 19;
    int type = 0;
    int cur_frame = 0;
    std::string head_name = "";

public:
    void setContent(std::string c) { content_ = c; }
    void setHeadID(int h);
    void setTalkStyle(int s) { type = s; }
    void setFontSize(int s) { font_size = s; }
    void setTextPosition(int x, int y) { text_x = x; text_y = y; }
    void setTextSize(int x, int y) { text_w = x; text_h = y; }
    void setNamePosition(int x, int y) { name_x = x; name_y = y; }
    void setHeadPosition(int x, int y) { head_x = x; head_y = y; }
    void setHeadSize(int x, int y) { head_w = x; head_h = y; }
    void setIconPosition(int x, int y) { icon_x = x; icon_y = y; }
    void setNameSize(int size) { name_size = size; }

    DEFAULT_CANCEL_EXIT;
};


