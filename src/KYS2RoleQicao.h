#pragma once
#include "Object.h"
#include "Scene.h"
#include "Types.h"
#include "KYS2MSButton.h"
#include "KYS2DrawNode.h"
#include "KYS2Qicao.h"


class KYS2RoleQicao : public  KYS2Qicao
{
public:
    KYS2RoleQicao();
    ~KYS2RoleQicao();

public:

    virtual void setbySF(int sf)override;

    virtual int getQicaoLevel()override;

protected:

};




