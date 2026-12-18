#pragma once
#include "Scene.h"
#include "Save.h"
#include "KYS2Event.h"
#include "KYS2SSButton.h"

class KYS2SubScene : public Scene
{
private:
    KYS2SubScene();
public:
    KYS2SubScene(int id);
    virtual ~KYS2SubScene();

    int view_x_ = 0, view_y_ = 0;

    int submap_id_;   //场景号

    KYS2_SubMapInfo* submap_info_;

    int force_begin_event_ = -1;
    int scene_begin_event_ = -1;
    int button_num = 0;
    int has_ui;

private:
    std::vector<std::shared_ptr<KYS2SSButton> > button_arr;

public:
    KYS2_SubMapInfo* getMapInfo() { return submap_info_; }

    void setID(int id);

    //注意视角和主角的位置可能不一样
    void setViewPosition(int x, int y) { view_x_ = x; view_y_ = y; }
    void setManViewPosition(int x, int y) { setManPosition(x, y); setViewPosition(x, y); }

    virtual void draw() override;
    virtual void dealEvent(BP_Event& e) override;
    virtual void backRun() override;
    virtual void onEntrance() override;
    virtual void onExit() override;
    virtual void onPressedCancel() override;
    //virtual void onExit() override;

    //void ExitKYS2SubSceneTMP(KYS2SubScene* sub_tmp);
    void forceExit();
    void forceJumpKYS2SubScene(int submap_id);

    void setForceBeginEvent(int e) { force_begin_event_ = e; }
    void setNormalBeginEvent(int e) { scene_begin_event_ = e; }

    void setChildVisible(int i, int v) { getChild(i)->setVisible(v); }
    void setAChildEvent(int i, int e);

    void setAChildText(int i, std::string text);

    bool checkEvent(int x, int y, int tw /*= None*/, int item_id /*= -1*/);

    bool isExit(int x, int y);

    void lightScene();
    void darkScene();


};