#include "pch.h"
#include "CtrTypCapacitorPilotHor.h"
#include "Controller.h"

CCtrTypCapacitorPilotHor::CCtrTypCapacitorPilotHor(CController* _pCtr)
    : CCtrTyp(_pCtr)
{
    // minPx/maxPx basés sur org.x + minLen/maxLen (comme tes autres types)
    pCtr->setMinPx(pCtr->getOrg().x + pCtr->getMinLen());
    pCtr->setMaxPx(pCtr->getOrg().x + pCtr->getMaxLen());
}

CCtrTypCapacitorPilotHor::~CCtrTypCapacitorPilotHor() {}

void CCtrTypCapacitorPilotHor::calcController(CPoint _pos, CDC* pDC)
{
    // pilot: act.x suit la souris
    pCtr->setActPointX(_pos.x);

    // ?? IMPORTANT (sinon clic impossible) : garder act.y = org.y
    pCtr->setActPointY(pCtr->getOrg().y);

    // clamp min
    if (pCtr->getActX() < pCtr->getMinPx())
        pCtr->setActPointX(pCtr->getMinPx());

    // clamp max : maxPx - 5*xFactor (pilot)
    const int xFactor = (pCtr->getHotWidth() >= 10) ? (pCtr->getHotWidth() / 10) : 1;
    const int maxAllowed = pCtr->getMaxPx() - 5 * xFactor;

    if (pCtr->getActX() > maxAllowed)
        pCtr->setActPointX(maxAllowed);

    // mapping linéaire (pilot)
    double actValue =
        pCtr->getPCO()->getMinVal()
        + ((double)pCtr->getActX() - (double)pCtr->getMinPx())
        * (pCtr->getPCO()->getMaxVal() - pCtr->getPCO()->getMinVal())
        / ((double)pCtr->getMaxPx() - (double)pCtr->getMinPx());

    pCtr->getPCO()->setActualValue(actValue);

    if (pDC) pCtr->getPModel()->calcModel(pDC);
}