#include "NewSave.h"
#include "PotConv.h"
#include <fstream>
#include <iostream>

#include "fmt1.h"

#define GET_OFFSET(field) (int((char*)(&(a.field)) - (char*)(&a)))
#define BIND_FIELD_INT(key, field) FieldInfo(key, 0, GET_OFFSET(field), sizeof(a.field))
#define BIND_FIELD_TEXT(key, field) FieldInfo(key, 1, GET_OFFSET(field), sizeof(a.field))

const std::vector<NewSave::FieldInfo>& NewSave::getFieldInfo(const std::string& name)
{
    if (name == "Base") { return getInstance()->base_; }
    if (name == "ItemList") { return getInstance()->item_list_; }
    if (name == "Role") { return getInstance()->role_; }
    if (name == "Item") { return getInstance()->item_; }
    if (name == "Magic") { return getInstance()->magic_; }
    if (name == "SubMapInfo") { return getInstance()->submapinfo_; }
    if (name == "Shop") { return getInstance()->shop_; }
    if (name == "kys2role") { return getInstance()->kys2_role_; }
    if (name == "kys2neigong") { return getInstance()->kys2_neigong_; }
    if (name == "kys2head") { return getInstance()->kys2_head_; }
    if (name == "kys2shop") { return getInstance()->kys2_shop_; }
    if (name == "kys2item") { return getInstance()->kys2_item_; }
    if (name == "kys2submapinfo") { return getInstance()->kys2_submapinfo_; }
}

/*
struct BaseInfo
{
    int hengshan1, love_henshan1, love_hengshan2, love_TBG, love_YL, love_LPZ, love_YBQ, love_LHC, love_YLS, love_wuliang, love_jianzhong;
    int cjID; int aaa, bbb, ccc, ddd, eee, fff; int hhh, iii, kkk, lll, mmm, nnn, ooo, ppp, qqq, rrr, sss, ttt;
    char jjj[10]; int SQ1, SQ2, SQ3, SQ4, SQ5, SQ6, SQ7, SQ8, SQ9;
    int Encode
};
*/

void NewSave::initDBFieldInfo()
{
    if (base_.size() == 0)
    {
        Save::BaseInfo a;
        base_ =
        {
            BIND_FIELD_INT("衡山1", hengshan1),
            BIND_FIELD_INT("爱衡山1", love_hengshan1),
            BIND_FIELD_INT("爱衡山2", love_hengshan2),
            BIND_FIELD_INT("爱华山", love_huashan),
            BIND_FIELD_INT("田伯光剧情", love_TBG),
            BIND_FIELD_INT("仪琳剧情", love_YL),
            BIND_FIELD_INT("林平之剧情", love_LPZ),
            BIND_FIELD_INT("岳不群剧情", love_YBQ),
            BIND_FIELD_INT("令狐冲剧情", love_LHC),
            BIND_FIELD_INT("岳灵珊剧情", love_YLS),
            BIND_FIELD_INT("无量剧情", love_wuliang),
            BIND_FIELD_INT("剑冢剧情", love_jianzhong),
            BIND_FIELD_INT("场景编码", cjID),

            BIND_FIELD_INT("左右互搏", aaa),
            BIND_FIELD_INT("五岳掌门", bbb),
            BIND_FIELD_INT("何太冲剧情", ccc),
            BIND_FIELD_INT("万劫谷剧情", ddd),
            BIND_FIELD_INT("天龙寺剧情", eee),
            BIND_FIELD_INT("武当剧情", fff),
            BIND_FIELD_INT("九阴等级", hhh),
            BIND_FIELD_INT("九阴经验", iii),
            BIND_FIELD_INT("绝招等级", kkk),
            BIND_FIELD_INT("绝招经验", lll),
            BIND_FIELD_INT("光明剧情", mmm),

            BIND_FIELD_INT("雪山剧情", nnn),
            BIND_FIELD_INT("未知一", ooo),
            BIND_FIELD_INT("未知二", ppp),
            BIND_FIELD_INT("未知三", qqq),
            BIND_FIELD_INT("打赢作者次数", rrr),
            BIND_FIELD_INT("嵩山剧情", sss),
            BIND_FIELD_INT("襄阳衙门", ttt),
            BIND_FIELD_INT("几成功力", xxx),

            BIND_FIELD_TEXT("选择", jjj),

            BIND_FIELD_INT("黑木崖剧情", SQ1),
            BIND_FIELD_INT("阿紫剧情", SQ2),
            BIND_FIELD_INT("少林弃徒", SQ3),
            BIND_FIELD_INT("杀人数量", SQ4),
            BIND_FIELD_INT("乔峰聚贤庄", SQ5),

            BIND_FIELD_INT("未知六", SQ6),
            BIND_FIELD_INT("未知七", SQ7),
            BIND_FIELD_INT("未知八", SQ8),
            BIND_FIELD_INT("未知九", SQ9),

            BIND_FIELD_INT("内部编码", Encode),
        };
    }
    if (item_list_.size() == 0)
    {
        ItemList a;
        item_list_ =
        {
            BIND_FIELD_INT("物品编号", item_id),
            BIND_FIELD_INT("物品数量", count),
        };
    }

    /*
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
};
    */
    if (kys2_role_.size() == 0)
    {
        KYS2_Role a;
        kys2_role_ =
        {
            BIND_FIELD_INT("编号", ID),
            BIND_FIELD_TEXT("姓名", Name),
            BIND_FIELD_TEXT("姓", Name1),
            BIND_FIELD_TEXT("名", Name2),

            BIND_FIELD_INT("声望", S_W),
            BIND_FIELD_INT("银子", Y_Z),
            BIND_FIELD_INT("道德", X_Y),
            BIND_FIELD_TEXT("门派", MenPai),
            BIND_FIELD_TEXT("称号", Chenhao),

            BIND_FIELD_INT("内力", N_L),
            BIND_FIELD_INT("内力0", N_L0),

            BIND_FIELD_INT("生命", S_M),
            BIND_FIELD_INT("生命0", S_M0),

            BIND_FIELD_INT("身法", S_F),

            BIND_FIELD_INT("基础力道", L_D0),
            BIND_FIELD_INT("加成力道", BQL_D),

            BIND_FIELD_INT("基础护体", H_T0),
            BIND_FIELD_INT("加成护体", HJH_T),

            BIND_FIELD_INT("医疗", Y_L),
            BIND_FIELD_INT("用毒", Y_D),

            BIND_FIELD_INT("解毒", J_D),
            BIND_FIELD_INT("拳掌", Q_Z),

            BIND_FIELD_INT("御剑", Y_J),
            BIND_FIELD_INT("暗器", A_Q),

            BIND_FIELD_INT("悟性", W_X),
            BIND_FIELD_INT("福缘", F_Y),

            BIND_FIELD_INT("内力属性", NL),
            BIND_FIELD_INT("经验值", JYZ),
            BIND_FIELD_INT("学习点", XXD),
            BIND_FIELD_INT("等级", LV),

            BIND_FIELD_INT("形意拳等级", lv_xingyi),
            BIND_FIELD_INT("形意拳经验", exp_xingyi),
            BIND_FIELD_INT("罗汉拳等级", lv_luohan),
            BIND_FIELD_INT("罗汉拳经验", exp_luohan),
            BIND_FIELD_INT("空明拳等级", lv_kongming),
            BIND_FIELD_INT("空明拳经验", exp_kongming),
            BIND_FIELD_INT("太极拳等级", lv_taijiquan),
            BIND_FIELD_INT("太极拳经验", exp_taijiquan),
            BIND_FIELD_INT("七伤拳等级", lv_qishang),
            BIND_FIELD_INT("七伤拳经验", exp_qishang),

            BIND_FIELD_INT("铁掌等级", lv_tiezhang),
            BIND_FIELD_INT("铁掌经验", exp_tiezhang),
            BIND_FIELD_INT("浑元掌等级", lv_hunyuan),
            BIND_FIELD_INT("浑元掌经验", exp_hunyuan),
            BIND_FIELD_INT("绵掌等级", lv_mianzhang),
            BIND_FIELD_INT("绵掌经验", exp_mianzhang),
            BIND_FIELD_INT("黯然掌等级", lv_anran),
            BIND_FIELD_INT("黯然掌经验", exp_anran),
            BIND_FIELD_INT("天山掌等级", lv_tianshan),
            BIND_FIELD_INT("天山掌经验", exp_tianshan),
            BIND_FIELD_INT("降龙掌等级", lv_xianglong),
            BIND_FIELD_INT("降龙掌经验", exp_xianglong),
            
            BIND_FIELD_INT("弹指等级", lv_tanzhi),
            BIND_FIELD_INT("弹指经验", exp_tanzhi),
            BIND_FIELD_INT("一阳指等级", lv_yiyang),
            BIND_FIELD_INT("一阳指经验", exp_yiyang),
            BIND_FIELD_INT("拈花等级", lv_nianhua),
            BIND_FIELD_INT("拈花经验", exp_nianhua),
            BIND_FIELD_INT("参合等级", lv_canhe),
            BIND_FIELD_INT("参合经验", exp_canhe),
            BIND_FIELD_INT("六脉等级", lv_liumai),
            BIND_FIELD_INT("六脉经验", exp_liumai),

            BIND_FIELD_INT("五岳等级", lv_wuyue),
            BIND_FIELD_INT("五岳经验", exp_wuyue),
            BIND_FIELD_INT("金蛇剑等级", lv_jinshe),
            BIND_FIELD_INT("金蛇剑经验", exp_jinshe),
            BIND_FIELD_INT("太极剑等级", lv_taijijian),
            BIND_FIELD_INT("太极剑经验", exp_taijijian),
            BIND_FIELD_INT("玄铁剑等级", lv_xuantie),
            BIND_FIELD_INT("玄铁剑经验", exp_xuantie),
            BIND_FIELD_INT("独孤等级", lv_dugu),
            BIND_FIELD_INT("独孤经验", exp_dugu),
            BIND_FIELD_INT("辟邪等级", lv_pixie),
            BIND_FIELD_INT("辟邪经验", exp_pixie),

            BIND_FIELD_INT("吐纳等级", lv_jinzhong),
            BIND_FIELD_INT("吐纳经验", exp_jinzhong),
            BIND_FIELD_INT("寒冰等级", lv_hanbing),
            BIND_FIELD_INT("寒冰经验", exp_hanbing),
            BIND_FIELD_INT("北冥等级", lv_beiming),
            BIND_FIELD_INT("北冥经验", exp_beiming),
            BIND_FIELD_INT("九阳等级", lv_jiuyang),
            BIND_FIELD_INT("九阳经验", exp_jiuyang),
            BIND_FIELD_INT("龙象等级", lv_longxiang),
            BIND_FIELD_INT("龙象经验", exp_longxiang),
            BIND_FIELD_INT("太玄等级", lv_taixuan),
            BIND_FIELD_INT("太玄经验", exp_taixuan),

            BIND_FIELD_INT("基础拳等级", lv_jichuquan),
            BIND_FIELD_INT("基础拳经验", exp_jichuquan),
            BIND_FIELD_INT("基础剑等级", lv_jichujian),
            BIND_FIELD_INT("基础剑经验", exp_jichujian),

            BIND_FIELD_INT("吐纳心法等级", lv_tnxf),
            BIND_FIELD_INT("华山心法等级", lv_hsxf),
            BIND_FIELD_INT("紫霞心法等级", lv_zixiaxf),
            BIND_FIELD_INT("武当心法等级", lv_wudangxf),
            BIND_FIELD_INT("含沙心法等级", lv_hanshaxf),
            BIND_FIELD_INT("凌波心法等级", lv_lingboxf),
            BIND_FIELD_INT("药王心法等级", lv_yaowangxf),
            BIND_FIELD_INT("梯云心法等级", lv_tiyunxf),
            BIND_FIELD_INT("九阳心法等级", lv_jiuyangxf),
            BIND_FIELD_INT("葵花心法等级", lv_kUIhuaxf),
            BIND_FIELD_INT("九阴心法等级", lv_jiuyinxf),
            BIND_FIELD_INT("辟邪心法等级", lv_pixiexf),

            BIND_FIELD_INT("北冥心法等级", lv_beimingxf),
            BIND_FIELD_INT("乾坤心法等级", lv_qiankunxf),
            BIND_FIELD_INT("六脉心法等级", lv_liumaixf),
            BIND_FIELD_INT("易筋心法等级", lv_yijinxf),

            BIND_FIELD_INT("铁剑数", no_tj),
            BIND_FIELD_INT("金蛇剑数", no_jsj),
            BIND_FIELD_INT("真武剑数", no_zwj),
            BIND_FIELD_INT("倚天剑数", no_ytj),
            BIND_FIELD_INT("玄铁剑数", no_xtj),
            BIND_FIELD_INT("飞镖数", no_fb),
            BIND_FIELD_INT("生死符数", no_ssf),
            BIND_FIELD_INT("布衣数", no_by),
            BIND_FIELD_INT("铁甲数", no_tiejia),
            BIND_FIELD_INT("乌蝉衣数", no_wcy),

            BIND_FIELD_INT("金盆洗手帖数", no_jpxst),
            BIND_FIELD_INT("笑傲江湖谱数", no_xajh),
            BIND_FIELD_INT("赏善罚恶令数", no_ssfel),
            BIND_FIELD_INT("五岳令旗数", no_wylq),
            BIND_FIELD_INT("瑶琴数", no_yq),
            BIND_FIELD_INT("打狗棒数", no_dgb),
            BIND_FIELD_INT("关外白酒数", no_gwbj),
            BIND_FIELD_INT("犀角杯数", no_xjb),
            BIND_FIELD_INT("葡萄酒数", no_ptj),
            BIND_FIELD_INT("夜光杯数", no_ygb),

            BIND_FIELD_INT("黑木令数", no_hml),
            BIND_FIELD_INT("聚贤庄请帖数", no_jxzqt),
            BIND_FIELD_INT("擂鼓山请帖数", no_lgsqt),
            BIND_FIELD_INT("华山论剑帖数", no_yxdhqt),
            
            BIND_FIELD_INT("金疮药数", no_jcy),
            BIND_FIELD_INT("小还丹数", no_xhd),
            BIND_FIELD_INT("玉真散数", no_yzs),
            BIND_FIELD_INT("大还丹数", no_dhd),
            BIND_FIELD_INT("九转熊蛇丸数", no_jzxsw),
            BIND_FIELD_INT("九花玉露丸数", no_jhylw),
            BIND_FIELD_INT("黑玉断续膏数", no_hydxg),
            BIND_FIELD_INT("腊八粥数", no_lbz),
            BIND_FIELD_INT("豹胎易筋丸数", no_btyjw),
            BIND_FIELD_INT("青蛙数", no_qingwa),

            BIND_FIELD_INT("天山雪莲数", no_tsxl),
            BIND_FIELD_INT("蟠桃数", no_pt),
            BIND_FIELD_INT("玄冰碧火酒数", no_xbbhj),
        };
    }

    if (kys2_neigong_.size() == 0)
    {
        KYS2_Neigong a;
        kys2_neigong_ =
        {
            BIND_FIELD_INT("编号", ID),
            BIND_FIELD_TEXT("名称", Name),
            BIND_FIELD_INT("悟出武功", final_magic),
            BIND_FIELD_INT("生命因子", factor_hp),
            BIND_FIELD_INT("内力因子", factor_mp),
            BIND_FIELD_INT("身法因子", factor_sf),
            BIND_FIELD_INT("力道因子", factor_ld),
            BIND_FIELD_INT("护体因子", factor_ht),
            BIND_FIELD_INT("暗器因子", factor_aq),
            BIND_FIELD_INT("御剑因子", factor_yl),

            BIND_FIELD_INT("增加拳掌", add_qz),
            BIND_FIELD_INT("增加御剑", add_yj),
            BIND_FIELD_INT("增加身法", add_sf),
            BIND_FIELD_INT("增加暗器", add_aq),
        };
    }

    if (kys2_head_.size() == 0)
    {
        KYS2_Head a;
        kys2_head_ =
        {
            BIND_FIELD_TEXT("头像姓", Name1),
            BIND_FIELD_TEXT("头像名", Name2),
            BIND_FIELD_INT("编号", ID),
        };
    }

    if (kys2_shop_.size() == 0)
    {
        KYS2_Shop a;
        kys2_shop_ =
        {
            BIND_FIELD_TEXT("物品名称", Name),
            BIND_FIELD_TEXT("介紹", intro),
            BIND_FIELD_INT("售价", price),
        };
    }

    /*
    int ID;
    char Name[30];
    int type;//1补充生命 2增加最大生命 3.豹胎易筋丸 4.玄冰碧火酒 5;青蛙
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
    */

    if (kys2_item_.size() == 0)
    {
        KYS2_Item a;
        kys2_item_ =
        {
            BIND_FIELD_INT("物品编号", ID),
            BIND_FIELD_TEXT("物品名字", Name),
            BIND_FIELD_INT("物品类型", type),

            BIND_FIELD_INT("生命因子", HP_factor),
            BIND_FIELD_INT("内力因子", MP_factor),
            BIND_FIELD_INT("最大生命因子", MaxHP_factor),
            BIND_FIELD_INT("最大内力因子", MaxMP_factor),

            BIND_FIELD_INT("力道加成", addLD),
            BIND_FIELD_INT("护体加成", addHT),
            BIND_FIELD_INT("身法加成", addSF),
            BIND_FIELD_INT("拳掌加成", addQZ),
            BIND_FIELD_INT("御剑加成", addYJ),
            BIND_FIELD_INT("暗器加成", addAQ),

        };
    }

    if (kys2_submapinfo_.size() == 0)
    {
        KYS2_SubMapInfo a;
        kys2_submapinfo_ =
        {
            BIND_FIELD_INT("场景编号", ID),
            BIND_FIELD_TEXT("场景名字", Name),

            BIND_FIELD_INT("场景进入事件", enter_event),
            BIND_FIELD_INT("按钮数量", buttonCount),
            BIND_FIELD_INT("有属性界面", hasUI),

            BIND_FIELD_INT("纹理横坐标1", tex_x[0]),
            BIND_FIELD_INT("纹理横坐标2", tex_x[1]),
            BIND_FIELD_INT("纹理横坐标3", tex_x[2]),
            BIND_FIELD_INT("纹理横坐标4", tex_x[3]),
            BIND_FIELD_INT("纹理横坐标5", tex_x[4]),
            BIND_FIELD_INT("纹理横坐标6", tex_x[5]),
            BIND_FIELD_INT("纹理横坐标7", tex_x[6]),
            BIND_FIELD_INT("纹理横坐标8", tex_x[7]),

            BIND_FIELD_INT("纹理纵坐标1", tex_y[0]),
            BIND_FIELD_INT("纹理纵坐标2", tex_y[1]),
            BIND_FIELD_INT("纹理纵坐标3", tex_y[2]),
            BIND_FIELD_INT("纹理纵坐标4", tex_y[3]),
            BIND_FIELD_INT("纹理纵坐标5", tex_y[4]),
            BIND_FIELD_INT("纹理纵坐标6", tex_y[5]),
            BIND_FIELD_INT("纹理纵坐标7", tex_y[6]),
            BIND_FIELD_INT("纹理纵坐标8", tex_y[7]),

            BIND_FIELD_INT("文字横坐标1", text_x[0]),
            BIND_FIELD_INT("文字横坐标2", text_x[1]),
            BIND_FIELD_INT("文字横坐标3", text_x[2]),
            BIND_FIELD_INT("文字横坐标4", text_x[3]),
            BIND_FIELD_INT("文字横坐标5", text_x[4]),
            BIND_FIELD_INT("文字横坐标6", text_x[5]),
            BIND_FIELD_INT("文字横坐标7", text_x[6]),
            BIND_FIELD_INT("文字横坐标8", text_x[7]),

            BIND_FIELD_INT("文字纵坐标1", text_y[0]),
            BIND_FIELD_INT("文字纵坐标2", text_y[1]),
            BIND_FIELD_INT("文字纵坐标3", text_y[2]),
            BIND_FIELD_INT("文字纵坐标4", text_y[3]),
            BIND_FIELD_INT("文字纵坐标5", text_y[4]),
            BIND_FIELD_INT("文字纵坐标6", text_y[5]),
            BIND_FIELD_INT("文字纵坐标7", text_y[6]),
            BIND_FIELD_INT("文字纵坐标8", text_y[7]),

            BIND_FIELD_INT("正常纹理1", normal_tex_id[0]),
            BIND_FIELD_INT("正常纹理2", normal_tex_id[1]),
            BIND_FIELD_INT("正常纹理3", normal_tex_id[2]),
            BIND_FIELD_INT("正常纹理4", normal_tex_id[3]),
            BIND_FIELD_INT("正常纹理5", normal_tex_id[4]),
            BIND_FIELD_INT("正常纹理6", normal_tex_id[5]),
            BIND_FIELD_INT("正常纹理7", normal_tex_id[6]),
            BIND_FIELD_INT("正常纹理8", normal_tex_id[7]),

            BIND_FIELD_INT("非正常纹理1", unnormal_tex_id[0]),
            BIND_FIELD_INT("非正常纹理2", unnormal_tex_id[1]),
            BIND_FIELD_INT("非正常纹理3", unnormal_tex_id[2]),
            BIND_FIELD_INT("非正常纹理4", unnormal_tex_id[3]),
            BIND_FIELD_INT("非正常纹理5", unnormal_tex_id[4]),
            BIND_FIELD_INT("非正常纹理6", unnormal_tex_id[5]),
            BIND_FIELD_INT("非正常纹理7", unnormal_tex_id[6]),
            BIND_FIELD_INT("非正常纹理8", unnormal_tex_id[7]),

            BIND_FIELD_INT("文字大小1", text_size[0]),
            BIND_FIELD_INT("文字大小2", text_size[1]),
            BIND_FIELD_INT("文字大小3", text_size[2]),
            BIND_FIELD_INT("文字大小4", text_size[3]),
            BIND_FIELD_INT("文字大小5", text_size[4]),
            BIND_FIELD_INT("文字大小6", text_size[5]),
            BIND_FIELD_INT("文字大小7", text_size[6]),
            BIND_FIELD_INT("文字大小8", text_size[7]),

            BIND_FIELD_INT("触发事件1", trigger_event[0]),
            BIND_FIELD_INT("触发事件2", trigger_event[1]),
            BIND_FIELD_INT("触发事件3", trigger_event[2]),
            BIND_FIELD_INT("触发事件4", trigger_event[3]),
            BIND_FIELD_INT("触发事件5", trigger_event[4]),
            BIND_FIELD_INT("触发事件6", trigger_event[5]),
            BIND_FIELD_INT("触发事件7", trigger_event[6]),
            BIND_FIELD_INT("触发事件8", trigger_event[7]),

            BIND_FIELD_INT("头像编号1", head_id[0]),
            BIND_FIELD_INT("头像编号2", head_id[1]),
            BIND_FIELD_INT("头像编号3", head_id[2]),
            BIND_FIELD_INT("头像编号4", head_id[3]),
            BIND_FIELD_INT("头像编号5", head_id[4]),
            BIND_FIELD_INT("头像编号6", head_id[5]),
            BIND_FIELD_INT("头像编号7", head_id[6]),
            BIND_FIELD_INT("头像编号8", head_id[7]),

            BIND_FIELD_TEXT("按钮文字1", text1),
            BIND_FIELD_TEXT("按钮文字2", text2),
            BIND_FIELD_TEXT("按钮文字3", text3),
            BIND_FIELD_TEXT("按钮文字4", text4),
            BIND_FIELD_TEXT("按钮文字5", text5),
            BIND_FIELD_TEXT("按钮文字6", text6),
            BIND_FIELD_TEXT("按钮文字7", text7),
            BIND_FIELD_TEXT("按钮文字8", text8),
        };
    }

    if (role_.size() == 0)
    {
        Role a;
        role_ =
        {
            BIND_FIELD_INT("编号", ID),
            BIND_FIELD_INT("头像", HeadID),
            BIND_FIELD_INT("生命成长", IncLife),
            BIND_FIELD_INT("无用", UnUse),
            BIND_FIELD_TEXT("名字", Name),
            BIND_FIELD_TEXT("外号", Nick),
            BIND_FIELD_INT("性别", Sexual),
            BIND_FIELD_INT("等级", Level),
            BIND_FIELD_INT("经验", Exp),
            BIND_FIELD_INT("生命", HP),
            BIND_FIELD_INT("生命最大值", MaxHP),
            BIND_FIELD_INT("内伤", Hurt),
            BIND_FIELD_INT("中毒", Poison),
            BIND_FIELD_INT("体力", PhysicalPower),
            BIND_FIELD_INT("物品修炼点数", ExpForMakeItem),
            BIND_FIELD_INT("武器", EqUIp0),
            BIND_FIELD_INT("防具", EqUIp1),
            BIND_FIELD_INT("装备武功1", EqUIpMagic[0]),
            BIND_FIELD_INT("装备武功2", EqUIpMagic[1]),
            BIND_FIELD_INT("装备武功3", EqUIpMagic[2]),
            BIND_FIELD_INT("装备武功4", EqUIpMagic[3]),
            BIND_FIELD_INT("二组装备武功1", EqUIpMagic2[0]),
            BIND_FIELD_INT("二组装备武功2", EqUIpMagic2[1]),
            BIND_FIELD_INT("二组装备武功3", EqUIpMagic2[2]),
            BIND_FIELD_INT("二组装备武功4", EqUIpMagic2[3]),
            BIND_FIELD_INT("装备物品", EqUIpItem),
            //BIND_FIELD_INT("动作帧数1", Frame[0]),
            //BIND_FIELD_INT("动作帧数2", Frame[1]),
            //BIND_FIELD_INT("动作帧数3", Frame[2]),
            //BIND_FIELD_INT("动作帧数4", Frame[3]),
            //BIND_FIELD_INT("动作帧数5", Frame[4]),
            //BIND_FIELD_INT("动作帧数6", Frame[5]),
            BIND_FIELD_INT("内力性质", MPType),
            BIND_FIELD_INT("内力", MP),
            BIND_FIELD_INT("内力最大值", MaxMP),
            BIND_FIELD_INT("攻击力", Attack),
            BIND_FIELD_INT("轻功", Speed),
            BIND_FIELD_INT("防御力", Defence),
            BIND_FIELD_INT("医疗", Medicine),
            BIND_FIELD_INT("用毒", UsePoison),
            BIND_FIELD_INT("解毒", Detoxification),
            BIND_FIELD_INT("抗毒", AntiPoison),
            BIND_FIELD_INT("拳掌", Fist),
            BIND_FIELD_INT("御剑", Sword),
            BIND_FIELD_INT("耍刀", Knife),
            BIND_FIELD_INT("特殊", Unusual),
            BIND_FIELD_INT("暗器", HiddenWeapon),
            BIND_FIELD_INT("武学常识", Knowledge),
            BIND_FIELD_INT("品德", Morality),
            BIND_FIELD_INT("攻击带毒", AttackWithPoison),
            BIND_FIELD_INT("左右互搏", AttackTwice),
            BIND_FIELD_INT("声望", Fame),
            BIND_FIELD_INT("资质", IQ),
            BIND_FIELD_INT("修炼物品", PracticeItem),
            BIND_FIELD_INT("修炼点数", ExpForItem),
            BIND_FIELD_INT("所会武功1", MagicID[0]),
            BIND_FIELD_INT("所会武功2", MagicID[1]),
            BIND_FIELD_INT("所会武功3", MagicID[2]),
            BIND_FIELD_INT("所会武功4", MagicID[3]),
            BIND_FIELD_INT("所会武功5", MagicID[4]),
            BIND_FIELD_INT("所会武功6", MagicID[5]),
            BIND_FIELD_INT("所会武功7", MagicID[6]),
            BIND_FIELD_INT("所会武功8", MagicID[7]),
            BIND_FIELD_INT("所会武功9", MagicID[8]),
            BIND_FIELD_INT("所会武功10", MagicID[9]),
            BIND_FIELD_INT("武功等级1", MagicLevel[0]),
            BIND_FIELD_INT("武功等级2", MagicLevel[1]),
            BIND_FIELD_INT("武功等级3", MagicLevel[2]),
            BIND_FIELD_INT("武功等级4", MagicLevel[3]),
            BIND_FIELD_INT("武功等级5", MagicLevel[4]),
            BIND_FIELD_INT("武功等级6", MagicLevel[5]),
            BIND_FIELD_INT("武功等级7", MagicLevel[6]),
            BIND_FIELD_INT("武功等级8", MagicLevel[7]),
            BIND_FIELD_INT("武功等级9", MagicLevel[8]),
            BIND_FIELD_INT("武功等级10", MagicLevel[9]),
            BIND_FIELD_INT("携带物品1", TakingItem[0]),
            BIND_FIELD_INT("携带物品2", TakingItem[1]),
            BIND_FIELD_INT("携带物品3", TakingItem[2]),
            BIND_FIELD_INT("携带物品4", TakingItem[3]),
            BIND_FIELD_INT("携带物品数量1", TakingItemCount[0]),
            BIND_FIELD_INT("携带物品数量2", TakingItemCount[1]),
            BIND_FIELD_INT("携带物品数量3", TakingItemCount[2]),
            BIND_FIELD_INT("携带物品数量4", TakingItemCount[3]),
        };
    }
    if (item_.size() == 0)
    {
        Item a;
        item_ =
        {
            BIND_FIELD_INT("编号", ID),
            BIND_FIELD_TEXT("物品名", Name),
            BIND_FIELD_INT("物品名无用1", Name1[0]),
            BIND_FIELD_INT("物品名无用2", Name1[1]),
            BIND_FIELD_INT("物品名无用3", Name1[2]),
            BIND_FIELD_INT("物品名无用4", Name1[3]),
            BIND_FIELD_INT("物品名无用5", Name1[4]),
            BIND_FIELD_INT("物品名无用6", Name1[5]),
            BIND_FIELD_INT("物品名无用7", Name1[6]),
            BIND_FIELD_INT("物品名无用8", Name1[7]),
            BIND_FIELD_INT("物品名无用9", Name1[8]),
            BIND_FIELD_INT("物品名无用10", Name1[9]),
            BIND_FIELD_TEXT("物品说明", Introduction),
            BIND_FIELD_INT("练出武功", MagicID),
            BIND_FIELD_INT("暗器动画编号", HiddenWeaponEffectID),
            BIND_FIELD_INT("使用人", User),
            BIND_FIELD_INT("装备类型", EqUIpType),
            BIND_FIELD_INT("显示物品说明", ShowIntroduction),
            BIND_FIELD_INT("物品类型", ItemType),
            BIND_FIELD_INT("未知5", UnKnown5),
            BIND_FIELD_INT("未知6", UnKnown6),
            BIND_FIELD_INT("未知7", UnKnown7),
            BIND_FIELD_INT("加生命", AddHP),
            BIND_FIELD_INT("加生命最大值", AddMaxHP),
            BIND_FIELD_INT("加中毒解毒", AddPoison),
            BIND_FIELD_INT("加体力", AddPhysicalPower),
            BIND_FIELD_INT("改变内力性质", ChangeMPType),
            BIND_FIELD_INT("加内力", AddMP),
            BIND_FIELD_INT("加内力最大值", AddMaxMP),
            BIND_FIELD_INT("加攻击力", AddAttack),
            BIND_FIELD_INT("加轻功", AddSpeed),
            BIND_FIELD_INT("加防御力", AddDefence),
            BIND_FIELD_INT("加医疗", AddMedicine),
            BIND_FIELD_INT("加使毒", AddUsePoison),
            BIND_FIELD_INT("加解毒", AddDetoxification),
            BIND_FIELD_INT("加抗毒", AddAntiPoison),
            BIND_FIELD_INT("加拳掌", AddFist),
            BIND_FIELD_INT("加御剑", AddSword),
            BIND_FIELD_INT("加耍刀", AddKnife),
            BIND_FIELD_INT("加特殊兵器", AddUnusual),
            BIND_FIELD_INT("加暗器技巧", AddHiddenWeapon),
            BIND_FIELD_INT("加武学常识", AddKnowledge),
            BIND_FIELD_INT("加品德", AddMorality),
            BIND_FIELD_INT("加左右互搏", AddAttackTwice),
            BIND_FIELD_INT("加攻击带毒", AddAttackWithPoison),
            BIND_FIELD_INT("仅修炼人物", OnlySUItableRole),
            BIND_FIELD_INT("需内力性质", NeedMPType),
            BIND_FIELD_INT("需内力", NeedMP),
            BIND_FIELD_INT("需攻击力", NeedAttack),
            BIND_FIELD_INT("需轻功", NeedSpeed),
            BIND_FIELD_INT("需用毒", NeedUsePoison),
            BIND_FIELD_INT("需医疗", NeedMedicine),
            BIND_FIELD_INT("需解毒", NeedDetoxification),
            BIND_FIELD_INT("需拳掌", NeedFist),
            BIND_FIELD_INT("需御剑", NeedSword),
            BIND_FIELD_INT("需耍刀", NeedKnife),
            BIND_FIELD_INT("需特殊兵器", NeedUnusual),
            BIND_FIELD_INT("需暗器", NeedHiddenWeapon),
            BIND_FIELD_INT("需资质", NeedIQ),
            BIND_FIELD_INT("需经验", NeedExp),
            BIND_FIELD_INT("练出物品需经验", NeedExpForMakeItem),
            BIND_FIELD_INT("需材料", NeedMaterial),
            BIND_FIELD_INT("练出物品1", MakeItem[0]),
            BIND_FIELD_INT("练出物品2", MakeItem[1]),
            BIND_FIELD_INT("练出物品3", MakeItem[2]),
            BIND_FIELD_INT("练出物品4", MakeItem[3]),
            BIND_FIELD_INT("练出物品5", MakeItem[4]),
            BIND_FIELD_INT("练出物品数量1", MakeItemCount[0]),
            BIND_FIELD_INT("练出物品数量2", MakeItemCount[1]),
            BIND_FIELD_INT("练出物品数量3", MakeItemCount[2]),
            BIND_FIELD_INT("练出物品数量4", MakeItemCount[3]),
            BIND_FIELD_INT("练出物品数量5", MakeItemCount[4]),
        };
    }
    if (submapinfo_.size() == 0)
    {
        SubMapInfo a;
        submapinfo_ =
        {
            BIND_FIELD_INT("编号", ID),
            BIND_FIELD_TEXT("名称", Name),
            BIND_FIELD_INT("出门音乐", ExitMusic),
            BIND_FIELD_INT("进门音乐", EntranceMusic),
            BIND_FIELD_INT("跳转场景", JumpSubMap),
            BIND_FIELD_INT("进入条件", EntranceCondition),
            BIND_FIELD_INT("外景入口X1", MainEntranceX1),
            BIND_FIELD_INT("外景入口Y1", MainEntranceY1),
            BIND_FIELD_INT("外景入口X2", MainEntranceX2),
            BIND_FIELD_INT("外景入口Y2", MainEntranceY2),
            BIND_FIELD_INT("入口X", EntranceX),
            BIND_FIELD_INT("入口Y", EntranceY),
            BIND_FIELD_INT("出口X1", ExitX[0]),
            BIND_FIELD_INT("出口X2", ExitX[1]),
            BIND_FIELD_INT("出口X3", ExitX[2]),
            BIND_FIELD_INT("出口Y1", ExitY[0]),
            BIND_FIELD_INT("出口Y2", ExitY[1]),
            BIND_FIELD_INT("出口Y3", ExitY[2]),
            BIND_FIELD_INT("跳转X", JumpX),
            BIND_FIELD_INT("跳转Y", JumpY),
            BIND_FIELD_INT("跳转返还X", JumpReturnX),
            BIND_FIELD_INT("跳转返还Y", JumpReturnY),
        };
    }
/*
    struct MagicSave
    {
 int ID;char Name[20];int MagicType;    //1-拳，2-掌，3-指，4-剑 5-内
 int EffectID;int FrameCount;int NeedMP; //消耗的内力
int NeedQiCao;

 int SM_Adv[10];int NL_Adv[10];
 int QZ_Adv[10];int YJ_Adv[10];
 int YL_Adv[10];int JD_Adv[10];

int LevelExp[10];int BasicHurt[10];

int LD_Factor[10];int QZ_Factor[10];
int YJ_Factor[10];int XY_Factor[10];
int DSH_Factor[10];

int uSkill_Factor1[10];int uSkill_Factor2[10];
    };
*/
    if (magic_.size() == 0)
    {
        Magic a;
        magic_ =
        {
            BIND_FIELD_INT("编号", ID),
            BIND_FIELD_TEXT("名称", Name),
            BIND_FIELD_INT("武功类型", MagicType),
            BIND_FIELD_INT("效果编号", EffectID),
            BIND_FIELD_INT("效果帧数", FrameCount),
            BIND_FIELD_INT("所需内力", NeedMP),
            BIND_FIELD_INT("所需气槽", NeedQiCao),

            BIND_FIELD_INT("增生命1", SM_Adv[0]),
            BIND_FIELD_INT("增生命2", SM_Adv[1]),
            BIND_FIELD_INT("增生命3", SM_Adv[2]),
            BIND_FIELD_INT("增生命4", SM_Adv[3]),
            BIND_FIELD_INT("增生命5", SM_Adv[4]),
            BIND_FIELD_INT("增生命6", SM_Adv[5]),
            BIND_FIELD_INT("增生命7", SM_Adv[6]),
            BIND_FIELD_INT("增生命8", SM_Adv[7]),
            BIND_FIELD_INT("增生命9", SM_Adv[8]),
            BIND_FIELD_INT("增生命10",SM_Adv[9]),

            BIND_FIELD_INT("增内力1", NL_Adv[0]),
            BIND_FIELD_INT("增内力2", NL_Adv[1]),
            BIND_FIELD_INT("增内力3", NL_Adv[2]),
            BIND_FIELD_INT("增内力4", NL_Adv[3]),
            BIND_FIELD_INT("增内力5", NL_Adv[4]),
            BIND_FIELD_INT("增内力6", NL_Adv[5]),
            BIND_FIELD_INT("增内力7", NL_Adv[6]),
            BIND_FIELD_INT("增内力8", NL_Adv[7]),
            BIND_FIELD_INT("增内力9", NL_Adv[8]),
            BIND_FIELD_INT("增内力10",NL_Adv[9]),

            BIND_FIELD_INT("增拳掌1", QZ_Adv[0]),
            BIND_FIELD_INT("增拳掌2", QZ_Adv[1]),
            BIND_FIELD_INT("增拳掌3", QZ_Adv[2]),
            BIND_FIELD_INT("增拳掌4", QZ_Adv[3]),
            BIND_FIELD_INT("增拳掌5", QZ_Adv[4]),
            BIND_FIELD_INT("增拳掌6", QZ_Adv[5]),
            BIND_FIELD_INT("增拳掌7", QZ_Adv[6]),
            BIND_FIELD_INT("增拳掌8", QZ_Adv[7]),
            BIND_FIELD_INT("增拳掌9", QZ_Adv[8]),
            BIND_FIELD_INT("增拳掌10",QZ_Adv[9]),

            BIND_FIELD_INT("增御剑1", YJ_Adv[0]),
            BIND_FIELD_INT("增御剑2", YJ_Adv[1]),
            BIND_FIELD_INT("增御剑3", YJ_Adv[2]),
            BIND_FIELD_INT("增御剑4", YJ_Adv[3]),
            BIND_FIELD_INT("增御剑5", YJ_Adv[4]),
            BIND_FIELD_INT("增御剑6", YJ_Adv[5]),
            BIND_FIELD_INT("增御剑7", YJ_Adv[6]),
            BIND_FIELD_INT("增御剑8", YJ_Adv[7]),
            BIND_FIELD_INT("增御剑9", YJ_Adv[8]),
            BIND_FIELD_INT("增御剑10",YJ_Adv[9]),

            BIND_FIELD_INT("增医疗1", YL_Adv[0]),
            BIND_FIELD_INT("增医疗2", YL_Adv[1]),
            BIND_FIELD_INT("增医疗3", YL_Adv[2]),
            BIND_FIELD_INT("增医疗4", YL_Adv[3]),
            BIND_FIELD_INT("增医疗5", YL_Adv[4]),
            BIND_FIELD_INT("增医疗6", YL_Adv[5]),
            BIND_FIELD_INT("增医疗7", YL_Adv[6]),
            BIND_FIELD_INT("增医疗8", YL_Adv[7]),
            BIND_FIELD_INT("增医疗9", YL_Adv[8]),
            BIND_FIELD_INT("增医疗10",YL_Adv[9]),

            BIND_FIELD_INT("增解毒1", JD_Adv[0]),
            BIND_FIELD_INT("增解毒2", JD_Adv[1]),
            BIND_FIELD_INT("增解毒3", JD_Adv[2]),
            BIND_FIELD_INT("增解毒4", JD_Adv[3]),
            BIND_FIELD_INT("增解毒5", JD_Adv[4]),
            BIND_FIELD_INT("增解毒6", JD_Adv[5]),
            BIND_FIELD_INT("增解毒7", JD_Adv[6]),
            BIND_FIELD_INT("增解毒8", JD_Adv[7]),
            BIND_FIELD_INT("增解毒9", JD_Adv[8]),
            BIND_FIELD_INT("增解毒10",JD_Adv[9]),

            BIND_FIELD_INT("升级经验1", LevelExp[0]),
            BIND_FIELD_INT("升级经验2", LevelExp[1]),
            BIND_FIELD_INT("升级经验3", LevelExp[2]),
            BIND_FIELD_INT("升级经验4", LevelExp[3]),
            BIND_FIELD_INT("升级经验5", LevelExp[4]),
            BIND_FIELD_INT("升级经验6", LevelExp[5]),
            BIND_FIELD_INT("升级经验7", LevelExp[6]),
            BIND_FIELD_INT("升级经验8", LevelExp[7]),
            BIND_FIELD_INT("升级经验9", LevelExp[8]),
            BIND_FIELD_INT("升级经验10",LevelExp[9]),

            BIND_FIELD_INT("基础伤害1", BasicHurt[0]),
            BIND_FIELD_INT("基础伤害2", BasicHurt[1]),
            BIND_FIELD_INT("基础伤害3", BasicHurt[2]),
            BIND_FIELD_INT("基础伤害4", BasicHurt[3]),
            BIND_FIELD_INT("基础伤害5", BasicHurt[4]),
            BIND_FIELD_INT("基础伤害6", BasicHurt[5]),
            BIND_FIELD_INT("基础伤害7", BasicHurt[6]),
            BIND_FIELD_INT("基础伤害8", BasicHurt[7]),
            BIND_FIELD_INT("基础伤害9", BasicHurt[8]),
            BIND_FIELD_INT("基础伤害10",BasicHurt[9]),

            BIND_FIELD_INT("力道因子1", LD_Factor[0]),
            BIND_FIELD_INT("力道因子2", LD_Factor[1]),
            BIND_FIELD_INT("力道因子3", LD_Factor[2]),
            BIND_FIELD_INT("力道因子4", LD_Factor[3]),
            BIND_FIELD_INT("力道因子5", LD_Factor[4]),
            BIND_FIELD_INT("力道因子6", LD_Factor[5]),
            BIND_FIELD_INT("力道因子7", LD_Factor[6]),
            BIND_FIELD_INT("力道因子8", LD_Factor[7]),
            BIND_FIELD_INT("力道因子9", LD_Factor[8]),
            BIND_FIELD_INT("力道因子10",LD_Factor[9]),

            BIND_FIELD_INT("拳掌因子1", QZ_Factor[0]),
            BIND_FIELD_INT("拳掌因子2", QZ_Factor[1]),
            BIND_FIELD_INT("拳掌因子3", QZ_Factor[2]),
            BIND_FIELD_INT("拳掌因子4", QZ_Factor[3]),
            BIND_FIELD_INT("拳掌因子5", QZ_Factor[4]),
            BIND_FIELD_INT("拳掌因子6", QZ_Factor[5]),
            BIND_FIELD_INT("拳掌因子7", QZ_Factor[6]),
            BIND_FIELD_INT("拳掌因子8", QZ_Factor[7]),
            BIND_FIELD_INT("拳掌因子9", QZ_Factor[8]),
            BIND_FIELD_INT("拳掌因子10",QZ_Factor[9]),

            BIND_FIELD_INT("御剑因子1", YJ_Factor[0]),
            BIND_FIELD_INT("御剑因子2", YJ_Factor[1]),
            BIND_FIELD_INT("御剑因子3", YJ_Factor[2]),
            BIND_FIELD_INT("御剑因子4", YJ_Factor[3]),
            BIND_FIELD_INT("御剑因子5", YJ_Factor[4]),
            BIND_FIELD_INT("御剑因子6", YJ_Factor[5]),
            BIND_FIELD_INT("御剑因子7", YJ_Factor[6]),
            BIND_FIELD_INT("御剑因子8", YJ_Factor[7]),
            BIND_FIELD_INT("御剑因子9", YJ_Factor[8]),
            BIND_FIELD_INT("御剑因子10",YJ_Factor[9]),

            BIND_FIELD_INT("道德因子1", XY_Factor[0]),
            BIND_FIELD_INT("道德因子2", XY_Factor[1]),
            BIND_FIELD_INT("道德因子3", XY_Factor[2]),
            BIND_FIELD_INT("道德因子4", XY_Factor[3]),
            BIND_FIELD_INT("道德因子5", XY_Factor[4]),
            BIND_FIELD_INT("道德因子6", XY_Factor[5]),
            BIND_FIELD_INT("道德因子7", XY_Factor[6]),
            BIND_FIELD_INT("道德因子8", XY_Factor[7]),
            BIND_FIELD_INT("道德因子9", XY_Factor[8]),
            BIND_FIELD_INT("道德因子10",XY_Factor[9]),

            BIND_FIELD_INT("敌伤害因子1", DSH_Factor[0]),
            BIND_FIELD_INT("敌伤害因子2", DSH_Factor[1]),
            BIND_FIELD_INT("敌伤害因子3", DSH_Factor[2]),
            BIND_FIELD_INT("敌伤害因子4", DSH_Factor[3]),
            BIND_FIELD_INT("敌伤害因子5", DSH_Factor[4]),
            BIND_FIELD_INT("敌伤害因子6", DSH_Factor[5]),
            BIND_FIELD_INT("敌伤害因子7", DSH_Factor[6]),
            BIND_FIELD_INT("敌伤害因子8", DSH_Factor[7]),
            BIND_FIELD_INT("敌伤害因子9", DSH_Factor[8]),
            BIND_FIELD_INT("敌伤害因子10",DSH_Factor[9]),

            BIND_FIELD_INT("绝技一因子1", uSkill_Factor1[0]),
            BIND_FIELD_INT("绝技一因子2", uSkill_Factor1[1]),
            BIND_FIELD_INT("绝技一因子3", uSkill_Factor1[2]),
            BIND_FIELD_INT("绝技一因子4", uSkill_Factor1[3]),
            BIND_FIELD_INT("绝技一因子5", uSkill_Factor1[4]),
            BIND_FIELD_INT("绝技一因子6", uSkill_Factor1[5]),
            BIND_FIELD_INT("绝技一因子7", uSkill_Factor1[6]),
            BIND_FIELD_INT("绝技一因子8", uSkill_Factor1[7]),
            BIND_FIELD_INT("绝技一因子9", uSkill_Factor1[8]),
            BIND_FIELD_INT("绝技一因子10",uSkill_Factor1[9]),

            BIND_FIELD_INT("绝技二因子1", uSkill_Factor2[0]),
            BIND_FIELD_INT("绝技二因子2", uSkill_Factor2[1]),
            BIND_FIELD_INT("绝技二因子3", uSkill_Factor2[2]),
            BIND_FIELD_INT("绝技二因子4", uSkill_Factor2[3]),
            BIND_FIELD_INT("绝技二因子5", uSkill_Factor2[4]),
            BIND_FIELD_INT("绝技二因子6", uSkill_Factor2[5]),
            BIND_FIELD_INT("绝技二因子7", uSkill_Factor2[6]),
            BIND_FIELD_INT("绝技二因子8", uSkill_Factor2[7]),
            BIND_FIELD_INT("绝技二因子9", uSkill_Factor2[8]),
            BIND_FIELD_INT("绝技二因子10",uSkill_Factor2[9]),
        };
    }
    if (shop_.size() == 0)
    {
        Shop a;
        shop_ =
        {
            BIND_FIELD_INT("物品编号1", ItemID[0]),
            BIND_FIELD_INT("物品编号2", ItemID[1]),
            BIND_FIELD_INT("物品编号3", ItemID[2]),
            BIND_FIELD_INT("物品编号4", ItemID[3]),
            BIND_FIELD_INT("物品编号5", ItemID[4]),
            BIND_FIELD_INT("物品总量1", Total[0]),
            BIND_FIELD_INT("物品总量2", Total[1]),
            BIND_FIELD_INT("物品总量3", Total[2]),
            BIND_FIELD_INT("物品总量4", Total[3]),
            BIND_FIELD_INT("物品总量5", Total[4]),
            BIND_FIELD_INT("物品价格1", Price[0]),
            BIND_FIELD_INT("物品价格2", Price[1]),
            BIND_FIELD_INT("物品价格3", Price[2]),
            BIND_FIELD_INT("物品价格4", Price[3]),
            BIND_FIELD_INT("物品价格5", Price[4]),
        };
    }
}

void NewSave::SaveDBBaseInfo(sqlite3* db, Save::BaseInfo* data, int length)
{
    sqlite3_exec(db, "drop table base", nullptr, nullptr, nullptr);

    std::string cmd = "create table base(";
    for (auto& info : getInstance()->base_)
    {
        cmd += info.name + " ";
        if (info.type == 0)
        {
            cmd += "int,";
        }
        else if (info.type == 1)
        {
            cmd += "text,";
        }
    }
    cmd.pop_back();
    cmd += ")";
	//fmt1::print("save base info cmd1 is {}.\n",cmd);
    sqlite3_exec(db, cmd.c_str(), nullptr, nullptr, nullptr);

    cmd = "insert into base values(";
    for (auto& info : getInstance()->base_)
    {
        //cmd += std::to_string(*(int*)((char*)data + info.offset)) + ",";

        
        if (info.type == 0)
        {
            cmd += std::to_string(*(int*)((char*)data + info.offset)) + ",";
            //fmt1::print("save base info cmd is {}.\n", cmd);
        }
        else
        {
            cmd += "'" + std::string((char*)((char*)data + info.offset)) + "',";
        }
        
    }
    cmd.pop_back();
    cmd += ")";
	//fmt1::print("save base info cmd2 is {}.\n",cmd);
    sqlite3_exec(db, cmd.c_str(), nullptr, nullptr, nullptr);
}

void NewSave::LoadDBBaseInfo(sqlite3* db, Save::BaseInfo* data, int length)
{
    std::vector<Save::BaseInfo> datas;
    readValues(db, "base", getInstance()->base_, datas);
    *data = datas[0];
}

void NewSave::SaveDBItemList(sqlite3* db, ItemList* data, int length)
{
    std::vector<ItemList> itemlist(length);
    for (int i = 0; i < length; i++)
    {
        itemlist[i] = data[i];
    }
    writeValues(db, "bag", getInstance()->item_list_, itemlist);
}

void NewSave::LoadDBItemList(sqlite3* db, ItemList* data, int length)
{
    std::vector<ItemList> itemlist;
    readValues(db, "bag", getInstance()->item_list_, itemlist);
    for (int i = 0; i < std::min(length, int(itemlist.size())); i++)
    {
        data[i] = itemlist[i];
    }
}

void NewSave::SaveDBRoleSave(sqlite3* db, const std::vector<Role>& data)
{
    writeValues(db, "role", getInstance()->role_, data);
}

void NewSave::LoadDBRoleSave(sqlite3* db, std::vector<Role>& data)
{
    readValues(db, "role", getInstance()->role_, data);
}

void NewSave::SaveDBItemSave(sqlite3* db, const std::vector<Item>& data)
{
    writeValues(db, "item", getInstance()->item_, data);
}

void NewSave::LoadDBItemSave(sqlite3* db, std::vector<Item>& data)
{
    readValues(db, "item", getInstance()->item_, data);
}

void NewSave::SaveDBSubMapInfoSave(sqlite3* db, const std::vector<SubMapInfo>& data)
{
    writeValues(db, "submap", getInstance()->submapinfo_, data);
}

void NewSave::LoadDBSubMapInfoSave(sqlite3* db, std::vector<SubMapInfo>& data)
{
    readValues(db, "submap", getInstance()->submapinfo_, data);
}

void NewSave::SaveDBMagicSave(sqlite3* db, const std::vector<Magic>& data)
{
    writeValues(db, "magic", getInstance()->magic_, data);
}

void NewSave::LoadDBMagicSave(sqlite3* db, std::vector<Magic>& data)
{
    readValues(db, "magic", getInstance()->magic_, data);
}

void NewSave::SaveDBKYS2RoleSave(sqlite3* db, const std::vector<KYS2_Role>& data)
{
    writeValues(db, "kys2role", getInstance()->kys2_role_, data);
}

void NewSave::LoadDBKYS2RoleSave(sqlite3* db, std::vector<KYS2_Role>& data)
{
    readValues(db, "kys2role", getInstance()->kys2_role_, data);
}

void NewSave::SaveDBKYS2NeigongSave(sqlite3* db, const std::vector<KYS2_Neigong>& data)
{
    writeValues(db, "kys2neigong", getInstance()->kys2_neigong_, data);
}

void NewSave::LoadDBKYS2NeigongSave(sqlite3* db, std::vector<KYS2_Neigong>& data)
{
    readValues(db, "kys2neigong", getInstance()->kys2_neigong_, data);
}

void NewSave::SaveDBKYS2HeadSave(sqlite3* db, const std::vector<KYS2_Head>& data)
{
    writeValues(db, "kys2head", getInstance()->kys2_head_, data);
}

void NewSave::LoadDBKYS2HeadSave(sqlite3* db, std::vector<KYS2_Head>& data)
{
    readValues(db, "kys2head", getInstance()->kys2_head_, data);
}

void NewSave::SaveDBKYS2ShopSave(sqlite3* db, const std::vector<KYS2_Shop>& data)
{
    writeValues(db, "kys2shop", getInstance()->kys2_shop_, data);
}

void NewSave::LoadDBKYS2ShopSave(sqlite3* db, std::vector<KYS2_Shop>& data)
{
    readValues(db, "kys2shop", getInstance()->kys2_shop_, data);
}

void NewSave::SaveDBKYS2ItemSave(sqlite3* db, const std::vector<KYS2_Item>& data)
{
    writeValues(db, "kys2item", getInstance()->kys2_item_, data);
}

void NewSave::LoadDBKYS2ItemSave(sqlite3* db, std::vector<KYS2_Item>& data)
{
    readValues(db, "kys2item", getInstance()->kys2_item_, data);
}

void NewSave::SaveDBKYS2SubMapInfoSave(sqlite3* db, const std::vector<KYS2_SubMapInfo>& data)
{
    writeValues(db, "kys2submapinfo", getInstance()->kys2_submapinfo_, data);
}

void NewSave::LoadDBKYS2SubMapInfoSave(sqlite3* db, std::vector<KYS2_SubMapInfo>& data)
{
    readValues(db, "kys2submapinfo", getInstance()->kys2_submapinfo_, data);
}

void NewSave::SaveDBShopSave(sqlite3* db, const std::vector<Shop>& data)
{
    writeValues(db, "shop", getInstance()->shop_, data);
}

void NewSave::LoadDBShopSave(sqlite3* db, std::vector<Shop>& data)
{
    readValues(db, "shop", getInstance()->shop_, data);
}

int NewSave::runSql(sqlite3* db, const std::string& cmd)
{
    int r = sqlite3_exec(db, cmd.c_str(), nullptr, nullptr, nullptr);
    if (r)
    {
        fmt1::print("{}\n", sqlite3_errmsg(db));
    }
    return r;
}
