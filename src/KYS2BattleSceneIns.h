#pragma once
#include "Object.h"
#include "Scene.h"
#include "Types.h"
#include "KYS2MSButton.h"
#include "KYS2DrawNode.h"

class KYS2BattleSceneIns : public Scene
{
public:
    KYS2BattleSceneIns();
    ~KYS2BattleSceneIns();

public:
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
    virtual void onPressedCancel() override;

    void reset();
    void setDrawNode(int now_tip);

protected:
    std::shared_ptr<KYS2DrawNode> battle_tip;

    std::vector<int> tip_icon_x; 
    std::vector<int> tip_icon_y;
    std::vector<int> tip_icon_id;

    std::vector<int> tip_text_x;
    std::vector<int> tip_text_y;

    std::vector<int> tip_text_w;
    std::vector<int> tip_text_h;

    std::vector<std::string> tip_text;

    std::vector<int> tip_rect_x;
    std::vector<int> tip_rect_y;

    std::vector<int> tip_text_size;

    int tip_rect_id = 0;
    int now_tip = 0;
    int now_frame = 0;
    //还需黑屏么，应该不需要
    int bg_x, bg_y; //战斗地图位置
    int tulv_x, tulv_y; //大师的坐标
    int tulv_tx_x, tulv_tx_y;
    int tulv_hp_x, tulv_hp_y;
    int tulv_mp_x, tulv_mp_y;
    int tulv_qicao_x, tulv_qicao_y;
    int tx_w, tx_h;

    int role_x, role_y;//主角的坐标
    int role_tx_x, role_tx_y;
    int role_hp_x, role_hp_y;
    int role_mp_x, role_mp_y;

    int top_ui_x, top_ui_y;//顶部ui的位置

    int down_ui_x, down_ui_y;//底部ui的位置
    int magic_icon_x, magic_icon_y;//武功图标的位置

};

