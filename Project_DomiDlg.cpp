// Project_DomiDlg.cpp: Implementierungsdatei

#include "pch.h"
#include "framework.h"
#include "Project_Domi.h"
#include "Project_DomiDlg.h"
#include "afxdialogex.h"
// tes nouveaux fichiers:

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CAboutDlg-Dialogfeld für Anwendungsbefehl "Info"
class CAboutDlg : public CDialogEx
{
public:
    CAboutDlg();

#ifdef AFX_DESIGN_TIME
    enum { IDD = IDD_ABOUTBOX };
#endif

protected:
    virtual void DoDataExchange(CDataExchange* pDX);

protected:
    DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX) {}
void CAboutDlg::DoDataExchange(CDataExchange* pDX) { CDialogEx::DoDataExchange(pDX); }

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// ===================== CProjectDomiDlg =====================

CProjectDomiDlg::CProjectDomiDlg(CWnd* pParent /*=nullptr*/)
    : CDialogEx(IDD_PROJECT_DOMI_DIALOG, pParent)
    // Positions de base (tu peux ajuster pour ressembler encore plus à la photo)
    , org(850, 120)                 // au lieu de 200
    , orgC(org.x + 260, org.y + 40)
    , pL(nullptr)
    , pR(nullptr)
    , ctrL(nullptr)
    , ctrR(nullptr)
    , cPtr(nullptr)
{
    m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);

    // Valeurs réglables (exemple)
    pL = new CControllableObject(1.0, 10.0, 100.0, "L");     // min, act, max, name
    pR = new CControllableObject(10.0, 200.0, 1000.0, "R");
    pC = new CControllableObject(1e-6, 10e-6, 100e-6, "C");

    // Controllers : ALLOCATION DYNAMIQUE (car le modèle les delete)
    // -> utilise le ctor qui ajoute automatiquement le controller au modèle (pModel->addCtr(this))
    ctrL = new CController(
        CPoint(org.x + 60, org.y),
        CPoint(org.x + 120, org.y),
        &m, pL,
        RGB(255, 0, 0), RGB(255, 0, 0)   // couleurs (ligne/zone)
    );

    // Résistance sur la branche droite : org = bas du corps (fixe)
    const int xRight = orgC.x + 260;
    const int yBus = org.y;
    const int yBottom = org.y + 120;

    // org en bas, act un peu au-dessus pour forcer le mode vertical dès le départ
    ctrR = new CController(
        CPoint(xRight, yBottom - 25),     // org (bas)
        CPoint(xRight, yBottom - 10),     // act (≠ org.y)
        &m, pR,
        RGB(0, 0, 0), RGB(0, 0, 0)
    );

    // --- Controller du condensateur (C) ---
    const int capCenterY = orgC.y + 20;
    ctrC = new CController(
        CPoint(orgC.x, capCenterY),
        CPoint(orgC.x + 20, capCenterY),   // act.y = org.y !!
        &m, pC,
        RGB(0, 0, 0), RGB(0, 0, 0)
    );

    // Maintenant qu’ils existent, on configure type + design
    initControllers();
}

CProjectDomiDlg::~CProjectDomiDlg()
{
    // ⚠️ Le modèle (CAbstractModel) delete ctrL/ctrR dans son destructeur.
    // Donc ici : NE PAS delete ctrL/ctrR (sinon double delete).

    // Par contre pL/pR ne sont pas gérés par le modèle → on les supprime ici
    delete pL; pL = nullptr;
    delete pR; pR = nullptr;
    delete pC; pC = nullptr;


    // cPtr est juste un pointeur vers un controller existant
    cPtr = nullptr;
}

void CProjectDomiDlg::initControllers()
{
    // ----- L (Inductance) -----
    ctrL->setHeigth(40);
    ctrL->setWidth(10);
    ctrL->setMaxLen(80);
    ctrL->setCtrDesign(new CInduktorDesign(ctrL));
    ctrL->setCtrTyp(new CCtrTypHor(ctrL));

    // ----- R (verticale sur branche droite, style "exemple") -----
    ctrR->setWidth(30);
    ctrR->setHeigth(10);

    ctrR->setMinLen(2);
    ctrR->setMaxLen(65);

    ctrR->setCtrDesign(new CWiderstandDesign(ctrR));
    ctrR->setCtrTyp(new CCtrTypVert(ctrR));

    // ✅ CHANGEMENT 2 : forcer une position initiale valide (sinon rendu mauvais au démarrage)
    ctrR->setActPointX(ctrR->getOrg().x);

    // plage CCtrTypVert : act.y ∈ [org.y - maxLen ; org.y - minLen]
    int yMin = ctrR->getOrg().y - ctrR->getMaxLen();
    int yMax = ctrR->getOrg().y - ctrR->getMinLen();

    int yInit = ctrR->getOrg().y - (ctrR->getMaxLen() / 2); // milieu de la course
    if (yInit < yMin) yInit = yMin;
    if (yInit > yMax) yInit = yMax;

    ctrR->setActPointY(yInit);

    // ----- C -----
    ctrC->setHeigth(30);
    ctrC->setWidth(15);
    ctrC->setMinLen(5);
    ctrC->setMaxLen(60);

    ctrC->setCtrDesign(new CCapacitorPilotDesign(ctrC));
    ctrC->setCtrTyp(new CCtrTypCapacitorPilotHor(ctrC));

    // sécurité : act.y aligné
    ctrC->setActPointY(ctrC->getOrg().y);
}

void CProjectDomiDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CProjectDomiDlg, CDialogEx)
    ON_WM_SYSCOMMAND()
    ON_WM_PAINT()
    ON_WM_QUERYDRAGICON()
    ON_WM_LBUTTONDOWN()
    ON_WM_LBUTTONUP()
    ON_WM_MOUSEMOVE()
END_MESSAGE_MAP()

BOOL CProjectDomiDlg::OnInitDialog()
{
    CDialogEx::OnInitDialog();

    // Ajout “Info…” au menu système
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

    SetIcon(m_hIcon, TRUE);
    SetIcon(m_hIcon, FALSE);

    // 1er dessin
    CClientDC dc(this);
    drawSchaltplan(&dc);
    m.calcModel(&dc);

    return TRUE;
}

void CProjectDomiDlg::OnSysCommand(UINT nID, LPARAM lParam)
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

void CProjectDomiDlg::OnPaint()
{
    if (IsIconic())
    {
        CPaintDC dc(this);
        SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

        int cxIcon = GetSystemMetrics(SM_CXICON);
        int cyIcon = GetSystemMetrics(SM_CYICON);
        CRect rect;
        GetClientRect(&rect);
        int x = (rect.Width() - cxIcon + 1) / 2;
        int y = (rect.Height() - cyIcon + 1) / 2;
        dc.DrawIcon(x, y, m_hIcon);
    }
    else
    {
        CPaintDC dc(this);

        // Schéma fixe + composants
        drawSchaltplan(&dc);
        m.calcModel(&dc);
        /*
        dc.TextOut(org.x - 70, org.y - 25, CString(_T("iPulse")));
        dc.TextOut(org.x + 90, org.y - 45, CString(_T("uL")));
        dc.TextOut(orgC.x + 120, org.y - 45, CString(_T("iR")));
        dc.TextOut(orgC.x + 140, org.y + 60, CString(_T("uOut")));
        dc.TextOut(orgC.x - 5, org.y + 100, CString(_T("iC")));
        */
        CDialogEx::OnPaint();
    }
}

HCURSOR CProjectDomiDlg::OnQueryDragIcon()
{
    return static_cast<HCURSOR>(m_hIcon);
}

/*void CProjectDomiDlg::drawSchaltplan(CDC* pDC)
{
    if (!pDC) return;

    // ===== Styles =====
    CBrush white(RGB(255, 255, 255));
    CBrush black(RGB(0, 0, 0));
    CPen penWire(PS_SOLID, 2, RGB(0, 0, 0));
    CPen penFrame(PS_SOLID, 1, RGB(210, 210, 210));

    // ===== Bus / boucle =====
    const int yBus = org.y;        // ligne principale (comme sur ton schéma)
    const int yBottom = org.y + 120;  // retour bas
    const int xRight = orgC.x + 260; // descente à droite
    const int nodeX = orgC.x;       // noeud central sur le bus
    const int nodeY = yBus;

    // ===== Bloc DC-DC (position comme l’image) =====
    const int srcL = org.x - 140;
    const int srcR = org.x - 20;

    // Le boîtier doit être plus bas pour que le bus passe au-dessus du cercle
    const int srcT = yBus - 40;
    const int srcB = yBus + 140;

    const int cx = (srcL + srcR) / 2;      // centre cercle (x)
    const int cy = yBus + 45;              // centre cercle (y) -> cercle sous le bus
    const int r = 30;                     // rayon cercle

    const int xTap = cx;               // tap vertical aligné au cercle
    const int xReturn = srcL - 25;        // côté gauche boucle (en dehors du boîtier)

    // ===== Cadre léger =====
    pDC->SelectObject(&white);
    pDC->SelectObject(&penFrame);
    pDC->Rectangle(org.x - 160, org.y - 90, orgC.x + 320, org.y + 170);

    // ===== 1) Dessiner le boîtier DC-DC (gris clair) =====
    {
        CPen dcPen(PS_SOLID, 2, RGB(180, 180, 180));
        CBrush dcBrush(RGB(245, 245, 245));
        pDC->SelectObject(&dcPen);
        pDC->SelectObject(&dcBrush);
        pDC->Rectangle(srcL, srcT, srcR, srcB);

        // cercle (noir)
        CPen blackPen(PS_SOLID, 2, RGB(0, 0, 0));
        CBrush whiteBrush(RGB(255, 255, 255));
        pDC->SelectObject(&blackPen);
        pDC->SelectObject(&whiteBrush);
        pDC->Ellipse(cx - r, cy - r, cx + r, cy + r);

        // signal carré interne (centré)
        pDC->MoveTo(cx - 20, cy + 12);
        pDC->LineTo(cx - 20, cy - 12);
        pDC->LineTo(cx - 7, cy - 12);
        pDC->LineTo(cx - 7, cy + 12);
        pDC->LineTo(cx + 7, cy + 12);
        pDC->LineTo(cx + 7, cy - 12);
        pDC->LineTo(cx + 20, cy - 12);

        // texte DC-DC (gris clair)
        pDC->SetBkMode(TRANSPARENT);
        pDC->SetTextColor(RGB(170, 170, 170));
        pDC->TextOut(srcL + 12, srcB - 28, CString(_T("DC-DC")));

        // flèche uPulse (dans le boîtier, à gauche du cercle)
        pDC->SetTextColor(RGB(0, 0, 0));
        pDC->SelectObject(&penWire);

        const int xArrow = srcL + 22;
        const int yA1 = cy - 10;
        const int yA2 = cy + 55;

        pDC->MoveTo(xArrow, yA1);
        pDC->LineTo(xArrow, yA2);

        POINT tri[3] = {
            { xArrow - 6, yA2 - 8 },
            { xArrow + 6, yA2 - 8 },
            { xArrow,     yA2 }
        };
        pDC->SelectObject(&black);
        pDC->Polygon(tri, 3);
        pDC->SelectObject(&white);

        pDC->TextOut(srcL + 8, cy + 10, CString(_T("uPulse")));
    }

    // ===== 2) Boucle principale (circuit fermé) =====
    pDC->SelectObject(&penWire);
    pDC->SelectObject(&white);

    // Bus haut (iPulse)
    pDC->MoveTo(xReturn, yBus);
    pDC->LineTo(xRight, yBus);

    // Descente à droite
    pDC->MoveTo(xRight, yBus);
    pDC->LineTo(xRight, yBottom);

    // Retour bas vers la gauche
    pDC->MoveTo(xRight, yBottom);
    pDC->LineTo(xReturn, yBottom);

    // Remontée à gauche
    pDC->MoveTo(xReturn, yBottom);
    pDC->LineTo(xReturn, yBus);

    // ===== 3) Tap vertical bus -> cercle (comme sur l’image) =====
    // du bus jusqu'au haut du cercle
    pDC->MoveTo(xTap, yBus);
    pDC->LineTo(xTap, cy - r);

    // du bas du cercle jusqu'au retour bas
    pDC->MoveTo(xTap, cy + r);
    pDC->LineTo(xTap, yBottom);

    // ===== 4) Noeud central =====
    pDC->SelectObject(&black);
    pDC->Ellipse(nodeX - 5, nodeY - 5, nodeX + 5, nodeY + 5);
    pDC->SelectObject(&white);

    // ===== 5) Branche condensateur (S1 supprimé -> fil direct) =====
    // descente depuis le noeud vers le condensateur
    pDC->MoveTo(nodeX, nodeY);
    pDC->LineTo(nodeX, orgC.y);

    // condensateur (2 plaques)
    pDC->SelectObject(&black);
    pDC->Rectangle(nodeX - 20, orgC.y, nodeX + 20, orgC.y + 10);
    pDC->Rectangle(nodeX - 20, orgC.y + 20, nodeX + 20, orgC.y + 30);
    pDC->SelectObject(&white);

    // vers le bas
    pDC->MoveTo(nodeX, orgC.y + 30);
    pDC->LineTo(nodeX, yBottom);

    // noeud bas
    pDC->SelectObject(&black);
    pDC->Ellipse(nodeX - 5, yBottom - 5, nodeX + 5, yBottom + 5);
    pDC->SelectObject(&white);

    // ===== 6) S2 supprimé -> fil direct (déjà couvert par le bus) =====
}*/
/*void CProjectDomiDlg::drawSchaltplan(CDC* pDC)
{
    if (!pDC) return;

    // ===== Styles =====
    CBrush white(RGB(255, 255, 255));
    CBrush black(RGB(0, 0, 0));
    CPen penWire(PS_SOLID, 2, RGB(0, 0, 0));
    CPen penFrame(PS_SOLID, 1, RGB(210, 210, 210));

    // ===== Bus / boucle =====
    const int yBus = org.y;
    const int yBottom = org.y + 120;
    const int xRight = orgC.x + 260;
    const int nodeX = orgC.x;
    const int nodeY = yBus;

    // ===== Bloc DC-DC =====
    const int srcL = org.x - 140;
    const int srcR = org.x - 20;
    const int srcT = yBus - 40;
    const int srcB = yBus + 140;

    const int cx = (srcL + srcR) / 2;
    const int cy = yBus + 45;
    const int r = 30;

    const int xTap = cx; // tap vertical aligné au cercle (et maintenant point de fermeture)

    // ===== Cadre léger =====
    pDC->SelectObject(&white);
    pDC->SelectObject(&penFrame);
    pDC->Rectangle(org.x - 160, org.y - 90, orgC.x + 320, org.y + 170);

    // ===== 1) Boîtier DC-DC (gris clair) =====
    {
        CPen dcPen(PS_SOLID, 2, RGB(180, 180, 180));
        CBrush dcBrush(RGB(245, 245, 245));
        pDC->SelectObject(&dcPen);
        pDC->SelectObject(&dcBrush);
        pDC->Rectangle(srcL, srcT, srcR, srcB);

        // cercle PWM
        CPen blackPen(PS_SOLID, 2, RGB(0, 0, 0));
        CBrush whiteBrush(RGB(255, 255, 255));
        pDC->SelectObject(&blackPen);
        pDC->SelectObject(&whiteBrush);
        pDC->Ellipse(cx - r, cy - r, cx + r, cy + r);

        // signal carré interne
        pDC->MoveTo(cx - 20, cy + 12);
        pDC->LineTo(cx - 20, cy - 12);
        pDC->LineTo(cx - 7, cy - 12);
        pDC->LineTo(cx - 7, cy + 12);
        pDC->LineTo(cx + 7, cy + 12);
        pDC->LineTo(cx + 7, cy - 12);
        pDC->LineTo(cx + 20, cy - 12);

        // texte DC-DC
        pDC->SetBkMode(TRANSPARENT);
        pDC->SetTextColor(RGB(170, 170, 170));
        pDC->TextOut(srcL + 12, srcB - 28, CString(_T("DC-DC")));

        // flèche uPulse
        pDC->SetTextColor(RGB(0, 0, 0));
        pDC->SelectObject(&penWire);

        const int xArrow = srcL + 22;
        const int yA1 = cy - 10;
        const int yA2 = cy + 55;

        pDC->MoveTo(xArrow, yA1);
        pDC->LineTo(xArrow, yA2);

        POINT tri[3] = { { xArrow - 6, yA2 - 8 }, { xArrow + 6, yA2 - 8 }, { xArrow, yA2 } };
        pDC->SelectObject(&black);
        pDC->Polygon(tri, 3);
        pDC->SelectObject(&white);

        pDC->TextOut(srcL + 8, cy + 10, CString(_T("uPulse")));
    }

    // ===== 2) Circuit principal (SANS branche de gauche) =====
    pDC->SelectObject(&penWire);
    pDC->SelectObject(&white);

    // Bus haut : commence au tap (plus de xReturn)
    pDC->MoveTo(xTap, yBus);
    pDC->LineTo(xRight, yBus);

    // Descente à droite
    pDC->MoveTo(xRight, yBus);
    pDC->LineTo(xRight, yBottom);

    // Retour bas : revient au tap (fermeture)
    pDC->MoveTo(xRight, yBottom);
    pDC->LineTo(xTap, yBottom);

    // ===== 3) Tap vertical bus -> cercle =====
    pDC->MoveTo(xTap, yBus);
    pDC->LineTo(xTap, cy - r);

    pDC->MoveTo(xTap, cy + r);
    pDC->LineTo(xTap, yBottom);

    // ===== 4) Noeud central =====
    pDC->SelectObject(&black);
    pDC->Ellipse(nodeX - 5, nodeY - 5, nodeX + 5, nodeY + 5);
    pDC->SelectObject(&white);

    // ===== 5) Branche condensateur (fil direct) =====
    pDC->MoveTo(nodeX, nodeY);
    pDC->LineTo(nodeX, orgC.y);

    pDC->SelectObject(&black);
    pDC->Rectangle(nodeX - 20, orgC.y, nodeX + 20, orgC.y + 10);
    pDC->Rectangle(nodeX - 20, orgC.y + 20, nodeX + 20, orgC.y + 30);
    pDC->SelectObject(&white);

    pDC->MoveTo(nodeX, orgC.y + 30);
    pDC->LineTo(nodeX, yBottom);

    pDC->SelectObject(&black);
    pDC->Ellipse(nodeX - 5, yBottom - 5, nodeX + 5, yBottom + 5);
    pDC->SelectObject(&white);
}*/
/*void CProjectDomiDlg::drawSchaltplan(CDC* pDC)
{
    if (!pDC) return;

    // ===== Styles =====
    CBrush white(RGB(255, 255, 255));
    CBrush black(RGB(0, 0, 0));
    CPen   penWire(PS_SOLID, 2, RGB(0, 0, 0));
    CPen   penFrame(PS_SOLID, 1, RGB(210, 210, 210));

    pDC->SetBkMode(TRANSPARENT);
    pDC->SetTextColor(RGB(0, 0, 0));

    // ===== Géométrie globale =====
    const int yBus = org.y;        // ligne principale (L/R)
    const int yBottom = org.y + 120;  // retour bas
    const int xRight = orgC.x + 260; // descente à droite

    // Noeud central
    const int nodeX = orgC.x;
    const int nodeY = yBus;

    // ===== DC-DC =====
    const int srcL = org.x - 140;
    const int srcR = org.x - 20;
    const int srcT = yBus - 40;
    const int srcB = yBus + 140;

    const int cx = (srcL + srcR) / 2;
    const int cy = yBus + 45;
    const int r = 30;

    // Tap vertical (centre PWM) => point de fermeture (pas de branche à gauche)
    const int xTap = cx;

    // ===== Cadre léger (optionnel, tu peux le supprimer si tu veux) =====
    pDC->SelectObject(&white);
    pDC->SelectObject(&penFrame);
    pDC->Rectangle(org.x - 160, org.y - 90, orgC.x + 320, org.y + 170);

    // =========================================================
    // 1) DC-DC (boîtier gris + PWM)
    // =========================================================
    {
        CPen   dcPen(PS_SOLID, 2, RGB(180, 180, 180));
        CBrush dcBrush(RGB(245, 245, 245));

        pDC->SelectObject(&dcPen);
        pDC->SelectObject(&dcBrush);
        pDC->Rectangle(srcL, srcT, srcR, srcB);

        // Cercle PWM
        CPen   blackPen(PS_SOLID, 2, RGB(0, 0, 0));
        CBrush whiteBrush(RGB(255, 255, 255));
        pDC->SelectObject(&blackPen);
        pDC->SelectObject(&whiteBrush);
        pDC->Ellipse(cx - r, cy - r, cx + r, cy + r);

        // Signal carré interne
        pDC->MoveTo(cx - 20, cy + 12);
        pDC->LineTo(cx - 20, cy - 12);
        pDC->LineTo(cx - 7, cy - 12);
        pDC->LineTo(cx - 7, cy + 12);
        pDC->LineTo(cx + 7, cy + 12);
        pDC->LineTo(cx + 7, cy - 12);
        pDC->LineTo(cx + 20, cy - 12);

        // Texte DC-DC
        pDC->SetTextColor(RGB(170, 170, 170));
        pDC->TextOut(srcL + 12, srcB - 28, CString(_T("DC-DC")));
        pDC->SetTextColor(RGB(0, 0, 0));

        // Flèche uPulse (dans le boîtier, à gauche du cercle)
        pDC->SelectObject(&penWire);

        const int xArrow = srcL + 22;
        const int yA1 = cy - 10;
        const int yA2 = cy + 55;

        pDC->MoveTo(xArrow, yA1);
        pDC->LineTo(xArrow, yA2);

        POINT tri[3] = { { xArrow - 6, yA2 - 8 }, { xArrow + 6, yA2 - 8 }, { xArrow, yA2 } };
        pDC->SelectObject(&black);
        pDC->Polygon(tri, 3);
        pDC->SelectObject(&white);

        pDC->TextOut(srcL + 8, cy + 10, CString(_T("uPulse")));
    }

    // =========================================================
    // 2) Circuit principal (sans branche de gauche)
    // =========================================================
    pDC->SelectObject(&penWire);
    pDC->SelectObject(&white);

    // Bus haut : commence au tap
    pDC->MoveTo(xTap, yBus);
    pDC->LineTo(xRight, yBus);

    // Descente à droite
    pDC->MoveTo(xRight, yBus);
    pDC->LineTo(xRight, yBottom);

    // Retour bas : revient au tap
    pDC->MoveTo(xRight, yBottom);
    pDC->LineTo(xTap, yBottom);

    // =========================================================
    // 3) Branche PWM : bus -> haut cercle ; bas cercle -> retour bas
    // =========================================================
    pDC->MoveTo(xTap, yBus);
    pDC->LineTo(xTap, cy - r);

    pDC->MoveTo(xTap, cy + r);
    pDC->LineTo(xTap, yBottom);

    // =========================================================
    // 4) Noeud central (point noir)
    // =========================================================
    pDC->SelectObject(&black);
    pDC->Ellipse(nodeX - 5, nodeY - 5, nodeX + 5, nodeY + 5);
    pDC->SelectObject(&white);

    // =========================================================
    // 5) Branche condensateur : FILS seulement (symbole dessiné par ctrC)
    // IMPORTANT : on coupe le fil pour ne pas traverser les plaques
    // (doit correspondre à CKondensatorDesign: plateH=10, gap=10 => bottom = y0+30)
    // =========================================================
    const int yCapTop = orgC.y;
    const int yCapBottom = orgC.y + 30;

    // du noeud vers le haut du condensateur
    pDC->MoveTo(nodeX, nodeY);
    pDC->LineTo(nodeX, yCapTop);

    // après le condensateur vers le bas
    pDC->MoveTo(nodeX, yCapBottom);
    pDC->LineTo(nodeX, yBottom);

    // Noeud bas (point noir)
    pDC->SelectObject(&black);
    pDC->Ellipse(nodeX - 5, yBottom - 5, nodeX + 5, yBottom + 5);
    pDC->SelectObject(&white);
}
*/
void CProjectDomiDlg::drawSchaltplan(CDC* pDC)
{
    if (!pDC) return;

    CBrush white(RGB(255, 255, 255));
    CBrush black(RGB(0, 0, 0));
    CPen penWire(PS_SOLID, 2, RGB(0, 0, 0));
    CPen penFrame(PS_SOLID, 1, RGB(210, 210, 210));

    const int yBus = org.y;
    const int yBottom = org.y + 120;
    const int xRight = orgC.x + 260;

    const int nodeX = orgC.x;
    const int nodeY = yBus;

    // ===================== DC-DC =====================
    const int srcL = org.x - 140;
    const int srcR = org.x - 20;
    const int srcT = yBus - 20;
    const int srcB = yBus + 140;

    // --- DC-DC: algo robuste pour centrer le rond sur la branche ---
    const int r = 30;               // rayon du cercle PWM
    const int pad = 10;             // marge intérieure dans le cadre gris
    const double kTap = 0.50;       // 0.50 = centre, (0.55 un peu à droite, 0.45 un peu à gauche)

    // 1) position de la branche (xTap) en % de la largeur de la boîte
    int xTap = srcL + (int)((srcR - srcL) * kTap + 0.5);

    // 2) clamp pour que le cercle reste dans la boîte
    if (xTap < srcL + pad + r) xTap = srcL + pad + r;
    if (xTap > srcR - pad - r) xTap = srcR - pad - r;

    // 3) centre du rond = branche
    const int cx = xTap;

    // 4) centre vertical du rond (robuste + clamp)
    int cy = srcT + (srcB - srcT) / 2;
    if (cy < srcT + pad + r) cy = srcT + pad + r;
    if (cy > srcB - pad - r) cy = srcB - pad - r;

    pDC->SetBkMode(TRANSPARENT);
    pDC->SetTextColor(RGB(0, 0, 0));

    // Cadre léger
    pDC->SelectObject(&white);
    pDC->SelectObject(&penFrame);
    pDC->Rectangle(org.x - 160, org.y - 90, orgC.x + 320, org.y + 170);

    // ===== DC-DC block =====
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

        // cercle centré sur la branche
        pDC->Ellipse(cx - r, cy - r, cx + r, cy + r);

        // signal carré interne (centré sur cx/cy)
        pDC->MoveTo(cx - 20, cy + 12);
        pDC->LineTo(cx - 20, cy - 12);
        pDC->LineTo(cx - 7, cy - 12);
        pDC->LineTo(cx - 7, cy + 12);
        pDC->LineTo(cx + 7, cy + 12);
        pDC->LineTo(cx + 7, cy - 12);
        pDC->LineTo(cx + 20, cy - 12);

        // texte DC-DC
        pDC->SetTextColor(RGB(170, 170, 170));
        pDC->TextOut(srcL + 12, srcB - 28, CString(_T("DC-DC")));
        pDC->SetTextColor(RGB(0, 0, 0));

        // flèche uPulse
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

        // --- Texte vertical "uPulse" à 90° anti-horaire ---
        {
            // 1) Récupérer une base de font (celle du système) puis la modifier
            LOGFONT lf{};
            CFont* pOldFont = nullptr;

            // Base : font GUI par défaut
            CFont* pGuiFont = CFont::FromHandle((HFONT)GetStockObject(DEFAULT_GUI_FONT));
            if (pGuiFont)
                pGuiFont->GetLogFont(&lf);
            else
                ::GetObject((HFONT)GetStockObject(DEFAULT_GUI_FONT), sizeof(lf), &lf);

            // 2) Rotation : 90° CCW (0.1° units)
            lf.lfEscapement = 900;     // 90° anti-horaire
            lf.lfOrientation = 900;

            // Optionnel : un peu plus petit si besoin
            // lf.lfHeight = -14;

            CFont rotFont;
            rotFont.CreateFontIndirect(&lf);

            pOldFont = pDC->SelectObject(&rotFont);

            // 3) Dessiner
            pDC->SetBkMode(TRANSPARENT);
            pDC->TextOut(srcL + 5, cy + 25, CString(_T("uPulse")));

            // 4) Restore
            pDC->SelectObject(pOldFont);
        }
    }

    // ===================== Circuit principal =====================
    pDC->SelectObject(&penWire);
    pDC->SelectObject(&white);

    // Fil haut
    pDC->MoveTo(xTap, yBus);
    pDC->LineTo(xRight, yBus);

    // ✅ BRANCHE DROITE : couper autour du corps fixe de la résistance
    if (ctrR)
    {
        const int bodyH = 40;   // doit matcher WiderstandDesign vertical
        const int gap = -1;      // marge anti-gap (pen 2px)

        int bodyTop = ctrR->getOrg().y - bodyH;
        int bodyBot = ctrR->getOrg().y;

        int cutTop = bodyTop - gap;
        int cutBot = bodyBot + gap;

        if (cutTop < yBus)    cutTop = yBus;
        if (cutBot > yBottom) cutBot = yBottom;

        pDC->MoveTo(xRight, yBus);
        pDC->LineTo(xRight, cutTop);

        pDC->MoveTo(xRight, cutBot);
        pDC->LineTo(xRight, yBottom);
    }
    else
    {
        pDC->MoveTo(xRight, yBus);
        pDC->LineTo(xRight, yBottom);
    }

    // Fil bas
    pDC->MoveTo(xRight, yBottom);
    pDC->LineTo(xTap, yBottom);

    // ===================== Branche PWM (centrée) =====================
    pDC->MoveTo(xTap, yBus);
    pDC->LineTo(xTap, cy - r);

    pDC->MoveTo(xTap, cy + r);
    pDC->LineTo(xTap, yBottom);

    // ===================== Noeud central =====================
    pDC->SelectObject(&black);
    pDC->Ellipse(nodeX - 5, nodeY - 5, nodeX + 5, nodeY + 5);
    pDC->SelectObject(&white);

    // ===================== Branche condensateur (pilot-like) =====================
    if (ctrC)
    {
        const int capY = ctrC->getOrg().y;
        const int hotH = ctrC->getHotHeight();

        const int yUpperBottom = capY - hotH / 6; // bas plaque haute
        const int yLowerTop = capY + hotH / 6; // haut plaque basse

        const int gap = 2; // marge anti-dépassement

        pDC->MoveTo(nodeX, nodeY);
        pDC->LineTo(nodeX, yUpperBottom - gap);

        pDC->MoveTo(nodeX, yLowerTop + gap);
        pDC->LineTo(nodeX, yBottom);
    }
    else
    {
        pDC->MoveTo(nodeX, nodeY);
        pDC->LineTo(nodeX, yBottom);
    }

    // Noeud bas
    pDC->SelectObject(&black);
    pDC->Ellipse(nodeX - 5, yBottom - 5, nodeX + 5, yBottom + 5);
    pDC->SelectObject(&white);
}
void CProjectDomiDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
    if (nFlags & MK_LBUTTON)
    {
        // récupère le controller dont le hotspot est actif
        cPtr = m.getCtrPtr(point);
    }
    CDialogEx::OnLButtonDown(nFlags, point);
}

void CProjectDomiDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
    cPtr = nullptr;
    CDialogEx::OnLButtonUp(nFlags, point);
}

void CProjectDomiDlg::OnMouseMove(UINT nFlags, CPoint point)
{
    if ((nFlags & MK_LBUTTON) && cPtr)
    {
        CClientDC dc(this);

        // update controller (position + valeur)
        cPtr->calcActualValue(point, &dc);

        // redraw
        drawSchaltplan(&dc);
        m.calcModel(&dc);
    }

    CDialogEx::OnMouseMove(nFlags, point);
}