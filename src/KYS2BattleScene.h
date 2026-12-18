#pragma once
#include "Object.h"
#include "Scene.h"
#include "Types.h"
#include "KYS2MSButton.h"
#include "KYS2DrawNode.h"
#include "KYS2BattleSceneIns.h"
#include "KYS2Qicao.h"
#include "KYS2RoleQicao.h"
#include "KYS2Enemy.h"
#include "KYS2AfterBattle.h"

#include "KYS2MagicSet.h"
#include "KYS2MagicSelectButton.h"

#include "KYS2ItemSet.h"
#include "KYS2AttackButton.h"
#include "KYS2ExitButton.h"
#include "KYS2UIRoleProp.h"

#include "KYS2Button.h"
#include "KYS2Effect.h"

class KYS2BattleScene : public KYS2BattleSceneIns
{
public:
    KYS2BattleScene();
    ~KYS2BattleScene();

public:
    enum BATTLE_STATE
    {
        NORMAL,
        ROLE_WIN,
        ENEMY_WIN
    };
    /*
    static std::shared_ptr<KYS2BattleSceneIns> getInstance()
    {
        static std::shared_ptr<KYS2BattleSceneIns> ms = std::make_shared<KYS2BattleSceneIns>();
        return ms;
    }
    */

    //todo: 休息未完成
    virtual void draw() override;
    virtual void dealEvent(BP_Event& e) override;
    virtual void onEntrance() override;
    virtual void onExit() override;

    void setBattleState(int s) {
        s_ =
            static_cast<BATTLE_STATE>(s);
    }

    void updateByQicao();
    void processSwitch(int a_child,int bs_child);

    void processMagicORItem(int bs_child, int select);

    void processMagic(int type, int select);

    void processItem(int select);

public:
    int get_shanhai() { return d_shanghai3;/*最好多考虑护体*/ };

    int get_role_attack_shanhai();
    int get_role_magic_shanhai(int id);


    std::shared_ptr<KYS2AfterBattle> after_battle;
    std::shared_ptr <KYS2Qicao> di_qicao;
    std::shared_ptr <KYS2RoleQicao> role_qicao;
    std::shared_ptr <class KYS2Enemy> enemy;
    std::shared_ptr <class KYS2Enemy> battle_role;

    std::shared_ptr <class KYS2Effect> role_effect;

    //五种类型的武功
    std::shared_ptr <KYS2MagicSet> quan_set;
    std::shared_ptr <KYS2MagicSet> zhang_set;
    std::shared_ptr <KYS2MagicSet> zhi_set;
    std::shared_ptr <KYS2MagicSet> jian_set;
    std::shared_ptr <KYS2MagicSet> nei_set;

    std::shared_ptr <KYS2ItemSet> item_set;

    //默认激活拳按钮
    
    std::vector<std::shared_ptr<KYS2MagicSelectButton>> magic_select_button_arr;

    std::shared_ptr <KYS2AttackButton> attack_button;
    std::shared_ptr <KYS2ExitButton> exit_button;
    std::shared_ptr <KYS2Button> prop_button;

    std::shared_ptr <KYS2UIRoleProp> ui_prop;

    Texture* hp_line, *mp_line;

protected:
    int quan_start_x = 117;
    int quan_start_y = 386;
    int select_step_w = 26;
    int quan_w = 25;
    int quan_h = 33;

    int can_exit = 0;

public:
    void dec_dsm(int sh);
    void dec_dnl(int sh);


protected:
    int bs_active_child = 0;

    BATTLE_STATE s_ = NORMAL;

    int d_sm = 250;
    int d_sm0 = 250;

    int d_nl;
    int d_nl0;
    
    int d_sf = 15;
    int d_shanghai3 = 35;
    int d_qicao_start_pos_x = 121;
    int d_qicao_start_pos_y = 85;

    int d_qicao_w = 163;
    int d_qicao_h = 5;


    int r_qicao_start_pos_x = 121;
    int r_qicao_start_pos_y = 85;

    int r_qicao_w = 163;
    int r_qicao_h = 5;
    
    int role_qicao_start_pos_x = 54;
    int role_qicao_start_pos_y = 466;

    int role_qicao_w = 259;
    int role_qicao_h = 11;
};


