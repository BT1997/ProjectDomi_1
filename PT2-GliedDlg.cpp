
// PT1-GliedDlg.cpp: Implementierungsdatei
//

#include "pch.h"
#include "framework.h"
#include "PT2-Glied.h"
#include "PT2-GliedDlg.h"

#include "afxdialogex.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CAboutDlg-Dialogfeld für Anwendungsbefehl "Info"

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// Dialogfelddaten
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

// Implementierung
protected:
	DECLARE_MESSAGE_MAP()
public:
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CPT2GliedDlg-Dialogfeld



CPT2GliedDlg::CPT2GliedDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_PT1GLIED_DIALOG, pParent)
	, org(CPoint(800, 89))
	, orgC(CPoint(org.x+280, org.y+40))
	, cPtr(NULL)
	, ctrR(CPoint(org.x + 40, org.y), CPoint(org.x + 90, org.y), &m, m.getR(), new CCtrTypHor(&ctrR), new CInduktorDesign(&ctrR), RGB(0, 0, 255), RGB(0, 0, 255))
	, ctrL(CPoint(org.x + 160, org.y), CPoint(org.x + 210, org.y), &m, m.getL(), new CCtrTypHor(&ctrR), new CInduktorDesign(&ctrR), RGB(255, 0, 0), RGB(255, 0, 0))
	, zeitVerlauf(&m)
	, omega(m.getOmega(), &m)
	, daempfung(m.getDaempfung(), &m)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	// Controllerdimension an Bauelementsymbol L anpassen
	ctrL.setHeigth(40);
	ctrL.setWidth(10);
	ctrL.setMaxLen(80);
	ctrL.setCtrDesign(new CInduktorDesign(&ctrL));
	ctrL.setCtrTyp(new CCtrTypHor(& ctrL));
	// Controllerdimension an Bauelementsymbol Widerstand anpassen
	ctrR.setHeigth(40);
	ctrR.setWidth(10);
	ctrR.setMaxLen(80);
	ctrR.setCtrDesign(new CWiderstandDesign(&ctrR));
	ctrR.setCtrTyp(new CCtrTypHor(&ctrR));
	zeitVerlauf.setYmin(0);
	zeitVerlauf.setYmax(20);
}

void CPT2GliedDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CPT2GliedDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
END_MESSAGE_MAP()


// CPT2GliedDlg-Meldungshandler

BOOL CPT2GliedDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// Hinzufügen des Menübefehls "Info..." zum Systemmenü.

	// IDM_ABOUTBOX muss sich im Bereich der Systembefehle befinden.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// Symbol für dieses Dialogfeld festlegen.  Wird automatisch erledigt
	//  wenn das Hauptfenster der Anwendung kein Dialogfeld ist
	SetIcon(m_hIcon, TRUE);			// Großes Symbol verwenden
	SetIcon(m_hIcon, FALSE);		// Kleines Symbol verwenden

	// TODO: Hier zusätzliche Initialisierung einfügen
	CClientDC dc(this);
	drawSchaltplan(&dc);
	m.calcModel(&dc);

	return TRUE;  // TRUE zurückgeben, wenn der Fokus nicht auf ein Steuerelement gesetzt wird
}

void CPT2GliedDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// Wenn Sie dem Dialogfeld eine Schaltfläche "Minimieren" hinzufügen, benötigen Sie
//  den nachstehenden Code, um das Symbol zu zeichnen.  Für MFC-Anwendungen, die das 
//  Dokument/Ansicht-Modell verwenden, wird dies automatisch ausgeführt.

void CPT2GliedDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // Gerätekontext zum Zeichnen

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// Symbol in Clientrechteck zentrieren
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Symbol zeichnen
	}
	else
	{
		CPaintDC dc(this); // Gerätekontext zum Zeichnen
		drawSchaltplan(&dc);
		m.calcModel(&dc);
		CDialogEx::OnPaint();
	}
}

// Die System ruft diese Funktion auf, um den Cursor abzufragen, der angezeigt wird, während der Benutzer
//  das minimierte Fenster mit der Maus zieht.
HCURSOR CPT2GliedDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

void CPT2GliedDlg::drawSchaltplan(CDC * _pDC) {
	// weisses Hintergrundrechteck zeichnen
	CBrush white(RGB(255,255, 255));
	CPen pen(PS_SOLID, 1, RGB(0, 0, 0));
	_pDC->SelectObject(&pen);
	_pDC->SelectObject(white);
	_pDC->Rectangle(org.x-20, org.y - 40, orgC.x+50, orgC.y+120);
	// Leiter
	_pDC->MoveTo(org);
	_pDC->LineTo(orgC.x,org.y);
	_pDC->LineTo(orgC.x, org.y+40);
	// Kondensator
	CBrush black(RGB(0, 0, 0));
	_pDC->SelectObject(black);
	_pDC->Rectangle(orgC.x - 20, orgC.y, orgC.x + 20, orgC.y + 10);
	_pDC->Rectangle(orgC.x - 20, orgC.y + 20, orgC.x + 20, orgC.y + 30);
	// Leiter
	_pDC->MoveTo(orgC.x, orgC.y + 30);
	_pDC->LineTo(orgC.x, orgC.y + 70);
	_pDC->LineTo(org.x, org.y + 110);
}

void CPT2GliedDlg::OnLButtonDown(UINT nFlags, CPoint point) {
	// Überprüfen, welcher Controller ausgelöst hat.
	// Zeiger auf diesen Controller speichern
	// Wenn kein Controller ausgelöst hat, ist cPtr = NULL
	if (nFlags & MK_LBUTTON) {
		cPtr = m.getCtrPtr(point);
	}
	CDialogEx::OnLButtonDown(nFlags, point);
}


void CPT2GliedDlg::OnLButtonUp(UINT nFlags, CPoint point) {
	if (cPtr) {
		// den bisher aktiven Conroller deaktivieren
		cPtr = NULL;
	}
	CDialogEx::OnLButtonUp(nFlags, point);
}


void CPT2GliedDlg::OnMouseMove(UINT nFlags, CPoint point) {
	if (nFlags & MK_LBUTTON) {
		CClientDC dc(this);
		if (cPtr) {
			cPtr->calcActualValue(point, &dc);
			drawSchaltplan(&dc);
			m.calcModel(&dc);
		}
	}
	CDialogEx::OnMouseMove(nFlags, point);
}
