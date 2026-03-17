#include "pch.h"
#include "SquareDesign.h"

CSquareDesign::CSquareDesign(CController* _pCtr)
	: CCtrDesign()
{
	pCtr = _pCtr;
}

CSquareDesign::~CSquareDesign()
{
}

void CSquareDesign::draw(CDC* _pDC) {
	CPen pen(1, 7, pCtr->getLineCol());
	_pDC->SelectObject(&pen);
	CPoint act = pCtr->getAct();
	int hotWidth = pCtr->getHotWidth();
	int hotHeight = pCtr->getHotHeight();
	_pDC->Rectangle(act.x - hotWidth / 2, act.y - hotHeight / 2, act.x + hotWidth / 2, act.y + hotHeight / 2);

}