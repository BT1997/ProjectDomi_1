#pragma once
// hier entstünde ein Zirkularverweis; daher MUSS dieser durch die Angabe "class CAbstractView;" unterbrochen werden.
// Damit bring mant zum Ausdruck, dass CAbstractView eine Klasse ist
// #include "AbstractView.h"
class CAbstractView;
class CController;
#include "Data.h"
#include "vector"

class CAbstractModel {
protected:
	vector <CAbstractView *> viewListe;
	vector <CController *> controllerListe;
public:
	CAbstractModel();
	virtual ~CAbstractModel();
	void addView(CAbstractView * _pV);
	void notifyViews(CDC * pDC);
	void notifyCtr(CDC * pDC);
	virtual void calcModel(CDC * pDC);
	void addCtr(CController * _pM);

	bool controllerCheck(CPoint _pos);
	CController * getCtrPtr(CPoint _pos);
	// rein virtuelle Methode zum Zugriff auf die Daten des Models
	virtual CData* getData(void) = 0;
};

