#pragma once
//#include "Model.h"

using namespace std;

#include <string>      
#include <afxwin.h>

class CData {
protected:
	double *ptrXVal;		//Datenfeld für X-Koordinaten
	double *ptrYVal;		//Datenfeld für Y-Koordinaten
	int length;				//Länge des Feldes
	string name;			//name des Verlaufs;
	bool pointView;			//Punktdarstellung ON/OFF
	int lineStyle;
	int lineWidth;
	COLORREF lineCol;
public:
	CData & getModel();
	void setDataValueY(double _value, int _index);
	void setDataValueX(double _value, int _index);
	int getLength(void)const;
	void setPointView(void);
	bool getPointView(void);
	void setName(string _name);
	string getName(void)const;
	double* getXData(void);
	double* getYData(void);
	CData(void);				//Standard-Konstruktor
	CData(const CData &CD);		//Kopier-Konstruktor
	CData(int _width, int _style, string _name, bool _pointView, int _length);
	double getMinX(void)const;
	double getMaxX(void)const;
	double getMinY(void)const;
	double getMaxY(void)const;
	double getMeanY(void)const;
	int getLineWidth()const;
	int getLineStyle() const;
	void setLineWidth(int _width);
	void setLineStyle(int _style);
	~CData(void);
	double Round(double Zahl, int Stellen);
	void setYDataValueFromTo(int start, int end, double val);
	COLORREF getLineCol(void) const;
	void setLineCol(COLORREF _col);
};

