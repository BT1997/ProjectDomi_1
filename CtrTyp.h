#include "pch.h"
#include "CtrTyp.h"

CCtrTyp::CCtrTyp(CController* _pCtr)
	: pCtr(_pCtr)
{
}

CCtrTyp::~CCtrTyp()
{
}


void CCtrTyp::init(void) {
	pCtr->setActPointX((int)((pCtr->getPCO()->getActualVal() - pCtr->getPCO()->getMinVal()) * (pCtr->getMaxPx() - pCtr->getMinPx()) / (pCtr->getPCO()->getMaxVal() - pCtr->getPCO()->getMinVal())) + (pCtr->getOrg().x + pCtr->getMinPx()));
}