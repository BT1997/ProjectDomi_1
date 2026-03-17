#pragma once
#pragma once
// hier entstünde ein Zirkularverweis; daher MUSS dieser durch die Angabe "class CAbstractView;" unterbrochen werden.
// Damit bring mant zum Ausdruck, dass CAbstractView eine Klasse ist
// #include "AbstractView.h"
class CAbstractView;
class CController;
class CModell;
#include "Daten.h"
#include "vector"

class CAbstractModel {
protected:
	vector <CAbstractView*> viewListe;
	vector <CController*> controllerListe;
public:
	CAbstractModel();
	virtual ~CAbstractModel();
	void addView(CAbstractView* _pV);
	void notifyViews(CDC* pDC);
	void notifyCtr(CDC* pDC);
	virtual void calcModel(CDC* pDC);
	void addCtr(CController* _pM);
	void removeCtr(CController* _pC);

	bool controllerCheck(CPoint _pos);
	CController* getCtrPtr(CPoint _pos);

	virtual CDaten* getDaten(void) = 0;
};

