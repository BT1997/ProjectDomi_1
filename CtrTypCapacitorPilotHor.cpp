#pragma once
#include "Controller.h"

class CCtrTyp {
protected:
	CController* pCtr;

public:
	CCtrTyp(CController* pCtr);
	~CCtrTyp();

	virtual double calcController(CPoint _pos, CDC* pDC, CController* ctrfs) = 0;
	void init(void);
};


