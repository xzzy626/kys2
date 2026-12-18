#include "KYS2BattleScene.h"

#include <Timer.h>
#include <ctime>

#include "Console.h"
#include "GameUtil.h"
#include "Random.h"
#include "Save.h"
#include "SubScene.h"
#include "TextureManager.h"
#include "UI.h"
#include "UISave.h"
#include "filefunc.h"
#include "Engine.h"
//#include "KYS2MSButton.h"
#include "game_data.h"
#include "KYS2SubScene.h"
#include "KYS2Event.h"
#include "KYS2DrawNode.h"

KYS2BattleScene::KYS2BattleScene()
{
    full_window_ = 1;

    bg_y = 160;

    tulv_x = 136;
    tulv_y = 145;

    role_x = 349;
    role_y = 225;

    //top_ui_x ,top_ui_y

    //down_ui_x,down_ui_y

    d_sm = 250;
    d_sm0 = d_sm;

    d_nl = 50;
    d_nl0 = d_nl;


    d_sf = 15;
    d_shanghai3 = 35;
    d_qicao_start_pos_x = 119;
    d_qicao_start_pos_y = 89;

    d_qicao_w = 163;
    d_qicao_h = 5;


    role_qicao_start_pos_x = 54;
    role_qicao_start_pos_y = 466;

    role_qicao_w = 259;
    role_qicao_h = 11;

    clearChilds();

    hp_line = TextureManager::getInstance()->getTexture("battlescene",
        4);
    mp_line = TextureManager::getInstance()->getTexture("battlescene",
        5);

    hp_line->load();
    mp_line->load();

    //暂时将quan_set作为第一个child
    quan_set = std::make_shared<KYS2MagicSet>(0);
    addChild(quan_set);

    zhang_set = std::make_shared<KYS2MagicSet>(1);
    zhi_set = std::make_shared<KYS2MagicSet>(2);
    jian_set = std::make_shared<KYS2MagicSet>(3);
    nei_set = std::make_shared<KYS2MagicSet>(4);

    item_set = std::make_shared<KYS2ItemSet>();


    //int quan_start_x,quan_start_y, select_step_w
    for (int i = 0; i < 5; i++)
    {
        auto button = std::make_shared<KYS2MagicSelectButton>();
        button->setPosition(quan_start_x+i* select_step_w, 
            quan_start_y);

        button->setSize(quan_w,quan_h);
        button->setid(11+2*i,12+2*i);

        magic_select_button_arr.push_back(button);
        addChild(button);
    }

    //将药品按钮加入
    auto button = std::make_shared<KYS2MagicSelectButton>();
    button->setPosition(252,381);

    button->setSize(35,35);
    button->setid(24,25);
    magic_select_button_arr.push_back(button);
    addChild(button);


    attack_button=std::make_shared<KYS2AttackButton>();
    attack_button->setPosition(316,429);
    attack_button->setSize(35,35);
    attack_button->setid(22);
    attack_button->setNeedQicao(2);
    addChild(attack_button);

    exit_button = std::make_shared<KYS2ExitButton>();
    exit_button->setPosition(15,409);
    exit_button->setSize(35, 35);
    exit_button->setid(26);
    exit_button->setNeedQicao(2);
    exit_button->setcanExit(can_exit);
    addChild(exit_button);

    prop_button = std::make_shared<KYS2Button>(68,344,0,0,35,
        35,"battlescene",28,29,30);
    addChild(prop_button);

    ui_prop = std::make_shared<KYS2UIRoleProp>();
    ui_prop->setVisible(false);
    addChild(ui_prop);


//=======================================
    di_qicao = std::make_shared<KYS2Qicao>();
    di_qicao->setQicaoPos(d_qicao_start_pos_x, d_qicao_start_pos_y);
    di_qicao->setQicaoSize(d_qicao_w, d_qicao_h);
    di_qicao->setbySF(d_sf);
    addChild(di_qicao);

    auto role = Save::getInstance()->getKYS2Role(0);
    role_qicao = std::make_shared<KYS2RoleQicao>();
    role_qicao->setQicaoPos(role_qicao_start_pos_x, role_qicao_start_pos_y);
    role_qicao->setQicaoSize(role_qicao_w, role_qicao_h);
    role_qicao->setbySF(role->S_F);
    role_qicao->setQicaoColor({ 128,0,128,255 });
    addChild(role_qicao);

    enemy = std::make_shared<KYS2Enemy>(this);
    enemy->setPosition(tulv_x, tulv_y);
    enemy->setid(1);
    //x1,y1,x2,y2,x3,y3,x4,y4
    enemy->setEachCond(0, 8, 8, 17, 0, 0, 25, 5);
    enemy->setshFrame(7, 10);
    addChild(enemy);


    battle_role = std::make_shared<KYS2Enemy>(this);
    battle_role->setPosition(role_x, role_y);
    battle_role->setid(0);
    battle_role->setType(1);
    //x1,y1,x2,y2,x3,y3,x4,y4
    battle_role->setEachCond(0, 8, 8, 9, 17, 13, 30, 7);
    battle_role->setshFrame(3, 7);
    addChild(battle_role);

    role_effect = std::make_shared<KYS2Effect>(this);
    role_effect->setPosition(341,256);
    role_effect->setType(1);
    role_effect->setEffectRunState(0);
    role_effect->setTotalFrame(13);
    role_effect->setshFrame(2, 7);
    role_effect->setNowFrame(0);
    addChild(role_effect);


    magic_select_button_arr[0]->setButtonState(1);
//=======================================

    after_battle = std::make_shared<KYS2AfterBattle>();

}

KYS2BattleScene::~KYS2BattleScene()
{
}


void KYS2BattleScene::draw()
{

    BP_Rect src_rect, dst_rect;
    auto role = Save::getInstance()->getKYS2Role(0);
        
    //画战斗地图位置
    Engine::getInstance()->fillColor({ 0,0,0,255 }, 0, 0, 600, 480);

    TextureManager::getInstance()->renderTexture("battlescene",
        0, bg_x, bg_y);

    //画老虎
    //TextureManager::getInstance()->renderTexture("battlescene",
        //1, tulv_x, tulv_y);

    //画主角
    //TextureManager::getInstance()->renderTexture("battlescene",
        //2, role_x, role_y);

    //画顶部ui
    TextureManager::getInstance()->renderTexture("battlescene",
        3, top_ui_x, top_ui_y);

    //画两人头像
    TextureManager::getInstance()->renderTexture("event",
        33, { tulv_tx_x, tulv_tx_y ,tx_w,tx_h });

    TextureManager::getInstance()->renderTexture("head",
        0, { role_tx_x, role_tx_y ,tx_w,tx_h });

    //画两人血条蓝条


    //TextureManager::getInstance()->renderTexture("battlescene",
       //4, tulv_hp_x, tulv_hp_y);

    //TextureManager::getInstance()->renderTexture("battlescene",
       //5, tulv_mp_x, tulv_mp_y);

    
    {
        //TextureManager::getInstance()->renderTexture("battlescene",
            //5, role_mp_x, role_mp_y);

        int total_w = 173;
        int total_h = 16;
        int tmp_w;

        tmp_w = d_sm0 * total_w / d_sm;
        src_rect = { 0,0,tmp_w,total_h };
        dst_rect = { tulv_hp_x,
            tulv_hp_y,tmp_w,total_h };

        Engine::getInstance()->setColor(hp_line->tex[0], { 255,255,255,255 });
        Engine::getInstance()->renderCopy(hp_line->tex[0],
            &src_rect, &dst_rect);


        tmp_w = d_nl0 * total_w / d_nl;
        src_rect = { 0,0,tmp_w,total_h };
        dst_rect = { tulv_mp_x,
            tulv_mp_y,tmp_w,total_h };

        Engine::getInstance()->setColor(mp_line->tex[0], { 255,255,255,255 });
        Engine::getInstance()->renderCopy(mp_line->tex[0],
            &src_rect, &dst_rect);
    }
    
    
    {
        //TextureManager::getInstance()->renderTexture("battlescene",
            //5, role_mp_x, role_mp_y);

        int total_w = 173;
        int total_h = 16;
        int tmp_w;

        tmp_w = role->S_M0 * total_w / role->S_M;
        src_rect = { total_w-tmp_w,0,tmp_w,total_h};
        dst_rect = { role_hp_x+ total_w - tmp_w, 
            role_hp_y,tmp_w,total_h};

        Engine::getInstance()->setColor(hp_line->tex[0], { 255,255,255,255 });
        Engine::getInstance()->renderCopy(hp_line->tex[0],
            &src_rect, &dst_rect);


        tmp_w = role->N_L0 * total_w / role->N_L;
        src_rect = { total_w - tmp_w,0,tmp_w,total_h };
        dst_rect = { role_mp_x + total_w - tmp_w,
            role_mp_y,tmp_w,total_h };

        Engine::getInstance()->setColor(mp_line->tex[0], { 255,255,255,255 });
        Engine::getInstance()->renderCopy(mp_line->tex[0],
            &src_rect, &dst_rect);
    }
    

    //画秃驴气槽
    TextureManager::getInstance()->renderTexture("battlescene",
        6, tulv_qicao_x, tulv_qicao_y);

    //画底层ui
    TextureManager::getInstance()->renderTexture("battlescene",
        7, down_ui_x, down_ui_y);

    //TextureManager::getInstance()->renderTexture("battlescene",
        //8, magic_icon_x, magic_icon_y);


}


void KYS2BattleScene::dealEvent(BP_Event& e)
{
    //需要检测是否失败
    auto role = Save::getInstance()->getKYS2Role(0);
    if (role->S_M0 <= 0)//role 失败
    {
        role->S_M0 = 1;
        
        {
            setBattleState(2); //战斗失败
            di_qicao->setQicaoState(0);
            role_qicao->setQicaoState(0);

            enemy->setEnemyState(0);
            enemy->setEnemyRunState(0);
            enemy->setNowFrame(0);

            battle_role->setEnemyState(3);
            battle_role ->setNowFrame(0);

            //drawAndPresent(300);
            //绘制二十帧再说

            after_battle->setPosition(120, 140);
            after_battle->setType(1);
            after_battle->run();

            setExit(true);
        }
        
        return;
        //role本身的状态调整，暂未实现。
    }
    else if(d_sm0<=0)
    {
        setBattleState(3); //战斗胜利
        di_qicao->setQicaoState(0);
        role_qicao->setQicaoState(0);

        enemy->setEnemyState(3);
        //enemy->setEnemyRunState(0);
        enemy->setNowFrame(0);

        battle_role->setEnemyState(0);
        battle_role->setEnemyRunState(0);
        battle_role->setNowFrame(0);

        //drawAndPresent(300);

        after_battle->setPosition(120, 140);
        after_battle->setType(0);
        after_battle->run();

        setExit(true);

        return;
    }

    //更新by qicao
    updateByQicao();

    if (e.type == BP_MOUSEBUTTONUP)
    {
        if (active_child_ >= 1 && active_child_ <= 6)
        {
            if (getChild(active_child_)->state_ == NodePress)
            {
                processSwitch(active_child_,bs_active_child);
            }
        }
        else if (active_child_ == 7 )
        {
            //点击攻击按钮的效果
            if (attack_button->getResult()>-1)
            {
                battle_role->setEnemyState(1);
                battle_role->setNowFrame(0);
            }
        }
        //逃跑按钮
        else if (active_child_ == 8)
        {
            if (exit_button->getResult() > -1)
            {
                //暂时不设计。
            }
        }

        //状态按钮
        else if (active_child_ == 9)
        {
            if (getChild(active_child_)->state_ == NodePress)
            {
                ui_prop->setVisible(true);
            }
        }

        //处理按到武功或者药品的情况
        {
            int tmp_result = childs_[0]->getResult();
            if (tmp_result > -1)
            {
                processMagicORItem(bs_active_child,tmp_result);
            }
        }
    }
}


void KYS2BattleScene::processMagicORItem(int bs_child, int select)
{
    if (bs_child < 5)
    {
        processMagic(bs_child, select);
    }
    else
    {
        processItem(select);
    }
}

void KYS2BattleScene::processMagic(int type, int select)
{
    //需要处理effect_layer
    //需要处理body_layer
    //需要处理text_layer
    if (type == 0 && select == 0)
    {
        role_effect->setid(6*type+select);
        role_effect->setEffectRunState(1);

        //气槽暂停
        role_qicao->setQicaoState(0);

        //role_body设置
        battle_role->setEnemyState(2);
        battle_role->setNowFrame(0);

    }

    //role_qicao->reset();
}

void KYS2BattleScene::processItem(int select)
{
    role_qicao->reset();
    //待完善
}

void KYS2BattleScene::processSwitch(int a_child, int bs_child)
{
    if (a_child-1 == bs_child)
        return;

    magic_select_button_arr[bs_child]->setButtonState(0);
    magic_select_button_arr[a_child - 1]->setButtonState(1);

    if (a_child == 1)
    {
        bs_active_child = 0;
        childs_[0] = quan_set;
    }
    else if (a_child == 2)
    {
        bs_active_child = 1;
        childs_[0] = zhang_set;
    }
    else if (a_child == 3)
    {
        bs_active_child = 2;
        childs_[0] = zhi_set;
    }
    else if (a_child == 4)
    {
        bs_active_child = 3;
        childs_[0] = jian_set;
    }
    else if (a_child == 5)
    {
        bs_active_child = 4;
        childs_[0] = nei_set;
    }
    else if (a_child == 6)
    {
        bs_active_child = 5;
        childs_[0] = item_set;
    }
}

void KYS2BattleScene::updateByQicao()
{
    int qicao_level=role_qicao->getQicaoLevel();

    quan_set->UpdatebyQicao(qicao_level);
    zhang_set->UpdatebyQicao(qicao_level);
    zhi_set->UpdatebyQicao(qicao_level);
    jian_set->UpdatebyQicao(qicao_level);
    nei_set->UpdatebyQicao(qicao_level);

    item_set->UpdatebyQicao(qicao_level);

    attack_button->setbyQicao(qicao_level);
    exit_button->setbyQicao(qicao_level);
}

int KYS2BattleScene::get_role_magic_shanhai(int id)
{
    return 1200;
}

int KYS2BattleScene::get_role_attack_shanhai()
{
    auto role = Save::getInstance()->getKYS2Role(0);
    int total_ld = (role->L_D0 + role->BQL_D);

    int extra_add = 0;
    switch (bs_active_child)
    {
    case 1:
    case 2:
    case 4:
    case 0:
        extra_add = role->Q_Z;
        break;
    case 3:
        extra_add = role->Y_J;
        break;
    }

    int shanghai;
    shanghai = (total_ld + extra_add) * 5;
    return shanghai;
}


void KYS2BattleScene::onEntrance()
{
    lightScene();
}

void KYS2BattleScene::onExit()
{
}

void KYS2BattleScene::dec_dsm(int sh) 
{ d_sm0 -= sh; if (d_sm0 < 0) d_sm0 = 0; }
void KYS2BattleScene::dec_dnl(int sh) 
{ d_nl0 -= sh; if (d_nl0 < 0) d_nl0 = 0; }
