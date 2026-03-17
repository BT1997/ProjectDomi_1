#pragma once
#include "CtrDesign.h"
class CLast_WiderstandDesign : public CCtrDesign {
public:
	CLast_WiderstandDesign(CController* _pCtr);
	~CLast_WiderstandDesign();
	void draw(CDC* _pDC);
};


