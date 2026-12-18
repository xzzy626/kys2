#pragma once
#include "Object.h"
#include "Scene.h"
#include "Types.h"
#include "KYS2MSButton.h"
#include "KYS2DrawNode.h"
#include "KYS2MagicButton.h"


class KYS2ItemButton : public KYS2MagicButton
{
public:
    KYS2ItemButton();
    ~KYS2ItemButton();

public:

    //todo: ÐÝÏ¢Î´Íê³É
    virtual void draw() override;
    virtual void dealEvent(BP_Event& e) override;
    virtual void onEntrance() override;
    virtual void onExit() override;

    virtual void setbyQicao(int qicao);

    void setOffset(int i) { offset = i; }
    int getOffset() { return offset; }

protected:
    int offset;



};





