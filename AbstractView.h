#include "pch.h"
#include "AbstractView.h"
#include <sstream>   
#include <cmath>     
#include <string>    


CAbstractView::CAbstractView(CAbstractModel* _pM)
	:pModel(_pM)
{
	pModel->addView(this);
}

CAbstractView::~CAbstractView()
{
}


void CAbstractView::varAusgabe(CDC* _pDC, double _val, int _posX, int _posY)
{
	if (!_pDC) return;

	std::ostringstream text;
	text << (std::floor(_val * 100.0 + 0.5) / 100.0) << "    ";

	CString s(text.str().c_str());
	_pDC->TextOut(_posX, _posY, s);
}

