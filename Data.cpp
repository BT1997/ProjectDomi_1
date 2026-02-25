#include "pch.h"
#include "Data.h"

CData::CData(void)	{					//Standard-Konstruktor
	name = "";
	pointView=0;
	lineStyle = 1; // 1 == PS_SOLID
	lineWidth = 1;
	lineCol = RGB(0, 0, 255);
	length=361;
	ptrXVal = new double[length];
	ptrYVal = new double[length];
	for (int i = 0; i < length; i++) {
		*(ptrXVal + i) = i * 1.0;
		*(ptrYVal + i) = 0.0;
	}

}

CData::~CData(void) {
	delete[] ptrXVal; 
	delete[] ptrYVal; 
}

CData::CData(int _width, int _style, string _name, bool _pointView, int _length) {
	lineWidth = _width;
	lineStyle = _style;
	name = _name;
	length = _length;
	ptrXVal = new double[length];
	ptrYVal = new double[length];
}

CData::CData(const CData &CD) {			//Kopier-Konstruktor
	length = CD.length;
	pointView = CD.pointView;
	lineStyle = CD.lineStyle;
	lineWidth = CD.lineWidth;
	ptrXVal = new double[length];
	ptrYVal = new double[length];
	for(int i=0; i<length;i++)
	{
		ptrXVal[i]=CD.ptrXVal[i];
	}
	for(int i=0; i<length;i++)
	{
		ptrYVal[i]=CD.ptrYVal[i];
	}
	name = CD.name;
}

void CData::setPointView(void) {
	pointView=1;
}

void CData::setName(string _name) {
	name = _name;
}
bool CData::getPointView(void) {
	return pointView;
}
double* CData::getXData(void) {
	return ptrXVal;
}
double* CData::getYData(void) {
	return ptrYVal;
}
string CData::getName(void) const{
	return name;
}
int CData::getLength(void) const{
	return length;
}
CData & CData::getModel(){
		return *this;
}


double CData::getMaxY(void) const {
	double max = *ptrYVal;
	for (int i = 1; i < length; i++) {
		if (*(ptrYVal + i) > max)
			max = *(ptrYVal+i);
	}
	return max;
}

double CData::getMinY(void) const{
	double min = *ptrYVal;
	for (int i = 1; i < length; i++) {
		if (*(ptrYVal + i) < min)
			min = *(ptrYVal+i);
	}
	return min;
}

double CData::getMaxX(void) const{
	double max = *ptrXVal;
	for (int i = 1; i < length; i++) {
		if (*(ptrXVal + i) > max)
			max = *(ptrXVal+i);
	}
	return max;
}

double CData::getMinX(void) const{
	double min = *ptrXVal;
	for (int i = 1; i < length; i++) {
		if (*(ptrXVal + i) < min)
			min = *(ptrXVal+i);
	}
	return min;
}

double CData::getMeanY(void) const {
	double mean = 0;
	for (int i = 0; i < length; i++)
		mean += *(ptrYVal + i);
	mean /= length;
	return mean;
}

int CData::getLineWidth() const {
	return lineWidth;
}
int CData::getLineStyle() const{
	return lineStyle;
}
void CData::setLineWidth(int _width) {
	lineWidth = _width;
}

void CData::setLineStyle(int _style) {
	lineStyle = _style;
}

double CData::Round(double Zahl, int Stellen) {
    return floor(Zahl * pow( 10.0, Stellen) + 0.5) * pow(10.0, -Stellen);
}

// setzt den Y-Wert
void CData::setDataValueY(double _value, int _index) {
	if (_index < this->length) {
		ptrYVal[_index] = _value;
	}
}

// setzt den X-Wert
void CData::setDataValueX(double _value, int _index) {
	if (_index < this->length) {
		ptrXVal[_index] = _value;
	}
}

void CData::setYDataValueFromTo(int start, int end, double val) {
	for (int k = start; k < end; k++)
		ptrYVal[k] = val;
}

COLORREF CData::getLineCol(void) const {
	return lineCol;
}

void CData::setLineCol(COLORREF _col) {
	lineCol = _col;
}


