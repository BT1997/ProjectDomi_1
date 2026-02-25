#pragma once
#include "CtrDesign.h"

class CCapacitorPilotDesign : public CCtrDesign
{
public:
    CCapacitorPilotDesign(CController* _pCtr);
    ~CCapacitorPilotDesign();          // PAS override (base non virtual)
    void draw(CDC* _pDC) override;
};