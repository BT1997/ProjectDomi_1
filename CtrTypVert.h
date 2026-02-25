#pragma once
#include "Controller.h"
#include "CtrTyp.h"
class CCtrTypVert : public CCtrTyp {
public:
	CCtrTypVert(CController* pCtr);
	~CCtrTypVert();
	void calcController(CPoint _pos, CDC* pDC);
};