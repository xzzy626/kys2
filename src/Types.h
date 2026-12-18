#pragma once
#include "Point.h"
#include <cstdint>
#include <string>
#include <vector>

using MAP_INT = int16_t;

template <typename T>
struct MapSquare
{
    MapSquare() {}
    MapSquare(int size) : MapSquare() { resize(size); }
    ~MapSquare()
    {
        if (data_)
        {
            delete[] data_;
        }
    }
    //不会保留原始数据
    void resize(int x)
    {
        if (data_)
        {
            delete[] data_;
        }
        data_ = new T[x * x];
        line_ = x;
    }

    T& data(int x, int y) { return data_[x + line_ * y]; }
    T& data(int x) { return data_[x]; }
    int size() { return line_; }
    int squareSize() { return line_ * line_; }
    void setAll(T v)
    {
        for (int i = 0; i < squareSize(); i++)
        {
            data_[i] = v;
        }
    }
    void copyTo(MapSquare* ms)
    {
        for (int i = 0; i < squareSize(); i++)
        {
            ms->data_[i] = data_[i];
        }
    }
    void copyFrom(MapSquare* ms)
    {
        for (int i = 0; i < squareSize(); i++)
        {
            data_[i] = ms->data_[i];
        }
    }

private:
    T* data_ = nullptr;
    int line_ = 0;
};

using MapSquareInt = MapSquare<MAP_INT>;

//前置声明
struct Role;
struct Item;
struct Magic;
struct SubMapInfo;
struct Shop;
class Save;

enum
{
    SUBMAP_COORD_COUNT = 64,
    SUBMAP_LAYER_COUNT = 6,
    MAINMAP_COORD_COUNT = 480,
    SUBMAP_EVENT_COUNT = 200,    //单场景最大事件数
    ITEM_IN_BAG_COUNT = 1000,    //最大物品数
    TEAMMATE_COUNT = 6,          //最大队伍人员数

    SCENE_MAX_BUTTON_COUNT = 8
};

enum
{
    ROLE_MAGIC_COUNT = 10,
    ROLE_TAKING_ITEM_COUNT = 4,

    MAX_MAGIC_LEVEL = 999,
    MAX_MAGIC_LEVEL_INDEX = 9,
};

enum
{
    SHOP_ITEM_COUNT = 5,
};

enum class ActType_t : int
{
    None = -1,
    Medcine,
    Fist,
    Sword,
    Knife,
    Unusual,
};

enum class OperationType_t : int
{
    None = -1,
    Light,
    Heavy,
    Long,
    Slash,
    Item,
};

using AT = ActType_t;
using OT = OperationType_t;

//成员函数若是开头大写，并且无下划线，则可以直接访问并修改

//存档中的角色数据
struct RoleSave
{
public:
    int ID;
    int HeadID, IncLife, UnUse;
    char Name[20], Nick[20];
    int Sexual;    //性别 0-男 1 女 2 其他
    int Level;
    int Exp;
    int HP, MaxHP, Hurt, Poison, PhysicalPower;
    int ExpForMakeItem;
    int EqUIp0, EqUIp1;
    //int Frame[15];    //动作帧数，改为不在此处保存，故实际无用，另外延迟帧数对效果几乎无影响，废弃
    int EqUIpMagic[4];     //装备武学
    int EqUIpMagic2[4];    //装备被动武学
    int EqUIpItem;         //装备物品
    int Frame[6];          //帧数，现仅用于占位
    int MPType, MP, MaxMP;
    int Attack, Speed, Defence, Medicine, UsePoison, Detoxification, AntiPoison, Fist, Sword, Knife, Unusual, HiddenWeapon;
    int Knowledge, Morality, AttackWithPoison, AttackTwice, Fame, IQ;
    int PracticeItem;
    int ExpForItem;
    int MagicID[ROLE_MAGIC_COUNT], MagicLevel[ROLE_MAGIC_COUNT];
    int TakingItem[ROLE_TAKING_ITEM_COUNT], TakingItemCount[ROLE_TAKING_ITEM_COUNT];
};

//实际的角色数据，基类之外的通常是战斗属性
struct Role : public RoleSave
{
public:
    int Team = 0;
    int FaceTowards = 0, Dead = 0, Step = 0;
    int Pic = 0, BattleSpeed = 0;
    int ExpGot = 0, Auto = 0;
    int FightFrame[5] = { -1 };
    int FightingFrame = 0;
    int Moved = 0, Acted = 0;
    int ActTeam = 0;    //选择行动阵营 0-我方，1-非我方，画效果层时有效

    int SelectedMagic = -1;

    int Progress = 0;

    struct ShowString
    {
        struct Color_t
        {
            uint8_t r, g, b, a;
        };
        std::string Text;
        Color_t Color;
        int Size = 0;
    };
    //显示文字效果使用
    struct ActionShowInfo
    {
        std::vector<ShowString> ShowStrings;
        int BattleHurt = 0;
        int ProgressChange = 0;
        int Effect = -1;
        ActionShowInfo()
        {
            clear();
        }
        void clear()
        {
            ShowStrings.clear();
            BattleHurt = 0;
            ProgressChange = 0;
            Effect = -1;
        }
    };
    ActionShowInfo Show;

private:
    int X_ = 0, Y_ = 0;
    int prevX_ = 0, prevY_ = 0;

public:
    MapSquare<Role*>* position_layer_ = nullptr;
    void setRolePositionLayer(MapSquare<Role*>* l) { position_layer_ = l; }
    void setPosition(int x, int y);
    void setPositionOnly(int x, int y)
    {
        X_ = x;
        Y_ = y;
    }
    void setPrevPosition(int x, int y)
    {
        prevX_ = x;
        prevY_ = y;
    }
    void resetPosition() { setPosition(prevX_, prevY_); }
    int X() { return X_; }
    int Y() { return Y_; }

    //带role的，表示后面的参数是人物武功栏
    int getRoleShowLearnedMagicLevel(int i);
    int getRoleMagicLevelIndex(int i);

    int getLearnedMagicCount();
    int getMagicLevelIndex(Magic* magic);
    int getMagicLevelIndex(int magic_id);
    int getMagicOfRoleIndex(Magic* magic);
    int getEqUIpMagicOfRoleIndex(Magic* magic);

    std::vector<Magic*> getLearnedMagics();

    void limit();

    int learnMagic(Magic* magic);
    int learnMagic(int magic_id);

    bool isAuto() { return Auto != 0 || Team != 0; }

    void addShowString(std::string text, ShowString::Color_t color = { 255, 255, 255, 255 }, int size = 28) { Show.ShowStrings.push_back({ text, color, size }); }
    void clearShowStrings() { Show.ShowStrings.clear(); }

    int movedDistance() { return abs(X_ - prevX_) + abs(Y_ - prevY_); }

    int getActProperty(int type)
    {
        switch (type)
        {
        case 0: return Medicine; break;
        case 1: return Fist; break;
        case 2: return Sword; break;
        case 3: return Knife; break;
        case 4: return Unusual; break;
        }
        return 0;
    }

    bool canUseItem(Item* i);
    void useItem(Item* i);
    void levelUp();
    bool canLevelUp();
    int getLevelUpExp(int level);
    bool canFinishedItem();
    int getFinishedExpForItem(Item* i);

    void eqUIp(Item* i);

    //以下3个函数的返回值为需要显示的数值
    int medicine(Role* r2);
    int detoxification(Role* r2);
    int usePoison(Role* r2);

public:
    int AI_Action = 0;
    int AI_MoveX = 0, AI_MoveY = 0;
    int AI_ActionX = 0, AI_ActionY = 0;
    Magic* AI_Magic = nullptr;
    Item* AI_Item = nullptr;

public:
    int Network_Action = 0;
    int Network_MoveX = 0;
    int Network_MoveY = 0;
    int Network_ActionX = 0;
    int Network_ActionY = 0;
    Magic* Network_Magic = nullptr;
    Item* Network_Item = nullptr;

public:
    int RealID = -1;
    bool Networked = false;
    bool Competing = false;

public:
    Pointf Pos;            //亚像素的直角坐标
    Pointf RealTowards;    //面对的方向，计算攻击位置，击退方向等
    //以下用于一些被动移动的计算，例如闪身，击退等，主动移动可以直接修改坐标
    Pointf Velocity;           //指该质点的速度，每帧据此计算坐标
    Pointf Acceleration;       //加速度
    //int VelocitytFrame = 0;    //大于0时质点速度才生效
    int HurtFrame = 0;         //正在受到伤害
    int CoolDown = 0;          //冷却
    int Attention = 0;         //出场
    int Invincible = 0;        //无敌时间
    int Frozen = 0;            //静止时间
    int Shake = 0;             //震动时间

    int HaveAction = 0;        //开始行动
    int ActType = -1;          //医拳剑刀特
    int ActFrame = 0;          //行动帧数
    int PreActTimer = 0;       //上次行动的时间
    int OperationType = -1;    //0-点攻击，1-面攻击，2-远程，3-闪身， 4-器
    int OperationCount = 0;    //使用同一攻击的计数
    int HurtThisFrame = 0;     //一帧内受到伤害累积
    int FindingWay = 0;        //ai正在找路

    Magic* UsingMagic = nullptr;
    Item* UsingItem = nullptr;

public:
    static Role* getMaxValue()
    {
        static Role max_role_value;
        return &max_role_value;
    }
    static std::vector<int>& level_up_list()
    {
        static std::vector<int> list;
        return list;
    }

    static void setMaxValue();
    static void setLevelUpList();
    void resetBattleInfo();
};

//存档中的物品数据
struct ItemSave
{
    int ID;
    char Name[40];
    int Name1[10];
    char Introduction[60];
    int MagicID, HiddenWeaponEffectID, User, EqUIpType, ShowIntroduction;
    int ItemType;    //0剧情，1装备，2秘笈，3药品，4暗器
    int UnKnown5, UnKnown6, UnKnown7;
    int AddHP, AddMaxHP, AddPoison, AddPhysicalPower, ChangeMPType, AddMP, AddMaxMP;
    int AddAttack, AddSpeed, AddDefence, AddMedicine, AddUsePoison, AddDetoxification, AddAntiPoison;
    int AddFist, AddSword, AddKnife, AddUnusual, AddHiddenWeapon, AddKnowledge, AddMorality, AddAttackTwice, AddAttackWithPoison;
    int OnlySUItableRole, NeedMPType, NeedMP, NeedAttack, NeedSpeed, NeedUsePoison, NeedMedicine, NeedDetoxification;
    int NeedFist, NeedSword, NeedKnife, NeedUnusual, NeedHiddenWeapon, NeedIQ;
    int NeedExp, NeedExpForMakeItem, NeedMaterial;
    int MakeItem[5], MakeItemCount[5];
};

//实际的物品数据
struct Item : ItemSave
{
public:
    static int MoneyItemID;
    static int CompassItemID;

public:
    bool isCompass();
    static void setSpecialItems();
};

//存档中的武学数据（无适合对应翻译，而且武侠小说中的武学近于魔法，暂且如此）
struct MagicSave
{
    int ID;
    char Name[20];
    int MagicType;    //1-拳，2-掌，3-指，4-剑 5-内 6-吸内力 7-补生命
    int EffectID;
    int FrameCount;
    int NeedMP; //消耗的内力

    int NeedQiCao;

    int SM_Adv[10];
    int NL_Adv[10];
    int QZ_Adv[10];
    int YJ_Adv[10];
    int YL_Adv[10];
    int JD_Adv[10];

    int LevelExp[10];
    int BasicHurt[10];

    int LD_Factor[10];
    int QZ_Factor[10];
    int YJ_Factor[10];
    int XY_Factor[10];
    int DSH_Factor[10];

    int uSkill_Factor1[10];
    int uSkill_Factor2[10];
};

struct Magic : MagicSave
{
    int calNeedMP(int level_index) { return NeedMP * ((level_index + 2) / 2); }
    //int calMaxLevelIndexByMP(int mp, int max_level);
};

//存档中的子场景数据
//约定：Scene表示游戏中运行的某个Element实例，而Map表示存储的数据
struct SubMapInfoSave
{
    int ID;
    char Name[20];
    int ExitMusic, EntranceMusic;
    int JumpSubMap, EntranceCondition;
    int MainEntranceX1, MainEntranceY1, MainEntranceX2, MainEntranceY2;
    int EntranceX, EntranceY;
    int ExitX[3], ExitY[3];
    int JumpX, JumpY, JumpReturnX, JumpReturnY;
};

//场景事件数据
struct SubMapEvent
{
    //event1为主动触发，event2为物品触发，event3为经过触发
    MAP_INT CannotWalk, Index, Event1, Event2, Event3, CurrentPic, EndPic, BeginPic, PicDelay;

private:
    MAP_INT X_, Y_;

public:
    MAP_INT X() { return X_; }
    MAP_INT Y() { return Y_; }
    void setPosition(int x, int y, SubMapInfo* submap_record);
    void setPic(int pic)
    {
        BeginPic = pic;
        CurrentPic = pic;
        EndPic = pic;
    }
};

//实际的场景数据
struct SubMapInfo : public SubMapInfoSave
{
public:
    MAP_INT& LayerData(int layer, int x, int y)
    {
        return layer_data_[layer][x + y * SUBMAP_COORD_COUNT];
    }

    MAP_INT& Earth(int x, int y)
    {
        return LayerData(0, x, y);
    }

    MAP_INT& BUIlding(int x, int y)
    {
        return LayerData(1, x, y);
    }

    MAP_INT& Decoration(int x, int y)
    {
        return LayerData(2, x, y);
    }

    MAP_INT& EventIndex(int x, int y)
    {
        return LayerData(3, x, y);
    }

    MAP_INT& BUIldingHeight(int x, int y)
    {
        return LayerData(4, x, y);
    }

    MAP_INT& DecorationHeight(int x, int y)
    {
        return LayerData(5, x, y);
    }

    SubMapEvent* Event(int x, int y)
    {
        int i = EventIndex(x, y);
        return Event(i);
    }

    SubMapEvent* Event(int i)
    {
        if (i < 0 || i >= SUBMAP_EVENT_COUNT)
        {
            return nullptr;
        }
        return &events_[i];
    }

private:
    MAP_INT layer_data_[SUBMAP_LAYER_COUNT][SUBMAP_COORD_COUNT * SUBMAP_COORD_COUNT];
    SubMapEvent events_[SUBMAP_EVENT_COUNT];
};

//存档中的商店数据
struct ShopSave
{
    int ItemID[SHOP_ITEM_COUNT], Total[SHOP_ITEM_COUNT], Price[SHOP_ITEM_COUNT];
};

//实际商店数据
struct Shop : ShopSave
{
};


struct KYS2_HeadSave
{
    char Name1[10];
    char Name2[10];
    int ID;
};

//实际内功数据
struct KYS2_Head : KYS2_HeadSave
{
};

struct KYS2_ShopSave
{
    char Name[20];
    char intro[40];
    int price;
};

//实际内功数据
struct KYS2_Shop : KYS2_ShopSave
{
};

struct KYS2_ItemSave
{
    int ID;
    char Name[30];
    int type;//0装备 1补充生命 2增加最大生命 3.豹胎易筋丸 4.玄冰碧火酒 5;青蛙 6 剧情
    int HP_factor;
    int MP_factor;
    int MaxHP_factor;
    int MaxMP_factor;
    
    int addLD;
    int addHT;
    int addSF;
    int addQZ;
    int addYJ;
    int addAQ;

};

//实际内功数据
struct KYS2_Item : KYS2_ItemSave
{
};


struct KYS2_SubMapInfoSave
{
    int ID;
    char Name[30];

    int enter_event;
    int buttonCount;
    int hasUI;

    int tex_x[SCENE_MAX_BUTTON_COUNT];
    int tex_y[SCENE_MAX_BUTTON_COUNT];
    int text_x[SCENE_MAX_BUTTON_COUNT];
    int text_y[SCENE_MAX_BUTTON_COUNT];

    int normal_tex_id[SCENE_MAX_BUTTON_COUNT];
    int unnormal_tex_id[SCENE_MAX_BUTTON_COUNT];

    int text_size[SCENE_MAX_BUTTON_COUNT];
    int trigger_event[SCENE_MAX_BUTTON_COUNT];
    int head_id[SCENE_MAX_BUTTON_COUNT];

    char text1[15];
    char text2[15];
    char text3[15];
    char text4[15];
    char text5[15];
    char text6[15];
    char text7[15];
    char text8[15];

};

//实际内功数据
struct KYS2_SubMapInfo : KYS2_SubMapInfoSave
{
    std::string getChildText(int i)
    {
        std::string result;
        switch (i)
        {
        case 0:
            result = text1;
            break;

        case 1:
            result = text2;
            break;

        case 2:
            result = text3;
            break;

        case 3:
            result = text4;
            break;

        case 4:
            result = text5;
            break;

        case 5:
            result = text6;
            break;

        case 6:
            result = text7;
            break;

        case 7:
            result = text8;
            break;
        }

        return result;
    }
};



struct KYS2_NeigongSave
{
    int ID;
    char Name[30];

    int final_magic;
    int factor_hp;
    int factor_mp;
    int factor_sf;
    int factor_ld;
    int factor_ht;
    int factor_aq;
    int factor_yl;

    int add_qz;
    int add_yj;
    int add_sf;
    int add_aq;
};

//实际内功数据
struct KYS2_Neigong : KYS2_NeigongSave
{
};

struct KYS2_RoleSave
{
    int ID;
    char Name[20];
    char Name1[10];
    char Name2[10];

    int S_W;
    int Y_Z;
    int X_Y;
    char MenPai[15];
    char Chenhao[20];

    int N_L;
    int N_L0;

    int S_M;
    int S_M0;

    int S_F;

    int L_D0;
    int BQL_D;

    int H_T0;
    int HJH_T;

    int Y_L;
    int Y_D;

    int J_D;
    int Q_Z;

    int Y_J;
    int A_Q;

    int W_X;
    int F_Y;

    int NL;
    int JYZ;
    int XXD;
    int LV;
    
    int lv_xingyi;
    int exp_xingyi;
    int lv_luohan;
    int exp_luohan;
    int lv_kongming;
    int exp_kongming;
    int lv_taijiquan;
    int exp_taijiquan;
    int lv_qishang;
    int exp_qishang;
    //int lv_juezhao;

    int lv_tiezhang;
    int exp_tiezhang;
    int lv_hunyuan;
    int exp_hunyuan;
    int lv_mianzhang;
    int exp_mianzhang;
    int lv_anran;
    int exp_anran;
    int lv_tianshan;
    int exp_tianshan;
    int lv_xianglong;
    int exp_xianglong;

    int lv_tanzhi;
    int exp_tanzhi;
    int lv_yiyang;
    int exp_yiyang;
    int lv_nianhua;
    int exp_nianhua;
    int lv_canhe;
    int exp_canhe;
    int lv_liumai;
    int exp_liumai;
    //int lv_jiuyin;

    int lv_wuyue;
    int exp_wuyue;
    int lv_jinshe;
    int exp_jinshe;
    int lv_taijijian;
    int exp_taijijian;
    int lv_xuantie;
    int exp_xuantie;
    int lv_dugu;
    int exp_dugu;
    int lv_pixie;
    int exp_pixie;

    int lv_jinzhong;
    int exp_jinzhong;
    int lv_hanbing;
    int exp_hanbing;
    int lv_beiming;
    int exp_beiming;
    int lv_jiuyang;
    int exp_jiuyang;
    int lv_longxiang;
    int exp_longxiang;
    int lv_taixuan;
    int exp_taixuan;

    int lv_jichuquan;
    int exp_jichuquan;
    int lv_jichujian;
    int exp_jichujian;

    int lv_tnxf;
    int lv_hsxf;
    int lv_zixiaxf;
    int lv_wudangxf;
    int lv_hanshaxf;
    int lv_lingboxf;
    int lv_yaowangxf;
    int lv_tiyunxf;

    //1,9,11,12,15
    int lv_jiuyangxf;
    int lv_kUIhuaxf;
    int lv_jiuyinxf;
    int lv_pixiexf;
    int lv_beimingxf;
    int lv_qiankunxf;

    int lv_liumaixf;
    int lv_yijinxf;

    /*兵器變量*/
    int no_tj;
    int no_jsj;
    int no_zwj;
    int no_ytj;
    int no_xtj;
    int no_fb;
    int no_ssf;

    int no_by;
    int no_tiejia;
    int no_wcy;

    /*劇情變量*/
    int no_jpxst;
    int no_xajh;
    int no_ssfel;
    int no_wylq;
    int no_yq;
    int no_dgb;
    int no_gwbj;
    int no_xjb;
    int no_ptj;
    int no_ygb;
    int no_hml;
    int no_jxzqt;
    int no_lgsqt;
    int no_yxdhqt;

    /*物品變量*/
    int no_jcy;
    int no_xhd;
    int no_yzs;
    int no_dhd;
    int no_jzxsw;
    int no_jhylw;
    int no_hydxg;
    int no_lbz;
    int no_btyjw;
    int no_qingwa;
    int no_tsxl;
    int no_pt;
    int no_xbbhj;
};

struct KYS2_Role :public KYS2_RoleSave
{

};