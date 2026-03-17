#pragma once
#include "AbstractModel.h"
class CAbstractView {
protected:
	CAbstractModel* pModel;
public:
	CAbstractView(CAbstractModel* _pM);
	virtual ~CAbstractView();
	virtual void update(CDC* pDC) =0;
	void varAusgabe(CDC* _pDC, double _val, int _posX, int _posY);
};


