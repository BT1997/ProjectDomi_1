#include "pch.h"
#include "CtrTypHor.h"

CCtrTypHor::CCtrTypHor(CController* _pCtr)
: CCtrTyp(_pCtr)
{	// horizontaler Controller mit Bewegungsrichtung nach RECHTS
	pCtr->setMinPx(pCtr->getOrg().x + pCtr->getMinLen());
	pCtr->setMaxPx(pCtr->getOrg().x + pCtr->getMaxLen());
}

CCtrTypHor::~CCtrTypHor()
{}

void CCtrTypHor::calcController(CPoint _pos, CDC* pDC) {
		pCtr->setActPointX(_pos.x);
		if (pCtr->getActX() < pCtr->getMinPx())
			pCtr->setActPointX(pCtr->getMinPx());
		if (pCtr->getActX() > pCtr->getMaxPx())
			pCtr->setActPointX(pCtr->getMaxPx());
		double actValue = pCtr->getPCO()->getMinVal() + ((double)(pCtr->getActX() - pCtr->getMinPx())) * (pCtr->getPCO()->getMaxVal() - pCtr->getPCO()->getMinVal()) / ((double)(pCtr->getMaxPx() - pCtr->getMinPx()));
		// Setzen des "beeinflussten" Wertes im zugehörigen ControllableObject
		pCtr->getPCO()->setActualValue(actValue);
		// Model neu berechnen
		pCtr->getPModel()->calcModel(pDC);
}
