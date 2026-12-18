#pragma once
#include "KYS2DrawNode.h"
#include "FunctionTrait.h"
#include "Menu.h"
#include "Random.h"
#include "KYS2SubScene.h"
#include "KYS2Talk.h"
#include "Font.h"
#include "KYS2TalkMenu.h"
#include "KYS2TalkMenuTip.h"
#include "KYS2Tip.h"
#include "RunNode.h"
#include "KYS2UIRestart.h"
#include "KYS2BattleSceneIns.h"
#include "KYS2BattleSceneTBG.h"

#include "KYS2BattleScene.h"

//KYS2Event_id表示在kdef中的编号，KYS2Event_index表示在场景中的编号

class KYS2Event
{
private:
    KYS2Event();
    virtual ~KYS2Event();

public:
    static KYS2Event* getInstance()
    {
        static KYS2Event e;
        return &e;
    }

    //静态剧情变量，仅有少林惩罚事件
    static int shaolin_cf;

private:

    std::vector<int> offset, length;
    std::vector<std::string> talk_contents_;
    std::vector<std::vector<int>> kdef_;

    int leave_KYS2Event_0_;
    std::vector<int> leave_KYS2Event_id_;

    //两个对话，用于上面和下面，两个可以同时显示
    //视需要可增加更多
    std::shared_ptr<RunNode> talk_box_;
    std::shared_ptr<KYS2Talk> talk_box_right_, talk_box_left_;

    //专用于显示确认和取消选项
    std::shared_ptr<KYS2TalkMenu> kys2_menu_;
    std::shared_ptr<KYS2TalkMenuTip> kys2_menu_tip_;
    std::shared_ptr<KYS2Tip> kys2_tip_;
    std::shared_ptr<KYS2UIRestart> kys2_restart_;
    //专用于显示一个文本框
    std::shared_ptr<TextBox> text_box_;
    int KYS2Event_id_ = -1;

    RandomDouble rand_;

public:
    bool loadKYS2EventData();    //加载事件数据
    //这里再设计
    bool callKYS2Event(int KYS2Event_id, RunNode* subscene = nullptr, 
        int supmap_id = -1, int item_id = -1, int KYS2Event_index = -1, 
        int x = -1, int y = -1);    
    //调用指令的内容写这里

private:
    class KYS2SubScene*  subscene_;
    class KYS2BattleSceneTBG* battle_subscene_;
    int submap_id_;
    int x_, y_;
    int KYS2Event_index_;
    int item_id_;
    Item* item_;
    //Save* save_;
    bool exit_ = false;
    int use_script_ = 0;

private:
    KYS2_SubMapInfo* getSubMapRecordFromID(int submap_id);

public:
    int getLeaveKYS2Event(Role* role);
    void callLeaveKYS2Event(Role* role);
    void forceExit();
    void setUseScript(int u);
    bool isExiting() { return exit_; }

public:
    int getRandInt(int i);

    void newTalk(const std::string& talk_content, int head_id, int style);
    void UIRestart();

    void playAVwithText(const std::string& talk_content, 
        int text_start_frame,int text_total_frame,
        int start_x, int start_y, int end_x, int end_y, int pic_id, 
        int pic_frame, int delay,
        int pic_x, int pic_y);

    void TalkTip(const std::string& talk_content);
    int TalkMenu(const std::string& talk_content, int head_id, int style);
    int TalkMenuTip(const std::string& talk_content1,
        const std::string& talk_content2,
        int head_id, int style);

    std::string getRoleName();
    std::string getRoleMenpai();

    bool RoleSFLimit(int limit);

    int getCFcount() { return shaolin_cf; }
    void setCFcount() { shaolin_cf += 1; }

    int getRoleProp(int offset);
    void setRoleProp(int offset, int v);

    int getBaseProp(int offset);
    void setBaseProp(int offset, int v);

    void setMenPai(std::string s);
    void setChenhao(std::string s);

    bool KYS2TryBattle(int id);
    void BattleIns();
    void BattleTBG();

    void setBattleState(int s);

    void setBattleTBG_Frame_Pos(int frame,int x,int y);
    void setBattleRole_Frame_Pos(int frame, int x, int y);

    void playAV(int pic_id, int pic_frame, int delay,
        int pic_x, int pic_y);

    void playAVwithPos(const std::string& pos_x, const std::string& pos_y,
        int pic_id, int pic_frame, int delay, int flip);

    void ExitKYS2SubScene();
    void SetKYS2SubSceneChildVisible();
    void SetKYS2MainSceneChildVisible();

    void SetKYS2SubSceneAChildVisible1(int i,int v);

    void SetKYS2SubSceneChildVisible1(int v);
    void SetKYS2MainSceneChildVisible1(int v);

    void SetKYS2SubSceneAChildEvent(int i,int e);
    void SetKYS2SubSceneAChildText(int i, std::string str);

    void JumpIntoAnotherSubScene(int id);
    void SetSubSceneForceEvent(int id);
    void SetSubSceneBeginEvent(int id);

    void MSforceIntoSS(int id,int event_id);
    void MSDarkScene();

    void SSDarkScene();
    void SSLightScene();

    void my_blank(){}
    void KYS2MYShop();

    void addDrawNodeInfo(int id, int pos_x, int pos_y);
    void delDrawNodeInfo(int num);
    void clearDrawNodeInfo();
    void deadDrawNodeInfo(int num,int frame);
    void ChangeDrawNodeInfoAV(int num, int start, int total);
    void DelayFrame(int frame);

    void DrawNodeAV(const std::string& pic_num, const std::string& pic_id,
        const std::string& pic_x, const std::string& pic_y, int delay,
        int if_del);

    void DrawNodeAVwithAlpha(const std::string& pic_num,
        const std::string& pic_alpha,
        const std::string& pic_x, const std::string& pic_y, int delay, int if_del);

    void DeadSomeDrawNode(const std::string& pic_num, int frame);

    void AddTextRect(const std::string& s, int num, int x, int y,
        int alpha);

    std::vector<int> parseStringToIntVec(const std::string& input)
    {
        std::vector<int> result;
        std::istringstream ss(input);
        std::string token;

        while (std::getline(ss, token, '|'))
        {
            if (!token.empty())
                result.push_back(std::stoi(token));
        }
        return result;
    }

private:
    int x50[0x10000];

public:
    int e_GetValue(int bit, int t, int x)
    {
        int i = t & (1 << bit);
        if (i == 0)
        {
            return x;
        }
        else
        {
            return x50[x];
        }
    }

    //扩展的50指令，传入下一个指令的指针，某一条需要
    void instruct_50e(int code, int e1, int e2, int e3, int e4, int e5, int e6, int* code_ptr = nullptr, int* code_value = nullptr);

    //某些指令需要绘图
    std::shared_ptr<KYS2DrawNode> KYS2Event_node_;

public:
    void print_e(const std::vector<int>& e, int i, int size)
    {
        auto v = std::vector<int>(e.begin() + i, e.begin() + i + size);
        fmt1::print("{}\n", v);
    }

    template <typename F, typename C, std::size_t... I>
    typename std::enable_if<check_return_type<F, C, void>::value, void>::type
        runner_impl(F f, C* c, const std::vector<int>& e, int& i, std::index_sequence<I...>)
    {
        auto cur_i = i;
        i += sizeof...(I) + 1;
        print_e(e, cur_i + 1, sizeof...(I));
        (c->*f)(e[I + cur_i + 1]...);
    }

    template <typename F, typename C, std::size_t... I>
    typename std::enable_if<check_return_type<F, C, bool>::value, void>::type
        runner_impl(F f, C* c, const std::vector<int>& e, int& i, std::index_sequence<I...>)
    {
        auto cur_i = i;
        i += sizeof...(I) + 1;
        print_e(e, cur_i + 1, sizeof...(I) + 2);
        if ((c->*f)(e[I + cur_i + 1]...))
        {
            i += e[i];
        }
        else
        {
            i += e[i + 1];
        }
        i += 2;
    }

    template <typename F, typename C>
    void runner(F f, C* c, const std::vector<int>& e, int& i)
    {
        runner_impl(f, c, e, i, std::make_index_sequence<arg_counter<F, C>::value>{});
    }
};

