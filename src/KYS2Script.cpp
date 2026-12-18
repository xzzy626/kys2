#include "KYS2Script.h"
#include "KYS2Event.h"
#include "KYS2EventMacro.h"
#include "NewSave.h"
#include "PotConv.h"
#include "strfunc.h"
#include <array>
#include <functional>
#include <windows.h>

int rModifier(auto data_name, auto getDataFromIndex, lua_State* L)
{
    int index = lua_tonumber(L, 1);
    std::string name = lua_tostring(L, 2);
    int n = lua_gettop(L);
    for (auto& info : NewSave::getFieldInfo(data_name))
    {
        if (name == info.name)
        {
            char* p = (char*)(std::invoke(getDataFromIndex, Save::getInstance(), index)) + info.offset;
            if (info.type == 0)
            {
                if (n == 2)
                {
                    lua_pushnumber(L, *(int*)p);
                }
                else
                {
                    *(int*)p = lua_tonumber(L, 3);
                }
            }
            else
            {
                if (n == 2)
                {
                    lua_pushstring(L, p);
                }
                else
                {
                    std::string str = lua_tostring(L, 3);
                    memset(p, 0, info.length);
                    memcpy(p, str.c_str(), str.size());
                }
            }
            break;
        }
    }
    if (n == 2)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

int kys2_p50_32_value = 0;
int kys2_p50_32_pos = INT_MAX;

int kys2_lua_tonumber1(lua_State* L, int idx)
{
    int n = lua_gettop(L);
    int r = lua_tointeger(L, idx);
    if (idx == kys2_p50_32_pos)
    {
        r = kys2_p50_32_value;
        kys2_p50_32_pos = INT_MAX;
    }
    return r;
}

KYS2Script::KYS2Script()
{
    lua_state_ = luaL_newstate();

    luaL_openlibs(lua_state_);
    luaopen_base(lua_state_);
    luaopen_table(lua_state_);
    luaopen_math(lua_state_);
    luaopen_string(lua_state_);

    registerKYS2EventFunctions();
}

KYS2Script::~KYS2Script()
{
    lua_close(lua_state_);
}

int KYS2Script::runKYS2Script(const std::string& filename)
{
    std::string content = strfunc::readStringFromFile(filename);
    fmt1::print("{}\n", content.c_str());
    //char absolutepath[400];
    //GetFullPathNameA(filename.c_str(),400,absolutepath,nullptr);
    //fmt1::print("path is {}\n", absolutepath);

    std::transform(content.begin(), content.end(), content.begin(), ::tolower);
    luaL_loadbuffer(lua_state_, content.c_str(), content.size(), "code");
    int r = lua_pcall(lua_state_, 0, 0, 0);
    if (r)
    {
        fmt1::print("\nError: {}\n", lua_tostring(lua_state_, -1));
    }
    return r;
}

int KYS2Script::registerKYS2EventFunctions()
{
#define REGISTER_INSTRUCT_ALIAS(name, function) \
    { \
        auto function = [](lua_State* L) -> int \
        { \
            if (KYS2Event::getInstance()->isExiting()) { return 0; } \
            constexpr std::size_t arg_count = arg_counter<decltype(&KYS2Event::function), KYS2Event>::value; \
            std::array<int, arg_count> args; \
            for (int i = 0; i < arg_count; i++) \
            { \
                args[i] = kys2_lua_tonumber1(L, i + 1); \
            } \
            return runner(&KYS2Event::function, KYS2Event::getInstance(), args, L); \
        }; \
        std::string name_str = name; \
        std::transform(name_str.begin(), name_str.end(), name_str.begin(), ::tolower); \
        lua_register(lua_state_, name_str.c_str(), function); \
    }

#define REGISTER_INSTRUCT(function) REGISTER_INSTRUCT_ALIAS(#function, function)

    auto my_blank = [](lua_State* L) -> int
        {
            return 0;
        };


    //这里先注册一个子场景退出事件试试看
    REGISTER_INSTRUCT(my_blank);
    REGISTER_INSTRUCT(ExitKYS2SubScene);
    REGISTER_INSTRUCT(SetKYS2SubSceneChildVisible)
    REGISTER_INSTRUCT(SetKYS2MainSceneChildVisible);
    REGISTER_INSTRUCT(KYS2MYShop);
    REGISTER_INSTRUCT(JumpIntoAnotherSubScene);

    REGISTER_INSTRUCT(setRoleProp);
    REGISTER_INSTRUCT(KYS2TryBattle)
    REGISTER_INSTRUCT(playAV);

    REGISTER_INSTRUCT(addDrawNodeInfo)
    REGISTER_INSTRUCT(delDrawNodeInfo);
    REGISTER_INSTRUCT(clearDrawNodeInfo);
    REGISTER_INSTRUCT(deadDrawNodeInfo);
    REGISTER_INSTRUCT(ChangeDrawNodeInfoAV);

    REGISTER_INSTRUCT(DelayFrame);
    REGISTER_INSTRUCT(SetSubSceneForceEvent);
    
    REGISTER_INSTRUCT(SetKYS2SubSceneChildVisible1);
    REGISTER_INSTRUCT(SetKYS2MainSceneChildVisible1);

    REGISTER_INSTRUCT(MSforceIntoSS);
    REGISTER_INSTRUCT(MSDarkScene);
    REGISTER_INSTRUCT(setBaseProp);

    REGISTER_INSTRUCT(UIRestart);
    REGISTER_INSTRUCT(RoleSFLimit);

    REGISTER_INSTRUCT(SSDarkScene);
    REGISTER_INSTRUCT(SSLightScene);
    //REGISTER_INSTRUCT(TalkTip);
    REGISTER_INSTRUCT(setCFcount);

    REGISTER_INSTRUCT(SetSubSceneBeginEvent);

    REGISTER_INSTRUCT(SetKYS2SubSceneAChildVisible1);

    REGISTER_INSTRUCT(SetKYS2SubSceneAChildEvent);

    REGISTER_INSTRUCT(BattleIns);

    REGISTER_INSTRUCT(setBattleTBG_Frame_Pos);
    REGISTER_INSTRUCT(setBattleRole_Frame_Pos);
    REGISTER_INSTRUCT(setBattleState);

    REGISTER_INSTRUCT(BattleTBG);

    REGISTER_INSTRUCT(instruct_00);
    REGISTER_INSTRUCT(instruct_71);
    REGISTER_INSTRUCT(instruct_72);
    REGISTER_INSTRUCT(instruct_73);
    REGISTER_INSTRUCT(instruct_74);
    REGISTER_INSTRUCT(instruct_75);

    REGISTER_INSTRUCT(instruct_76);
    REGISTER_INSTRUCT(instruct_77);
    REGISTER_INSTRUCT(instruct_78);

    REGISTER_INSTRUCT(instruct_79);
    REGISTER_INSTRUCT(instruct_80);
    REGISTER_INSTRUCT(instruct_81);
    REGISTER_INSTRUCT(instruct_82);

    REGISTER_INSTRUCT(instruct_83);
    REGISTER_INSTRUCT(instruct_84);

    REGISTER_INSTRUCT(instruct_85);

    REGISTER_INSTRUCT(instruct_86);
    REGISTER_INSTRUCT(instruct_87);

    REGISTER_INSTRUCT(instruct_88);
    REGISTER_INSTRUCT(instruct_89);

    REGISTER_INSTRUCT(instruct_90);
    REGISTER_INSTRUCT(instruct_91);

    REGISTER_INSTRUCT(instruct_92);

    REGISTER_INSTRUCT(instruct_93);
    REGISTER_INSTRUCT(instruct_94);

    REGISTER_INSTRUCT(instruct_95);

    REGISTER_INSTRUCT(instruct_96);

    REGISTER_INSTRUCT(instruct_97);
    REGISTER_INSTRUCT(instruct_98);

    REGISTER_INSTRUCT(instruct_99);

    REGISTER_INSTRUCT(instruct_100);
    REGISTER_INSTRUCT(instruct_101);
    REGISTER_INSTRUCT(instruct_102);

    REGISTER_INSTRUCT(instruct_103);
    //REGISTER_INSTRUCT(instruct_91);
    //lua_register(lua_state_, "instruct_65", blank);
    //REGISTER_INSTRUCT(instruct_50e);

    auto instruct_50e = [](lua_State* L) -> int
        {
            std::vector<int> args(7);
            for (int i = 0; i < 7; i++)
            {
                args[i] = kys2_lua_tonumber1(L, i + 1);
            }
            KYS2Event::getInstance()->instruct_50e(args[0], args[1], args[2], args[3], args[4], args[5], args[6], &kys2_p50_32_pos, &kys2_p50_32_value);
            return 0;
        };
    //lua_register(lua_state_, "instruct_50e", instruct_50e);

    //以下为新指令

    auto newTalk = [](lua_State* L) -> int
        {
            std::vector<int> args(3);
            for (int i = 1; i < 3; i++)
            {
                args[i] = lua_tonumber(L, i + 1);
            }
            std::string str(lua_tostring(L, 1));
            KYS2Event::getInstance()->newTalk(str, args[1], args[2]);
            return 0;
        };
    lua_register(lua_state_, "newtalk", newTalk);

    auto talkTip = [](lua_State* L) -> int
        {
            std::string str(lua_tostring(L, 1));
            KYS2Event::getInstance()->TalkTip(str);
            return 0;
        };
    lua_register(lua_state_, "talktip", talkTip);

    auto playAVpos = [](lua_State* L) -> int
        {
            int in_arg;
            int in_arg1;
            int in_arg2;
            int in_arg3;

            std::string str1(lua_tostring(L, 1));
            std::string str2(lua_tostring(L, 2));

            in_arg = lua_tonumber(L, 3);
            in_arg1 = lua_tonumber(L, 4);

            in_arg2 = lua_tonumber(L, 5);
            in_arg3 = lua_tonumber(L, 6);

            KYS2Event::getInstance()->playAVwithPos
            (str1, str2, in_arg, in_arg1,in_arg2,in_arg3);
            return 0;
        };
    lua_register(lua_state_, "playavpos", playAVpos);

    auto playAVText = [](lua_State* L) -> int
        {
            std::vector<int> args(12);
            for (int i = 1; i < 12; i++)
            {
                args[i] = lua_tonumber(L, i + 1);
            }
            std::string str(lua_tostring(L, 1));
            KYS2Event::getInstance()->KYS2Event::playAVwithText
            (str, args[1], args[2], args[3], args[4],
                args[5], args[6], args[7], args[8], 
                args[9], args[10], args[11]);
            return 0;
        };
    lua_register(lua_state_, "play_av_text", playAVText);

    auto playDrawNodeAV = [](lua_State* L) -> int
        {
            int in_arg;
            int in_arg1;
            std::string str1(lua_tostring(L, 1));
            std::string str2(lua_tostring(L, 2));
            std::string str3(lua_tostring(L, 3));
            std::string str4(lua_tostring(L, 4));
            in_arg = lua_tonumber(L, 5);
            in_arg1 = lua_tonumber(L, 6);
            KYS2Event::getInstance()->DrawNodeAV
            (str1,str2,str3,str4,in_arg,in_arg1);
            return 0;
        };
    lua_register(lua_state_, "drawnode_av", playDrawNodeAV);

    auto playDrawNodeAVwithAlpha = [](lua_State* L) -> int
        {
            int in_arg;
            int in_arg1;
            std::string str1(lua_tostring(L, 1));
            std::string str2(lua_tostring(L, 2));
            std::string str3(lua_tostring(L, 3));
            std::string str4(lua_tostring(L, 4));
            in_arg = lua_tonumber(L, 5);
            in_arg1 = lua_tonumber(L, 6);
            KYS2Event::getInstance()->DrawNodeAVwithAlpha
            (str1, str2, str3, str4, in_arg, in_arg1);
            return 0;
        };
    lua_register(lua_state_, "drawnode_av_alpha", playDrawNodeAVwithAlpha);

    auto deadManyPeople = [](lua_State* L) -> int
        {
            int in_arg;
            std::string str1(lua_tostring(L, 1));
            in_arg = lua_tonumber(L, 2);
 
            KYS2Event::getInstance()->DeadSomeDrawNode
            (str1,in_arg);
            return 0;
        };
    lua_register(lua_state_, "dead_some_people", deadManyPeople);

    auto TalkMenu = [](lua_State* L) -> int
        {
            std::vector<int> args(3);
            int r;
            for (int i = 1; i < 3; i++)
            {
                args[i] = lua_tonumber(L, i + 1);
            }
            std::string str(lua_tostring(L, 1));
            r=KYS2Event::getInstance()->TalkMenu(str, args[1], args[2]);
            lua_pushinteger(L,r);
            //这里的return指的是返回值的数量
            return 1;
        };
    lua_register(lua_state_, "talkmenu", TalkMenu);

    auto AddTextRect = [](lua_State* L) -> int
        {
            std::vector<int> args(5);
            int r;
            for (int i = 1; i < 5; i++)
            {
                args[i] = lua_tonumber(L, i + 1);
            }
            std::string str(lua_tostring(L, 1));
            KYS2Event::getInstance()->AddTextRect(str, args[1], args[2],
                args[3], args[4] );
           
            //lua_pushinteger(L, r);
            //这里的return指的是返回值的数量
            return 0;
        };
    lua_register(lua_state_, "add_text_rect", AddTextRect);

    auto TalkMenuTip = [](lua_State* L) -> int
        {
            std::vector<int> args(4);
            int r;
            for (int i = 2; i < 4; i++)
            {
                args[i] = lua_tonumber(L, i + 1);
            }
            std::string str1(lua_tostring(L, 1));
            std::string str2(lua_tostring(L, 2));
            r = KYS2Event::getInstance()->TalkMenuTip(str1, str2,args[2], args[3]);
            lua_pushinteger(L, r);
            //这里的return指的是返回值的数量
            return 1;
        };
    lua_register(lua_state_, "talkmenutip", TalkMenuTip);

    auto setrolemenpai = [](lua_State* L) -> int
        {
            std::string str(lua_tostring(L, 1));
            KYS2Event::getInstance()->setMenPai(str);
            return 0;
        };
    lua_register(lua_state_, "setrolemenpai", setrolemenpai);

    auto setrolechenhao = [](lua_State* L) -> int
        {
            std::string str(lua_tostring(L, 1));
            KYS2Event::getInstance()->setChenhao(str);
            return 0;
        };
    lua_register(lua_state_, "setrolechenhao", setrolechenhao);

    auto setssbutton_name = [](lua_State* L) -> int
        {
            int in_arg;
            in_arg= lua_tonumber(L, 1);
            std::string str(lua_tostring(L, 2));
            KYS2Event::getInstance()->SetKYS2SubSceneAChildText(in_arg,
                str);
            return 0;
        };
    lua_register(lua_state_, "setssbutton_name", setssbutton_name);

    auto getrolename = [](lua_State* L) -> int
        {
            std::string str;

            str = KYS2Event::getInstance()->getRoleName();
            lua_pushstring(L,str.c_str());
            return 1;
        };
    lua_register(lua_state_, "get_rolename", getrolename);

    auto getrolemenpai = [](lua_State* L) -> int
        {
            std::string str;

            str = KYS2Event::getInstance()->getRoleMenpai();
            lua_pushstring(L, str.c_str());
            return 1;
        };
    lua_register(lua_state_, "get_rolemenpai", getrolemenpai);

    auto getcf = [](lua_State* L) -> int
        {   
            int r;
            r = KYS2Event::getInstance()->getCFcount();
            lua_pushinteger(L, r);
            //这里的return指的是返回值的数量
            return 1;
        };
    lua_register(lua_state_, "getcf", getcf);

    auto getroleprop = [](lua_State* L) -> int
        {
            int in_arg;
            int r;

            in_arg=lua_tonumber(L, 1);
            
            r = KYS2Event::getInstance()->getRoleProp(in_arg);
            lua_pushinteger(L, r);
            return 1;
        };
    lua_register(lua_state_, "get_roleprop", getroleprop);
    //lua_register(lua_state_, "talk", newTalk);

    auto getbaseprop = [](lua_State* L) -> int
        {
            int in_arg;
            int r;

            in_arg = lua_tonumber(L, 1);

            r = KYS2Event::getInstance()->getBaseProp(in_arg);
            lua_pushinteger(L, r);
            return 1;
        };
    lua_register(lua_state_, "get_baseprop", getbaseprop);

    auto getrandint = [](lua_State* L) -> int
        {
            int in_arg;
            int r;

            in_arg = lua_tonumber(L, 1);
         

            r = KYS2Event::getInstance()->getRandInt(in_arg);
            lua_pushinteger(L, r);
            //这里的return指的是返回值的数量
            return 1;
        };
    lua_register(lua_state_, "get_randint", getrandint);


    auto getItemCountInBag = [](lua_State* L) -> int
        {
            int i = lua_tonumber(L, 1);
            i = Save::getInstance()->getItemCountInBag(i);
            lua_pushnumber(L, i);
            return 1;
        };
    //lua_register(lua_state_, "getitemcountinbag", getItemCountInBag);

    auto autoSave = [](lua_State* L) -> int
        {
            Save::getInstance()->save(11);
            return 0;
        };
    //lua_register(lua_state_, "autosave", autoSave);

    auto runSql = [](lua_State* L) -> int
        {
            std::string cmd(lua_tostring(L, 1));
            Save::getInstance()->runSql(cmd);
            return 0;
        };
    //lua_register(lua_state_, "runsql", runSql);

    auto getRole = [](lua_State* L)
        {
            return rModifier("Role", &Save::getRole, L);
        };
    //lua_register(lua_state_, "getrole", getRole);
    //lua_register(lua_state_, "setrole", getRole);

    auto getItem = [](lua_State* L)
        {
            return rModifier("Item", &Save::getItem, L);
        };
    //lua_register(lua_state_, "getitem", getItem);
    //lua_register(lua_state_, "setitem", getItem);

    auto getMagic = [](lua_State* L)
        {
            return rModifier("Magic", &Save::getMagic, L);
        };
    //lua_register(lua_state_, "getmagic", getMagic);
    //lua_register(lua_state_, "setmagic", getMagic);

    auto getSubMapInfo = [](lua_State* L)
        {
            return rModifier("SubMapInfo", &Save::getSubMapInfo, L);
        };
    //lua_register(lua_state_, "getsubmapinfo", getSubMapInfo);
    //lua_register(lua_state_, "setsubmapinfo", getSubMapInfo);

    auto getShop = [](lua_State* L)
        {
            return rModifier("Shop", &Save::getShop, L);
        };
    //lua_register(lua_state_, "getshop", getShop);
    //lua_register(lua_state_, "setshop", getShop);

    //std::string content = "";
    //luaL_loadbuffer(lua_state_, content.c_str(), content.size(), "code");
    //lua_pcall(lua_state_, 0, 0, 0);

    return 0;
}
