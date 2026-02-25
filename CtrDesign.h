#pragma once
#include "Controller.h"
class CCtrDesign {
protected:
	CController* pCtr;
public:
	CCtrDesign();
	~CCtrDesign();
	virtual void draw(CDC* _pDC) = 0;
};

