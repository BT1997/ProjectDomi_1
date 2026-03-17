#pragma once
#include "CtrTyp.h"

class CCtrTypCapacitorPilotHor : public CCtrTyp
{
public:
    CCtrTypCapacitorPilotHor(CController* _pCtr);
    ~CCtrTypCapacitorPilotHor();
    double calcController(CPoint _pos, CDC* pDC, CController* ctrfs) override;
};