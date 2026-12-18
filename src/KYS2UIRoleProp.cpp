#include "KYS2UIRoleProp.h"
#include "Font.h"
#include "PotConv.h"
#include "KYS2Button.h"
#include "game_data.h"
#include "Save.h"


KYS2UIRoleProp::KYS2UIRoleProp()
{
    auto ui_role_prop_cancel = std::make_shared<KYS2Button>(x_+ SS_UI_ROLE_PROP_CANCEL_POS_X,
        y_+ SS_UI_ROLE_PROP_CANCEL_POS_Y, SS_UI_ROLE_PROP_CANCEL_W,
        SS_UI_ROLE_PROP_CANCEL_W);
    addChild(ui_role_prop_cancel);
}

KYS2UIRoleProp::KYS2UIRoleProp(int pos_x,int pos_y) : KYS2UIRoleProp()
{
    
}


KYS2UIRoleProp::~KYS2UIRoleProp()
{
}

void KYS2UIRoleProp::dealEvent(BP_Event& e)
{
    result_ = -1;
    if (e.type == BP_MOUSEBUTTONUP)
    {
        if (active_child_ >= 0)
        {
            if (getChild(active_child_)->state_ == NodePress)
            {
                setVisible(false);
            }
        }
    }
}

void KYS2UIRoleProp::draw()
{
    TextureManager::getInstance()->renderTexture("title", 7, 
        SS_UI_ROLE_PROP_RECT_POS_X, SS_UI_ROLE_PROP_RECT_POS_Y, 
        {255,255,255,255},255);

    BP_Color color_black = { 0,0,0,255 };
    BP_Color color_white = { 255,255,255,255 };
    int alpha = 255;
    auto role = Save::getInstance()->getKYS2Role(0);

    Font::getInstance()->draw(role->Name,
        SS_UI_ROLE_PROP_NAME_SIZE, SS_UI_ROLE_PROP_NAME_POS_X,
        SS_UI_ROLE_PROP_NAME_POS_Y, color_white);

    Font::getInstance()->draw(fmt1::format("{}",
        role->LV),
        SS_UI_ROLE_PROP_LV_SIZE, SS_UI_ROLE_PROP_LV_POS_X,
        SS_UI_ROLE_PROP_LV_POS_Y, color_white);

    Font::getInstance()->draw(role->MenPai,
        SS_UI_ROLE_PROP_MENPAI_SIZE, SS_UI_ROLE_PROP_MENPAI_POS_X,
        SS_UI_ROLE_PROP_MENPAI_POS_Y, color_black);

    Font::getInstance()->draw(role->Chenhao,
        SS_UI_ROLE_PROP_CHENHAO_SIZE, SS_UI_ROLE_PROP_CHENHAO_POS_X,
        SS_UI_ROLE_PROP_CHENHAO_POS_Y, color_black);

    //»­ÉúÃü
    Font::getInstance()->draw(fmt1::format("{}", role->S_M0),
        SS_UI_ROLE_PROP_BASIC_SIZE, SS_UI_ROLE_PROP_SM0_POS_X,
        SS_UI_ROLE_PROP_SM0_POS_Y, color_white);

    Font::getInstance()->draw(fmt1::format("{}", role->S_M),
        SS_UI_ROLE_PROP_BASIC_SIZE, SS_UI_ROLE_PROP_SM_POS_X,
        SS_UI_ROLE_PROP_SM_POS_Y, color_white);

    //»­ÄÚÁ¦
    Font::getInstance()->draw(fmt1::format("{}", role->N_L0),
        SS_UI_ROLE_PROP_BASIC_SIZE, SS_UI_ROLE_PROP_NL0_POS_X,
        SS_UI_ROLE_PROP_NL0_POS_Y, color_white);

    Font::getInstance()->draw(fmt1::format("{}", role->N_L),
        SS_UI_ROLE_PROP_BASIC_SIZE, SS_UI_ROLE_PROP_NL_POS_X,
        SS_UI_ROLE_PROP_NL_POS_Y, color_white);

    //»­¸£Ôµ
    Font::getInstance()->draw(fmt1::format("{}",role->F_Y),
        SS_UI_ROLE_PROP_BASIC_SIZE, SS_UI_ROLE_PROP_FY_POS_X,
        SS_UI_ROLE_PROP_FY_POS_Y, color_white);

    //»­ÉùÍû
    Font::getInstance()->draw(fmt1::format("{}",role->S_W),
        SS_UI_ROLE_PROP_BASIC_SIZE, 
        SS_UI_ROLE_PROP_FY_POS_X+ PROP_STEP_X,
        SS_UI_ROLE_PROP_FY_POS_Y, color_white);
    
    //»­ÎòÐÔ
    Font::getInstance()->draw(fmt1::format("{}",role->W_X),
        SS_UI_ROLE_PROP_BASIC_SIZE,
        SS_UI_ROLE_PROP_FY_POS_X,
        SS_UI_ROLE_PROP_FY_POS_Y+PROP_STEP_Y, color_white);


    int L_D = role->L_D0 + role->BQL_D;
    //»­Á¦µÀ
    Font::getInstance()->draw(fmt1::format("{}",L_D),
        SS_UI_ROLE_PROP_BASIC_SIZE,
        SS_UI_ROLE_PROP_FY_POS_X+PROP_STEP_X,
        SS_UI_ROLE_PROP_FY_POS_Y + PROP_STEP_Y, color_white);
    //Font::getInstance()->draw(fmt1::format("{:5}", role_->Level), );

    //»­»¤Ìå
    int H_T = role->H_T0 + role->HJH_T;
    Font::getInstance()->draw(fmt1::format("{}", H_T),
        SS_UI_ROLE_PROP_BASIC_SIZE,
        SS_UI_ROLE_PROP_FY_POS_X,
        SS_UI_ROLE_PROP_FY_POS_Y + 2*PROP_STEP_Y, color_white);

    //»­Éí·¨
    Font::getInstance()->draw(fmt1::format("{}", role->S_F),
        SS_UI_ROLE_PROP_BASIC_SIZE,
        SS_UI_ROLE_PROP_FY_POS_X+PROP_STEP_X,
        SS_UI_ROLE_PROP_FY_POS_Y + 2 * PROP_STEP_Y, color_white);

    //»­È­ÕÆ
    Font::getInstance()->draw(fmt1::format("{}", role->Q_Z),
        SS_UI_ROLE_PROP_BASIC_SIZE,
        SS_UI_ROLE_PROP_FY_POS_X,
        SS_UI_ROLE_PROP_FY_POS_Y + 3 * PROP_STEP_Y, color_white);

    //»­Óù½£
    Font::getInstance()->draw(fmt1::format("{}", role->Y_J),
        SS_UI_ROLE_PROP_BASIC_SIZE,
        SS_UI_ROLE_PROP_FY_POS_X+PROP_STEP_X,
        SS_UI_ROLE_PROP_FY_POS_Y + 3 * PROP_STEP_Y, color_white);

    //»­°µÆ÷
    Font::getInstance()->draw(fmt1::format("{}", role->A_Q),
        SS_UI_ROLE_PROP_BASIC_SIZE,
        SS_UI_ROLE_PROP_FY_POS_X,
        SS_UI_ROLE_PROP_FY_POS_Y + 4 * PROP_STEP_Y, color_white);

    //»­Ò½ÁÆ
    Font::getInstance()->draw(fmt1::format("{}", role->Y_L),
        SS_UI_ROLE_PROP_BASIC_SIZE,
        SS_UI_ROLE_PROP_FY_POS_X + PROP_STEP_X,
        SS_UI_ROLE_PROP_FY_POS_Y + 4 * PROP_STEP_Y, color_white);

    //»­ÓÃ¶¾
    Font::getInstance()->draw(fmt1::format("{}", role->Y_D),
        SS_UI_ROLE_PROP_BASIC_SIZE,
        SS_UI_ROLE_PROP_FY_POS_X,
        SS_UI_ROLE_PROP_FY_POS_Y + 5 * PROP_STEP_Y, color_white);

    //»­½â¶¾
    Font::getInstance()->draw(fmt1::format("{}", role->J_D),
        SS_UI_ROLE_PROP_BASIC_SIZE,
        SS_UI_ROLE_PROP_FY_POS_X + PROP_STEP_X,
        SS_UI_ROLE_PROP_FY_POS_Y + 5 * PROP_STEP_Y, color_white);

    //»­Òø×Ó
    Font::getInstance()->draw(fmt1::format("{}", role->Y_Z),
        SS_UI_ROLE_PROP_BASIC_SIZE,
        SS_UI_ROLE_PROP_YZ_POS_X,
        SS_UI_ROLE_PROP_YZ_POS_Y, color_white);
}

