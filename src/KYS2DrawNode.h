#pragma once
#include "RunNode.h"

//辅助绘制的类
class KYS2DrawNode : public RunNode
{
public:
    virtual ~KYS2DrawNode() {}
    virtual void draw() override;
    void addPicInfo(int num,int x,int y) ;
    void picInfoAnimation(int num, int start_frame,int total_frame);
    //第num个事件对象的死亡动画
    void picDeadAnimation(int num, int total_frame);
    //删除某个指定的pic
    void delNumPic(int num);
    void setNumPicPosition(int num,int x,int y);

    //增加一个文本框
    void addPicInfotype2(const std::string&s, int num, int x, int y,int alpha);

    void setSomePicPositionAndID(const std::vector<int> &pic_num,
        const std::vector<int>& pic_id, const std::vector<int>& pic_x,
        const std::vector<int>& pic_y,int delay_,int if_del);

    void setSomePicPositionAndAlpha(const std::vector<int>& pic_num,
        const std::vector<int>& pic_alpha, const std::vector<int>& pic_x,
        const std::vector<int>& pic_y, int delay_, int if_del);

    void manyPicDeadAnimation(const std::vector<int>& pic_nums,
        int total_frame);

    void setAinfoText(int i, std::string text_) { Infos[i].text = text_; }
    void setAinfoFontsize(int i, int size) { Infos[i].font_size = size; }
    void setAinfoTextWH(int i,int w,int h) { Infos[i].text_w=w; 
        Infos[i].text_h = h;}

    void setAinfoID(int i, int id) { Infos[i].num = id; }
    void setAinfoColor(int i,BP_Color c) { Infos[i].color = c; }
    void setAinfoType(int i, int t) { Infos[i].type= t; }
    void setAinfoPath(int i, std::string p) { Infos[i].path = p; }

    //void setNumPicPosition(int num, int x, int y);

    void clear()
    {
        Infos.clear();
    }
    struct Info
    {
        int type = 0;
        int x = 0, y = 0;
        std::string text;
        int num = 0;
        int alpha = 255;
        int need_white = 0;
        int alpha1 = 255;

        int font_size = 20;
        int text_w = 0;
        int text_h = 0;
        BP_Color color = { 255,255,255,255 };
        std::string path = "";
    };
    std::vector<Info> Infos;
};


