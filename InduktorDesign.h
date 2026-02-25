#pragma once
#include "CtrDesign.h"
class CInduktorDesign : public CCtrDesign {
public:
	CInduktorDesign(CController* _pCtr);
	~CInduktorDesign();
	void draw(CDC* _pDC);
};

