#pragma once
#include "Controller.h"

class CCtrTyp {
protected:
	CController* pCtr;	// Zeigerattribut auf den zugehörigen Controller,
						// der diesen Algorithmus nutzt
public:
	CCtrTyp(CController* pCtr);
	~CCtrTyp();
	// rein virtuelle Berechnungmethode
	virtual void calcController(CPoint _pos, CDC* pDC) = 0;
	void init(void);
};

