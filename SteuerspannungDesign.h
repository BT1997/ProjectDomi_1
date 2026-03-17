#pragma once
#include "CtrDesign.h"
class CSquareDesign : public CCtrDesign {
public:
	CSquareDesign(CController* _pCtr);
	~CSquareDesign();
	void draw(CDC* pDC);
};


