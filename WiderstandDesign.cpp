#include "pch.h"
#include "WiderstandDesign.h"

CWiderstandDesign::CWiderstandDesign(CController* _pCtr)
	: CCtrDesign()
{
	pCtr = _pCtr;
}

CWiderstandDesign::~CWiderstandDesign()
{}

void CWiderstandDesign::draw(CDC* dc)
{
    if (!dc || !pCtr) return;

    const CPoint org = pCtr->getOrg();
    const CPoint act = pCtr->getAct();

    // On détecte si on est en mode vertical (résistance sur branche droite)
    const bool isVertical = (abs(act.y - org.y) > abs(act.x - org.x));

    CPen penBlack(PS_SOLID, 1, RGB(0, 0, 0));
    dc->SelectObject(&penBlack);
    dc->SetBkMode(TRANSPARENT);

    if (!isVertical)
    {
        // ---- mode horizontal (garde ton comportement existant si tu en as besoin ailleurs) ----
        CBrush white(RGB(255, 255, 255));
        dc->SelectObject(&white);

        int x1 = org.x, x2 = act.x;
        if (x2 < x1) { int t = x1; x1 = x2; x2 = t; }

        const int bodyH = 20;
        dc->Rectangle(x1, org.y - bodyH / 2, x2, org.y + bodyH / 2);

        // curseur rouge
        CBrush red(RGB(255, 0, 0));
        dc->SelectObject(&red);
        dc->Rectangle(act.x - 5, org.y - bodyH / 2, act.x + 5, org.y + bodyH / 2);
        return;
    }

    // ---- mode vertical (style "exemple") ----
    const int bodyW = 30;
    const int bodyH = 70;

    const int xC = org.x;
    const int yBottom = org.y;
    const int yTop = org.y - bodyH;

    // corps blanc fixe
    CBrush white(RGB(255, 255, 255));
    dc->SelectObject(&white);
    dc->Rectangle(xC - bodyW / 2, yTop, xC + bodyW / 2, yBottom);

    // curseur rouge (bande) centré sur act.y, X fixé sur le fil
    int bandH = pCtr->getHotHeight();           // = 10 si tu as mis setHeigth(10)
    int bandY = act.y;

    // clamp pour rester dans le corps
    if (bandY < yTop + bandH / 2)      bandY = yTop + bandH / 2;
    if (bandY > yBottom - bandH / 2)   bandY = yBottom - bandH / 2;

    CBrush red(RGB(255, 0, 0));
    dc->SelectObject(&red);
    dc->Rectangle(xC - bodyW / 2, bandY - bandH / 2, xC + bodyW / 2, bandY + bandH / 2);
}