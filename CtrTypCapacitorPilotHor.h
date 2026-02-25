#pragma once
#include "CtrTyp.h"

class CCtrTypCapacitorPilotHor : public CCtrTyp
{
public:
    CCtrTypCapacitorPilotHor(CController* _pCtr);
    ~CCtrTypCapacitorPilotHor();      // PAS override (base non virtual)
    void calcController(CPoint _pos, CDC* pDC) override;
};