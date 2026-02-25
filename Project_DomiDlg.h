#pragma once

#include "afxdialogex.h"
#include <vector>   // requis car AbstractModel.h utilise vector
#include <string>   // requis car Data.h utilise string
#include "Controller.h"
#include "ControllableObject.h"
#include "CtrTypHor.h"
#include "CtrTypVert.h"
#include "InduktorDesign.h"
#include "WiderstandDesign.h"

#include "CapacitorPilotDesign.h"
#include "CtrTypCapacitorPilotHor.h"

#include "AbstractModel.h"   // donne CAbstractModel + CData (via Data.h)

// Forward declarations : on évite d’inclure tout le projet ici
class CControllableObject;
class CController;
class CDC;

// ---- Model concret minimal (car AbstractModel est abstrait) ----
class CSimpleModel : public CAbstractModel
{
private:
    CData mData;

public:
    CData* getData() override { return &mData; }
};

// CProjectDomiDlg-Dialogfeld
class CProjectDomiDlg : public CDialogEx
{
public:
    CProjectDomiDlg(CWnd* pParent = nullptr);
    virtual ~CProjectDomiDlg();

#ifdef AFX_DESIGN_TIME
    enum { IDD = IDD_PROJECT_DOMI_DIALOG };
#endif

protected:
    virtual void DoDataExchange(CDataExchange* pDX);

protected:
    HICON m_hIcon;

    // ====== Schéma : points de référence ======
    CPoint org;    // point de départ (entrée)
    CPoint orgC;   // zone condensateur (branche)

    // ====== Model + composants ======
    CSimpleModel m;

    // Valeurs controllables
    CControllableObject* pL = nullptr;
    CControllableObject* pR = nullptr;
    CControllableObject* pC = nullptr;

    // Controllers
    CController* ctrL = nullptr;
    CController* ctrR = nullptr;
    CController* ctrC = nullptr;

    // Controller actif pendant le drag
    CController* cPtr = nullptr;

    // Dessin du schéma fixe
    void drawSchaltplan(CDC* pDC);

    // Init des controllers
    void initControllers();

    // Generated message map functions
    virtual BOOL OnInitDialog();
    afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
    afx_msg void OnPaint();
    afx_msg HCURSOR OnQueryDragIcon();

    // Drag & drop
    afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
    afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
    afx_msg void OnMouseMove(UINT nFlags, CPoint point);

    DECLARE_MESSAGE_MAP()
};