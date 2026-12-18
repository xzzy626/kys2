#pragma once
#include "KYS2TalkMenu.h"
#include "strfunc.h"

class KYS2TalkMenuTip:public KYS2TalkMenu
{
public:
	KYS2TalkMenuTip();
	virtual ~KYS2TalkMenuTip(){}

	virtual void draw()override;
	void setTip(std::string c,std::string c1);
private:
	std::vector<std::string> tip_lines_;

};