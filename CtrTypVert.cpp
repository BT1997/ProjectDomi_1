#pragma once
#include "Controller.h"
#include "CtrTyp.h"
class CCtrTypHor : public CCtrTyp {
public:
	CCtrTypHor(CController* pCtr );
	~CCtrTypHor();
	double calcController(CPoint _pos, CDC* pDC, CController* ctrfs);
};
