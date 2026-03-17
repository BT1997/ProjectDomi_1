#pragma once
#include "CtrDesign.h"
class CSchaltfrequenzDesign : public CCtrDesign {
public:
	CSchaltfrequenzDesign(CController* _pCtr);
	~CSchaltfrequenzDesign();
	void draw(CDC* _pDC);
};
