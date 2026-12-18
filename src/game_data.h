#pragma once
#include "Save.h"
#include "NewSave.h"
#include "Types.h"
#include <vector>

extern Save::BaseInfo globalData;
extern std::vector<Magic> kys2Magic;
extern std::vector<KYS2_Role> kys2Role;
extern std::vector<KYS2_Neigong>kys2Neigong;
extern std::vector<KYS2_Head>kys2Head;
extern std::vector<KYS2_Shop>kys2Shop;
extern std::vector<KYS2_Item>kys2Item;
extern std::vector<KYS2_SubMapInfo>kys2SubMapInfo;

static const int MS_HENYANG_POS_X = 368;
static const int MS_HENYANG_POS_Y = 443;
static const int MS_HENYANG_W = 50;
static const int MS_HENYANG_H = 20;
static const int MS_HENYANG_TEXT_X = 0;
static const int MS_HENYANG_TEXT_Y = 0;
static const int MS_HENYANG_TEXT_SIZE = 16;
static const int MS_HENYANG_EVENT = 20;

static const int MS_WULIANG_POS_X = 229;
static const int MS_WULIANG_POS_Y = 411;
static const int MS_WULIANG_W = 65;
static const int MS_WULIANG_H = 20;
static const int MS_WULIANG_TEXT_X = 0;
static const int MS_WULIANG_TEXT_Y = 0;
static const int MS_WULIANG_TEXT_SIZE = 16;
static const int MS_WULIANG_EVENT = 21;

static const int MS_HOME_POS_X = 325;
static const int MS_HOME_POS_Y = 393;
static const int MS_HOME_W = 50;
static const int MS_HOME_H = 20;
static const int MS_HOME_TEXT_X = 0;
static const int MS_HOME_TEXT_Y = 0;
static const int MS_HOME_TEXT_SIZE = 16;
static const int MS_HOME_EVENT = 23;

static const int MS_FW_POS_X = 440;
static const int MS_FW_POS_Y = 410;
static const int MS_FW_W = 65;
static const int MS_FW_H = 20;
static const int MS_FW_TEXT_X = 0;
static const int MS_FW_TEXT_Y = 0;
static const int MS_FW_TEXT_SIZE = 16;
static const int MS_FW_EVENT = 25;

static const int MS_PoMiao_POS_X = 132;
static const int MS_PoMiao_POS_Y = 313;
static const int MS_PoMiao_W = 45;
static const int MS_PoMiao_H = 20;
static const int MS_PoMiao_TEXT_X = 0;
static const int MS_PoMiao_TEXT_Y = 0;
static const int MS_PoMiao_TEXT_SIZE = 16;
static const int MS_PoMiao_EVENT = 28;

static const int MS_SHaoLin_POS_X = 272;
static const int MS_SHaoLin_POS_Y = 180;
static const int MS_SHaoLin_W = 50;
static const int MS_SHaoLin_H = 20;
static const int MS_SHaoLin_TEXT_X = 0;
static const int MS_SHaoLin_TEXT_Y = 0;
static const int MS_SHaoLin_TEXT_SIZE = 16;
static const int MS_SHaoLin_EVENT = 29;


static const int MS_wudang_POS_X = 224;
static const int MS_wudang_POS_Y = 254;
static const int MS_wudang_W = 50;
static const int MS_wudang_H = 20;
static const int MS_wudang_TEXT_X = 0;
static const int MS_wudang_TEXT_Y = 0;
static const int MS_wudang_TEXT_SIZE = 16;
static const int MS_wudang_EVENT = 37;


static const int MS_huashan_POS_X = 200;
static const int MS_huashan_POS_Y = 159;
static const int MS_huashan_W = 50;
static const int MS_huashan_H = 20;
static const int MS_huashan_TEXT_X = 0;
static const int MS_huashan_TEXT_Y = 0;
static const int MS_huashan_TEXT_SIZE = 16;
static const int MS_huashan_EVENT = 40;


static const int MS_mingjiao_POS_X = 87;
static const int MS_mingjiao_POS_Y = 87;
static const int MS_mingjiao_W = 65;
static const int MS_mingjiao_H = 20;
static const int MS_mingjiao_TEXT_X = 0;
static const int MS_mingjiao_TEXT_Y = 0;
static const int MS_mingjiao_TEXT_SIZE = 16;
static const int MS_mingjiao_EVENT = 52;

//Subscene的UI系统位置
static const int SS_UI_WHOLE_POS_X = -1;
static const int SS_UI_WHOLE_POS_Y = 0;

static const int SS_UI_POS_X = 4;
static const int SS_UI_POS_Y = 3;
static const int SS_UI_NAME_POS_X = 59;
static const int SS_UI_NAME_POS_Y = 15;
static const int SS_UI_NAME_SIZE = 15;
static const int SS_UI_CHENHAO_POS_X = 122;
static const int SS_UI_CHENHAO_POS_Y = 15;
static const int SS_UI_CHENHAO_SIZE = 13;

static const int SS_UI_HEAD_POS_X = 16;
static const int SS_UI_HEAD_POS_Y = 17;

static const int SS_UI_HP_POS_X = 59;
static const int SS_UI_HP_POS_Y = 34;
static const int SS_UI_HP_LINE_POS_X = 90;
static const int SS_UI_HP_LINE_POS_Y = 38;

static const int SS_UI_MP_POS_X = 59;
static const int SS_UI_MP_POS_Y = 46;
static const int SS_UI_MP_LINE_POS_X = 90;
static const int SS_UI_MP_LINE_POS_Y = 49;

static const int SS_UI_JYZ_POS_X = 59;
static const int SS_UI_JYZ_POS_Y = 58;
static const int SS_UI_JYZ_LINE_POS_X = 90;
static const int SS_UI_JYZ_LINE_POS_Y = 61;

static const int SS_UI_HP_SIZE = 11;

static const int SS_UI_NEXT_LEVEL_POS_X = 7;
static const int SS_UI_NEXT_LEVEL_POS_Y = 80;
static const int NEXT_LEVEL_STEP_X = 36;

static const int SS_UI_NEXT_LEVEL_W = 27;
static const int SS_UI_NEXT_LEVEL_H = 31;

//UI ROLE_PROPERTY的基本设置
static const int SS_UI_ROLE_PROP_RECT_POS_X = 215;
static const int SS_UI_ROLE_PROP_RECT_POS_Y = 102;

static const int SS_UI_ROLE_PROP_CANCEL_POS_X = 395;
static const int SS_UI_ROLE_PROP_CANCEL_POS_Y = 104;

static const int SS_UI_ROLE_PROP_CANCEL_W = 15;
static const int SS_UI_ROLE_PROP_CANCEL_H = 15;

//
static const int SS_UI_ROLE_PROP_NAME_POS_X = 230;
static const int SS_UI_ROLE_PROP_NAME_POS_Y = 114;
static const int SS_UI_ROLE_PROP_NAME_SIZE = 16;

static const int SS_UI_ROLE_PROP_LV_POS_X = 352;
static const int SS_UI_ROLE_PROP_LV_POS_Y = 115;
static const int SS_UI_ROLE_PROP_LV_SIZE = 14;

static const int SS_UI_ROLE_PROP_MENPAI_POS_X = 230;
static const int SS_UI_ROLE_PROP_MENPAI_POS_Y = 140;
static const int SS_UI_ROLE_PROP_MENPAI_SIZE = 16;

static const int SS_UI_ROLE_PROP_CHENHAO_POS_X = 300;
static const int SS_UI_ROLE_PROP_CHENHAO_POS_Y = 140;
static const int SS_UI_ROLE_PROP_CHENHAO_SIZE = 16;

static const int SS_UI_ROLE_PROP_SM0_POS_X = 283;
static const int SS_UI_ROLE_PROP_SM0_POS_Y = 174;
static const int SS_UI_ROLE_PROP_SM0_SIZE = 14;

static const int SS_UI_ROLE_PROP_SM_POS_X = 331;
static const int SS_UI_ROLE_PROP_SM_POS_Y = 174;

static const int SS_UI_ROLE_PROP_NL0_POS_X = 288;
static const int SS_UI_ROLE_PROP_NL0_POS_Y = 192;

static const int SS_UI_ROLE_PROP_NL_POS_X = 331;
static const int SS_UI_ROLE_PROP_NL_POS_Y = 192;

//基本人物属性所在位置
static const int SS_UI_ROLE_PROP_BASIC_SIZE = 16;

static const int SS_UI_ROLE_PROP_FY_POS_X = 279;
static const int SS_UI_ROLE_PROP_FY_POS_Y = 215;

static const int PROP_STEP_X = 74;
static const int PROP_STEP_Y = 20;

static const int SS_UI_ROLE_PROP_YZ_POS_X = 281;
static const int SS_UI_ROLE_PROP_YZ_POS_Y = 347;


//UI MAGIC 位置的基本设置
static const int SS_UI_MAGIC_RECT_POS_X = 202;
static const int SS_UI_MAGIC_RECT_POS_Y = 87;

static const int SS_UI_MAGIC_CANCEL_POS_X = 403;
static const int SS_UI_MAGIC_CANCEL_POS_Y = 88;
static const int SS_UI_MAGIC_CANCEL_W = 15;
static const int SS_UI_MAGIC_CANCEL_H = 15;

static const int SS_UI_QUAN_POS_X = 205;
static const int SS_UI_QUAN_POS_Y = 89;
static const int SS_UI_QUAN_W = 36;
static const int SS_UI_QUAN_H = 20;

static const int MAGIC_STEP_X = 39;

//具体武功的位置
static const int SS_UI_MAGIC1_POS_X = 213;
static const int SS_UI_MAGIC1_POS_Y = 124;
static const int MAGIC_TEX_STEP_Y = 40;

static const int MAGIC_TEXT_REL_POS_X = 42;
static const int MAGIC_TEXT_REL_POS_Y = 4;

static const int MAGIC_LV_3_REL_POS_X = 133;
static const int MAGIC_LV_4_REL_POS_X = 144;
static const int MAGIC_LV_5_REL_POS_X = 155;
static const int MAGIC_LV_REL_POS_Y = 4;
static const int MAGIC_TEXT_SIZE = 24;

static const int EACH_TYPE_MAGIC_NUM = 6;

//退出游戏ui相关参数
static const int SS_UI_CANCEL_RECT_POS_X = 162;
static const int SS_UI_CANCEL_RECT_POS_Y = 123;

static const int SS_UI_CANCEL_TEXT_POS_X = 186;
static const int SS_UI_CANCEL_TEXT_POS_Y = 142;
static const int SS_UI_CANCEL_TEXT_SIZE = 21;

static const int SS_UI_CANCEL_BUTTON_OK_POS_X = 242;
static const int SS_UI_CANCEL_BUTTON_OK_POS_Y = 172;

static const int SS_UI_CANCEL_BUTTON_OK_W = 55;
static const int SS_UI_CANCEL_BUTTON_OK_H = 20;

static const int SS_UI_CANCEL_BUTTON_TEXT_X = 18;
static const int SS_UI_CANCEL_BUTTON_TEXT_Y = 1;

static const int SS_UI_CANCEL_BUTTON_CANCEL_POS_X = 307;
static const int SS_UI_CANCEL_BUTTON_CANCEL_POS_Y = 172;

//保存游戏ui相关位置
static const int SS_UI_SAVE_RECT_POS_X = 184;
static const int SS_UI_SAVE_RECT_POS_Y = 102;

static const int SS_UI_SAVE_TEXT_POS_X = 249;
static const int SS_UI_SAVE_TEXT_POS_Y = 112;
static const int SS_UI_SAVE_TEXT_SIZE = 26;

static const int SS_UI_SAVE_CANCEL_BUTTON_POS_X = 276;
static const int SS_UI_SAVE_CANCEL_BUTTON_POS_Y = 354;

static const int SS_UI_SAVE_CANCEL_TEXT_POS_X = 10;
static const int SS_UI_SAVE_CANCEL_TEXT_POS_Y = 1;
static const int SS_UI_SAVE_CANCEL_TEXT_SIZE = 17;

static const int SS_UI_SAVE_RECORD1_BUTTON_POS_X = 200;
static const int SS_UI_SAVE_RECORD1_BUTTON_POS_Y = 145;
static const int SS_UI_SAVE_RECORD1_BUTTON_W = 201;
static const int SS_UI_SAVE_RECORD1_BUTTON_H = 59;

static const int SS_UI_SAVE_RECORD1_TEXT_POS_X = 213;
static const int SS_UI_SAVE_RECORD1_TEXT_POS_Y = 152;
static const int SS_UI_SAVE_RECORD1_TEXT_SIZE = 18;

static const int SS_UI_SAVE_RECORD1_LV_POS_X = 283;
static const int SS_UI_SAVE_RECORD1_LV_POS_Y = 152;

//
static const int SS_UI_SAVE_RECORD1_MENPAI_POS_X = 333;
static const int SS_UI_SAVE_RECORD1_MENPAI_POS_Y = 152;

//年月日
static const int SS_UI_SAVE_RECORD1_NYR_POS_X = 207;
static const int SS_UI_SAVE_RECORD1_NYR_POS_Y = 179;

//时分
static const int SS_UI_SAVE_RECORD1_SF_POS_X = 315;
static const int SS_UI_SAVE_RECORD1_SF_POS_Y = 179;

static const int SS_UI_SAVE_STEP_Y = 66;



//==============================================================
//物品ui相关位置
static const int SS_UI_ITEM_RECT_POS_X = 183;
static const int SS_UI_ITEM_RECT_POS_Y = 69;

static const int SS_UI_ITEM_EQUIP_TEXT_POS_X = 192;
static const int SS_UI_ITEM_EQUIP_TEXT_POS_Y = 105;
static const int SS_UI_ITEM_EQUIP_TEXT_SIZE = 12;

static const int SS_UI_ITEM_EQUIP_BUTTON_POS_X = 184;
static const int SS_UI_ITEM_EQUIP_BUTTON_POS_Y = 71;

static const int SS_UI_ITEM_EQUIP_BUTTON_W = 58;
static const int SS_UI_ITEM_EQUIP_BUTTON_H = 21;
static const int SS_UI_ITEM_EQUIP_X_STEP = 63;

static const int SS_UI_ITEM_CANCEL_BUTTON_POS_X = 372;
static const int SS_UI_ITEM_CANCEL_BUTTON_POS_Y = 71;
static const int SS_UI_ITEM_CANCEL_BUTTON_W = 21;
static const int SS_UI_ITEM_CANCEL_BUTTON_H = 21;

static const int SS_UI_ITEM_ZHUANG_TEXT_POS_X = 30;
static const int SS_UI_ITEM_ZHUANG_TEXT_POS_Y = 26;
static const int SS_UI_ITEM_ZHUANG_TEXT_SIZE = 9;

static const int SS_UI_ITEM_FIRST_POS_X = 196;
static const int SS_UI_ITEM_FIRST_POS_Y = 124;
static const int SS_UI_ITEM_NAME_POS_X = 3;
static const int SS_UI_ITEM_NAME_POS_Y = 39;
static const int SS_UI_ITEM_NAME_TEXT_SIZE = 10;

static const int SS_UI_ITEM_BUTTON_W = 36;
static const int SS_UI_ITEM_BUTTON_H = 36;

static const int SS_UI_ITEM_BUTTON_STEP_W = 48;
static const int SS_UI_ITEM_BUTTON_STEP_H = 57;

//
static const int SS_UI_ITEM_EQUIP_XB_POS_X = 291;
static const int SS_UI_ITEM_EQUIP_XB_POS_Y = 302;
static const int SS_UI_ITEM_EQUIP_XB_TEXT_SIZE = 15;

static const int SS_UI_ITEM_EQUIP_XB_W = 35;
static const int SS_UI_ITEM_EQUIP_XB_H = 32;

static const int SS_UI_ITEM_EQUIP_XJ_POS_X = 339;
static const int SS_UI_ITEM_EQUIP_XJ_POS_Y = 302;

static const int SS_UI_SPEC_EQUIP_REL_X = 30;
static const int SS_UI_SPEC_EQUIP_REL_Y = 23;
static const int SS_UI_SPEC_EQUIP_TEXT_SIZE = 9;

static const int SS_UI_SPEC_EQUIP_RECT_W = 49;
static const int SS_UI_SPEC_EQUIP_RECT_H = 23;

static const int SS_UI_SPEC_DAN_REL_X = 26;
static const int SS_UI_SPEC_DAN_REL_Y = 23;
static const int SS_UI_SPEC_DAN_TEXT_SIZE = 9;

static const int SS_UI_SPEC_DAN_RECT_W = 65;
static const int SS_UI_SPEC_DAN_RECT_H = 25;

static const int NUM_ITEM_PLOT = 14;
static const int NUM_ITEM_DAN = 13;

static const int NUM_ITEM_ATTACK = 7;
static const int NUM_ITEM_DEFEND = 4;
static const int NUM_ITEM_EQUIP = 11;
//====================================================


//内功ui相关位置
static const int SS_UI_Neigong_RECT_POS_X = 168;
static const int SS_UI_Neigong_RECT_POS_Y = 52;

static const int SS_UI_Neigong_First_POS_X = 181;
static const int SS_UI_Neigong_First_POS_Y = 100;

static const int SS_UI_Neigong_STEP_W = 61;
static const int SS_UI_Neigong_STEP_H = 67;

static const int SS_UI_Neigong_Cancel_BUTTON_POS_X = 411;
static const int SS_UI_Neigong_Cancel_BUTTON_POS_Y = 55;

static const int SS_UI_Neigong_Cancel_BUTTON_W = 15;
static const int SS_UI_Neigong_Cancel_BUTTON_H = 15;

static const int SS_UI_Neigong_ICON_W = 36;
static const int SS_UI_Neigong_ICON_H = 36;

static const int SS_UI_Neigong_Name_POS_X = -3;
static const int SS_UI_Neigong_Name_POS_Y = 41;
static const int SS_UI_Neigong_Name_TEXT_SIZE = 13;

static const int SS_UI_Neigong_LV_ICON_X = 36;
static const int SS_UI_Neigong_LV_ICON_Y = 6;

static const int SS_UI_Neigong_XXD_POS_X = 308;
static const int SS_UI_Neigong_XXD_POS_Y = 360;
static const int SS_UI_Neigong_XXD_SIZE = 17;

static const int NUM_ITEM_Neigong = 16;
static const int NEIGONG_FIRST_NUM = 38;

//内功有单独的结构，弃用此变量。
static const int NUM_ITEM_NEIGONG_FIRST = 40;

static const int NUM_NEIGONG_LV_FIRST_TITLE = 19;


static const int SS_UI_Neigong_SHOW_ABS_X = 454;
static const int SS_UI_Neigong_SHOW_ABS_Y = 108;

static const int SS_UI_Neigong_SHOW_POS_X = -2;
static const int SS_UI_Neigong_SHOW_POS_Y = 45;

static const int SS_UI_Neigong_SHOW_FINAL_POS_X = -2;
static const int SS_UI_Neigong_SHOW_FINAL_POS_Y = -14;

static const int SS_UI_Neigong_SHOW_TEXT_SIZE = 19;
//===================================================


//talk data
static const int SS_TALK_RIGHT_RECT_POS_X = 584;
static const int SS_TALK_RIGHT_RECT_POS_Y = 311;

static const int SS_TALK_LEFT_RECT_POS_X = 12;
static const int SS_TALK_LEFT_RECT_POS_Y = 311;

static const int SS_TALK_TEXT_W = 438;
static const int SS_TALK_TEXT_H = 75;

static const int SS_TALK_RIGHT_TEXT_POS_X = 19;
static const int SS_TALK_RIGHT_TEXT_POS_Y = 359;

static const int SS_TALK_LEFT_TEXT_POS_X = 114;
static const int SS_TALK_LEFT_TEXT_POS_Y = 359;

static const int SS_TALK_TEXT_SIZE = 19;

static const int SS_TALK_RIGHT_HEAD_POS_X = 496;
static const int SS_TALK_RIGHT_HEAD_POS_Y = 322;

static const int SS_TALK_LEFT_HEAD_POS_X = 22;
static const int SS_TALK_LEFT_HEAD_POS_Y = 324;

static const int SS_TALK_HEAD_W = 83;
static const int SS_TALK_HEAD_H = 99;

//
static const int SS_TALK_RIGHT_NAME_POS_X = 380;
static const int SS_TALK_RIGHT_NAME_POS_Y = 326;

static const int SS_TALK_LEFT_NAME_POS_X = 122;
static const int SS_TALK_LEFT_NAME_POS_Y = 326;

static const int SS_TALK_NAME_SIZE = 22;


static const int SS_TALK_RIGHT_ICON_POS_X = 432;
static const int SS_TALK_RIGHT_ICON_POS_Y = 424;

static const int SS_TALK_LEFT_ICON_POS_X = 534;
static const int SS_TALK_LEFT_ICON_POS_Y = 424;

static const int SS_TALK_ICON_START_FRAME = 29;
static const int SS_TALK_ICON_TOTAL_FRAME = 5;

static const int TALK_BOX_RIGHT_NUM = 34;
static const int TALK_BOX_LEFT_NUM = 28;
//================================================

static const int NUM_OF_SHOP = 4;

static const int UI_SHOP_RECT_TEX_ID = 35;
static const int UI_SHOP_FIRST_TEXT_SIZE = 18;

static const int UI_SHOP_RECT_POS_X = 156;
static const int UI_SHOP_RECT_POS_Y = 128;

static const int UI_SHOP_FIRST_TEXT_POS_X = 167;
static const int UI_SHOP_FIRST_TEXT_POS_Y = 137;

static const int UI_SHOP_SECOND_TEXT_SIZE = 18;
static const int UI_SHOP_SECOND_TEXT_POS_X = 174;
static const int UI_SHOP_SECOND_TEXT_POS_Y = 164;

static const int UI_SHOP_YZ_TEXT_SIZE = 16;
static const int UI_SHOP_YZ_TEXT_POS_X = 301;
static const int UI_SHOP_YZ_TEXT_POS_Y = 269;

static const int UI_SHOP_FIRST_ITEM_POS_X = 168;
static const int UI_SHOP_FIRST_ITEM_POS_Y = 189;
static const int UI_SHOP_ITEM_STEP_H = 19;

static const int UI_SHOP_ITEM_W = 258;
static const int UI_SHOP_ITEM_H = 16;

static const int UI_SHOP_ITEM_TEXT_SIZE = 16;

static const int UI_SHOP_ITEM_TEX_ID = 14;

static const int  UI_SHOP_CANCEL_POS_X = 175;
static const int  UI_SHOP_CANCEL_POS_Y = 270;
static const int  UI_SHOP_CANCEL_W = 31;
static const int  UI_SHOP_CANCEL_H = 16;

static const int  UI_SHOP_CANCEL_TEXT_SIZE = 16;


static const int  UI_SHOP_NORMAL_TEXT_SIZE = 17;
static const int  UI_SHOP_NORMAL_BUTTON_W = 55;
static const int  UI_SHOP_NORMAL_BUTTON_H = 20;

static const int  UI_SHOP_NORMAL_DIST_W = 8;
static const int  UI_SHOP_NORMAL_DIST_H = 8;

static const int  UI_SHOP_NORMAL_BUTTON_ID = 10;

static const int  UI_SHOP_NORMAL_TIP_RECT_TEX_ID = 9;
static const int  UI_SHOP_NORMAL_TIP_TEXT_SIZE = 21;
static const int  UI_SHOP_NORMAL_TIP_RECT_POS_X = 164;
static const int  UI_SHOP_NORMAL_TIP_RECT_POS_Y = 146;

static const int  UI_SHOP_NORMAL_TIP_RECT_W = 272;
static const int  UI_SHOP_NORMAL_TIP_RECT_H = 92;

static const int  UI_SHOP_NORMAL_TIP_TEXT_POS_X = 186;
static const int  UI_SHOP_NORMAL_TIP_TEXT_POS_Y = 166;



//=================================
static const int  UI_RESTART_BASIC_POS_X = 250;
static const int  UI_RESTART_BASIC_POS_Y = 200;

static const int  UI_RESTART_ROLE_POS_X = -58;
static const int  UI_RESTART_ROLE_POS_Y = -42;

static const int  UI_RESTART_TEXT1_POS_X = 266;
static const int  UI_RESTART_TEXT1_POS_Y = -146;

static const int  UI_RESTART_TEXT2_POS_X = 207;
static const int  UI_RESTART_TEXT2_POS_Y = -134;

static const int  UI_RESTART_TEXT3_POS_X = 207;
static const int  UI_RESTART_TEXT3_POS_Y = 8;

static const int  UI_RESTART_TEXT4_POS_X = 145;
static const int  UI_RESTART_TEXT4_POS_Y = -146;

static const int  UI_RESTART_BUTTON_POS_X = -210;
static const int  UI_RESTART_BUTTON_POS_Y = 112;

static const int  UI_RESTART_BUTTON_W = 38;
static const int  UI_RESTART_BUTTON_H = 130;

static const int  UI_RESTART_ROLE_ID = 40;

static const int  UI_RESTART_TEXT1_ID = 36;
static const int  UI_RESTART_TEXT2_ID = 37;
static const int  UI_RESTART_TEXT3_ID = 38;
static const int  UI_RESTART_TEXT4_ID = 39;

static const int  UI_RESTART_BUTTON_NORAML_ID = 41;
static const int  UI_RESTART_BUTTON_PASS_ID = 42;
static const int  UI_RESTART_BUTTON_PRESS_ID = 43;

static const int  BLACK_BG_ID = 44;


//battlescene

/*
int bg_x, bg_y; //战斗地图位置
int tulv_x, tulv_y; //大师的坐标
int role_x, role_y;//主角的坐标
int top_ui_x, top_ui_y;//顶部ui的位置

int down_ui_x, down_ui_y;//底部ui的位置
int magic_icon_x, magic_icon_y;//武功图标的位置
*/

static const int  UI_BATTLEINS_BG_POS_X = 0;
static const int  UI_BATTLEINS_BG_POS_Y = 132;

static const int  UI_BATTLEINS_TULV_POS_X = 144;
static const int  UI_BATTLEINS_TULV_POS_Y = 133;
static const int  UI_BATTLEINS_TULV_TX_POS_X = 30;
static const int  UI_BATTLEINS_TULV_TX_POS_Y = 20;
static const int  UI_BATTLEINS_TULV_HP_POS_X = 110;
static const int  UI_BATTLEINS_TULV_HP_POS_Y = 25;
static const int  UI_BATTLEINS_TULV_MP_POS_X = 110;
static const int  UI_BATTLEINS_TULV_MP_POS_Y = 48;

static const int  UI_BATTLEINS_TULV_QICAO_POS_X = 117;
static const int  UI_BATTLEINS_TULV_QICAO_POS_Y = 88;

static const int  UI_BATTLEINS_TX_W = 56;
static const int  UI_BATTLEINS_TX_H = 67;

static const int  UI_BATTLEINS_ROLE_POS_X = 396;
static const int  UI_BATTLEINS_ROLE_POS_Y = 212;
static const int  UI_BATTLEINS_ROLE_TX_POS_X = 514;
static const int  UI_BATTLEINS_ROLE_TX_POS_Y = 20;
static const int  UI_BATTLEINS_ROLE_HP_POS_X = 311;
static const int  UI_BATTLEINS_ROLE_HP_POS_Y = 25;
static const int  UI_BATTLEINS_ROLE_MP_POS_X = 311;
static const int  UI_BATTLEINS_ROLE_MP_POS_Y = 48;

static const int  UI_BATTLEINS_TOPUI_POS_X = 0;
static const int  UI_BATTLEINS_TOPUI_POS_Y = 0;

static const int  UI_BATTLEINS_DOWNUI_POS_X = 0;
static const int  UI_BATTLEINS_DOWNUI_POS_Y = 303;

static const int  UI_BATTLEINS_MICON_POS_X = 52;
static const int  UI_BATTLEINS_MICON_POS_Y = 386;
//==========================================

static const int  UI_BATTLE_TBG_POS_X = 117;
static const int  UI_BATTLE_TBG_POS_Y = 75;

static const int  UI_BATTLE_ROLE_POS_X = 198;
static const int  UI_BATTLE_ROLE_POS_Y = 141;


//titlescene  pos
static const int  UI_TITLE_BG_START_FRAME = 10;
static const int  UI_TITLE_BG_FINAL_FRAME = 24;

static const int  UI_TITLE_BG_START_ALPHA = 25;
static const int  UI_TITLE_BG_STEP_ALPHA = 12;

static const int  UI_TITLE_BT_START_FRAME = 38;
static const int  UI_TITLE_BT_FINAL_FRAME = 52;

static const int  UI_TITLE_BT_START_ID = 32;
static const int  UI_TITLE_BT_FINAL_ID = 39;

static const int  UI_TITLE_BT_POS_X = 140;
static const int  UI_TITLE_BT_POS_Y = 50;

static const int  UI_TITLE_PAPER_START_FRAME = 66;
static const int  UI_TITLE_PAPER_FINAL_FRAME = 84;

static const int  UI_TITLE_PAPER_ID = 2;


static const int  UI_TITLE_PAPER_REL_POS_X = 457;

static const int  UI_TITLE_PAPER_START_POS_X = 405;
static const int  UI_TITLE_PAPER_START_POS_Y = 240;
static const int  UI_TITLE_PAPER_FINAL_POS_X = 170;
static const int  UI_TITLE_PAPER_FINAL_POS_Y = 240;

static const int  UI_TITLE_TOTAL_FRAME = 86;
static const int  UI_TITLE_DELAY_FRAME = 2;

static const int  UI_TITLE_BUTTON1_POS_X = 226;
static const int  UI_TITLE_BUTTON1_POS_Y = 269;

static const int  UI_TITLE_BUTTON_STEP_POS_X = 50;

static const int  UI_TITLE_BUTTON1_ID = 3;
static const int  UI_TITLE_BUTTON2_ID = 7;
static const int  UI_TITLE_BUTTON3_ID = 11;
static const int  UI_TITLE_BUTTON4_ID = 15;