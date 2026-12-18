#include "KYS2UIMagic.h"
#include "Font.h"
#include "PotConv.h"
#include "KYS2Button.h"
#include "game_data.h"
#include "Save.h"


KYS2UIMagic::KYS2UIMagic()
{
    auto ui_magic_quan = std::make_shared<KYS2Button>(SS_UI_QUAN_POS_X,
        SS_UI_QUAN_POS_Y, SS_UI_QUAN_W,
        SS_UI_QUAN_H);
    addChild(ui_magic_quan);

    auto ui_magic_zhang = std::make_shared<KYS2Button>(SS_UI_QUAN_POS_X+ 
        MAGIC_STEP_X,
        SS_UI_QUAN_POS_Y, SS_UI_QUAN_W,
        SS_UI_QUAN_H);
    addChild(ui_magic_zhang);

    auto ui_magic_zhi = std::make_shared<KYS2Button>(SS_UI_QUAN_POS_X +
        2*MAGIC_STEP_X,
        SS_UI_QUAN_POS_Y, SS_UI_QUAN_W,
        SS_UI_QUAN_H);
    addChild(ui_magic_zhi);

    auto ui_magic_jian = std::make_shared<KYS2Button>(SS_UI_QUAN_POS_X +
        3 * MAGIC_STEP_X,
        SS_UI_QUAN_POS_Y, SS_UI_QUAN_W,
        SS_UI_QUAN_H);
    addChild(ui_magic_jian);

    auto ui_magic_nei = std::make_shared<KYS2Button>(SS_UI_QUAN_POS_X +
        4 * MAGIC_STEP_X,
        SS_UI_QUAN_POS_Y, SS_UI_QUAN_W,
        SS_UI_QUAN_H);
    addChild(ui_magic_nei);

    auto ui_magic_cancel = std::make_shared<KYS2Button>(SS_UI_MAGIC_CANCEL_POS_X,
        SS_UI_MAGIC_CANCEL_POS_Y, SS_UI_MAGIC_CANCEL_W,
        SS_UI_MAGIC_CANCEL_H);
    addChild(ui_magic_cancel);
}

KYS2UIMagic::KYS2UIMagic(int pos_x, int pos_y) : KYS2UIMagic()
{
    setPosition(pos_x, pos_y);
}


KYS2UIMagic::~KYS2UIMagic()
{
}

void KYS2UIMagic::dealEvent(BP_Event& e)
{
    result_ = -1;
    if (e.type == BP_MOUSEBUTTONUP)
    {
        if (active_child_ == 5)
        {
            if (getChild(active_child_)->state_ == NodePress)
            {
                setVisible(false);
            }
        }
    }
}

void KYS2UIMagic:: drawMagic(int magic_level[],int magic_icon[],
                  std::string magic_name[])
{
    auto tex_manager = TextureManager::getInstance();
    auto font = Font::getInstance();
    for (int i = 0; i < EACH_TYPE_MAGIC_NUM; i++)
    {
        if (magic_level[i] < 1)
        {
            tex_manager->renderTexture("magic", 0, x_ + SS_UI_MAGIC1_POS_X,
                y_ + SS_UI_MAGIC1_POS_Y+ i* MAGIC_TEX_STEP_Y);
        }
        else
        {
            tex_manager->renderTexture("magic", magic_icon[i], 
                x_ + SS_UI_MAGIC1_POS_X,
                y_ + SS_UI_MAGIC1_POS_Y+ i* MAGIC_TEX_STEP_Y);
            font->draw(magic_name[i], MAGIC_TEXT_SIZE,
                x_ + SS_UI_MAGIC1_POS_X + MAGIC_TEXT_REL_POS_X,
                y_ + SS_UI_MAGIC1_POS_Y + MAGIC_TEXT_REL_POS_Y+
                i * MAGIC_TEX_STEP_Y,{0,0,0,255});

            font->draw(fmt1::format("{}", magic_level[i]),
                MAGIC_TEXT_SIZE,
                x_ + SS_UI_MAGIC1_POS_X + MAGIC_TEXT_REL_POS_X 
                + MAGIC_LV_3_REL_POS_X,
                y_ + SS_UI_MAGIC1_POS_Y + MAGIC_LV_REL_POS_Y+
                i* MAGIC_TEX_STEP_Y);
        }
    }
}

void KYS2UIMagic::draw()
{
    TextureManager::getInstance()->renderTexture("title", 8,
        SS_UI_MAGIC_RECT_POS_X, SS_UI_MAGIC_RECT_POS_Y,
        { 255,255,255,255 }, 255);

    //auto font = Font::getInstance();
    //auto magics = Save::getInstance()->getMagics();
    //auto tex_manager = TextureManager::getInstance();
    auto save = Save::getInstance();
    auto role = Save::getInstance()->getKYS2Role(0);
    int magic_level[EACH_TYPE_MAGIC_NUM];
    std::string magic_name[EACH_TYPE_MAGIC_NUM];
    int magic_icon[EACH_TYPE_MAGIC_NUM];

    if (active_child_ >= 0)
    {
        //画各种武功
        if (active_child_ == 0)
        {
            magic_level[0] = role->lv_xingyi;
            magic_level[1] = role->lv_luohan;
            magic_level[2] = role->lv_kongming;
            magic_level[3] = role->lv_taijiquan;
            magic_level[4] = role->lv_qishang;
            magic_level[5] = save->kkk;

            magic_name[0] = "形意拳";
            magic_name[1] = "罗汉拳";
            magic_name[2] = "空明拳";
            magic_name[3] = "太极拳";
            magic_name[4] = "七伤拳";
            magic_name[5] = "还我漂漂拳";

            //for(int i=0;i<EACH_TYPE_MAGIC_NUM;i++)
                //magic_icon[i] = EACH_TYPE_MAGIC_NUM* active_child_+i+1;
            //drawMagic(magic_level, magic_name);
        }
        //掌法
        else if (active_child_ == 1)
        {
            magic_level[0] = role->lv_tiezhang;
            magic_level[1] = role->lv_mianzhang;
            magic_level[2] = role->lv_hunyuan;
            magic_level[3] = role->lv_anran;
            magic_level[4] = role->lv_tianshan;
            magic_level[5] = role->lv_xianglong;

            magic_name[0] = "铁掌";
            magic_name[1] = "绵掌";
            magic_name[2] = "混元掌";
            magic_name[3] = "黯然销魂掌";
            magic_name[4] = "天山六阳掌";
            magic_name[5] = "降龙十八掌";
        }
        else if (active_child_ == 2)
        {
            magic_level[0] = role->lv_tanzhi;
            magic_level[1] = role->lv_yiyang;
            magic_level[2] = role->lv_nianhua;
            magic_level[3] = role->lv_canhe;
            magic_level[4] = role->lv_liumai;
            magic_level[5] = save->hhh;

            magic_name[0] = "弹指神通";
            magic_name[1] = "一阳指";
            magic_name[2] = "拈花指";
            magic_name[3] = "参合指";
            magic_name[4] = "六脉神剑";
            magic_name[5] = "九阴白骨爪";
        }
        else if (active_child_ == 3)
        {
            magic_level[0] = role->lv_wuyue;
            magic_level[1] = role->lv_jinshe;
            magic_level[2] = role->lv_taijijian;
            magic_level[3] = role->lv_xuantie;
            magic_level[4] = role->lv_dugu;
            magic_level[5] = role->lv_pixie;

            magic_name[0] = "五岳剑法";
            magic_name[1] = "金蛇剑法";
            magic_name[2] = "太极剑法";
            magic_name[3] = "玄铁剑法";
            magic_name[4] = "独孤九剑";
            magic_name[5] = "辟邪剑法";
        }
        else if (active_child_ == 4)
        {
            magic_level[0] = role->lv_jinzhong;
            magic_level[1] = role->lv_hanbing;
            magic_level[2] = role->lv_beiming;
            magic_level[3] = role->lv_jiuyang;
            magic_level[4] = role->lv_longxiang;
            magic_level[5] = role->lv_taixuan;

            magic_name[0] = "吐纳术";
            magic_name[1] = "寒冰真气";
            magic_name[2] = "北冥神功";
            magic_name[3] = "九阳神功";
            magic_name[4] = "龙象波若功";
            magic_name[5] = "太玄神功";
        }

        for (int i = 0; i < EACH_TYPE_MAGIC_NUM; i++)
            magic_icon[i] = EACH_TYPE_MAGIC_NUM * active_child_ + i + 1;
        drawMagic(magic_level, magic_icon,magic_name);

    }
}

void KYS2UIMagic::forceActiveChild()
{
    for (int i = 0; i < childs_.size(); i++)
    {
        childs_[i]->setState(NodeNormal);
        if (i == active_child_)
        {
            childs_[i]->setState(NodePress);
        }
    }
}

int KYS2UIMagic::checkChildState()
{
    int r = -1;
    for (int i = 0; i < getChildCount(); i++)
    {
        if (getChild(i)->getState() == NodePress)
        {
            r = i;
        }
    }
    return r;
}

