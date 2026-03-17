#pragma once
#include "Controller.h"
#include "CtrTyp.h"
class CCtrTypVert : public CCtrTyp {
public:
	CCtrTypVert(CController* pCtr);
	~CCtrTypVert();
	double calcController(CPoint _pos, CDC* pDC, CController* ctrfs);
};
