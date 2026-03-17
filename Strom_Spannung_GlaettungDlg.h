
// Strom_Spannung_GlaettungDlg.h: Headerdatei
//

#pragma once

#include "afxdialogex.h"
#include <vector>   
#include <string>   
#include "Controller.h"
#include "ControllableObject.h"
#include "CtrTypHor.h"
#include "CtrTypVert.h"
#include "InduktorDesign.h"
#include "Last_WiderstandDesign.h"
#include "resource.h"

#include "CapacitorPilotDesign.h"
#include "CtrTypCapacitorPilotHor.h"

#include "AbstractModel.h"   


class CControllableObject;
class CController;
class CDC;


//class CSimpleModel : public CAbstractModel{
//private:
//	CDaten mDaten;

//public:
//	CDaten* getDaten() override { return &mDaten; }}; 

// CStromSpannungGlaettungDlg-Dialogfeld
class CStromSpannungGlaettungDlg : public CDialogEx
{
// Konstruktion
public:
	CStromSpannungGlaettungDlg(CWnd* pParent = nullptr);	// Standardkonstruktor
	~CStromSpannungGlaettungDlg();

// Dialogfelddaten
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_STROM_SPANNUNG_GLAETTUNG_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV-Unterstützung


// Implementierung
protected:
	HICON m_hIcon;

	CPoint org;
	CPoint orgC;

	bool m_bS1Closed = false;
	bool m_bS2Closed = false;
	


	CModell* p_modell;

	CControllableObject* pL = nullptr;
	CControllableObject* pRL = nullptr;
	CControllableObject* pC = nullptr;
	CControllableObject* pR = nullptr;
	CControllableObject* pUstr = nullptr;
	CControllableObject* pfs = nullptr;

	CController* ctrL = nullptr;
	CController* ctrRL = nullptr;
	CController* ctrC = nullptr;
	CController* ctrR = nullptr;
	CController* ctrUstr = nullptr;
	CController* ctrfs = nullptr;

	CController* cPtr = nullptr;


	void drawSchaltplan(CDC* pDC);



	void initControllers();
	void legende(CDC* pDC);


	// Generierte Funktionen für die Meldungstabellen
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedNo_Filter();
	afx_msg void OnBnClickedL_Filter();
	afx_msg void OnBnClickedRC_filter();
	afx_msg void OnBnClickedRC_und_Load_filter();
	afx_msg void OnBnClickedLC();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	CStatic L;
	CStatic C;

	//CStatic R;
	CStatic RL;
	CStatic R;
	CStatic f0;
	CStatic Ustr;
	CStatic fs;
	CStatic Ts;
	CStatic Tastgrad;
};
