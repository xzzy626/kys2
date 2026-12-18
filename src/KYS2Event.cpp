#include "KYS2Event.h"
#include "Audio.h"
#include "BattleScene.h"

#include "Font.h"
#include "GameUtil.h"
#include "GrpIdxFile.h"
#include "KYS2MainScene.h"
//#include "MainScene.h"
#include "Menu.h"


#include "PotConv.h"
#include "Save.h"
#include "KYS2Script.h"
#include "SubScene.h"
#include "Talk.h"
#include "KYS2Shop.h"
#include "filefunc.h"
#include "strfunc.h"
#include <string>
#include <iostream>

KYS2Event::KYS2Event()
{
    loadKYS2EventData();
    talk_box_ = std::make_shared<RunNode>();
    talk_box_right_ = std::make_shared<KYS2Talk>("", SS_TALK_RIGHT_TEXT_POS_X,
        SS_TALK_RIGHT_TEXT_POS_Y, SS_TALK_TEXT_W, SS_TALK_TEXT_H,
        SS_TALK_RIGHT_NAME_POS_X, SS_TALK_RIGHT_NAME_POS_Y,
        SS_TALK_RIGHT_HEAD_POS_X, SS_TALK_RIGHT_HEAD_POS_Y,
        SS_TALK_RIGHT_ICON_POS_X, SS_TALK_RIGHT_ICON_POS_Y,
        -1,0, SS_TALK_TEXT_SIZE,SS_TALK_NAME_SIZE,
        SS_TALK_HEAD_W, SS_TALK_HEAD_H
        );

    //此前设置style为0，所以一直为right_talk
    talk_box_left_ = std::make_shared<KYS2Talk>("", SS_TALK_LEFT_TEXT_POS_X,
        SS_TALK_LEFT_TEXT_POS_Y, SS_TALK_TEXT_W, SS_TALK_TEXT_H,
        SS_TALK_LEFT_NAME_POS_X, SS_TALK_LEFT_NAME_POS_Y,
        SS_TALK_LEFT_HEAD_POS_X, SS_TALK_LEFT_HEAD_POS_Y,
        SS_TALK_LEFT_ICON_POS_X, SS_TALK_LEFT_ICON_POS_Y,
        -1, 1, SS_TALK_TEXT_SIZE, SS_TALK_NAME_SIZE,
        SS_TALK_HEAD_W, SS_TALK_HEAD_H
    );

    talk_box_->addChild(talk_box_right_);
    talk_box_->addChild(talk_box_left_);

    
    kys2_menu_ = std::make_shared<KYS2TalkMenu>();
    kys2_menu_tip_ = std::make_shared<KYS2TalkMenuTip>();

    kys2_tip_ = std::make_shared<KYS2Tip>();
    kys2_tip_->setMyPos(103,160);
    kys2_tip_->setTextPosition(108,165);

    kys2_restart_ = std::make_shared<KYS2UIRestart>();


    //menu2_->setStrings({ "干就干", "怂了，不干" });
    //menu2_->setPosition(400, 300);
    //menu2_->setFontSize(24);
    //menu2_->setHaveBox(true);
    //竖着放
    //menu2_->arrange(0, 50, 0, 70);
    


    text_box_ = std::make_shared<TextBox>();
    text_box_->setPosition(400, 200);
    text_box_->setTextPosition(-20, 100);
    KYS2Event_node_ = std::make_shared<KYS2DrawNode>();
}

KYS2Event::~KYS2Event()
{
}

bool KYS2Event::loadKYS2EventData()
{
    //读取talk
    auto talk = GrpIdxFile::getIdxContent(GameUtil::PATH() + "resource/talk.idx", GameUtil::PATH() + "resource/talk.grp", &offset, &length);
    for (int i = 0; i < offset.back(); i++)
    {
        if (talk[i])
        {
            talk[i] = talk[i] ^ 0xff;
        }
    }

    //
    for (int i = 0; i < length.size(); i++)
    {
        std::string str = strfunc::replaceAllSubString(PotConv::cp950toutf8(talk.data() + offset[i]), "*", "");
        if (i < 10)
            ;
        //fmt1::print("str is ggg_{}.\n",str);
        talk_contents_.push_back(str);
    }
    //fmt1::print("ending.\n");
    //fmt1::print("talk5 is {},talk 6 is {}\n",(std::string(talk.data() + offset[5])),(std::string(talk.data() + offset[6])));
    //fmt1::print("length 5 is {}, str5 is {}\n",length[5],PotConv::cp950toutf8(PotConv::cputf8to950(talk_contents_[5]).data()));
    //fmt1::print("length 6 is {}, str6 is {}\n",length[6],PotConv::cp950toutf8(PotConv::cputf8to950(talk_contents_[6]).data()));

    //读取事件，全部转为整型
    auto kdef = GrpIdxFile::getIdxContent(GameUtil::PATH() + "resource/kdef.idx", GameUtil::PATH() + "resource/kdef.grp", &offset, &length);
    kdef_.resize(length.size());
    //fmt1::print("kdef is {}.\n",kdef);
    //fmt1::print("kdef size is {}.\n",length.size());

    for (int i = 0; i < length.size(); i++)
    {
        kdef_[i].resize(length[i] / sizeof(int16_t), -1);
        for (int k = 0; k < length[i] / sizeof(int16_t); k++)
        {
            kdef_[i][k] = *(int16_t*)(kdef.data() + offset[i] + k * 2);
            if (i < 10 && k < 10)
            {
                ;
                //fmt1::print("kdef[{}][{}] is {}.\n",i,k,kdef_[i][k]);
            }
        }
    }

    //读取离队列表
    std::string leave_txt = strfunc::readStringFromFile(GameUtil::PATH() + "list/leave.txt");
    strfunc::findNumbers(leave_txt, &leave_KYS2Event_id_);

    //fmt1::print("leave_txt is {}.\n",leave_txt);
    /*
    for (int i = 0; i < leave_KYS2Event_id_.size(); i++)
    {
        fmt1::print("leave_id is {}.\n",leave_KYS2Event_id_[i]);
    }
    */

    if (leave_KYS2Event_id_.size() > 0)
    {
        leave_KYS2Event_0_ = leave_KYS2Event_id_[0];
        leave_KYS2Event_id_.erase(leave_KYS2Event_id_.begin());
    }
    return false;
}

//返回值为是否成功执行事件
bool KYS2Event::callKYS2Event(int KYS2Event_id, RunNode* subscene, int supmap_id, int item_id, int KYS2Event_index, int x, int y)
{
    bool ret = true;
    if (use_script_ == 0
        && (KYS2Event_id <= 0 || KYS2Event_id >= kdef_.size()))
    {
        return false;
    }
    subscene_ = dynamic_cast<KYS2SubScene*>(subscene);
    submap_id_ = -1;
    if (subscene_)
    {
        submap_id_ = subscene_->getMapInfo()->ID;
    }

    battle_subscene_ = dynamic_cast<KYS2BattleSceneTBG*>(subscene);

    item_id_ = item_id;
    KYS2Event_index_ = KYS2Event_index;
    x_ = x;
    y_ = y;

    //将节点加载到绘图栈的最上
    RunNode::addIntoDrawTop(KYS2Event_node_);

    talk_box_->setExit(false);
    talk_box_->setVisible(true);
    RunNode::addIntoDrawTop(talk_box_);
    int p = 0;
    exit_ = false;
    int i = 0;

    //这些宏仅为了在事件程序中简化代码，不要用在其他地方
#define REGISTER_INSTRUCT(code, function) \
    { \
    case (code): \
        fmt1::print("{} ", #function); \
        runner(&KYS2Event::function, this, e, i); \
        break; \
    }

    if (use_script_)
    {
        auto script = fmt1::format(GameUtil::PATH() + "script/event/ka{}.lua", KYS2Event_id);
        if (!filefunc::fileExist(script))
        {
            script = fmt1::format(GameUtil::PATH() + "script/oldKYS2event/oldevent_{}.lua", KYS2Event_id);
        }
        //fmt1::print("KYS2Event {}: {}\n ", KYS2Event_id, script);
        ret = KYS2Script::getInstance()->runKYS2Script(script) == 0;
    }
    else
    {
        auto e = kdef_[KYS2Event_id];
        fmt1::print("KYS2Event {}: {}\n ", KYS2Event_id, e);
        e.resize(e.size() + 20, -1);    //后面的是缓冲区，避免出错
        while (i < e.size() && !exit_)
        {
            fmt1::print("instruct {}\n", e[i]);
            switch (e[i])
            {
                //这里有什么用
                //gggg
                //yyyy

                REGISTER_INSTRUCT(71, ExitKYS2SubScene);
                REGISTER_INSTRUCT(72, SetKYS2SubSceneChildVisible);


            case 50:
                if (e[i + 1] > 128)
                {
                    fmt1::print("{}\n", "checkHave5Item");
                    //if (checkHave5Item(e[i + 1], e[i + 2], e[i + 3], e[i + 4], e[i + 5]))
                    if(1)
                    {
                        i += e[i + 6];
                    }
                    else
                    {
                        i += e[i + 7];
                    }
                    i += 8;
                }
                else
                {
                    instruct_50e(e[i + 1], e[i + 2], e[i + 3], e[i + 4], e[i + 5], e[i + 6], e[i + 7], &e[i + 8]);
                    i += 8;
                }
                break;

            default:
                //不存在的指令，移动一格
                i += 1;
            }
        }
    }
    RunNode::removeFromDraw(talk_box_);
    //clearTalkBox();

    RunNode::removeFromDraw(KYS2Event_node_);
    KYS2Event_node_->clear();

    if (subscene_)
    {
        //subscene_->forceManPic(-1);
    }
    exit_ = false;
    return ret;
    //if (loop)
    //{ return 0; }
    //else
    //{ return 1; }
}


void KYS2Event::newTalk(const std::string& talk_content, int head_id, int style)
{
    talk_box_->setVisible(true);
    auto talk= talk_box_right_;
    if (style % 2 != 0)
    {
        talk = talk_box_left_;
    }

    talk->setContent(talk_content);
    talk->setHeadID(head_id);
    talk->run(false);
    talk->setContent("");
    talk_box_->setVisible(false);
}


void KYS2Event::UIRestart()
{
    kys2_restart_->setVisible(true);
    kys2_restart_->reset();
    kys2_restart_->run();

    kys2_restart_->setVisible(false);
}

KYS2_SubMapInfo* KYS2Event::getSubMapRecordFromID(int submap_id)
{
    auto submap_record = Save::getInstance()->getKYS2SubMapInfo(submap_id);
    if (submap_record == nullptr) { submap_record = subscene_->getMapInfo(); }
    return submap_record;
}

int KYS2Event::getLeaveKYS2Event(Role* role)
{
    for (int i = 0; i < leave_KYS2Event_id_.size(); i++)
    {
        if (leave_KYS2Event_id_[i] == role->ID)
        {
            return leave_KYS2Event_0_ + 2 * i;
        }
    }
    return -1;
}

void KYS2Event::callLeaveKYS2Event(Role* role)
{
    callKYS2Event(getLeaveKYS2Event(role));
}

int KYS2Event::getRandInt(int i)
{
    int a = rand_.rand_int(i);
    return a;
}

void KYS2Event::forceExit()
{
    exit_ = true;
    talk_box_right_->setExit(true);
    talk_box_left_->setExit(true);
}

void KYS2Event::ExitKYS2SubScene()
{
    subscene_->forceExit();
    KYS2MainScene::getInstance()->setAllChildVisible(false);
    KYS2MainScene::getInstance()->setStartEvent(2);
    //刚才因为修改了onexit，所以会有错误
}

void KYS2Event::SetKYS2SubSceneChildVisible()
{
    subscene_->setAllChildVisible(true);
}

void KYS2Event::SetKYS2MainSceneChildVisible()
{
    KYS2MainScene::getInstance()->setAllChildVisible(true);
}


void KYS2Event::SetKYS2SubSceneAChildVisible1(int i, int v)
{
    subscene_->setChildVisible(i,v);
}

void KYS2Event::SetKYS2SubSceneChildVisible1(int i)
{
    subscene_->setAllChildVisible(i);
}

void KYS2Event::SetKYS2MainSceneChildVisible1(int i)
{
    KYS2MainScene::getInstance()->setAllChildVisible(i);
}

void KYS2Event::SetKYS2SubSceneAChildEvent(int i, int e)
{
    subscene_->setAChildEvent(i,e);
}

void KYS2Event::SetKYS2SubSceneAChildText(int i, std::string str)
{
    subscene_->setAChildText(i, str);
}

void KYS2Event::KYS2MYShop()
{
    auto shop = std::make_shared<KYS2Shop>();
    shop->setHeadID(rand_.rand_int(4));
    int result = shop->run();
}

void KYS2Event::JumpIntoAnotherSubScene(int id)
{
    if (subscene_)
    {
        subscene_->darkScene();
        subscene_->setID(id);
        subscene_->lightScene();
    }
}

void KYS2Event::setMenPai(std::string s)
{
    auto role = Save::getInstance()->getKYS2Role(0);
    strncpy(role->MenPai ,s.c_str(),14);
}

void KYS2Event::setChenhao(std::string s)
{
    auto role = Save::getInstance()->getKYS2Role(0);
    strncpy(role->Chenhao, s.c_str(), 19);
}

void KYS2Event::SetSubSceneForceEvent(int id)
{
    if (subscene_)
    {
        subscene_->setForceBeginEvent(id);
    }
}

void KYS2Event::SetSubSceneBeginEvent(int id)
{
    if (subscene_)
    {
        subscene_->setNormalBeginEvent(id);
    }
}

void KYS2Event::MSforceIntoSS(int id, int event_id)
{
    KYS2MainScene::getInstance()->forceEnterSubScene(id,event_id);
}

void KYS2Event::MSDarkScene()
{
    KYS2MainScene::getInstance()->darkScene();
}

void KYS2Event::TalkTip(const std::string& talk_content)
{
    kys2_tip_->setVisible(true);
    
    kys2_tip_->setText(talk_content);
    //此处不设置type为0会出现什么情况么
    kys2_tip_->setType(0);
    kys2_tip_->run();
    kys2_tip_->setVisible(false);
    //fmt1::print("the return v is {}\n", r);
    return;
}

int KYS2Event::TalkMenu(const std::string& talk_content, int head_id, int style)
{
    kys2_menu_->setVisible(true);
    kys2_menu_->setTalkStyle(style);
    kys2_menu_->setContent(talk_content);
    kys2_menu_->setHeadID(head_id);

    int r = kys2_menu_->run();
    kys2_menu_->setVisible(false);
    fmt1::print("the return v is {}\n",r);
    return r;
}

int KYS2Event::TalkMenuTip(const std::string& talk_content1, 
    const std::string& talk_content2,
    int head_id, int style)
{
    kys2_menu_tip_->setVisible(true);
    kys2_menu_tip_->setTalkStyle(style);
    kys2_menu_tip_->setTip(talk_content1, talk_content2);
    kys2_menu_tip_->setHeadID(head_id);

    int r = kys2_menu_tip_->run();
    kys2_menu_tip_->setVisible(false);
    //fmt1::print("the return v is {}\n", r);
    return r;
}

std::string KYS2Event::getRoleName()
{
    auto role = Save::getInstance()->getKYS2Role(0);
    std::string a = role->Name;
    return a;
}

std::string KYS2Event::getRoleMenpai()
{
    auto role = Save::getInstance()->getKYS2Role(0);
    std::string a = role->MenPai;
    return a;
}


int KYS2Event::getRoleProp(int offset)
{
    auto role = Save::getInstance()->getKYS2Role(0);
    int* now_p = (int*)(((char*)&role->ID) + offset);
    int v = *now_p;
    //fmt1::print("the lv is {}\n", v);
    return v;
}

void KYS2Event::setRoleProp(int offset,int v)
{
    auto role = Save::getInstance()->getKYS2Role(0);
    int* now_p = (int*)( ((char*)&role->ID) + offset);
    *now_p = v;
}

int KYS2Event::getBaseProp(int offset)
{
    auto save = Save::getInstance();
    int* now_p = (int*)(((char*)&save->hengshan1) + offset);
    int v = *now_p;

    //fmt1::print("the offset is {} prop is {}\n", offset,v);
    return v;
}

void KYS2Event::setBaseProp(int offset, int v)
{
    auto save = Save::getInstance();
    int* now_p = (int*)(((char*)&save->hengshan1) + offset);
    *now_p = v;
    //fmt1::print("the lv is {}\n", v);
    return;
}

void KYS2Event::SSDarkScene()
{
    if (subscene_)
    {
        subscene_->darkScene();
    }
}

void KYS2Event::SSLightScene()
{
    if (subscene_)
    {
        subscene_->lightScene();
    }
}

bool KYS2Event::RoleSFLimit(int limit)
{
    int sf = Save::getInstance()->getKYS2Role(0)->S_F;
    int rand1 = rand_.rand_int(sf);
    int rand2 = rand_.rand_int(limit);
    return rand1 > rand2;
}

void KYS2Event::BattleIns()
{
    //auto battle_ins_tmp = std::make_shared<KYS2BattleSceneIns>();

    //battle_ins_tmp->run();

    auto battle_ins_tmp = std::make_shared<KYS2BattleScene>();

    battle_ins_tmp->run();
}

void KYS2Event::BattleTBG()
{
    auto battle_ins_tmp = std::make_shared<KYS2BattleSceneTBG>();
    battle_ins_tmp->run();
    /*
    battle_subscene_->setVisible(true);
    if(battle_subscene_)
        battle_subscene_->run();
    battle_subscene_->setVisible(false);
    */
}

void KYS2Event::setBattleTBG_Frame_Pos(int frame, int x, int y)
{
    if (battle_subscene_)
    {
        battle_subscene_->setTBGFrame(frame);
        if(x!=-1 && y!=-1)
        battle_subscene_->setTBGPos(x, y);
    }
}

void KYS2Event::setBattleRole_Frame_Pos(int frame, int x, int y)
{
    if (battle_subscene_)
    {
        battle_subscene_->setRoleFrame(frame);
        if (x != -1 && y != -1)
        battle_subscene_->setRolePos(x, y);
    }
}

void KYS2Event::setBattleState(int s)
{
    if (battle_subscene_)
    {
        if (s == 0)
        {
            battle_subscene_->setstate(KYS2BattleSceneTBG::ROLE_START);
        }

        if (s == 1)
        {
            battle_subscene_->setstate(KYS2BattleSceneTBG::TBG_KFDF);
        }

        if (s == 2)
        {
            battle_subscene_->setstate(KYS2BattleSceneTBG::TBG_EXIT);
        }

        if (s == 3)
        {
            battle_subscene_->setstate(KYS2BattleSceneTBG::ROLE_EXIT);
        }
    }
}

bool KYS2Event::KYS2TryBattle(int id)
{
    kys2_menu_->setVisible(true);
    kys2_menu_->setTalkStyle(1);
    kys2_menu_->setContent("胜利|失败");
    kys2_menu_->setHeadID(0);

    int r = kys2_menu_->run();
    kys2_menu_->setVisible(false);

    fmt1::print("the battle id is {}\n", id);
    return r==0;
}

/*
void KYS2UINeigong::showTextAnimation(std::string text,
    int delay, int total_frame,
    const std::pair<int, int>& start_pos,
    const std::pair<int, int>& final_pos,
    int font_size,
    BP_Color color_text)
{
    int single_loop_frames = total_frame;
    for (int i_frame = 0; i_frame <= single_loop_frames; i_frame++)
    {
        if (exit_)
        {
            break;
        }
        auto drawNumber = [&](void*) -> void
        {
            int x = start_pos.first+(final_pos.first-start_pos.first)*
                i_frame / single_loop_frames;

            int y = start_pos.second + (final_pos.second - start_pos.second) *
                i_frame / single_loop_frames;

            Font::getInstance()->draw(text, font_size,
                x, y, color_text, 255 - 255 / single_loop_frames * i_frame);
        };
        drawAndPresent(delay, drawNumber);
    }

}
*/
void KYS2Event::addDrawNodeInfo(int id,int pos_x,int pos_y)
{
    KYS2Event_node_->addPicInfo(id,pos_x,pos_y);
}

void KYS2Event::delDrawNodeInfo(int num)
{
    KYS2Event_node_->delNumPic(num);
}

void KYS2Event::clearDrawNodeInfo()
{
    KYS2Event_node_->clear();
}

void KYS2Event::deadDrawNodeInfo(int num,int frame)
{
    KYS2Event_node_->picDeadAnimation(num,frame);
}

void KYS2Event::ChangeDrawNodeInfoAV(int num, int start, int total)
{
    KYS2Event_node_->picInfoAnimation(num,start,total);
}

void KYS2Event::DelayFrame(int frame)
{
    if (subscene_)
    {
        subscene_->drawAndPresent(frame);
    }
    else if (battle_subscene_)
    {
        battle_subscene_->drawAndPresent(frame);
    }
}

void KYS2Event::DeadSomeDrawNode(const std::string& pic_num,int frame)
{
    std::vector<int> pic_num_;
    pic_num_ = parseStringToIntVec(pic_num);
    KYS2Event_node_->manyPicDeadAnimation(pic_num_,frame);
}

void KYS2Event::AddTextRect(const std::string& s, int num,int x,int y,
    int alpha)
{
    KYS2Event_node_->addPicInfotype2(s,num,x,y,alpha);
}

void KYS2Event::DrawNodeAV(const std::string& pic_num, const std::string& pic_id,
    const std::string& pic_x, const std::string& pic_y,int delay,int if_del)
{
    std::vector<int> pic_num_;
    std::vector<int> pic_id_;
    std::vector<int> pic_x_;
    std::vector<int> pic_y_;

    pic_num_ = parseStringToIntVec(pic_num);
    pic_id_ = parseStringToIntVec(pic_id);
    pic_x_ = parseStringToIntVec(pic_x);
    pic_y_ = parseStringToIntVec(pic_y);

    KYS2Event_node_->setSomePicPositionAndID(pic_num_, pic_id_,
        pic_x_, pic_y_,delay,if_del);
}


void KYS2Event::DrawNodeAVwithAlpha(const std::string& pic_num, 
    const std::string& pic_alpha,
    const std::string& pic_x, const std::string& pic_y, int delay, int if_del)
{
    std::vector<int> pic_num_;
    std::vector<int> pic_alpha_;
    std::vector<int> pic_x_;
    std::vector<int> pic_y_;

    pic_num_ = parseStringToIntVec(pic_num);
    pic_alpha_ = parseStringToIntVec(pic_alpha);
    pic_x_ = parseStringToIntVec(pic_x);
    pic_y_ = parseStringToIntVec(pic_y);

    KYS2Event_node_->setSomePicPositionAndAlpha(pic_num_, pic_alpha_,
        pic_x_, pic_y_, delay, if_del);
}

void KYS2Event::playAVwithPos(const std::string& pos_x, const std::string& pos_y,
    int pic_id, int pic_frame, int delay, int flip)
{
    int total_frame = pic_frame;
    int now_pic_id;
    std::vector<int> vec_pos_x;
    std::vector<int> vec_pos_y;

    vec_pos_x = parseStringToIntVec(pos_x);
    vec_pos_y = parseStringToIntVec(pos_y);

    int pic_x, pic_y;
    int pic_w, pic_h;

    for (int i_frame = 0; i_frame <= total_frame; i_frame++)
    {
        if (exit_)
        {
            break;
        }

        pic_x = vec_pos_x[i_frame];
        pic_y = vec_pos_y[i_frame];

        int incre = i_frame;
        incre = incre > (pic_frame - 1) ? (pic_frame - 1) : (incre);
        now_pic_id = pic_id + incre;

        if (flip)
        {
            auto tex = TextureManager::getInstance()->getTexture("animation", now_pic_id);
            tex->load();
            pic_w = tex->w;
            //pic_h = tex->h;
            pic_x = pic_x - pic_w;
        }

        //now_pic_id = now_pic_id > (pic_frame - 1) ? (pic_frame - 1) : (now_pic_id);

        auto drawPic = [&](void*) -> void
            {
                TextureManager::getInstance()->renderTexture("animation", now_pic_id,
                    pic_x, pic_y);

            };

        subscene_->drawAndPresent(delay, drawPic);
    }
}


void KYS2Event::playAV(int pic_id, int pic_frame, int delay,
    int pic_x, int pic_y)
{
    int total_frame = pic_frame;
    int now_pic_id;
    for (int i_frame = 0; i_frame <= total_frame; i_frame++)
    {
        if (exit_)
        {
            break;
        }

        int incre = i_frame;
        incre = incre > (pic_frame - 1) ? (pic_frame - 1) : (incre);
        now_pic_id = pic_id + incre;
        //now_pic_id = now_pic_id > (pic_frame - 1) ? (pic_frame - 1) : (now_pic_id);

        auto drawPic = [&](void*) -> void
            {
                TextureManager::getInstance()->renderTexture("animation", now_pic_id,
                    pic_x, pic_y);
                
            };

        if(subscene_)
            subscene_->drawAndPresent(delay, drawPic);
        else if(battle_subscene_)
            battle_subscene_->drawAndPresent(delay, drawPic);
    }
}

void KYS2Event::playAVwithText(const std::string& text, int text_start_frame,
    int text_total_frame,
     int start_x,int start_y,int end_x,int end_y,int pic_id,int pic_frame,int delay,
    int pic_x,int pic_y)
{
    
    int x_text, y_text;
    int now_pic_id = pic_id;
    int basic_delay = 2;
    int single_loop_frames = pic_frame* basic_delay;
    int font_size = 25;
    BP_Color color_text = {255,0,0,255};

    for (int i_frame = 0; i_frame <= single_loop_frames; i_frame++)
    {
        if (exit_)
        {
            break;
        }

        int incre= i_frame / 2;
        incre= incre > (pic_frame - 1) ? (pic_frame - 1) : (incre);
        now_pic_id = pic_id + incre;
        //now_pic_id = now_pic_id > (pic_frame - 1) ? (pic_frame - 1) : (now_pic_id);
        if (i_frame >= text_start_frame)
        {
            x_text= start_x + (end_x-start_x) *
                (i_frame- text_start_frame) / text_total_frame;
            y_text= start_y + (end_y - start_y) *
                (i_frame- text_start_frame) / text_total_frame;
        }
        auto drawPicText = [&](void*) -> void
        {
                TextureManager::getInstance()->renderTexture("animation", now_pic_id,
                    pic_x,pic_y);
                if (i_frame >= text_start_frame&& i_frame<=(text_start_frame+
                    text_total_frame))
                {
                    Font::getInstance()->draw(text, font_size,
                        x_text, y_text, color_text,
                        255 - 255 / text_total_frame * (i_frame- text_start_frame));
                }
        };

        subscene_->drawAndPresent(delay, drawPicText);
    }
}

void KYS2Event::setUseScript(int u)
{
    use_script_ = u;
    //if (u)
    //{
    //    auto str = strfunc::readStringFromFile(GameUtil::PATH()+"script/talk.txt");
    //    strfunc::replaceAllSubStringRef(str, "\r", "");
    //    strfunc::replaceAllSubStringRef(str, "*", "");
    //    talk_contents_ = strfunc::splitString(str, "\n");
    //}
}


//50扩展指令
//虽然有一定程度的支持，但是这不表示推荐使用
void KYS2Event::instruct_50e(int code, int e1, int e2, int e3, int e4, int e5, int e6, int* code_ptr, int* code_value)
{
    int index = 0, len = 0, offset = 0;
    char* char_ptr = nullptr, * char_ptr1 = nullptr;
    int* save_int_ptr = nullptr;
    int i1 = 0;
    int i2 = 0;
    std::string str;
    std::vector<std::string> strs;

    auto save = Save::getInstance();

    switch (code)
    {
    case 0:    //赋值
        x50[e1] = e2;
        break;
    case 1:    //数组赋值，e2不为0表示仅要一个字节
        index = e3 + e_GetValue(0, e1, e4);
        x50[index] = e_GetValue(1, e1, e5);
        if (e2) { x50[index] = x50[index] & 0x000000ff; }
        break;
    case 2:    //数组取值
        index = e3 + e_GetValue(0, e1, e4);
        x50[e5] = x50[index];
        if (e2) { x50[index] = x50[index] & 0x000000ff; }
        break;
    case 3:    //基本运算
        index = e_GetValue(0, e1, e5);
        switch (e2)
        {
        case 0:
            x50[e3] = x50[e4] + index;
            break;
        case 1:
            x50[e3] = x50[e4] - index;
            break;
        case 2:
            x50[e3] = x50[e4] * index;
            break;
        case 3:
            if (index != 0) { x50[e3] = x50[e4] / index; }
            break;
        case 4:
            if (index != 0) { x50[e3] = x50[e4] % index; }
            break;
        case 5:
            if (index != 0) { x50[e3] = uint32_t(x50[e4]) / index; }
            break;
        }
        break;
    case 4:    //判断变量，改写跳转标记
        x50[0x7000] = 0;
        index = e_GetValue(0, e1, e4);
        switch (e2)
        {
        case 0:
            if (!(x50[e3] < index)) { x50[0x7000] = 1; }
            break;
        case 1:
            if (!(x50[e3] <= index)) { x50[0x7000] = 1; }
            break;
        case 2:
            if (!(x50[e3] == index)) { x50[0x7000] = 1; }
            break;
        case 3:
            if (!(x50[e3] != index)) { x50[0x7000] = 1; }
            break;
        case 4:
            if (!(x50[e3] >= index)) { x50[0x7000] = 1; }
            break;
        case 5:
            if (!(x50[e3] > index)) { x50[0x7000] = 1; }
            break;
        case 6:
            x50[0x7000] = 0;
            break;
        case 7:
            x50[0x7000] = 1;
            break;
        }
        break;
    case 5:    //全部清零
        memset(x50, 0, sizeof(x50));
        break;
    case 6: break;
    case 7: break;
    case 8:    //读对话
        index = e_GetValue(0, e1, e2);
        char_ptr = (char*)&x50[e3];
        sprintf(char_ptr, "%s", talk_contents_[index].c_str());
        break;
    case 9:    //格式化字串
        e4 = e_GetValue(0, e1, e4);
        char_ptr = (char*)&x50[e2];
        char_ptr1 = (char*)&x50[e3];
        sprintf(char_ptr, char_ptr1, e4);
        break;
    case 10:    //字串长度
        x50[e2] = Font::getTextDrawSize((char*)&x50[e1]);
        break;
    case 11:    //合并字串
        char_ptr = (char*)&x50[e1];
        char_ptr1 = (char*)&x50[e2];
        sprintf(char_ptr, "%s%s", char_ptr, char_ptr1);
        break;
    case 12:    //制造一个是空格的字串
        //Note: here the width of one 'space' is the same as one Chinese character.
        e3 = e_GetValue(0, e1, e3);
        char_ptr = (char*)&x50[e2];
        for (int i = 0; i < e3 / 2; i++)
        {
            *char_ptr = char(0x20);
            char_ptr++;
        }
        *char_ptr = char(0);
        break;
    case 13: break;
    case 14: break;
    case 15: break;
    case 16:    //写存档数据
        e3 = e_GetValue(0, e1, e3);
        e4 = e_GetValue(1, e1, e4);
        e5 = e_GetValue(2, e1, e5);
        e4 *= 2;
        save_int_ptr = nullptr;
        switch (e2)
        {
        case 0: save_int_ptr = (int*)((char*)(save->getRole(e3)) + e4); break;
        case 1: save_int_ptr = (int*)((char*)(save->getItem(e3)) + e4); break;
        case 2: save_int_ptr = (int*)((char*)(save->getSubMapInfo(e3)) + e4); break;
        case 3: save_int_ptr = (int*)((char*)(save->getMagic(e3)) + e4); break;
        case 4: save_int_ptr = (int*)((char*)(save->getShop(e3)) + e4); break;
        }
        if (save_int_ptr) { *save_int_ptr = e5; }
        break;
    case 17:    //读存档数据
        e3 = e_GetValue(0, e1, e3);
        e4 = e_GetValue(1, e1, e4);
        e4 *= 2;
        switch (e2)
        {
        case 0: x50[e5] = *(int*)((char*)(save->getRole(e3)) + e4); break;
        case 1: x50[e5] = *(int*)((char*)(save->getItem(e3)) + e4); break;
        case 2: x50[e5] = *(int*)((char*)(save->getSubMapInfo(e3)) + e4); break;
        case 3: x50[e5] = *(int*)((char*)(save->getMagic(e3)) + e4); break;
        case 4: x50[e5] = *(int*)((char*)(save->getShop(e3)) + e4); break;
        }
        break;
    case 18:    //写队伍数据
        e2 = e_GetValue(0, e1, e2);
        e3 = e_GetValue(1, e1, e3);
        save->Team[e2] = e3;
        break;
    case 19:    //读队伍数据
        e2 = e_GetValue(0, e1, e2);
        x50[e3] = save->Team[e2];
        break;
    case 20:    //获取物品个数
        e2 = e_GetValue(0, e1, e2);
        x50[e3] = save->getItemCountInBag(e2);
        break;
    case 21:    //写场景事件数据
        e2 = e_GetValue(0, e1, e2);
        e3 = e_GetValue(1, e1, e3);
        e4 = e_GetValue(2, e1, e4);
        e5 = e_GetValue(3, e1, e5);
        *(MAP_INT*)(save->getSubMapInfo(e2)->Event(e3) + e4) = e5;
        break;
    case 22:    //读场景事件数据
        e2 = e_GetValue(0, e1, e2);
        e3 = e_GetValue(1, e1, e3);
        e4 = e_GetValue(2, e1, e4);
        x50[e5] = *(MAP_INT*)(save->getSubMapInfo(e2)->Event(e3) + e4);
        break;
    case 23:
        e2 = e_GetValue(0, e1, e2);
        e3 = e_GetValue(1, e1, e3);
        e4 = e_GetValue(2, e1, e4);
        e5 = e_GetValue(3, e1, e5);
        e6 = e_GetValue(4, e1, e6);
        save->getSubMapInfo(e2)->LayerData(e3, e4, e5) = e6;
        break;
    case 24:
        e2 = e_GetValue(0, e1, e2);
        e3 = e_GetValue(1, e1, e3);
        e4 = e_GetValue(2, e1, e4);
        e5 = e_GetValue(3, e1, e5);
        x50[e6] = save->getSubMapInfo(e2)->LayerData(e3, e4, e5);
        break;
    case 25:    //强行写入内存地址，不要了，自己看着办
        e5 = e_GetValue(0, e1, e5);
        e6 = e_GetValue(1, e1, e6);
        break;
    case 26:    //读内存地址，同上
        e6 = e_GetValue(0, e1, e6);
        break;
    case 27:    //读名字到变量
        e3 = e_GetValue(0, e1, e3);
        char_ptr = (char*)&x50[e4];
        switch (e2)
        {
        case 0: sprintf(char_ptr, "%s", save->getRole(e3)->Name); break;
        case 1: sprintf(char_ptr, "%s", save->getItem(e3)->Name); break;
        case 2: sprintf(char_ptr, "%s", save->getSubMapInfo(e3)->Name); break;
        case 3: sprintf(char_ptr, "%s", save->getMagic(e3)->Name); break;
        }
        break;
    case 28:    //28~31为战斗指令，不要了
        break;
    case 29: break;
    case 30: break;
    case 31: break;
    case 32:    //修改下一条指令
        e3 = e_GetValue(0, e1, e3);
        if (use_script_ == 0)
        {
            *(code_ptr + e3) = x50[e2];
        }
        else
        {
            *code_ptr = e3;
            *code_value = x50[e2];
        }
        break;
    case 33:    //画一个字串
        e3 = e_GetValue(0, e1, e3);
        e4 = e_GetValue(1, e1, e4);
        e5 = e_GetValue(2, e1, e5);
        char_ptr = (char*)&x50[e2];
        //KYS2Event_node_->Infos.emplace_back(DrawNode::Info{ 0, e3, e4, char_ptr });
        break;
    case 34:    //画一个背景框，废弃
        e2 = e_GetValue(0, e1, e2);
        e3 = e_GetValue(1, e1, e3);
        e4 = e_GetValue(2, e1, e4);
        e5 = e_GetValue(3, e1, e5);
        //Engine::getInstance()->fillColor({ 0, 0, 0, 128 }, e2, e3, e4, e5);
        break;
    case 35:    //暂停等待按键
        text_box_->setText("");
        text_box_->setTexture("", 0);
        x50[e1] = text_box_->run();
        KYS2Event_node_->clear();
        switch (x50[e1])
        {
        case SDLK_LEFT: x50[e1] = 154; break;
        case SDLK_RIGHT: x50[e1] = 156; break;
        case SDLK_UP: x50[e1] = 158; break;
        case SDLK_DOWN: x50[e1] = 152; break;
        }
        break;
    case 36:    //画带背景框的字串等待按键，如果按下的是y设置跳转指示为0
        e3 = e_GetValue(0, e1, e3);
        e4 = e_GetValue(1, e1, e4);
        e5 = e_GetValue(2, e1, e5);
        char_ptr = (char*)&x50[e2];
        talk_box_right_->setContent(char_ptr);
        talk_box_right_->setHeadID(-1);
        //talk_box_right_->setHeadStyle(2);
        x50[0x7000] = talk_box_right_->run();
        break;
    case 37:    //延时
        Engine::getInstance()->delay(e2 = e_GetValue(0, e1, e2));
        break;
    case 38:    //随机数
        e2 = e_GetValue(0, e1, e2);
        x50[e3] = rand_.rand_int(e2);
        break;
    case 39:
    case 40:    //菜单
    {
        e2 = e_GetValue(0, e1, e2);
        e5 = e_GetValue(1, e1, e5);
        e6 = e_GetValue(2, e1, e6);
        for (int i = 0; i < e2; i++)
        {
            char_ptr = (char*)&x50[x50[e3 + i]];
            strs.push_back(std::to_string(i) + char_ptr);
        }
        auto menu = std::make_shared<MenuText>();
        menu->setStrings(strs);
        menu->setPosition(e5, e6);
        x50[e4] = menu->run() + 1;
    }
    break;
    case 41:    //画一张图
        e3 = e_GetValue(0, e1, e3);
        e4 = e_GetValue(1, e1, e4);
        e5 = e_GetValue(2, e1, e5);
        switch (e2)
        {
        case 0:
            if (submap_id_ < 0)
            {
                //KYS2Event_node_->Infos.emplace_back(DrawNode::Info{ 1, e3, e4, "mmap", e5 });
            }
            else
            {
                //KYS2Event_node_->Infos.emplace_back(DrawNode::Info{ 1, e3, e4, "smap", e5 });
            }
            break;
        case 1: 
            //KYS2Event_node_->Infos.emplace_back(DrawNode::Info{ 1, e3, e4, "head", e5 }); 
            break;
        }
        break;
    case 42:    //改变主地图坐标
        e2 = e_GetValue(0, e1, e2);
        e3 = e_GetValue(0, e1, e3);
        //MainScene::getInstance()->setManPosition(e2, e3);
        break;
    case 43:    //调用另外事件
        e2 = e_GetValue(0, e1, e2);
        e3 = e_GetValue(1, e1, e3);
        e4 = e_GetValue(2, e1, e4);
        e5 = e_GetValue(3, e1, e5);
        e6 = e_GetValue(4, e1, e6);
        x50[0x7100] = e3;
        x50[0x7101] = e4;
        x50[0x7102] = e5;
        x50[0x7103] = e6;
        callKYS2Event(e2);
        break;
    case 44:    //44~47为战斗指令，不要了
        break;
    case 45: break;
    case 46:
        e2 = e_GetValue(0, e1, e2);
        e3 = e_GetValue(1, e1, e3);
        e4 = e_GetValue(2, e1, e4);
        e5 = e_GetValue(3, e1, e5);
        e6 = e_GetValue(4, e1, e6);
        for (int i1 = e2; i1 < e2 + e4 - 1; i1++)
        {
            for (int i2 = e3; i1 < e3 + e5 - 1; i2++)
            {
                //bfield[4, i1, i2] : = e6;
            }
        }
        break;
    case 47: break;
    case 48:    //自己调试吧，懒得管
        for (int i = e1; i < e1 + e2 - 1; i++)
        {
            fmt1::print("x50[%d]=%d\n", i, x50[i]);
        }
        break;
    case 49: break;
    case 50:    //输入名字，删除
        e2 = e_GetValue(0, e1, e2);
        e3 = e_GetValue(1, e1, e3);
        e4 = e_GetValue(2, e1, e4);
        e5 = e_GetValue(3, e1, e5);
        switch (e2)
        {
            //0: p: = @Rrole[e3].Name[0];
            //1: p: = @Ritem[e3].Name[0];
            //2: p: = @Rmagic[e3].Name[0];
            //3: p: = @Rscence[e3].Name[0];
        }
        str = "請輸入名字：";
        char_ptr1 = (char*)&str[1];
        break;
    case 51: break;
    case 52:    //判断某人是否已掌握某武学等级
        e2 = e_GetValue(0, e1, e2);
        e3 = e_GetValue(1, e1, e3);
        e4 = e_GetValue(2, e1, e4);
        x50[0x7000] = 1;
        if (save->getRole(e2)->getMagicLevelIndex(e3) + 1 >= e4) { x50[0x7000] = 0; }
        break;
    case 53: break;
    case 54: break;
    case 55: break;
    case 56: break;
    case 57: break;
    case 58: break;
    case 59: break;
    case 60: break;
    default: break;
    }
}
