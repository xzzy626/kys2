#pragma once
#include "Object.h"
#include "Scene.h"
#include "Types.h"
#include "KYS2MSButton.h"

class KYS2MainScene : public Scene
{
public:
    KYS2MainScene();
    ~KYS2MainScene();

public:
    static std::shared_ptr<KYS2MainScene> getInstance()
    {
        static std::shared_ptr<KYS2MainScene> ms = std::make_shared<KYS2MainScene>();
        return ms;
    }

    MapSquareInt entrance_layer_;
    bool data_readed_ = false;

    int force_submap_ = -1;
    int force_event_ = -1;
    int begin_event = -1;

    //todo: 休息未完成
    virtual void draw() override;
    virtual void backRun() override;
    virtual void dealEvent(BP_Event& e) override;
    virtual void onEntrance() override;
    virtual void onExit() override;
    virtual void onPressedCancel() override;

    void setEntrance();

    bool checkEntrance(int x, int y, bool only_check = false);    //主地图主要是检测入口

    void forceEnterSubScene(int submap_id, int event = -1);    //在下一个事件循环会强制进入某场景，用于开始和读取存档

    void lightScene();
    void darkScene();

    void setStartEvent(int i);

private:
    std::vector<std::shared_ptr<KYS2MSButton>> MSButton_arr;
};
