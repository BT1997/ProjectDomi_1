#include "pch.h"
#include "CapacitorPilotDesign.h"
#include "Controller.h"

static inline int imin(int a, int b) { return (a < b) ? a : b; }
static inline int imax(int a, int b) { return (a > b) ? a : b; }

CCapacitorPilotDesign::CCapacitorPilotDesign(CController* _pCtr)
{
    pCtr = _pCtr;
}

CCapacitorPilotDesign::~CCapacitorPilotDesign() {}

void CCapacitorPilotDesign::draw(CDC* dc)
{
    if (!dc || !pCtr) return;

    const CPoint org = pCtr->getOrg();
    const CPoint act = pCtr->getAct();

    const int hotW = pCtr->getHotWidth();
    const int hotH = pCtr->getHotHeight();
    const int minPx = pCtr->getMinPx();
    const int maxPx = pCtr->getMaxPx();

    // équivalent du pilot (xFactor)
    const int xFactor = (hotW >= 10) ? (hotW / 10) : 1;
    const int bias = 6 * xFactor;

    const int yUpperTop = org.y - hotH / 2;
    const int yUpperBottom = org.y - hotH / 6;
    const int yLowerTop = org.y + hotH / 6;
    const int yLowerBottom = org.y + hotH / 2;

    CPen pen(PS_SOLID, 1, RGB(0, 0, 0));
    CPen* oldPen = dc->SelectObject(&pen);

    CBrush black(RGB(0, 0, 0));
    CBrush* oldBrush = dc->SelectObject(&black);

    // plaques noires (droite + miroir)
    dc->Rectangle(org.x - bias, yUpperTop, act.x, yUpperBottom);
    dc->Rectangle(2 * org.x - act.x - hotW / 2, yUpperTop, org.x - bias, yUpperBottom);

    dc->Rectangle(org.x - bias, yLowerTop, act.x, yLowerBottom);
    dc->Rectangle(2 * org.x - act.x - hotW / 2, yLowerTop, org.x - bias, yLowerBottom);

    dc->SetBkMode(TRANSPARENT);
    dc->TextOut(org.x, yUpperBottom+20, CString(_T("C")));

    // poignée rouge
    CBrush red(RGB(255, 0, 0));
    dc->SelectObject(&red);
    dc->Rectangle(act.x - hotW / 2, org.y - hotH / 2, act.x + hotW / 2, org.y - hotH / 6);
    dc->Rectangle(act.x - hotW / 2, org.y + hotH / 6, act.x + hotW / 2, org.y + hotH / 2);

    // nettoyage blanc à droite + miroir (comme pilot)
    CBrush white(RGB(255, 255, 255));
    dc->SelectObject(&white);

    const int rightEdge = imin(act.x + hotW / 2 - 1, maxPx);
    const int mirroredRightEdge = imax((2 * org.x) - (act.x + hotW / 2 - 1), (2 * org.x) - maxPx);
    const int leftBound = (2 * org.x) - maxPx;

    dc->Rectangle(rightEdge, yUpperTop, maxPx, yUpperBottom);
    dc->Rectangle(mirroredRightEdge, yUpperTop, leftBound, yUpperBottom);

    dc->Rectangle(rightEdge, yLowerTop, maxPx, yLowerBottom);
    dc->Rectangle(mirroredRightEdge, yLowerTop, leftBound, yLowerBottom);

    // restore (propre)
    dc->SelectObject(oldBrush);
    dc->SelectObject(oldPen);
}