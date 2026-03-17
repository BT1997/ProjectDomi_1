
// Strom_Spannung_GlaettungDlg.cpp: Implementierungsdatei

#include "pch.h"
#include "framework.h"
#include "Strom_Spannung_Glaettung.h"
#include "Strom_Spannung_GlaettungDlg.h"
#include "afxdialogex.h"
#include "CModell.h"
#include "resource.h"
#include "WiderstandDisign.h"
#include "SteuerspannungDesign.h"
#include "SchaltfrequenzDesign.h"

class CAboutDlg; 

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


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

CStromSpannungGlaettungDlg::CStromSpannungGlaettungDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_STROM_SPANNUNG_GLAETTUNG_DIALOG, pParent), org(850, 120)
	, orgC(org.x + 260, org.y + 40)
	, pL(nullptr)
	, pRL(nullptr)
    , pR(nullptr)
    , pC(nullptr)
    , pfs(nullptr)
	, ctrL(nullptr)
	, ctrRL(nullptr)
    , ctrR(nullptr)
	, cPtr(nullptr)
    , ctrfs(nullptr)
    
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
    p_modell = new CModell();
    pL = new CControllableObject(0.0001, p_modell->get_induktivitaet(), 0.001, "L");     // min, act, max, name
    pRL = new CControllableObject(0.5, p_modell->get_Lastwiderstand(), 1, "RL");
    pC = new CControllableObject(0.00025, p_modell->get_Kapazitaet(), 0.001, "C");
    pR = new CControllableObject(0.5, p_modell->get_widerstand(), 1, "R");
    pUstr = new CControllableObject(0, p_modell->get_steuers_spannung(), 5, "Ustr");
    pfs = new CControllableObject(2000, p_modell->get_dreieck_frequenz(), 100, "fs");



    // Kontroller fs
    ctrfs = new CController( // Diese Punkte wurde aus der Graph mithilfe von setNettoWidth(500) und setNettoHeight(100) ermitteln
        CPoint(60, 60),
        CPoint(160, 60),
        p_modell, pfs,
        RGB(255, 0, 0), RGB(255, 0, 0)
    );
     // Kontroller Ustr
        ctrUstr = new CController( // Diese Punkte wurde aus der Graph mithilfe von setNettoWidth(500) und setNettoHeight(100) ermitteln
            CPoint(310, 160),
            CPoint(310 , 100),
            p_modell, pUstr,
            RGB(255, 0, 0), RGB(255, 0, 0)
        );
    // Induktivitaet L
	ctrL = new CController(
		CPoint(org.x + 60, org.y),
		CPoint(org.x + 120, org.y),
		p_modell, pL,
		RGB(255, 0, 0), RGB(255, 0, 0)    
	); 
    //  Widerstand R
    ctrR = new CController(
        CPoint(org.x + 60, org.y),
        CPoint(org.x + 120, org.y),
        p_modell, pR,
        RGB(255, 0, 0), RGB(255, 255, 255)   
    );
	// Lastwiderstand RL
	const int xRight = orgC.x + 260;             
	const int yBus = org.y;                           
	const int yBottom = org.y + 120;   


	ctrRL = new CController(
		CPoint(xRight, yBottom - 25),
		CPoint(xRight, yBottom - 10),
		p_modell, pRL,
		RGB(0, 0, 0), RGB(0, 0, 0)
	);

	// --- Kondensatorsteuerung (C) ---
	const int capCenterY = orgC.y + 40;
	ctrC = new CController(
		CPoint(orgC.x, capCenterY),
		CPoint(orgC.x + 20, capCenterY),
		p_modell, pC,
		RGB(0, 0, 0), RGB(0, 0, 0)
	);

    // Die Controller beim Modell anmelden!
   // p_modell->addCtr(ctrL);
    p_modell->addCtr(ctrR);
    p_modell->addCtr(ctrRL);
    p_modell->addCtr(ctrC);
    p_modell->addCtr(ctrUstr);
    p_modell->addCtr(ctrfs);
	initControllers();
}
CStromSpannungGlaettungDlg::~CStromSpannungGlaettungDlg()
{
    delete pL; pL = nullptr;
    delete pRL; pRL = nullptr;
    delete pR; pR = nullptr;
    delete pC; pC = nullptr;
    delete pUstr; pUstr = nullptr;
    delete pfs; pfs = nullptr;
    delete p_modell; p_modell = nullptr;
    delete ctrL; ctrL = nullptr;
    delete ctrR; ctrR = nullptr;
    delete ctrRL; ctrRL = nullptr;
    delete ctrC; ctrC = nullptr;
    delete ctrUstr; ctrUstr = nullptr;
    delete ctrfs; ctrfs = nullptr;
    cPtr = nullptr;
}

void CStromSpannungGlaettungDlg::initControllers()
{
    // ----- fs  -----
    ctrfs->setHeigth(40);
    ctrfs->setWidth(10);
    ctrfs->setMaxLen(480);  // MaxLen in pixel
    //ctrfs->setMinPx(85);
    //ctrfs->setMaxPx(560);
    ctrfs->setCtrDesign(new CSchaltfrequenzDesign(ctrfs));
    ctrfs->setMinLen(25);
    ctrfs->setMaxLen(500);
    ctrfs->setCtrTyp(new CCtrTypHor(ctrfs));
    // ----- Ustr  -----
    ctrUstr->setHeigth(40);
    ctrUstr->setWidth(10);
    ctrUstr->setMaxLen(110);  // MaxLen in pixel
    ctrUstr->setCtrDesign(new CSteuerspannungDesign(ctrUstr));
    ctrUstr->setCtrTyp(new CCtrTypVert(ctrUstr));

	// ----- L (Induktivität) -----
	ctrL->setHeigth(40);
	ctrL->setWidth(10);
	ctrL->setMaxLen(80);
	ctrL->setCtrDesign(new CInduktorDesign(ctrL));
	ctrL->setCtrTyp(new CCtrTypHor(ctrL));

    // ----- R (Widerstand) -----
    ctrR->setHeigth(40);
    ctrR->setWidth(10);
    ctrR->setMaxLen(80);
    ctrR->setCtrDesign(new CWiderstandDisign(ctrR));
    ctrR->setCtrTyp(new CCtrTypHor(ctrR));

	// ----- RL  -----
	ctrRL->setWidth(30);
	ctrRL->setHeigth(10);

	ctrRL->setMinLen(2);
	ctrRL->setMaxLen(65);

	ctrRL->setCtrDesign(new CLast_WiderstandDesign(ctrRL));
	ctrRL->setCtrTyp(new CCtrTypVert(ctrRL));

	ctrRL->setActPointX(ctrRL->getOrg().x);

	//  CCtrTypVert : act.y ∈ [org.y - maxLen ; org.y - minLen]
	int yMin = ctrRL->getOrg().y - ctrRL->getMaxLen();
	int yMax = ctrRL->getOrg().y - ctrRL->getMinLen();

	int yInit = ctrRL->getOrg().y - (ctrRL->getMaxLen() / 2);
	if (yInit < yMin) yInit = yMin;
	if (yInit > yMax) yInit = yMax;

	ctrRL->setActPointY(yInit);

	// ----- C -----
	ctrC->setHeigth(30);
	ctrC->setWidth(15);
	ctrC->setMinLen(5);
	ctrC->setMaxLen(60);

	ctrC->setCtrDesign(new CCapacitorPilotDesign(ctrC));
	ctrC->setCtrTyp(new CCtrTypCapacitorPilotHor(ctrC));
	ctrC->setActPointY(ctrC->getOrg().y);
}


void CStromSpannungGlaettungDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_STATIC_L, L);
    DDX_Control(pDX, IDC_STATIC_C, C);
    DDX_Control(pDX, IDC_STATIC_RL, RL);
    DDX_Control(pDX, IDC_STATIC_R, R);
    DDX_Control(pDX, IDC_STATIC_f0, f0);
    DDX_Control(pDX, IDC_STATIC_str, Ustr);
    DDX_Control(pDX, IDC_STATIC_fs, fs);
    DDX_Control(pDX, IDC_STATIC_Ts, Ts);
    DDX_Control(pDX, IDC_STATIC_D, Tastgrad);
}

BEGIN_MESSAGE_MAP(CStromSpannungGlaettungDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_RADIO1, &CStromSpannungGlaettungDlg::OnBnClickedNo_Filter)
	ON_BN_CLICKED(IDC_RADIO2, &CStromSpannungGlaettungDlg::OnBnClickedL_Filter)
	ON_BN_CLICKED(IDC_RADIO3, &CStromSpannungGlaettungDlg::OnBnClickedRC_filter)
	ON_BN_CLICKED(IDC_RADIO4, &CStromSpannungGlaettungDlg::OnBnClickedRC_und_Load_filter)
	ON_BN_CLICKED(IDC_RADIO5, &CStromSpannungGlaettungDlg::OnBnClickedLC)
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
END_MESSAGE_MAP()


// CStromSpannungGlaettungDlg-Meldungshandler
// gehört zum Modell
BOOL CStromSpannungGlaettungDlg::OnInitDialog()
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
	// 1. Zeichnung
	CClientDC dc(this);
	drawSchaltplan(&dc);
    p_modell->calcModel(&dc);
    
    
    

    CString strL, strRL, strC, strR, strf0, strUstr, strfs, strTs,strDuty;
    strL.Format(_T("%.2f "), p_modell->get_induktivitaet()*1000);
    L.SetWindowText(strL);
    strC.Format(_T("%.2f "), p_modell->get_Kapazitaet()*1000);
    C.SetWindowText(strC);
    strRL.Format(_T("%.2f "), p_modell->get_Lastwiderstand());
    RL.SetWindowText(strRL);
    strR.Format(_T("%.2f "), p_modell->get_widerstand());
    R.SetWindowText(strR);
    strf0.Format(_T("%.2f "), 1 / (2 * PI * sqrt(p_modell->get_Kapazitaet() * p_modell->get_induktivitaet())));
    f0.SetWindowText(strf0);
    strUstr.Format(_T("%.2f "), p_modell->get_steuers_spannung());
    Ustr.SetWindowText(strUstr);
    strfs.Format(_T("%.2f "), p_modell->get_dreieck_frequenz());
    fs.SetWindowText(strfs);
    strTs.Format(_T("%.2f "), 1000 / p_modell->get_dreieck_frequenz());
    Ts.SetWindowText(strTs);
    strDuty.Format(_T("%.2f "), p_modell->get_Tastgrad());
    Tastgrad.SetWindowText(strDuty);



   
	//Koordinatensystem für die Steurung
	p_modell->koord_str->setCoorZero(60, 150); 
	p_modell->koord_str->setNettoWidth(500); 
	p_modell->koord_str->setNettoHeight(100);
	p_modell->koord_str->setAxesLabelX("Zeit [s]");
	p_modell->koord_str->setAxesLabelY("U [V]");
	p_modell->koord_str->setGridON();
	p_modell->koord_str->setLabelFormatX("%.3f");
	p_modell->koord_str->setManuScale(0.001, 1, 0.01, 5, 0, 0);
	//Koordinatensystem für Spannungen 
	p_modell->koord_U->setCoorZero(60, 300);
	p_modell->koord_U->setNettoWidth(500);
	p_modell->koord_U->setNettoHeight(100);
	p_modell->koord_U->setAxesLabelX("Zeit [s]");
	p_modell->koord_U->setAxesLabelY("U [V]");
	p_modell->koord_U->setGridON();
	p_modell->koord_U->setLabelFormatX("%.3f");
	p_modell->koord_U->setManuScale(0.001, 2.5, 0.01, 5, 0, -5);
	//Koordinatensystem für  die Strömen
	p_modell->koord_I->setCoorZero(60, 450); 
	p_modell->koord_I->setNettoWidth(500);
	p_modell->koord_I->setNettoHeight(100);
	p_modell->koord_I->setAxesLabelX("Zeit [s]");
	p_modell->koord_I->setAxesLabelY("I [A]");
	p_modell->koord_I->setGridON();
	p_modell->koord_I->setLabelFormatX("%.3f");
	p_modell->koord_I->setManuScale(0.001, 5, 0.01, 15, 0, -15);
    OnBnClickedNo_Filter();
	CheckDlgButton(IDC_RADIO1, BST_CHECKED);
   

	return TRUE;  // TRUE zurückgeben, wenn der Fokus nicht auf ein Steuerelement gesetzt wird
}

void CStromSpannungGlaettungDlg::OnSysCommand(UINT nID, LPARAM lParam)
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
// Gehört zu View
void CStromSpannungGlaettungDlg::OnPaint()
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
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CPaintDC dc(this);
		
        

		p_modell->GetDataKoord_str()->Draw(&dc);
		p_modell->GetDataKoord_U()->Draw(&dc);
		p_modell->GetDataKoord_I()->Draw(&dc);
        // Dynamische Werte (Kontroller)
        
        drawSchaltplan(&dc);
        p_modell->calcModel(&dc);

        legende(&dc);
        
		CDialogEx::OnPaint();
	}
}

// Die System ruft diese Funktion auf, um den Cursor abzufragen, der angezeigt wird, während der Benutzer
//  das minimierte Fenster mit der Maus zieht.
HCURSOR CStromSpannungGlaettungDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}
// View-Methoden zum zeichnen von Schaltungen 
static void DrawSwitchH(CDC* pDC, int x1, int x2, int y, bool closed, int r = 4)
{
    // Kreise (Kontakte)
    pDC->Ellipse(x1 - r, y - r, x1 + r, y + r);
    pDC->Ellipse(x2 - r, y - r, x2 + r, y + r);

    if (closed)
    {
        // geschlossen: voller Kontakt
        pDC->MoveTo(x1 + r, y);
        pDC->LineTo(x2 - r, y);
    }
    else
    {
        // offen: kleines Segment auf der linken Seite + geneigter Hebel 
        const int leverY = y - 8;
        const int leverEndX = x2 - r - 3;
        const int leverStartX = x1 + r + 8;

        // kleines festes Segment links
        pDC->MoveTo(x1 + r, y);
        pDC->LineTo(leverStartX, y);

        // Schräghebel
        pDC->MoveTo(leverStartX, y);
        pDC->LineTo(leverEndX, leverY);
    }
}

static void DrawSwitchV(CDC* pDC, int x, int y1, int y2, bool closed, int r = 4)
{

    pDC->Ellipse(x - r, y1 - r, x + r, y1 + r);
    pDC->Ellipse(x - r, y2 - r, x + r, y2 + r);

    if (closed)
    {

        pDC->MoveTo(x, y1 + r);
        pDC->LineTo(x, y2 - r);
    }
    else
    {

        const int leverX = x + 8;
        const int leverEndY = y2 - r - 3;
        const int leverStartY = y1 + r + 8;

        pDC->MoveTo(x, y1 + r);
        pDC->LineTo(x, leverStartY);

        pDC->MoveTo(x, leverStartY);
        pDC->LineTo(leverX, leverEndY);
    }
}

// Eine View-Methode 
void CStromSpannungGlaettungDlg::drawSchaltplan(CDC* pDC)
{
    if (!pDC) return;

    CBrush white(RGB(255, 255, 255));
    CBrush black(RGB(0, 0, 0));
    CPen penWire(PS_SOLID, 2, RGB(0, 0, 0));
    CPen penFrame(PS_SOLID, 1, RGB(210, 210, 210));

    pDC->SetBkMode(TRANSPARENT);
    pDC->SetTextColor(RGB(0, 0, 0));

    const int yBus = org.y;
    const int yBottom = org.y + 120;

    const int nodeX = orgC.x;
    const int nodeY = yBus;

    const int xRight = orgC.x + 260;

    //  DC-DC
    const int srcL = org.x - 140;
    const int srcR = org.x - 20;
    const int srcT = yBus - 20;
    const int srcB = yBus + 140;

    // Rundzentrum auf Arm + Klemme
    const int r = 30;
    const int pad = 10;
    const double kTap = 0.50;

    int xTap = srcL + (int)((srcR - srcL) * kTap + 0.5);
    if (xTap < srcL + pad + r) xTap = srcL + pad + r;
    if (xTap > srcR - pad - r) xTap = srcR - pad - r;

    const int cx = xTap;

    int cy = srcT + (srcB - srcT) / 2;
    if (cy < srcT + pad + r) cy = srcT + pad + r;
    if (cy > srcB - pad - r) cy = srcB - pad - r;

    // Rahmen
    pDC->SelectObject(&white);
    pDC->SelectObject(&penFrame);
    pDC->Rectangle(org.x - 160, org.y - 90, orgC.x + 320, org.y + 170);

    //  DC-DC-Block (Zeichnung)
    {
        CPen dcPen(PS_SOLID, 2, RGB(180, 180, 180));
        CBrush dcBrush(RGB(245, 245, 245));
        pDC->SelectObject(&dcPen);
        pDC->SelectObject(&dcBrush);
        pDC->Rectangle(srcL, srcT, srcR, srcB);

        CPen blackPen(PS_SOLID, 2, RGB(0, 0, 0));
        CBrush whiteBrush(RGB(255, 255, 255));
        pDC->SelectObject(&blackPen);
        pDC->SelectObject(&whiteBrush);

        // Kreis PWM
        pDC->Ellipse(cx - r, cy - r, cx + r, cy + r);

        // internes Rechtecksignal
        pDC->MoveTo(cx - 20, cy + 12);
        pDC->LineTo(cx - 20, cy - 12);
        pDC->LineTo(cx - 7, cy - 12);
        pDC->LineTo(cx - 7, cy + 12);
        pDC->LineTo(cx + 7, cy + 12);
        pDC->LineTo(cx + 7, cy - 12);
        pDC->LineTo(cx + 20, cy - 12);

        // text DC-DC
        pDC->SetTextColor(RGB(170, 170, 170));
        pDC->TextOut(srcL + 12, srcB - 28, CString(_T("DC-DC")));
        pDC->SetTextColor(RGB(0, 0, 0));

        // Pfeil uPulse
        pDC->SelectObject(&penWire);
        const int xArrow = srcL + 22;
        const int yA1 = cy - 55;
        const int yA2 = cy + 55;

        pDC->MoveTo(xArrow, yA1);
        pDC->LineTo(xArrow, yA2);

        POINT tri[3] = { { xArrow - 6, yA2 - 8 }, { xArrow + 6, yA2 - 8 }, { xArrow, yA2 } };
        pDC->SelectObject(&black);
        pDC->Polygon(tri, 3);
        pDC->SelectObject(&white);

        // vertikaler Text "uPulse"
        {
            LOGFONT lf{};
            CFont* pOldFont = nullptr;

            CFont* pGuiFont = CFont::FromHandle((HFONT)GetStockObject(DEFAULT_GUI_FONT));
            if (pGuiFont) pGuiFont->GetLogFont(&lf);
            else ::GetObject((HFONT)GetStockObject(DEFAULT_GUI_FONT), sizeof(lf), &lf);

            lf.lfEscapement = 900;
            lf.lfOrientation = 900;

            CFont rotFont;
            rotFont.CreateFontIndirect(&lf);
            pOldFont = pDC->SelectObject(&rotFont);

            pDC->TextOut(srcL + 5, cy + 25, CString(_T("uPulse")));
            pDC->SelectObject(pOldFont);
        }
    }

    // Hauptstromkreis
    pDC->SelectObject(&penWire);
    pDC->SelectObject(&white);

    // Oberer Faden + S2
    const int rr = 4;
    const int s2x1 = nodeX + 70;
    const int s2x2 = nodeX + 115;

    pDC->MoveTo(xTap, yBus);
    pDC->LineTo(s2x1 - rr, yBus);

    DrawSwitchH(pDC, s2x1, s2x2, yBus, m_bS2Closed, rr);
    pDC->TextOut(nodeX + 85, yBus + 12, CString(_T("S2")));

    pDC->MoveTo(s2x2 + rr, yBus);
    pDC->LineTo(xRight, yBus);

    // Gerader Ast: um den Widerstand herum schneiden 
    if (ctrRL)
    {
        const int xR = ctrRL->getOrg().x;
        const int m = -1;

        const int y1 = min(ctrRL->getOrg().y, ctrRL->getAct().y);
        const int y2 = max(ctrRL->getOrg().y, ctrRL->getAct().y);

        int cutTop = y1 - m;
        int cutBot = y2 + m;

        if (cutTop < yBus)    cutTop = yBus;
        if (cutBot > yBottom) cutBot = yBottom;
        if (cutTop > cutBot) { int t = cutTop; cutTop = cutBot; cutBot = t; }

        pDC->MoveTo(xR, yBus);
        pDC->LineTo(xR, cutTop);

        pDC->MoveTo(xR, cutBot);
        pDC->LineTo(xR, yBottom);
    }
    else
    {
        pDC->MoveTo(xRight, yBus);
        pDC->LineTo(xRight, yBottom);
    }


    pDC->MoveTo(xRight, yBottom);
    pDC->LineTo(xTap, yBottom);

    // PWM-Zweig (vertikal) 
    pDC->MoveTo(xTap, yBus);
    pDC->LineTo(xTap, cy - r);

    pDC->MoveTo(xTap, cy + r);
    pDC->LineTo(xTap, yBottom);

    // Knoten 

    pDC->SelectObject(&black);
    pDC->Ellipse(nodeX - 5, nodeY - 5, nodeX + 5, nodeY + 5);
    pDC->Ellipse(nodeX - 5, yBottom - 5, nodeX + 5, yBottom + 5);
    pDC->SelectObject(&white);

    //  Kondensatorzweig + S1 
    if (ctrC)
    {
        const int capY = ctrC->getOrg().y;
        const int hotH = ctrC->getHotHeight();

        const int yUpperBottom = capY - hotH / 6;
        const int yLowerTop = capY + hotH / 6;
        const int gap = 2;


        const int yTarget = yUpperBottom - gap;
        int mid = (nodeY + yTarget) / 2;

        const int s1Half = 12;
        int s1y1 = mid - s1Half;
        int s1y2 = mid + s1Half;

        // Knotendraht S1
        pDC->MoveTo(nodeX, nodeY);
        pDC->LineTo(nodeX, s1y1 - rr);

        // switch S1
        DrawSwitchV(pDC, nodeX, s1y1, s1y2, m_bS1Closed, rr);
        pDC->TextOut(nodeX - 35, mid - 5, CString(_T("S1")));

        // Faden nach S1 
        pDC->MoveTo(nodeX, s1y2 + rr);
        pDC->LineTo(nodeX, yUpperBottom - gap);

        // Flachdraht  
        pDC->MoveTo(nodeX, yLowerTop + gap);
        pDC->LineTo(nodeX, yBottom);
    }
    else
    {
        pDC->MoveTo(nodeX, nodeY);
        pDC->LineTo(nodeX, yBottom);
    }
}
// Methoden der Kontrolller 
void CStromSpannungGlaettungDlg::OnBnClickedNo_Filter()
{
	p_modell->Kein_filter();
    p_modell->removeCtr(ctrL);
    p_modell->addCtr(ctrR);
    m_bS1Closed = false;
    m_bS2Closed = true;
	Invalidate();
}

void CStromSpannungGlaettungDlg::OnBnClickedL_Filter()
{
	p_modell->L_filter();
    p_modell->addCtr(ctrL);
    p_modell->removeCtr(ctrR);
    m_bS1Closed = false;
    m_bS2Closed = true;
	Invalidate();
}

void CStromSpannungGlaettungDlg::OnBnClickedRC_filter()
{
	p_modell->RC_filter();
    p_modell->removeCtr(ctrL);
    p_modell->addCtr(ctrR);
    m_bS1Closed = true;
    m_bS2Closed = false;
	Invalidate();
}

void CStromSpannungGlaettungDlg::OnBnClickedRC_und_Load_filter()
{
	p_modell->RC_und_Load_filter();
    p_modell->removeCtr(ctrL);
    p_modell->addCtr(ctrR);
    m_bS1Closed = true;
    m_bS2Closed = true;
	Invalidate();
}


void CStromSpannungGlaettungDlg::OnBnClickedLC()
{
	p_modell->LC_filter();
    p_modell->addCtr(ctrL);
    p_modell->removeCtr(ctrR);
    m_bS1Closed = true;
    m_bS2Closed = true;
	Invalidate();
}



void CStromSpannungGlaettungDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: Fügen Sie hier Ihren Meldungshandlercode ein, und/oder benutzen Sie den Standard.
    if ((nFlags & MK_LBUTTON) && cPtr)
    {
        CClientDC dc(this);

        // 1) update controller 
        double act;
        CString str, strf0, strUstr, strfs, strTs, strDuty;
        act = cPtr->calcActualValue(point, &dc, ctrfs);
        
        if (cPtr == ctrL && ctrL) {
            p_modell->set_induktivitaet(act);
            str.Format(_T("%.2f "), act * 1000);
            L.SetWindowText(str);
            p_modell->set_widerstand(ctrR->calcActualValue(point, &dc, ctrfs));

            if (IsDlgButtonChecked(IDC_RADIO2) == BST_CHECKED) { p_modell->L_filter(); Invalidate(); }
            else if (IsDlgButtonChecked(IDC_RADIO5) == BST_CHECKED) { p_modell->LC_filter(); Invalidate(); }

        }
        else if (cPtr == ctrUstr && ctrUstr) {
            Invalidate();
            p_modell->set_steuers_spannung(act);
            strUstr.Format(_T("%.2f "), act);
            Ustr.SetWindowText(strUstr);

            if (IsDlgButtonChecked(IDC_RADIO1) == BST_CHECKED) { p_modell->Kein_filter(); Invalidate(); }
            else if (IsDlgButtonChecked(IDC_RADIO3) == BST_CHECKED) { p_modell->RC_filter(); Invalidate(); }
            else if (IsDlgButtonChecked(IDC_RADIO2) == BST_CHECKED) { p_modell->L_filter(); Invalidate(); }
            else if (IsDlgButtonChecked(IDC_RADIO4) == BST_CHECKED) { p_modell->RC_und_Load_filter(); Invalidate(); }
            else if (IsDlgButtonChecked(IDC_RADIO5) == BST_CHECKED) { p_modell->LC_filter(); Invalidate(); }

        }
        else if (cPtr == ctrfs && ctrfs) {
            Invalidate();
            p_modell->set_dreieck_frequenz(act);
            strfs.Format(_T("%.2f "), act);
            fs.SetWindowText(strfs);

            if (IsDlgButtonChecked(IDC_RADIO1) == BST_CHECKED) { p_modell->Kein_filter(); Invalidate(); }
            else if (IsDlgButtonChecked(IDC_RADIO3) == BST_CHECKED) { p_modell->RC_filter(); Invalidate(); }
            else if (IsDlgButtonChecked(IDC_RADIO2) == BST_CHECKED) { p_modell->L_filter(); Invalidate(); }
            else if (IsDlgButtonChecked(IDC_RADIO4) == BST_CHECKED) { p_modell->RC_und_Load_filter(); Invalidate(); }
            else if (IsDlgButtonChecked(IDC_RADIO5) == BST_CHECKED) { p_modell->LC_filter(); Invalidate(); }

        }
        else if (cPtr == ctrC && ctrC) {
            p_modell->set_Kapazitaet(act);
            str.Format(_T("%.2f "), act*1000);
            C.SetWindowText(str);
            
            
            if (IsDlgButtonChecked(IDC_RADIO3) == BST_CHECKED) { p_modell->RC_filter(); Invalidate();}
            else if (IsDlgButtonChecked(IDC_RADIO4) == BST_CHECKED) { p_modell->RC_und_Load_filter(); Invalidate(); }
            else if (IsDlgButtonChecked(IDC_RADIO5) == BST_CHECKED) { p_modell->LC_filter(); Invalidate(); }

            
        }
        else if (cPtr == ctrRL && ctrRL) {
            p_modell->set_Lastwiderstand(act);
            str.Format(_T("%.2f "), act);
            RL.SetWindowText(str);
            if (IsDlgButtonChecked(IDC_RADIO1) == BST_CHECKED) { p_modell->Kein_filter(); Invalidate(); }
            else if (IsDlgButtonChecked(IDC_RADIO2) == BST_CHECKED) { p_modell->L_filter(); Invalidate(); }
            else if (IsDlgButtonChecked(IDC_RADIO4) == BST_CHECKED) { p_modell->RC_und_Load_filter(); Invalidate(); }
            else if (IsDlgButtonChecked(IDC_RADIO5) == BST_CHECKED) { p_modell->LC_filter(); Invalidate(); }
 
        }
        else if (cPtr == ctrR && ctrR) {
            p_modell->set_widerstand(act);
            p_modell->removeCtr(ctrL);
            str.Format(_T("%.2f "), act);
            R.SetWindowText(str);
            p_modell->set_induktivitaet(ctrL->calcActualValue(point, &dc, ctrfs));

            if (IsDlgButtonChecked(IDC_RADIO1) == BST_CHECKED) { p_modell->Kein_filter(); Invalidate(); }
            else if (IsDlgButtonChecked(IDC_RADIO3) == BST_CHECKED) { p_modell->RC_filter(); Invalidate(); }
            else if (IsDlgButtonChecked(IDC_RADIO4) == BST_CHECKED) { p_modell->RC_und_Load_filter(); Invalidate(); }

        }
        

        // 2) redraw + Model
        drawSchaltplan(&dc);
        p_modell->calcModel(&dc);

        strf0.Format(_T("%.2f "), 1 / (2 * PI * sqrt(p_modell->get_Kapazitaet() * p_modell->get_induktivitaet())));
        f0.SetWindowText(strf0);
        strUstr.Format(_T("%.2f "), p_modell->get_steuers_spannung());
        Ustr.SetWindowText(strUstr);
        strfs.Format(_T("%.2f "), p_modell->get_dreieck_frequenz());
        fs.SetWindowText(strfs);
        strTs.Format(_T("%.2f "), 1000/p_modell->get_dreieck_frequenz());
        Ts.SetWindowText(strTs);
        strDuty.Format(_T("%.2f "), p_modell->get_Tastgrad());
        Tastgrad.SetWindowText(strDuty);
 
        return;
    }
	CDialogEx::OnMouseMove(nFlags, point);
}

void CStromSpannungGlaettungDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
        cPtr = p_modell->getCtrPtr(point);
	CDialogEx::OnLButtonDown(nFlags, point);
}

void CStromSpannungGlaettungDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
    cPtr = nullptr;
	CDialogEx::OnLButtonUp(nFlags, point);
}

void CStromSpannungGlaettungDlg::legende(CDC* pDC) {
    // Für die Legende der Graphen
    CPen PenBlack(PS_SOLID, 1, RGB(0, 0, 0));
    pDC->SelectObject(PenBlack);
    pDC->SetBkMode(TRANSPARENT);
    // Ustr
    CString leg;
    CBrush blue(RGB(0, 0, 255));
    pDC->SelectObject(blue);
    pDC->Ellipse(575, 60, 590, 75);
    pDC->SetTextColor(RGB(0, 0, 0));
    pDC->SetBkMode(TRANSPARENT);
    leg.Format(_T("Ustr"));
    pDC->TextOut(595, 60, leg);
    // fsz
    CBrush grau(RGB(192, 192, 192));
    pDC->SelectObject(grau);
    pDC->Ellipse(575, 80, 590, 95);
    pDC->SetTextColor(RGB(0, 0, 0));
    pDC->SetBkMode(TRANSPARENT);
    leg.Format(_T("fsz"));
    pDC->TextOut(595, 80, leg);

    CBrush black_U(RGB(0, 0, 0));
    pDC->SelectObject(black_U);
    pDC->Ellipse(575, 210, 590, 225);
    pDC->SetTextColor(RGB(0, 0, 0));
    pDC->SetBkMode(TRANSPARENT);
    leg.Format(_T("Upulse"));
    pDC->TextOut(595, 210, leg);
    // fsz
    CBrush red_U(RGB(255, 0, 0));
    pDC->SelectObject(red_U);
    pDC->Ellipse(575, 230, 590, 245);
    pDC->SetTextColor(RGB(0, 0, 0));
    pDC->SetBkMode(TRANSPARENT);
    leg.Format(_T("Uout"));
    pDC->TextOut(595, 230, leg);

    CBrush black_I(RGB(0, 0, 0));
    pDC->SelectObject(black_I);
    pDC->Ellipse(575, 360, 590, 375);
    pDC->SetTextColor(RGB(0, 0, 0));
    pDC->SetBkMode(TRANSPARENT);
    leg.Format(_T("Ipulse"));
    pDC->TextOut(595, 360, leg);
    // fsz
    CBrush red_I(RGB(255, 0, 0));
    pDC->SelectObject(red_I);
    pDC->Ellipse(575, 380, 590, 395);
    pDC->SetTextColor(RGB(0, 0, 0));
    pDC->SetBkMode(TRANSPARENT);
    leg.Format(_T("Iout"));
    pDC->TextOut(595, 380, leg);

}
