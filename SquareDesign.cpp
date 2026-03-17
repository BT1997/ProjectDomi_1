#include "pch.h"
#include "SchaltfrequenzDesign.h"

CSchaltfrequenzDesign::CSchaltfrequenzDesign(CController* _pCtr)
    : CCtrDesign()
{
    pCtr = _pCtr;
    //pCtr->setOffsetY(0);
}

CSchaltfrequenzDesign::~CSchaltfrequenzDesign()
{
}

void CSchaltfrequenzDesign::draw(CDC* dc)
{

    if (!dc || !pCtr) return;

    const CPoint org = pCtr->getOrg();
    const CPoint act = pCtr->getAct();

    //const bool isVertical = (abs(act.y - org.y) > abs(act.x - org.x));

   // CPen penBleu(PS_SOLID, 2, RGB(0, 0, 255));
   // dc->SelectObject(&penBleu);
    dc->SetBkMode(TRANSPARENT);


    const int bodyW = 10; // Feste Körperbreite
    //const int xC = org.x;


    //dc->MoveTo(60, act.y);
    //dc->LineTo(560, act.y);

    CPen penRed(PS_SOLID, 2, (RGB(255, 0, 0)));
    dc->SelectObject(&penRed);

    CBrush red(RGB(255, 0, 0));
    dc->SelectObject(&red);
    //dc->Rectangle(xC - bodyW / 2, act.y - bodyW / 2, xC + bodyW / 2, act.y + bodyW / 2);
    dc->Rectangle(act.x - bodyW / 2, act.y - bodyW / 2, act.x + bodyW / 2, act.y + bodyW / 2);



    
}