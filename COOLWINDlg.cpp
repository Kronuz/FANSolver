// COOLWINDlg.cpp : implementation file
//

#include "stdafx.h"
#include "COOLWIN.h"
#include "COOLWINDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CCOOLWINDlg dialog
/*CCOOLWINDlg::CCOOLWINDlg(UNIT nIDTemplate, CWnd *pParentWnd=NULL)
	: CDialog(nIDTemplate, pParentWnd)
{
	//{{AFX_DATA_INIT(CCOOLWINDlg)
	m_ecuacion = _T("");
	m_resultado = _T("");
	m_XValue = _T("");
	m_YValue = _T("");
	m_LimInf = _T("");
	m_LimSup = _T("");
	m_MaxErr = _T("");
	//}}AFX_DATA_INIT
	// Note that LoadIcon does not require a subsequent DestroyIcon in Win32
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	m_hDIB=NULL;
	m_palDIB=NULL;
}*/
CCOOLWINDlg::CCOOLWINDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CCOOLWINDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CCOOLWINDlg)
	m_ecuacion = _T("");
	m_resultado = _T("");
	m_XValue = _T("");
	m_YValue = _T("");
	m_LimInf = _T("");
	m_LimSup = _T("");
	m_MaxErr = _T("");
	//}}AFX_DATA_INIT
	// Note that LoadIcon does not require a subsequent DestroyIcon in Win32
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	m_hDIB=NULL;
	m_palDIB=NULL;
	hay_ecuacion=TRUE;
}
CCOOLWINDlg::~CCOOLWINDlg() {
	if (m_hDIB != NULL)
		::GlobalFree((HGLOBAL) m_hDIB);
	if (m_palDIB != NULL)
		delete m_palDIB;
	hay_ecuacion=FALSE;
//	Shell_NotifyIcon (NIM_DELETE, &tnd);
}
void CCOOLWINDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CCOOLWINDlg)
	DDX_Control(pDX, IDC_ITERACION, m_iteracion);
	DDX_Control(pDX, IDC_EDIT1, m_eqedit);
	DDX_Text(pDX, IDC_EDIT1, m_ecuacion);
	DDV_MaxChars(pDX, m_ecuacion, 50);
	DDX_Text(pDX, IDC_EDIT2, m_resultado);
	DDX_Text(pDX, IDC_XVALUE, m_XValue);
	DDX_Text(pDX, IDC_YVALUE, m_YValue);
	DDX_Text(pDX, IDC_LIMINF_EDIT, m_LimInf);
	DDX_Text(pDX, IDC_LIMSUP_EDIT, m_LimSup);
	DDX_Text(pDX, IDC_ERROR_EDIT, m_MaxErr);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CCOOLWINDlg, CDialog)
	//{{AFX_MSG_MAP(CCOOLWINDlg)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_WM_ERASEBKGND()
//	ON_BN_CLICKED(IDC_BUTTON1, OnGraph)
	ON_WM_LBUTTONUP()
	ON_WM_PALETTECHANGED()
	ON_WM_QUERYNEWPALETTE()
	ON_EN_CHANGE(IDC_EDIT1, OnChangeEdit)
	ON_WM_LBUTTONDBLCLK()
	ON_WM_SETCURSOR()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONDBLCLK()
	ON_WM_RBUTTONUP()
	ON_WM_CTLCOLOR()
	ON_WM_ACTIVATE()
	ON_EN_CHANGE(IDC_LIMINF_EDIT, OnChangeLiminfEdit)
	ON_EN_CHANGE(IDC_LIMSUP_EDIT, OnChangeLimsupEdit)
//	ON_BN_CLICKED(IDOK, OnOk)
//	ON_MESSAGE(TRAY_CALLBACK, OnTrayCallback)
	ON_EN_CHANGE(IDC_ERROR_EDIT, OnChangeErrorEdit)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCOOLWINDlg message handlers
/*void CCOOLWINDlg::OnTrayCallback(WPARAM wParam, LPARAM lParam)
{
	UINT uID;
	UINT uMouseMsg;
	
	uID = (UINT)wParam;
	uMouseMsg = (UINT)lParam;
	CRect lRect;
	GetWindowRect(&lRect);
	if (uMouseMsg == WM_LBUTTONDOWN) {
		if (uID == (UINT)IDI_WINLOGO) {
			ShowWindow(SW_SHOW);
			SetForegroundWindow();
		}
		
	}
}/**/
void CCOOLWINDlg::termina()
{
	if (m_hDIB != NULL)
		::GlobalFree((HGLOBAL) m_hDIB);
	if (m_palDIB != NULL)
		delete m_palDIB;
//	Shell_NotifyIcon (NIM_DELETE, &tnd);
	exit(1);
}

BOOL CCOOLWINDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon
  ModifyStyleEx(WS_EX_APPWINDOW, WS_EX_TOOLWINDOW);
	/////////////////////////////////////////////////////////////
 m_redraw=FALSE;
 m_desactivada=FALSE;
 m_asking=FALSE;
 m_Mpressed=FALSE;
 m_olddes=FALSE;
 m_moving=FALSE;
 m_mined=FALSE;
 m_EQOK=FALSE;
 m_gracur=ASK;
 BGraAsk.selected=TRUE;
 m_onpan=FALSE;
 m_tozoom=FALSE;
 m_nomove=FALSE;
 m_cur=0;
 m_lined=FALSE;
 m_baseX=125;
 m_baseY=75;
 m_Yescala=3;
 m_Xescala=3;
 m_LimSup="0";
 m_LimInf="0";
 m_MaxErr="0.000001";
 oldpx=oldpy=0;
 pix1=pix2=0;
 UpdateData(FALSE);
	
	// TODO: Add extra initialization here
/*	lstrcpyn (tnd.szTip, "Programa de Fundamentos de Análisis Numérico", sizeof (tnd.szTip));
	tnd.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP;
	tnd.uID = (UINT)IDI_WINLOGO;
	tnd.cbSize = sizeof (NOTIFYICONDATA);
	tnd.hWnd = this->GetSafeHwnd();
	tnd.uCallbackMessage = TRAY_CALLBACK;
	tnd.hIcon = m_hIcon;
	Shell_NotifyIcon (NIM_ADD, &tnd);
	APPBARDATA appbar;
	appbar.cbSize=sizeof(APPBARDATA);
	appbar.hWnd = this->GetSafeHwnd();
	SHAppBarMessage(ABM_REMOVE, &appbar); 
/**/
	CRect lRect;
	GetWindowRect(&lRect);
	m_Grafica=FALSE;	
    MoveWindow(	lRect.left,
				lRect.top,
				300, 200);
	CFile file;
	CFile fileB;
	char arch[10];
	strcpy(arch,"BACK.BMP");
	if (!file.Open((LPCTSTR)arch, CFile::modeRead)) 
		exit(1);
	strcpy(arch,"BARS.BMP");
	if (!fileB.Open((LPCTSTR)arch, CFile::modeRead))
		exit(1);

	// replace calls to Serialize with ReadDIBFile function
	m_hDIB = ::ReadDIBFile(file);
	m_hBARS= ::ReadDIBFile(fileB);

	if(m_hBARS==NULL) {
		MessageBox("No se puede leer un archivo.(3)\nEl programa se cerrara.","Error!",MB_ICONSTOP);
		termina();
	}
	else if(m_hDIB==NULL) {
		MessageBox("No se puede leer un archivo.(4)\nEl programa se cerrara.","Error!",MB_ICONSTOP);
		termina();
	}
	else {
		m_palDIB = new CPalette;
		if (m_palDIB == NULL)
		{
			// we must be really low on memory
			::GlobalFree((HGLOBAL) m_hDIB);
			m_hDIB = NULL;
			MessageBox("No hay memoria suficiente.\nEl programa se cerrara.","Error!",MB_ICONSTOP);
		}
		if (::CreateDIBPalette(m_hDIB, m_palDIB) == NULL)
		{
			// DIB may not have a palette
			delete m_palDIB;
			m_palDIB = NULL;
			MessageBox("No existe una paleta.\nEl programa se cerrara.","Error!",MB_ICONSTOP);
		}
	}
	CRect lActivo;
	CRect lActivoB;
	CRect lInactivo;
	CRect lDC;
	
	lActivo.top=64;
	lDC.top=3;
	lActivo.bottom=lActivo.top+8;
	lInactivo.top=lActivo.bottom+1;
	lInactivo.bottom=lInactivo.top+8;
	lDC.bottom=lDC.top+8;

	lActivo.left=0;
	lDC.left=6;
	lActivo.right=lActivo.left+8;
	lDC.right=lDC.left+8;
	lInactivo.left=lActivo.left;
	lInactivo.right=lActivo.right;
	BSys.Inicia(&lActivo,&lInactivo,&lDC);

	lActivo.left=9;
	lDC.left=269;
	lActivo.right=lActivo.left+8;
	lDC.right=lDC.left+8;
	lInactivo.left=lActivo.left;
	lInactivo.right=lActivo.right;
	BMin.Inicia(&lActivo,&lInactivo,&lDC);

	lActivo.left=18;
	lDC.left=279;
	lActivo.right=lActivo.left+8;
	lDC.right=lDC.left+8;
	lInactivo.left=lActivo.left;
	lInactivo.right=lActivo.right;
	BMax.Inicia(&lActivo,&lInactivo,&lDC);

	lActivo.left=27;
	lDC.left=289;
	lActivo.right=lActivo.left+8;
	lDC.right=lDC.left+8;
	lInactivo.left=lActivo.left;
	lInactivo.right=lActivo.right;
	BClose.Inicia(&lActivo,&lInactivo,&lDC);
/////////////////////////////////////////////////
	lActivo.top=65;
	lDC.left=307;
	lActivo.bottom=lActivo.top+31;
	lDC.right=lDC.left+31;

	lActivo.left=45;
	lDC.top=20;
	lActivo.right=lActivo.left+31;
	lDC.bottom=lDC.top+31;
	BGraMove.Inicia(&lActivo,&lDC,FALSE);

	lActivo.left=77;
	lDC.top=52;
	lActivo.right=lActivo.left+31;
	lDC.bottom=lDC.top+31;
	BGraZoom.Inicia(&lActivo,&lDC,FALSE);

	lActivo.left=109;
	lDC.top=84;
	lActivo.right=lActivo.left+31;
	lDC.bottom=lDC.top+31;
	BGraAsk.Inicia(&lActivo,&lDC,FALSE);

///////////////////////////////////////////////////////
	lActivo.top=82;
	lDC.left=350;
	lActivo.bottom=lActivo.top+22;
	lInactivo.top=lActivo.bottom+1;
	lInactivo.bottom=lInactivo.top+22;
	lActivoB.top=lInactivo.bottom+1;
	lActivoB.bottom=lActivoB.top+22;
	lDC.right=lDC.left+44;
	
	lActivo.left=0;
	lDC.top=10;
	lActivo.right=lActivo.left+44;
	lInactivo.left=lActivo.left;
	lInactivo.right=lActivo.right;
	lActivoB.left=lActivo.left;
	lActivoB.right=lActivo.right;
	lDC.bottom=lDC.top+22;
	BAGra.Inicia(&lActivoB,&lInactivo,&lDC);
	BGra.Inicia(&lActivo,&lInactivo,&lDC);

	lActivo.top=160;
	lDC.left=189;
	lActivo.bottom=lActivo.top+24;
	lInactivo.top=lActivo.bottom+1;
	lInactivo.bottom=lInactivo.top+24;
	lActivoB.top=lInactivo.bottom+1;
	lActivoB.bottom=lActivoB.top+24;
	lDC.right=lDC.left+79;
	
	lActivo.left=231;
	lDC.top=121;
	lActivo.right=lActivo.left+79;
	lInactivo.left=lActivo.left;
	lInactivo.right=lActivo.right;
	lActivoB.left=lActivo.left;
	lActivoB.right=lActivo.right;
	lDC.bottom=lDC.top+24;
	BASolve.Inicia(&lActivoB,&lInactivo,&lDC);
	BSolve.Inicia(&lActivo,&lInactivo,&lDC);
///////////////////////////////////////////
	lActivo.top=65;
	lActivo.left=141;
	lActivo.bottom=lActivo.top+15;
	lActivo.right=lActivo.left+89;
	lDC.top=35;
	lDC.left=188;
	lDC.bottom=lDC.top+15;
	lDC.right=lDC.left+89;
	BM1.Inicia(&lActivo,&lDC); 

	lActivo.top=lActivo.top+48;
	lActivo.left=141;
	lActivo.bottom=lActivo.top+15;
	lActivo.right=lActivo.left+89;
	lDC.top=lDC.top+16;
	lDC.left=188;
	lDC.bottom=lDC.top+15;
	lDC.right=lDC.left+89;
	BM2.Inicia(&lActivo,&lDC);

	lActivo.top=lActivo.top+48;
	lActivo.left=141;
	lActivo.bottom=lActivo.top+15;
	lActivo.right=lActivo.left+89;
	lDC.top=lDC.top+16;
	lDC.left=188;
	lDC.bottom=lDC.top+15;
	lDC.right=lDC.left+89;
	BM3.Inicia(&lActivo,&lDC);

	lActivo.top=65;
	lActivo.left=231;
	lActivo.bottom=lActivo.top+15;
	lActivo.right=lActivo.left+89;
	lDC.top=lDC.top+16;
	lDC.left=188;
	lDC.bottom=lDC.top+15;
	lDC.right=lDC.left+89;
	BM4.Inicia(&lActivo,&lDC);

	lActivo.top=lActivo.top+48;
	lActivo.left=231;
	lActivo.bottom=lActivo.top+15;
	lActivo.right=lActivo.left+89;
	lDC.top=lDC.top+16;
	lDC.left=188;
	lDC.bottom=lDC.top+15;
	lDC.right=lDC.left+89;
	BM5.Inicia(&lActivo,&lDC);

	lActivo.top=152;
	lActivo.left=0;
	lActivo.bottom=lActivo.top+23;
	lActivo.right=lActivo.left+23;
	lDC.top=171;
	lDC.left=273;
	lDC.bottom=lDC.top+23;
	lDC.right=lDC.left+23;
	BMG.Inicia(&lActivo,&lDC);
	
	BM1.selected=TRUE;
	m_metodo=1;
	
	m_eqedit.BringWindowToTop();
	return TRUE;  // return TRUE  unless you set the focus to a control
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.
/*void CCOOLWINDlg::PutPixel(CClientDC *dc, int x, int y, COLORREF color)
{
	x=x+m_baseX+340;
	y=m_baseY-y+40;
	if(x<340||x>588||y<40||y>188) return;
	if(m_lined==TRUE) {
		if(!oldpx||!oldpy) dc->MoveTo(x,y);
		else dc->MoveTo(oldpx,oldpy);
		oldpx=x;
		oldpy=y;
		dc->LineTo(x,y);
	}
	else dc->SetPixel(x,y,color);
}*/
void CCOOLWINDlg::PutPixel(CClientDC *dc, int x, int y, COLORREF color)
{
	x=x+m_baseX+340;
	y=m_baseY-y+40;
	int toret=FALSE;
	if(x<340||x>588||y<40||y>188) toret=TRUE;
	if(x<340) x=340;
	if(x>588) x=588;
	if(y<40) y=40;
	if(y>188) y=188;
	if(!oldpx||!oldpy) dc->MoveTo(x,y);
	else dc->MoveTo(oldpx,oldpy);
	oldpx=x;
	oldpy=y;
	if(m_lined==TRUE) dc->LineTo(x,y);
	else dc->SetPixel(x,y,color);
}
void CCOOLWINDlg::DrawAxes()
{
  CClientDC dc(this);
  CRect rcDIB;
  rcDIB.top = 40;
  rcDIB.left = 340;
  rcDIB.right = 589;
  rcDIB.bottom = 189;
  ::PaintDIB(dc.m_hDC, &rcDIB, m_hDIB,
  	&rcDIB, m_palDIB);
  int xx1=-m_baseX;
  int xx2=xx1+250;
  int yy1=m_baseY-150;
  int yy2=m_baseY;
  COLORREF col = RGB(0,255,0);
  for(int x=xx1;x<xx2;x++)
	PutPixel(&dc,x,0,col);
  for(int y=yy1;y<yy2;y++)
	PutPixel(&dc,0,y,col);
  ReleaseDC(&dc);
}
void CCOOLWINDlg::DrawGraf(arbol &EQ, COLORREF col, BOOL Axes)
{
  if(m_Grafica==FALSE) return;
  if(m_mined==TRUE) return;
  if(Axes==TRUE) {
	  if(m_lined==TRUE) {
		m_lined=FALSE;
		DrawAxes();
		m_lined=TRUE;
	  }
	  else DrawAxes();
  }
  oldpx=oldpy=0;
  if(m_EQOK==TRUE) {
	CClientDC dc(this);
	CPen Pen;
	if(!Pen.CreatePen( PS_SOLID, 1, col)) {
		MessageBox("No se puede generar una pluma.\nEl programa se cerrara.","Error!",MB_ICONSTOP);
		OnCancel();
	}
	if(!dc.SelectObject(&Pen)) {
		MessageBox("No se puede seleccionar la pluma.\nEl programa se cerrara.","Error!",MB_ICONSTOP);
		OnCancel();
	}
	int xx1=-m_baseX;
	int xx2=xx1+250;
	double evaluado;
	double fnx,nx;
	for(int x=xx1;x<xx2;x++) {
		if(m_Xescala>0) {
			if(m_Yescala>0) {
				fnx=eval(EQ, nx=(double)x/(double)m_Xescala);
				evaluado=fnx*(double)m_Yescala;
			}
			else if(m_Yescala<0) {
				fnx=eval(EQ, nx=(double)x/(double)m_Xescala);
				evaluado=fnx/(double)-m_Yescala;
			}
		}
		else if(m_Xescala<0) {
			if(m_Yescala>0) {
				fnx=eval(EQ, nx=(double)x*(double)-m_Xescala);
				evaluado=fnx*(double)m_Yescala;
			}
			else if(m_Yescala<0) {
				fnx=eval(EQ, nx=(double)x*(double)-m_Xescala);
				evaluado=fnx/(double)-m_Yescala;
			}
		}
		if(!QERR) {
			double trata = (double)m_baseY-evaluado;
			//if(trata>=0&&trata<=148) 
			if(trata>=-200&&trata<=400) 
				PutPixel(&dc,x,(int)ceil(evaluado),col);
			else oldpx=oldpy=0;
		}
		else oldpx=oldpy=0;
	}
//	if(m_lined==TRUE) {
		int i;
		for(i=340;i<589;i++) 
			dc.SetPixel(i,40,0);
		for(i=40;i<189;i++) {
			dc.SetPixel(340,i,0);
			dc.SetPixel(588,i,0);
		}
		for(i=340;i<589;i++)
			dc.SetPixel(i,188,0);
//	}
	DeleteObject(Pen);
	ReleaseDC(&dc);
  }
}
CSize CCOOLWINDlg::EQsize(CClientDC *dc, int fs, arbol *A) {
	CFont Fuente;
	Fuente.CreateFont(fs,0,0,0,400,FALSE,FALSE,FALSE,ANSI_CHARSET,
					  OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
					  DEFAULT_QUALITY, DEFAULT_PITCH|FF_SWISS,
					  "Courier");
	CFont *pOldFont=dc->SelectObject(&Fuente);
	
	CSize tsize1, tsize2, tsizet;
	CString Texto;
	char Num[2];
	int ofs=fs;

	tsize1.cx=0;	tsize1.cy=0;
	tsize2.cx=0;	tsize2.cy=0;

    if(A->left) tsize1=EQsize(dc,fs,A->left);
	Num[0]=A->valor;
	Num[1]=0;
	Texto=Num;
	switch(A->valor) {
		case '*': Texto="·"; break;
		case 's': Texto="sen "; break;
		case 'c': Texto="cos "; break;
		case 't': Texto="tan "; break;
		case 'l': Texto="log "; break;
		case 'n': Texto="ln "; break;
		case 'f': Texto="IND!"; break;
	}
	if(A->valor>='A'&&A->valor<='Z') Texto=TXTVALS[A->valor-'A'];
	tsizet=dc->GetOutputTextExtent( Texto );
	if(A->valor=='e'&&A->left) {
		if(A->left->valor=='*'||A->left->valor=='/'||A->left->valor=='+'||
			A->left->valor=='l'||A->left->valor=='n'||A->left->valor=='s'||
			A->left->valor=='c'||A->left->valor=='t') {
			Texto="(";
			tsize1.cx+=(dc->GetOutputTextExtent( Texto ).cx)*2;
			tsize1.cy+=4;
		}
		fs-=2;
	    tsize1=EQsize(dc,fs,A->left);
		fs+=2;
		tsize1.cy+=(fs/2);
	}
	if(A->valor=='g'||A->valor=='+') tsizet.cx+=2;
	if(A->valor=='^') {
		fs-=2;
		tsizet.cx=0;
		tsizet.cy=0;
	}
	if(A->valor=='*'||A->valor=='+'||A->valor=='/') {
		tsizet.cy=0;
		if(A->valor=='*')tsizet.cx/=2;
	}
	if(A->right) tsize2=EQsize(dc,fs,A->right);
	if(A->valor=='+') {
		if(A->right->valor=='g') tsizet.cx=0;
		if(A->right->valor=='+'||A->right->valor=='-') 
			if(A->right->left->valor=='g') tsizet.cx=0;

		if(tsize1.cy>ofs*2+5&&A->left->valor=='/') {
			tsize1.cx+=ofs;
			tsize1.cy+=4;
		}
		if(tsize2.cy>ofs*2+5&&A->right->valor=='/') {
			tsize2.cx+=ofs;
			tsize2.cy+=4;
		}
	}
	if(A->valor=='^') {
		if(A->left->valor=='*'||A->left->valor=='/'||A->left->valor=='+'||
			A->left->valor=='l'||A->left->valor=='n'||A->left->valor=='s'||
			A->left->valor=='c'||A->left->valor=='t') {
			tsize1.cx+=ofs;
			tsize1.cy+=2;
		}
		if(A->right->valor=='*'||A->right->valor=='/'||A->right->valor=='+') {
			tsize2.cx+=ofs;
			tsize2.cy+=2;
		}
		fs+=2;
		tsize2.cy+=(tsize1.cy-ofs/2);
	}
	if(A->valor=='*') {
		if(A->left->valor=='+'||A->left->valor=='s'||A->left->valor=='c'||
			A->left->valor=='t'||A->left->valor=='l'||A->left->valor=='n') {
			tsize1.cx+=ofs;
			tsize1.cy+=4;
		}
		if(A->right->valor=='+'||A->right->valor=='s'||A->right->valor=='c'||
			A->right->valor=='t'||A->right->valor=='l'||A->right->valor=='n') {
			tsize2.cx+=ofs;
			tsize2.cy+=4;
		}
	}
	if(A->valor=='s'||A->valor=='c'||A->valor=='t'||A->valor=='l'||A->valor=='n') 
		if(tsize1.cy>ofs*2||A->left->valor=='+'||
			A->left->valor=='s'||A->left->valor=='c'||A->left->valor=='t'||
			A->left->valor=='l'||A->left->valor=='n') {
			tsize1.cx+=ofs;
			tsize1.cy+=4;
		}
	if(A->valor=='/') {
		tsizet.cy=3;
		tsizet+=(tsize1+tsize2);
		if(tsize1.cx>tsize2.cx) tsizet.cx=tsize1.cx;
		else tsizet.cx=tsize2.cx;
		tsizet.cx+=2;
	}
	else {
		if(!((A->valor>='A'&&A->valor<='Z')||(A->valor>='0'&&A->valor<='9')||A->valor=='x')) {
			if(A->left&&A->right) {
				tsizet+=(tsize1+tsize2);
				if(tsize1.cy>tsize2.cy) tsizet.cy=tsize1.cy;
				else tsizet.cy=tsize2.cy;
				//if(A->valor=='*') tsizet.cx-=(fs/2);
			}
			else if(A->left) {
				tsizet+=(tsize1+tsize2); ////////////////////////
				tsizet.cy=tsize1.cy;
			}
		}
		else tsizet+=(tsize1+tsize2); ////////////////////////
	}
	dc->SelectObject(pOldFont);
	DeleteObject(Fuente);
	return tsizet;
}
void CCOOLWINDlg::EQpaint(CClientDC *dc, int fs, int x, int y, arbol *A) {
	CFont Fuente;
	Fuente.CreateFont(fs,0,0,0,400,FALSE,FALSE,FALSE,ANSI_CHARSET,
					  OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
					  DEFAULT_QUALITY, DEFAULT_PITCH|FF_SWISS,
					  "Courier");
	CFont *pOldFont=dc->SelectObject(&Fuente);
	int ofs=fs;
	CSize tsize1, tsize2, tsizet, tsizem1,tsizem2,tsizem;
	CString Texto;
	char Num[2];

	tsize1.cx=0;	tsize1.cy=0;
	tsize2.cx=0;	tsize2.cy=0;

    if(A->left) tsize1=EQsize(dc,fs,A->left);
	Num[0]=A->valor;
	Num[1]=0;
	Texto=Num;
	switch(A->valor) {
		case '*': Texto="·"; break;
		case 's': Texto="sen "; break;
		case 'c': Texto="cos "; break;
		case 't': Texto="tan "; break;
		case 'l': Texto="log "; break;
		case 'n': Texto="ln "; break;
		case 'f': Texto="IND!"; break;
	}
	if(A->valor>='A'&&A->valor<='Z') Texto=TXTVALS[A->valor-'A'];
	tsizet=dc->GetOutputTextExtent( Texto );
		if(A->valor=='e'&&A->left) {
			if(A->left->valor=='*'||A->left->valor=='/'||A->left->valor=='+'||
			A->left->valor=='l'||A->left->valor=='n'||A->left->valor=='s'||
			A->left->valor=='c'||A->left->valor=='t') {
			Texto="(";
			tsize1.cx+=(dc->GetOutputTextExtent( Texto ).cx)*2;
			tsize1.cy+=4;
		}
		fs-=2;
	    tsize1=EQsize(dc,fs,A->left);
		fs+=2;
		tsize1.cy+=(fs/2);
	}
	if(A->valor=='g'||A->valor=='+') tsizet.cx+=2;
	if(A->valor=='^') {
		fs-=2;
		tsizet.cx=0;
		tsizet.cy=0;
	}
	if(A->valor=='*'||A->valor=='+'||A->valor=='/') {
		tsizet.cy=0;
		if(A->valor=='*')tsizet.cx/=2;
	}
	if(A->right) tsize2=EQsize(dc,fs,A->right);
	if(A->valor=='+') {
		//if(A->right->valor=='g') tsizet.cx=0;
		if(A->right->valor=='g') tsizet.cx=0;
		if(A->right->valor=='+'||A->right->valor=='-') 
			if(A->right->left->valor=='g') tsizet.cx=0;
		if(tsize1.cy>ofs*2+5&&A->left->valor=='/') {
			tsize1.cx+=ofs;
			tsize1.cy+=4;
		}
		if(tsize2.cy>ofs*2+5&&A->right->valor=='/') {
			tsize2.cx+=ofs;
			tsize2.cy+=4;
		}
	}
	if(A->valor=='^') {
		if(A->left->valor=='*'||A->left->valor=='/'||A->left->valor=='+'||
			A->left->valor=='l'||A->left->valor=='n'||A->left->valor=='s'||
			A->left->valor=='c'||A->left->valor=='t') {
			tsize1.cx+=ofs;
			tsize1.cy+=2;
		}
		if(A->right->valor=='*'||A->right->valor=='/'||A->right->valor=='+') {
			tsize2.cx+=ofs;
			tsize2.cy+=2;
		}
		fs+=2;
		tsize2.cy+=(tsize1.cy-ofs/2);
	}
	if(A->valor=='*') {
		if(A->left->valor=='+'||A->left->valor=='s'||A->left->valor=='c'||
			A->left->valor=='t'||A->left->valor=='l'||A->left->valor=='n') {
			tsize1.cx+=ofs;
			tsize1.cy+=4;
		}
		if(A->right->valor=='+'||A->right->valor=='s'||A->right->valor=='c'||
			A->right->valor=='t'||A->right->valor=='l'||A->right->valor=='n') {
			tsize2.cx+=ofs;
			tsize2.cy+=4;
		}
	}
	if(A->valor=='s'||A->valor=='c'||A->valor=='t'||A->valor=='l'||A->valor=='n')
		if(tsize1.cy>ofs*2||A->left->valor=='+'||
			A->left->valor=='s'||A->left->valor=='c'||A->left->valor=='t'||
			A->left->valor=='l'||A->left->valor=='n') {
			tsize1.cx+=ofs;
			tsize1.cy+=4;
		}

	int majorx, majory;
	int sx, sy;
	if(A->valor=='h') EQpaint(dc,ofs,x,y,A->left);
	else if(A->valor=='s'||A->valor=='c'||A->valor=='t'||A->valor=='l'||A->valor=='n'||A->valor=='f') {
		switch(A->valor) {
			case 's': Texto="sen "; break;
			case 'c': Texto="cos "; break;
			case 't': Texto="tan "; break;
			case 'l': Texto="log "; break;
			case 'n': Texto="ln "; break;
			case 'f': Texto="IND!"; break;
		}
		if(tsizet.cy>tsize1.cy) majory=tsizet.cy;
		else majory=tsize1.cy;
		sx=x;
		sy=y-(majory-tsizet.cy)/2-ofs;
		dc->SetTextColor(RGB(255,255,0));
		dc->TextOut(sx,sy,Texto);
		if(A->valor!='f') {
			sx+=tsizet.cx;
			sy=y-(majory-tsize1.cy)/2;
			if(A->valor=='s'||A->valor=='c'||A->valor=='t'||A->valor=='l'||A->valor=='n') 
				if(tsize1.cy>ofs*2||A->left->valor=='+'||
					A->left->valor=='s'||A->left->valor=='c'||A->left->valor=='t'||
					A->left->valor=='l'||A->left->valor=='n') {
					sx+=(ofs/2);
					sy-=2;
					for(int i=1;i<=tsize1.cy;i++) {
						dc->SetPixel(x+tsizet.cx+1,sy+3-i,RGB(255,255,0));
						dc->SetPixel(x+tsizet.cx+tsize1.cx-1,sy+3-i,RGB(255,255,0));
					}
					for(i=0;i<=3;i++) {
						dc->SetPixel(x+tsizet.cx+2+i,sy+3-1,RGB(255,255,0));
						dc->SetPixel(x+tsizet.cx+2+i,sy+3-tsize1.cy,RGB(255,255,0));
						dc->SetPixel(x+tsizet.cx+tsize1.cx-i-2,sy+3-1,RGB(255,255,0));
						dc->SetPixel(x+tsizet.cx+tsize1.cx-i-2,sy+3-tsize1.cy,RGB(255,255,0));
					}
				}
			EQpaint(dc,ofs,sx,sy,A->left);
		}
	}
	else if(A->valor=='e') {
		if(A->left) {
			sx=x;
			sy=y-ofs;
			Texto=Num;
			dc->SetTextColor(RGB(255,255,255));
			dc->TextOut(sx,sy,Texto);
			sx+=tsizet.cx;
			sy=y-(ofs/2);
			fs=ofs-2;
			EQpaint(dc,fs,sx,sy,A->left);
		}
		else {
			sx=x;
			sy=y-ofs;
			Texto=Num;
			dc->SetTextColor(RGB(255,255,255));
			dc->TextOut(sx,sy,Texto);
		}
	}
	else if(A->valor=='g') {
		sx=x;
		sy=y-ofs/2-tsize1.cy/2;
		Texto="-";
		dc->SetTextColor(RGB(255,255,0));
		dc->TextOut(sx,sy,Texto);
		sx+=tsizet.cx;
		sy=y;
		EQpaint(dc,ofs,sx,sy,A->left);
	}
	else if(A->valor=='/') {
		if(tsize1.cx>tsize2.cx) majorx=tsize1.cx;
		else majorx=tsize2.cx;
		sx=x+(majorx-tsize1.cx)/2;
		sy=y-tsize2.cy-3;
		EQpaint(dc,ofs,sx,sy,A->left); ////////////
		for(int i=0;i<=majorx;i++)
			dc->SetPixel(i+x,sy+2,RGB(255,255,0));  ////////
		
		sx=x+(majorx-tsize2.cx)/2; 
		sy=y;
		EQpaint(dc,ofs,sx,sy,A->right); ////////////
	}
	else if(A->valor=='^') {
		sx=x;
		sy=y;
		if(A->left->valor=='*'||A->left->valor=='/'||A->left->valor=='+'||
			A->left->valor=='l'||A->left->valor=='n'||A->left->valor=='s'||
			A->left->valor=='c'||A->left->valor=='t') {
			sx+=(ofs/2)+1;
			sy-=2;
			for(int i=1;i<=tsize1.cy;i++) {
				dc->SetPixel(x+4,sy+2-i,RGB(255,255,0));
				dc->SetPixel(x-3+tsize1.cx,sy+2-i,RGB(255,255,0));
			}
			for(i=0;i<=3;i++) {
				dc->SetPixel(x+4+i,sy+2-1,RGB(255,255,0));
				dc->SetPixel(x+4+i,sy+2-tsize1.cy,RGB(255,255,0));
				dc->SetPixel(x-4+tsize1.cx-i,sy+2-1,RGB(255,255,0));
				dc->SetPixel(x-4+tsize1.cx-i,sy+2-tsize1.cy,RGB(255,255,0));
			}
		}
		EQpaint(dc,ofs,sx,sy,A->left);

		sx=x+tsize1.cx;
		sy=y-(tsize1.cy-ofs/2);
		fs=ofs-2;
		if(A->right->valor=='*'||A->right->valor=='/'||A->right->valor=='+') {
			sx+=(fs/2)+1;
			sy-=1;
			for(int i=1;i<=tsize2.cy-(tsize1.cy-ofs/2);i++) {
				dc->SetPixel(x+tsize1.cx+1,sy+2-i,RGB(255,255,0));
				dc->SetPixel(x+tsize1.cx-3+tsize2.cx,sy+2-i,RGB(255,255,0));
			}
			for(i=0;i<=2;i++) {
				dc->SetPixel(x+tsize1.cx+2+i,sy+2-1,RGB(255,255,0));
				dc->SetPixel(x+tsize1.cx+2+i,sy+2-tsize2.cy+(tsize1.cy-ofs/2),RGB(255,255,0));
				dc->SetPixel(x+tsize1.cx-4-i+tsize2.cx,sy+2-1,RGB(255,255,0));
				dc->SetPixel(x+tsize1.cx-4-i+tsize2.cx,sy+2-tsize2.cy+(tsize1.cy-ofs/2),RGB(255,255,0));
			}
			sy+=1;
		}
		EQpaint(dc,fs,sx,sy,A->right);
	}
	else if(A->valor=='+'||A->valor=='-'||A->valor=='*') {
		if(tsize1.cy>tsize2.cy) majory=tsize1.cy;
		else majory=tsize2.cy;

		Texto=Num;
		if(A->valor=='*') {
			Texto="·";
		}
		if(A->valor=='+')
		if(A->right->valor=='g') {
			//A->right->valor='h';
			Texto="";
		}
		if(A->right->valor=='+'||A->right->valor=='-') {
			if(A->right->left->valor=='g') {
				//A->right->left->valor='h';
				Texto="";
			}
		}
		sx=x;
		sy=y;
		if(A->right) {
			if(A->right->valor=='/'||A->right->valor=='*') sy=y-(majory-tsize1.cy)/2;
			if(A->right->valor=='g')
				if(A->right->left->valor=='/'||A->right->left->valor=='*') sy=y-(majory-tsize1.cy)/2;
		}
		if(A->left) {
			if(A->left->valor=='/'||A->left->valor=='*') sy=y-(majory-tsize1.cy)/2;
			if(A->left->valor=='g')
				if(A->left->left->valor=='/'||A->left->left->valor=='*') sy=y-(majory-tsize1.cy)/2;
		}
		if(tsize1.cy<=ofs*2&&tsize2.cy<=ofs*2) {
			sx=x;
			sy=y;
		}
		if(A->valor=='+')
		if(tsize1.cy>ofs*2+5&&A->left->valor=='/') {
			//A->left->valor=='g'&&A->left->left->valor=='/') {
				sx+=(ofs/2);
				sy-=2;
			for(int i=1;i<=tsize1.cy;i++) {
				dc->SetPixel(x+1,sy+2-i,RGB(255,255,0));
				dc->SetPixel(x-3+tsize1.cx,sy+2-i,RGB(255,255,0));
			}
			for(i=0;i<=3;i++) {
				dc->SetPixel(x+2+i,sy+2-1,RGB(255,255,0));
				dc->SetPixel(x+2+i,sy+2-tsize1.cy,RGB(255,255,0));
				dc->SetPixel(x-4+tsize1.cx-i,sy+2-1,RGB(255,255,0));
				dc->SetPixel(x-4+tsize1.cx-i,sy+2-tsize1.cy,RGB(255,255,0));
			}
		}
		if(A->valor=='*') {
			if(A->left->valor=='+'||A->left->valor=='s'||A->left->valor=='c'||
				A->left->valor=='t'||A->left->valor=='l'||A->left->valor=='n') {
				sx+=(ofs/2);
				sy-=2;
				for(int i=1;i<=tsize1.cy;i++) {
					dc->SetPixel(x+1,sy+3-i,RGB(255,255,0));
					dc->SetPixel(x+tsize1.cx-1,sy+3-i,RGB(255,255,0));
				}
				for(i=0;i<=3;i++) {
					dc->SetPixel(x+2+i,sy+3-1,RGB(255,255,0));
					dc->SetPixel(x+2+i,sy+3-tsize1.cy,RGB(255,255,0));
					dc->SetPixel(x+tsize1.cx-i-2,sy+3-1,RGB(255,255,0));
					dc->SetPixel(x+tsize1.cx-i-2,sy+3-tsize1.cy,RGB(255,255,0));
				}
			}
		}

		EQpaint(dc,ofs,sx-1,sy,A->left);
		
		sx=x+tsize1.cx;
		sy=y-ofs;
		if(A->right) {
			if(A->right->valor=='/'||A->right->valor=='*') sy=y-(ofs/2)-majory/2-1;
			if(A->right->valor=='g')
				if(A->right->left->valor=='/'||A->right->left->valor=='*') sy=y-(ofs/2)-majory/2-1;
		}
		if(A->left) {
			if(A->left->valor=='/'||A->left->valor=='*') sy=y-(ofs/2)-majory/2-1;
			if(A->left->valor=='g')
				if(A->left->left->valor=='/'||A->left->left->valor=='*') sy=y-(ofs/2)-majory/2-1;
		}
		if(tsize1.cy<=ofs*2&&tsize2.cy<=ofs*2) {
			sx=x+tsize1.cx;
			sy=y-ofs;
		}
		
		int px=sx;
		if(A->valor=='*') px-=ofs/4;
		dc->SetTextColor(RGB(255,255,0));	
		dc->TextOut(px,sy,Texto);

		sy=y;
		if(A->right) {
			if(A->right->valor=='/'||A->right->valor=='*') sy=y-(majory-tsize2.cy)/2;
			if(A->right->valor=='g')
				if(A->right->left->valor=='/'||A->right->left->valor=='*') sy=y-(majory-tsize2.cy)/2;
		}
		if(A->left) {
			if(A->left->valor=='/'||A->left->valor=='*')	sy=y-(majory-tsize2.cy)/2;
			if(A->left->valor=='g')
				if(A->left->left->valor=='/'||A->left->left->valor=='*') sy=y-(majory-tsize2.cy)/2;
		}

		if(tsize1.cy<=ofs*2&&tsize2.cy<=ofs*2) sy=y;
		sx+=tsizet.cx;
	
		if(A->valor=='+')
		if(tsize2.cy>ofs*2+5&&A->right->valor=='/') {
			sx+=(ofs/2);
			sy-=2;
			for(int i=1;i<=tsize2.cy;i++) {
				dc->SetPixel(x+tsize1.cx+tsizet.cx+1,sy+2-i,RGB(255,255,0));
				dc->SetPixel(x+tsize1.cx+tsizet.cx-3+tsize2.cx,sy+2-i,RGB(255,255,0));
			}
			for(i=0;i<=3;i++) {
				dc->SetPixel(x+tsize1.cx+tsizet.cx+2+i,sy+2-1,RGB(255,255,0));
				dc->SetPixel(x+tsize1.cx+tsizet.cx+2+i,sy+2-tsize2.cy,RGB(255,255,0));
				dc->SetPixel(x+tsize1.cx+tsizet.cx-4-i+tsize2.cx,sy+2-1,RGB(255,255,0));
				dc->SetPixel(x+tsize1.cx+tsizet.cx-4-i+tsize2.cx,sy+2-tsize2.cy,RGB(255,255,0));
			}
		}
		if(A->valor=='*') {
			if(A->right->valor=='+'||A->right->valor=='s'||A->right->valor=='c'||
				A->right->valor=='t'||A->right->valor=='l'||A->right->valor=='n') {
				sx+=(ofs/2);
				sy-=2;
				for(int i=1;i<=tsize2.cy;i++) {
					dc->SetPixel(x+tsizet.cx+tsize1.cx+1,sy+3-i,RGB(255,255,0));
					dc->SetPixel(x+tsizet.cx+tsize1.cx+tsize2.cx-1,sy+3-i,RGB(255,255,0));
				}
				for(i=0;i<=3;i++) {
					dc->SetPixel(x+tsizet.cx+tsize1.cx+2+i,sy+3-1,RGB(255,255,0));
					dc->SetPixel(x+tsizet.cx+tsize1.cx+2+i,sy+3-tsize2.cy,RGB(255,255,0));
					dc->SetPixel(x+tsizet.cx+tsize1.cx+tsize2.cx-i-2,sy+3-1,RGB(255,255,0));
					dc->SetPixel(x+tsizet.cx+tsize1.cx+tsize2.cx-i-2,sy+3-tsize2.cy,RGB(255,255,0));
				}
			}
		}
		EQpaint(dc,ofs,sx,sy,A->right);
	}
	else {
		sx=x;
		sy=y-ofs;
		if(A->valor>='A'&&A->valor<='Z') Texto=TXTVALS[A->valor-'A'];
		else Texto=Num;
		dc->SetTextColor(RGB(255,255,255));
		dc->TextOut(sx,sy,Texto);
	}

	dc->SelectObject(pOldFont);
	DeleteObject(Fuente);
}
void EQxchg(arbol *A, char d, char o) {
	if(A->left) EQxchg(A->left,d,o);
	if(A->right) EQxchg(A->right,d,o);
	if(A->valor==o) A->valor=d;
}
void CCOOLWINDlg::DrawEQ() {
	if(m_EQOK==TRUE&&m_Grafica&&m_moving==FALSE) {
		CClientDC dc(this);
		dc.SetBkMode( TRANSPARENT );
		CRect rcDIB;

		rcDIB.top = 200;
		rcDIB.left = 0;
		rcDIB.right = 300;
		rcDIB.bottom = 400;
		::PaintDIB(dc.m_hDC, &rcDIB, m_hDIB,
			&rcDIB, m_palDIB);
		CSize s;
		s.cy=300;
		int fnt=13;
		while((s.cy>=90||s.cx>=290)&&fnt>5) {
			fnt--;
			s=EQsize(&dc,fnt,&A);
		}
		if(s.cy<90&&s.cx<290) {
		  EQpaint(&dc,fnt,150-s.cx/2,290-s.cy/2,&A);
		  //EQxchg(&A,'g','h');
		}
		fnt=13;
		s.cy=300;
		while((s.cy>=70||s.cx>=290)&&fnt>5) {
			fnt--;
			s=EQsize(&dc,fnt,&B);
		}
		if(s.cy<70&&s.cx<290) {
		  EQpaint(&dc,fnt,150-s.cx/2,370-s.cy/2,&B);
		  //EQxchg(&B,'g','h');
		}
		ReleaseDC(&dc);
	}
}
void CCOOLWINDlg::OnPaint() 
{
	if (!IsIconic()) {
		CClientDC dc(this);
		int q=0;
		if(m_EQOK==FALSE) 
			for(int y=70;y<77;y++) {
				for(int x=18;x<175;x++) 
					dc.SetPixel(x,y,RGB(255-q,0,0));
				q+=30;
			}
		else 
			for(int y=70;y<77;y++) {
				for(int x=18;x<175;x++) 
					dc.SetPixel(x,y,RGB(0,255-q,0));
				q+=30;
			}
		CDialog::OnPaint();
		if(m_moving==FALSE)
			m_lined=TRUE;
		DrawGraf(A);
		if(m_moving==FALSE) 
			DrawGraf(B,RGB(100,100,100),FALSE);
		m_lined=FALSE;
		if(m_EQOK==TRUE&&m_Grafica==TRUE&&m_moving==FALSE&&m_gracur==ASK) {
			int q1,q2;
			if(m_Xescala>0)	q1=pix1*m_Xescala;
			else q1=pix1/-m_Xescala; 
			if(m_Xescala>0)	q2=pix2*m_Xescala;
			else q2=pix2/-m_Xescala; 
			q1+=(340+m_baseX);
			q2+=(340+m_baseX);
			CRect lRect;
			lRect.top=40;
			lRect.bottom=189;
			/*if(q2>q1) {
				lRect.left=q1;
				lRect.right=q2;
			}
			else {
				lRect.left=q2;
				lRect.right=q1;
			}*/
			lRect.left=q1;
			lRect.right=q2;
			if(lRect.left<340)lRect.left=340;
			if(lRect.right>589)lRect.right=589;
			if(lRect.left>589)lRect.left=589;
			if(lRect.right<340)lRect.right=340;
			
			if(lRect.left!=lRect.right) {
				dc.InvertRect(lRect);
				m_redraw=TRUE;
			}
		}
		ReleaseDC(&dc);
		DrawEQ();
	}
	BShow();
	BShowG();
}
void CCOOLWINDlg::OnPaletteChanged( CWnd* pFocusWnd)
{
	CClientDC dc(this);
	CPalette* oldPalette = dc.SelectPalette(m_palDIB, TRUE);
	if (oldPalette != NULL) {
		UINT nColorsChanged = dc.RealizePalette();
		if (nColorsChanged > 0) 
			RedrawWindow();
		dc.SelectPalette(oldPalette, TRUE);
	}
	ReleaseDC(&dc);
}
BOOL CCOOLWINDlg::OnQueryNewPalette() 
{
	CClientDC dc(this);
	CPalette* oldPalette = dc.SelectPalette(m_palDIB, 0);
	if (oldPalette != NULL) {
		UINT nColorsChanged = dc.RealizePalette();
		if (nColorsChanged > 0) 
			RedrawWindow();
		dc.SelectPalette(oldPalette, TRUE);
	}
	ReleaseDC(&dc);
	return TRUE;
}

// The system calls this to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CCOOLWINDlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}

void CCOOLWINDlg::CheckSysButtons(int x, int y)
{
	if(m_desactivada==TRUE) return;
	CClientDC dc(this);
	BSys.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
	//if(BSys.activo==TRUE) 
	BMin.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
	BMax.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
	BClose.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
	BASolve.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
	if(m_Grafica) {
	  BAGra.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
	  //BAGraMove.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
	  //BAGraZoom.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
  	  //BAGraAsk.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
	}
	ReleaseDC(&dc);
}
void CCOOLWINDlg::CheckButtons(int x, int y)
{
	if(m_desactivada==TRUE) return;
	CClientDC dc(this);
	if(m_Grafica&&m_Mpressed==FALSE)
	  BGra.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
    if(m_Mpressed) {
		if(m_Grafica==TRUE) {
			BGraMove.Actualiza(&dc, m_hBARS, m_palDIB, x, y,TRUE);
			BGraZoom.Actualiza(&dc, m_hBARS, m_palDIB, x, y,TRUE);
			BGraAsk.Actualiza(&dc, m_hBARS, m_palDIB, x, y,TRUE);
		}
		BM1.Actualiza(&dc, m_hBARS, m_palDIB, x, y, TRUE);
		BM2.Actualiza(&dc, m_hBARS, m_palDIB, x, y, TRUE);
		BM3.Actualiza(&dc, m_hBARS, m_palDIB, x, y, TRUE);
		BM4.Actualiza(&dc, m_hBARS, m_palDIB, x, y, TRUE);
		BM5.Actualiza(&dc, m_hBARS, m_palDIB, x, y, TRUE);
		if(BMG.selected==TRUE) BMG.Actualiza(&dc, m_hBARS, m_palDIB, x, y, TRUE,FALSE,TRUE);
		else BMG.Actualiza(&dc, m_hBARS, m_palDIB, x, y, TRUE);
	}
	else {
		if(m_Grafica==TRUE) {
			BGraMove.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
			BGraZoom.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
			BGraAsk.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
		}

		BSolve.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
		BM1.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
		BM2.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
		BM3.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
		BM4.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
		BM5.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
		BMG.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
	}
	ReleaseDC(&dc);
}
void CCOOLWINDlg::MinMaxi()
{
  CClientDC dc(this);
  CRect lRect;
  CRect rcDIB;
  CRect rcBARS;
  GetWindowRect(&lRect);
  rcDIB.top = rcDIB.left = 0;
  rcDIB.right = 299;
  rcDIB.bottom = 15;
  rcBARS.left = 0;
  rcBARS.right = 299;
  int q=1,p=1;
  if(m_mined==FALSE) {
	if(m_Grafica==TRUE) {
		while(q<=200) {
			MoveWindow(	lRect.left,
						lRect.top,
						600, 400-q);
			//Sleep(1);
			p++;
			q=p*p;
		}
		p--;
		q=p*p;
		while(q<=200) { //185
			MoveWindow(	lRect.left,
						lRect.top,
						600, 400-q); //200-q
			//Sleep(1);
			q++;
		}
		p=1; q=1;
		while(q<=300) {
			MoveWindow(	lRect.left,
						lRect.top,
						600-q, 200);
			//Sleep(1);
			p++;
			q=p*p;
		}
		p--;
		q=p*p;
		while(q<=300) {
			MoveWindow(	lRect.left,
						lRect.top,
						600-q, 200);
			//Sleep(1);
			q++;
		}
		q=1,p=1;
	}
	while(q<=185) {
		MoveWindow(	lRect.left,
					lRect.top,
					300, 200-q);
		Sleep(1);
		p++;
		q=p*p;
	}
	p--;
	q=p*p;
	while(q<=185) { //185
		MoveWindow(	lRect.left,
					lRect.top,
					300, 200-q); //200-q
		Sleep(1);
		q++;
	}
	rcBARS.top = 32;
    rcBARS.bottom = rcBARS.top+15;
	::PaintDIB(dc.m_hDC, &rcDIB, m_hBARS,
		&rcBARS, m_palDIB);
	BMax.lACTIVORect.left+=18;
	BMax.lINACTIVORect.left+=18;
	BMax.lACTIVORect.right+=18;
	BMax.lINACTIVORect.right+=18;
	m_mined=TRUE;
  }
  else {
	rcBARS.top = 0;
    rcBARS.bottom = rcBARS.top+15;
	::PaintDIB(dc.m_hDC, &rcDIB, m_hBARS,
		&rcBARS, m_palDIB);
	while(q<=185) {
	    MoveWindow(	lRect.left,
					lRect.top,
					300, 15+q);
		p++;
		q=p*p;
		//Sleep(1);
	}
	p--;
	q=p*p;
	while(q<=185) {
	    MoveWindow(	lRect.left,
					lRect.top,
					300, 15+q);
		//Sleep(1);
		q++;
	}
	if(m_Grafica==TRUE) {
		p=1;
		q=1;
		while(q<=300) {
			MoveWindow(	lRect.left,
						lRect.top,
						300+q, 200);
			p++;
			q=p*p;
			//Sleep(1);
		}
		p--;
		q=p*p;
		while(q<=300) {
			MoveWindow(	lRect.left,
						lRect.top,
						300+q, 200);
			//Sleep(1);
			q++;
		}
		q=1; p=1;
		while(q<=200) {
			MoveWindow(	lRect.left,
						lRect.top,
						600, 200+q);
			p++;
			q=p*p;
			//Sleep(1);
		}
		p--;
		q=p*p;
		while(q<=200) {
			MoveWindow(	lRect.left,
						lRect.top,
						600, 200+q);
			//Sleep(1);
			q++;
		}
	}
	BMax.lACTIVORect.left-=18;
	BMax.lINACTIVORect.left-=18;
	BMax.lACTIVORect.right-=18;
	BMax.lINACTIVORect.right-=18;
	m_mined=FALSE;
  }
  ReleaseDC(&dc);
  if(m_mined==FALSE) {
	m_lined=TRUE;
	DrawGraf(A);
	DrawGraf(B,RGB(100,100,100),FALSE);
	DrawEQ();
	m_lined=FALSE;
  }
}
void CCOOLWINDlg::OnLButtonDblClk(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	if(point.y<16) m_moving=TRUE;
	else m_moving=FALSE;
	if(m_desactivada==TRUE) return;
	if(m_olddes==TRUE) {
		m_olddes=FALSE;
		return;
	}
	if(m_moving==TRUE&&(point.x>=269||point.x<15))
		m_moving=FALSE;
	if(m_moving==TRUE) {
		m_moving=FALSE;
		MinMaxi();
	}
	else OnLButtonDown(nFlags, point);
	CDialog::OnLButtonDblClk(nFlags, point);
}
void CCOOLWINDlg::OnRButtonDblClk(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	OnRButtonDown(nFlags, point);
	OnRButtonDown(nFlags, point);
	CDialog::OnRButtonDblClk(nFlags, point);
}

void CCOOLWINDlg::OnRButtonDown(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	if(m_desactivada==TRUE) return;
	if(m_olddes==TRUE) {
		m_olddes=FALSE;
		return;
	}
	CRect lRect;
	GetWindowRect(&lRect);
    m_olddx=point.x+lRect.left;
    m_olddy=point.y+lRect.top;
	if(point.x>340&&point.x<589&&point.y>40&&point.y<189) {
	    SetCapture();
		if(m_cur==ZOOM) {
			m_lastzoom=TRUE;
			m_tozoom=TRUE;
			m_zoomed=FALSE;
		}
		if(m_cur==ASK&&m_EQOK==TRUE&&m_Grafica==TRUE) {
			if(point.x>340&&point.x<589&&point.y>40&&point.y<189) {
				m_asking=TRUE;
				escribe(point.x-340-m_baseX,(nFlags&MK_LBUTTON),(nFlags&MK_RBUTTON));
			}
		}
	}
	CDialog::OnRButtonDown(nFlags, point);
}

void CCOOLWINDlg::OnLButtonDown(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
		CRect lRect;
		GetWindowRect(&lRect);
        SetCapture();
		BGraZoom.activo=FALSE;
		BGraMove.activo=FALSE;
		BGraAsk.activo=FALSE;
		CDialog::OnLButtonDown(nFlags, point);
		m_Mpressed=FALSE;
		if(point.y<16) m_moving=TRUE;
		else m_moving=FALSE;
	    m_olddx=point.x+lRect.left;
	    m_olddy=point.y+lRect.top;
		if(m_moving==TRUE&&(point.x>=340||point.x<0))
			m_moving=FALSE;
		if(m_desactivada==TRUE) return;
		if(m_olddes==TRUE) {
			m_olddes=FALSE;
			return;
		}
		if(m_moving==TRUE&&(point.x>=269||point.x<15))
			m_moving=FALSE;
		if(m_moving==FALSE) {
			m_Mpressed=TRUE;
			CheckSysButtons(point.x,point.y);
			CheckButtons(point.x,point.y);
		}
		if(point.x>340&&point.x<589&&point.y>40&&point.y<189) {
			m_Mpressed=FALSE;
			if(m_cur==PAN) {
				m_oldbaseX=m_baseX;
				m_oldbaseY=m_baseY;
				m_onpan=TRUE;
			}
			if(m_cur==ZOOM) {
				m_lastzoom=TRUE;
				m_tozoom=TRUE;
				m_zoomed=FALSE;
			}
			if(m_cur==ASK&&m_EQOK==TRUE&&m_Grafica==TRUE) {
				if(point.x>340&&point.x<589&&point.y>40&&point.y<189) {
					m_asking=TRUE;
					escribe(point.x-340-m_baseX,(nFlags&MK_LBUTTON),(nFlags&MK_RBUTTON));
				}
			}
		}
}
void CCOOLWINDlg::OnRButtonUp(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	m_asking=FALSE;
	if(m_tozoom==TRUE) {
		m_lined=TRUE;
		DrawGraf(A);
		DrawGraf(B,RGB(100,100,100),FALSE);
		m_lined=FALSE;
	}
	m_tozoom=FALSE;	
	if(point.x>340&&point.x<589&&point.y>40&&point.y<189) {
		if(m_cur==ZOOM&&m_zoomed==FALSE) {
			if(m_nomove==FALSE) {
			  int A=465-point.x;
			  A/=10;
			  A*=10;
			  m_baseX=m_baseX+A;
		      A=115-point.y;
			  A/=10;
			  A*=10;
			  m_baseY=m_baseY+A;
			  m_nomove=TRUE;
			}
			m_Xescala--;
			m_Yescala--;
			if(m_Xescala==0) m_Xescala=-2;
			if(m_Yescala==0) m_Yescala=-2;
			m_lined=TRUE;
			DrawGraf(A);
			DrawGraf(B,RGB(100,100,100),FALSE);
			m_lined=FALSE;
		}
	}
	ReleaseCapture();
	CDialog::OnRButtonUp(nFlags, point);
}
void CCOOLWINDlg::BShow()
{
  CClientDC dc(this);
  BM1.activo=FALSE;
  BM2.activo=FALSE;
  BM3.activo=FALSE;
  BM4.activo=FALSE;
  BM5.activo=FALSE;
  BMG.activo=FALSE;

  BM1.Actualiza(&dc, m_hBARS, m_palDIB, -1, -1,FALSE,TRUE);
  BM2.Actualiza(&dc, m_hBARS, m_palDIB, -1, -1,FALSE,TRUE);
  BM3.Actualiza(&dc, m_hBARS, m_palDIB, -1, -1,FALSE,TRUE);
  BM4.Actualiza(&dc, m_hBARS, m_palDIB, -1, -1,FALSE,TRUE);
  BM5.Actualiza(&dc, m_hBARS, m_palDIB, -1, -1,FALSE,TRUE);
  BMG.Actualiza(&dc, m_hBARS, m_palDIB, -1, -1,FALSE,TRUE);
  ReleaseDC(&dc);
}
void CCOOLWINDlg::Activa()
{
		CClientDC dc(this);
		BM1.activo=FALSE;
		BM2.activo=FALSE;
		BM3.activo=FALSE;
		BM4.activo=FALSE;
		BM5.activo=FALSE;
		BMG.activo=FALSE;
		if(BMG.presion) {
			if(BMG.selected==TRUE) BMG.selected=FALSE;
			else BMG.selected=TRUE;
			BMG.Actualiza(&dc, m_hBARS, m_palDIB, -1, -1,FALSE,TRUE);
			OnGraph();
			BMG.presion=FALSE;
			return;
		}
		if(BM1.selected!=BM1.presion) {
			BM1.selected=BM1.presion;
			if(BM1.selected==TRUE) {
				UpdateData(TRUE);
				pix2=pix1;
				m_LimSup=m_LimInf;
				UpdateData(FALSE);
				if(m_metodo!=1||m_metodo!=4)
					if(m_redraw==TRUE&&m_gracur==ASK&&m_Grafica==TRUE) OnPaint();
				m_redraw=FALSE;
				m_metodo=1;
			}
			BM1.Actualiza(&dc, m_hBARS, m_palDIB, -1, -1,FALSE,TRUE);
		}
		if(BM2.selected!=BM2.presion) {
			BM2.selected=BM2.presion;
			if(BM2.selected==TRUE) m_metodo=2;
			BM2.Actualiza(&dc, m_hBARS, m_palDIB, -1, -1,FALSE,TRUE);
		}
		if(BM3.selected!=BM3.presion) {
			BM3.selected=BM3.presion;
			if(BM3.selected==TRUE) m_metodo=3;
			BM3.Actualiza(&dc, m_hBARS, m_palDIB, -1, -1,FALSE,TRUE);
		}
		if(BM4.selected!=BM4.presion) {
			BM4.selected=BM4.presion;
			if(BM4.selected==TRUE) {
				UpdateData(TRUE);
				pix2=pix1;
				m_LimSup=m_LimInf;
				UpdateData(FALSE);
				if(m_metodo!=1||m_metodo!=4)
					if(m_redraw==TRUE&&m_gracur==ASK&&m_Grafica==TRUE) OnPaint();
				m_redraw=FALSE;
				m_metodo=4;
			}
			BM4.Actualiza(&dc, m_hBARS, m_palDIB, -1, -1,FALSE,TRUE);
		}
		if(BM5.selected!=BM5.presion) {
			BM5.selected=BM5.presion;
			if(BM5.selected==TRUE) m_metodo=5;
			BM5.Actualiza(&dc, m_hBARS, m_palDIB, -1, -1,FALSE,TRUE);
		}

		BM1.presion=FALSE;
		BM2.presion=FALSE;
		BM3.presion=FALSE;
		BM4.presion=FALSE;
		BM5.presion=FALSE;
		ReleaseDC(&dc);
}
void CCOOLWINDlg::BShowG()
{
  CClientDC dc(this);
  BGraZoom.activo=FALSE;
  BGraMove.activo=FALSE;
  BGraAsk.activo=FALSE;

  BGraMove.Actualiza(&dc, m_hBARS, m_palDIB, -1, -1,FALSE,TRUE);
  BGraZoom.Actualiza(&dc, m_hBARS, m_palDIB, -1, -1,FALSE,TRUE);
  BGraAsk.Actualiza(&dc, m_hBARS, m_palDIB, -1, -1,FALSE,TRUE);
  ReleaseDC(&dc);
}
void CCOOLWINDlg::ActivaG()
{
		CClientDC dc(this);
		BGraZoom.activo=FALSE;
		BGraMove.activo=FALSE;
		BGraAsk.activo=FALSE;
		if(BGraAsk.selected!=BGraAsk.presion) {
			BGraAsk.selected=BGraAsk.presion;
			if(BGraAsk.selected==TRUE) {
			if(m_gracur!=ASK) {
				m_gracur=ASK;
				int q1,q2;
				if(m_Xescala>0)	q1=pix1*m_Xescala;
				else q1=pix1/-m_Xescala; /**/
				if(m_Xescala>0)	q2=pix2*m_Xescala;
				else q2=pix2/-m_Xescala; /**/
				q1+=(340+m_baseX);
				q2+=(340+m_baseX);
				CRect lRect;
				lRect.top=40;
				lRect.bottom=189;
				lRect.left=q1;
				lRect.right=q2;
				if(lRect.left<340)lRect.left=340;
				if(lRect.right>589)lRect.right=589;
				if(lRect.left>589)lRect.left=589;
				if(lRect.right<340)lRect.right=340;
				
				if(lRect.left!=lRect.right) {
					dc.InvertRect(lRect);
					m_redraw=TRUE;
				}
			}
			
			}
			BGraAsk.Actualiza(&dc, m_hBARS, m_palDIB, -1, -1,FALSE,TRUE);
		}
		if(BGraMove.selected!=BGraMove.presion) {
			BGraMove.selected=BGraMove.presion;
			if(BGraMove.selected==TRUE) m_gracur=PAN;
			BGraMove.Actualiza(&dc, m_hBARS, m_palDIB, -1, -1,FALSE,TRUE);
		}
		if(BGraZoom.selected!=BGraZoom.presion) {
			BGraZoom.selected=BGraZoom.presion;
			if(BGraZoom.selected==TRUE) m_gracur=ZOOM;
			BGraZoom.Actualiza(&dc, m_hBARS, m_palDIB, -1, -1,FALSE,TRUE);
		}
		BGraAsk.presion=FALSE;
		BGraMove.presion=FALSE;
		BGraZoom.presion=FALSE;
		ReleaseDC(&dc);
}
void CCOOLWINDlg::OnLButtonUp(UINT nFlags, CPoint point) 
{
	int tod=FALSE;
	m_asking=FALSE;
	if(m_moving==TRUE) tod=TRUE;
	m_Mpressed=FALSE;
	if(BM1.presion||BM2.presion||BM3.presion||BM4.presion||BM5.presion||BMG.presion)
		Activa();
	if(BGraMove.presion||BGraAsk.presion||BGraZoom.presion)
		ActivaG();
	if(m_onpan==TRUE||m_tozoom==TRUE||m_moving==TRUE) {
		m_lined=TRUE;
		DrawGraf(A);
		DrawGraf(B,RGB(100,100,100),FALSE);
		m_lined=FALSE;
		if(m_Grafica==TRUE&&m_EQOK==TRUE&&m_gracur==ASK) {
			CClientDC dc(this);
			int q1,q2;
			if(m_Xescala>0)	q1=pix1*m_Xescala;
			else q1=pix1/-m_Xescala; 
			if(m_Xescala>0)	q2=pix2*m_Xescala;
			else q2=pix2/-m_Xescala; 
			q1+=(340+m_baseX);
			q2+=(340+m_baseX);
			CRect lRect;
			lRect.top=40;
			lRect.bottom=189;
			lRect.left=q1;
			lRect.right=q2;
			if(lRect.left<340)lRect.left=340;
			if(lRect.right>589)lRect.right=589;
			if(lRect.left>589)lRect.left=589;
			if(lRect.right<340)lRect.right=340;
			
			if(lRect.left!=lRect.right) {
				dc.InvertRect(lRect);
				m_redraw=TRUE;
			}
			ReleaseDC(&dc);
		}
	}
	m_moving=FALSE;
	m_onpan=FALSE;
	m_tozoom=FALSE;
	if(point.x>340&&point.x<589&&point.y>40&&point.y<189) {
		if(m_cur==ZOOM&&m_zoomed==FALSE) {
			if(m_nomove==FALSE) {
			  int A=465-point.x;
			  A/=10;
			  A*=10;
			  m_baseX=m_baseX+A;
		      A=115-point.y;
			  A/=10;
			  A*=10;
			  m_baseY=m_baseY+A;
			  m_nomove=TRUE;
			}
			m_Xescala++;
			m_Yescala++;
			if(m_Xescala==-1) m_Xescala=1;
			if(m_Yescala==-1) m_Yescala=1;
			m_lined=TRUE;
			DrawGraf(A);
			DrawGraf(B,RGB(100,100,100),FALSE);
			m_lined=FALSE;
		}
	}
		if(BClose.activo==TRUE) OnOK();
		if(BMin.activo==TRUE) {
			BMin.activo=FALSE;
			ShowWindow(SW_HIDE);
		}
		if(BASolve.activo==TRUE) OnSolve();
		if(BAGra.activo==TRUE) {
			m_Xescala=3;
			m_Yescala=3;
			m_baseX=125;
			m_baseY=75;
			m_LimSup="0";
			m_LimInf="0";
			UpdateData(FALSE);
			pix1=0;
			pix2=0;
			m_lined=TRUE;
			DrawGraf(A);
			DrawGraf(B,RGB(100,100,100),FALSE);
			m_lined=FALSE;
		}
		if(BMax.activo==TRUE) {
			BMax.activo=FALSE;
			MinMaxi();
		}
		if(BSys.activo==TRUE) {
			Acerca AC(this);
			AC.DoModal();
		}
		if(m_gracur!=ASK&&m_redraw==TRUE) {
			m_redraw=FALSE;
			m_lined=TRUE;
			DrawGraf(A);
			DrawGraf(B,RGB(100,100,100),FALSE);
			m_lined=FALSE;
		}
	ReleaseCapture();
	CheckSysButtons(-1,-1);
	CheckButtons(-1,-1);
	if(tod==TRUE) DrawEQ();
	CDialog::OnLButtonUp(nFlags, point);
}
void CCOOLWINDlg::Cursor(int tipo)
{
	if(m_Mpressed==TRUE) return;
	switch(tipo) {
		case ARROW: if(m_cur==tipo) break;
			::SetCursor(AfxGetApp()->LoadStandardCursor(IDC_ARROW));
			m_cur=tipo;
			break;
		case ASK: if(m_cur==tipo) break;
			::SetCursor(AfxGetApp()->LoadCursor(IDC_CURSORASK));
			m_cur=tipo;
			break;
		case PAN: if(m_cur==tipo) break;
			::SetCursor(AfxGetApp()->LoadCursor(IDC_CURSORPAN));
			m_cur=tipo;
			break;
		case ZOOM: if(m_cur==tipo) break;
			::SetCursor(AfxGetApp()->LoadCursor(IDC_CURSORZOOM));
			m_cur=tipo;
			break;
		case MOVE: if(m_cur==tipo) break;
			::SetCursor(AfxGetApp()->LoadCursor(IDC_CURSORMOVE));
			m_cur=tipo;
			break;
	}

}
void CCOOLWINDlg::escribe(int x, int d1, int d2)
{
	CClientDC dc(this);
	double fnx, nx, evaluado;
	char numx[30], numy[30];
	QERR=0;
	if(m_Xescala>0) {
		if(m_Yescala>0) {
			fnx=eval(A, nx=(double)x/(double)m_Xescala);
			evaluado=fnx*(double)m_Yescala;
		}
		else if(m_Yescala<0) {
			fnx=eval(A, nx=(double)x/(double)m_Xescala);
			evaluado=fnx/(double)-m_Yescala;
		}
	}
	else if(m_Xescala<0) {
	if(m_Yescala>0) {
			fnx=eval(A, nx=(double)x*(double)-m_Xescala);
			evaluado=fnx*(double)m_Yescala;
		}
		else if(m_Yescala<0) {
			fnx=eval(A, nx=(double)x*(double)-m_Xescala);
			evaluado=fnx/(double)-m_Yescala;
		}
	}
	if(!QERR) {
		double trata = (double)m_baseY-evaluado;
		if(trata>=0&&trata<=148) {
			ftoa(fnx,numy,10);
			m_YValue=numy;
		}
		else m_YValue="- - - - -";
	}
	else {
		if(QERR==IMA) m_YValue="- IMAG! -";
		else m_YValue="- ERROR -";
	}
	ftoa(nx,numx,10);
	m_XValue=numx;
	if(m_asking==FALSE) {
		UpdateData(FALSE);
		return;
	}
	int q;
	if(d1==MK_LBUTTON) {
		m_LimInf=numx;
		if(m_metodo==1||m_metodo==4) m_LimSup=numx;

		if(m_Xescala>0)	q=pix1*m_Xescala;
		else q=pix1/-m_Xescala; /**/
		//q=pix1;
		pix1=nx;
		if(m_Xescala>0)	x=pix1*m_Xescala;
		else x=pix1/-m_Xescala; /**/

		if(m_metodo==1||m_metodo==4) {
			pix2=pix1;
			if(m_redraw==TRUE) OnPaint();
			m_redraw=FALSE;
		}
	}
	else if(d2==MK_RBUTTON) {
		m_LimSup=numx;
		if(m_metodo==1||m_metodo==4) m_LimInf=numx;
		
		if(m_Xescala>0)	q=pix2*m_Xescala;
		else q=pix2/-m_Xescala; /**/
		//q=pix2;
		pix2=nx;

		if(m_Xescala>0)	x=pix2*m_Xescala;
		else x=pix2/-m_Xescala; /**/

		if(m_metodo==1||m_metodo==4) {
			pix1=pix2;
			if(m_redraw==TRUE) OnPaint();
			m_redraw=FALSE;
		}
	}
	if((d1==MK_LBUTTON||d2==MK_RBUTTON)&&m_metodo!=1&&m_metodo!=4) {
		CRect lRect;
		lRect.top=40;
		lRect.bottom=189;
		x+=(340+m_baseX);
		q+=(340+m_baseX);
		lRect.left=q;
		lRect.right=x;
		if(lRect.left<340)lRect.left=340;
		if(lRect.right>589)lRect.right=589;
		if(lRect.left>589)lRect.left=589;
		if(lRect.right<340)lRect.right=340;
		if(lRect.left!=lRect.right) {
			dc.InvertRect(lRect);
			m_redraw=TRUE;
		}
	}
	UpdateData(FALSE); 
	ReleaseDC(&dc);
}
void CCOOLWINDlg::OnMouseMove(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	if(m_gracur==ASK&&m_EQOK==TRUE&&m_Grafica==TRUE) {
	 if((point.x>340&&point.x<589&&point.y>40&&point.y<189)||m_asking==TRUE) 
		 escribe(point.x-340-m_baseX,(nFlags&MK_LBUTTON),(nFlags&MK_RBUTTON));
	 else {
		m_XValue="";
		m_YValue="";
		UpdateData(FALSE);
	 }
	}
	else if(m_lastzoom==FALSE) {
	   if((nFlags&MK_LBUTTON)!=MK_LBUTTON&&
	      (nFlags&MK_RBUTTON)!=MK_RBUTTON) 
	     m_nomove=FALSE;
	}
	else m_lastzoom=FALSE;
    if(m_tozoom==TRUE) {
		if((nFlags&MK_LBUTTON)==MK_LBUTTON||
		   (nFlags&MK_RBUTTON)==MK_RBUTTON) {
			CRect lRect;
			GetWindowRect(&lRect);
			int m_dx=point.x+lRect.left;
			int m_dy=point.y+lRect.top;
			int difx=m_dx-m_olddx;
			int dify=m_dy-m_olddy;
			if(difx||dify) {
			    m_Xescala+=difx;
			    m_Yescala+=dify;
				if(m_Xescala==0) 
					if(difx<0) m_Xescala=-2;
					else m_Xescala=1;
				if(m_Yescala==0) 
					if(dify<0) m_Yescala=-2;
					else m_Yescala=1;
				m_olddx=m_dx;
				m_olddy=m_dy;
				m_zoomed=TRUE;
				DrawGraf(A);
			}
		}
	}
	else if((nFlags&MK_LBUTTON)==MK_LBUTTON) {
		CRect lRect;
		GetWindowRect(&lRect);
	    int m_dx=point.x+lRect.left;
	    int m_dy=point.y+lRect.top;
	    int difx=m_dx-m_olddx;
	    int dify=m_dy-m_olddy;
		if(m_onpan==TRUE) {
			int q=10;
			if((nFlags&MK_CONTROL)==MK_CONTROL) q=1;
			if(abs(difx)>=q||abs(dify)>=q) {
				if(q==10) {
					difx/=10;
					dify/=10;
					difx*=10;
					dify*=10;
					m_baseX=m_baseX+difx;
					m_baseY=m_baseY+dify;
				    m_olddx=m_olddx+difx;
				    m_olddy=m_olddy+dify;
				
				}
				else {
					m_baseX=m_baseX+difx;
					m_baseY=m_baseY+dify;
				    m_olddx=m_dx;
				    m_olddy=m_dy;
				}
				DrawGraf(A);
			}
		}
		else if(m_moving==TRUE) {
		  if(difx||dify) {
            MoveWindow(difx+lRect.left,
					 dify+lRect.top,
					 lRect.right-lRect.left,
					 lRect.bottom-lRect.top);
		    m_olddx=m_dx;
		    m_olddy=m_dy;
		  }
		}
		else {
		  if(m_Mpressed==TRUE) CheckSysButtons(point.x,point.y);
		}
	}
    if(m_moving==FALSE&&m_tozoom==FALSE&&m_onpan==FALSE&&m_asking==FALSE) {
		CheckButtons(point.x,point.y);
		if(m_desactivada==TRUE) {
			if(point.y<16&&point.x<300&&point.x>0) Cursor(MOVE);
			else Cursor(ARROW);
		}
		else {
		  if(point.y<16&&point.x<269&&point.x>16) Cursor(MOVE);
		  else if(point.x>=340&&point.x<590&&point.y>=40&&point.y<190) Cursor(m_gracur);
		  else Cursor(ARROW);
		}
	}
	CDialog::OnMouseMove(nFlags, point);
}

BOOL CCOOLWINDlg::OnEraseBkgnd(CDC *dc)
{
	HDIB hDIB = m_hDIB;
	if (hDIB != NULL)
	{
//		dc->SelectPalette(m_palDIB, 0);
//		dc->RealizePalette();
		LPSTR lpDIB = (LPSTR) ::GlobalLock((HGLOBAL) hDIB);
		int cxDIB = (int) ::DIBWidth(lpDIB);         // Size of DIB - x
		int cyDIB = (int) ::DIBHeight(lpDIB);        // Size of DIB - y
		::GlobalUnlock((HGLOBAL) hDIB);
		CRect rcDIB;
		CRect rcBARS;

		rcDIB.top = rcDIB.left = 0;
		rcDIB.right = cxDIB;
		rcDIB.bottom = cyDIB;
		::PaintDIB(dc->m_hDC, &rcDIB, m_hDIB,
			&rcDIB, m_palDIB);

		rcDIB.top = rcDIB.left = 0;
		rcDIB.right = 299;
		rcDIB.bottom = 15;

		rcBARS.top = 0;
		if(m_mined==TRUE) rcBARS.top = 32;
		if(m_desactivada==TRUE) rcBARS.top+=16;
		rcBARS.left = 0;
		rcBARS.right = 299;
		rcBARS.bottom = rcBARS.top+15;
		
		::PaintDIB(dc->m_hDC, &rcDIB, m_hBARS,
			&rcBARS, m_palDIB);

}
	return TRUE;
}

void CCOOLWINDlg::OnGraph() 
{
	// TODO: Add your control notification handler code here
	CRect lRect;
	GetWindowRect(&lRect);
	int p=1, q=1;
	if(m_Grafica==FALSE) {
		while(q<=300) {
		    MoveWindow(	lRect.left,
						lRect.top,
						300+q, 200);
			p++;
			q=p*p;
			//Sleep(1);
		}
		p--;
		q=p*p;
		while(q<=300) {
		    MoveWindow(	lRect.left,
						lRect.top,
						300+q, 200);
			//Sleep(1);
			q++;
		}
		p=1; q=1;
		while(q<=200) {
		    MoveWindow(	lRect.left,
						lRect.top,
						600, 200+q);
			p++;
			q=p*p;
			//Sleep(1);
		}
		p--;
		q=p*p;
		while(q<=200) {
		    MoveWindow(	lRect.left,
						lRect.top,
						600, 200+q);
			//Sleep(1);
			q++;
		}
		m_Grafica=TRUE;
		m_lined=TRUE;
		DrawGraf(A);
		DrawGraf(B,RGB(100,100,100),FALSE);
		m_lined=FALSE;
	}
	else {
		while(q<=200) {
		    MoveWindow(	lRect.left,
						lRect.top,
						600, 400-q);
			p++;
			q=p*p;
			///Sleep(1);
		}
		p--;
		q=p*p;
		while(q<=200) {
		    MoveWindow(	lRect.left,
						lRect.top,
						600, 400-q);
			///Sleep(1);
			q++;
		}
		p=1; q=1;
		while(q<=300) {
		    MoveWindow(	lRect.left,
						lRect.top,
						600-q, 200);
			p++;
			q=p*p;
			///Sleep(1);
		}
		p--;
		q=p*p;
		while(q<=300) {
		    MoveWindow(	lRect.left,
						lRect.top,
						600-q, 200);
			///Sleep(1);
			q++;
		}
		m_Grafica=FALSE;
	}
	
}

void CCOOLWINDlg::OnResult() 
{
	// TODO: Add your control notification handler code here
/*	if (m_ResDlg == NULL)
	{
		m_ResDlg = new Result(this);
		if (m_ResDlg->Create() == TRUE)
			GetDlgItem(IDC_RESULT)->EnableWindow(FALSE);
		m_ResDlg->ShowWindow(TRUE);
	}
	else
		m_ResDlg->SetActiveWindow();*/
}

void CCOOLWINDlg::OnChangeEdit() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	m_resultado="";
	UpdateData(FALSE);
    CClientDC dc(this);
	char Q2[150];
	int x,y;
	strcpy(Q2,m_ecuacion);
	int W=rect(Q2);
//m_resultado=Q2;
//UpdateData(FALSE);
	int q=0;
	if( W ) {
		if(m_EQOK==TRUE) {
			for(y=70;y<77;y++) {
				for(x=18;x<175;x++) 
					dc.SetPixel(x,y,RGB(255-q,0,0));
				q+=30;
			}
			m_EQOK=FALSE;
		}
	}
	else {
		for(y=70;y<77;y++) {
			for(x=18;x<175;x++) 
				dc.SetPixel(x,y,RGB(0,255-q,0));
			q+=30;
		}
		A=org(Q2);
		while(simp(&A));
		B=deriva(A);
		while(simp(&B));
		m_EQOK=TRUE;
	}
    if(m_EQOK==TRUE) {
		m_lined=TRUE;
		DrawGraf(A);
		DrawGraf(B,RGB(100,100,100),FALSE);
		m_lined=FALSE;
		if(m_Grafica==TRUE&&m_gracur==ASK) {
			int q1,q2;
			if(m_Xescala>0)	q1=pix1*m_Xescala;
			else q1=pix1/-m_Xescala; 
			if(m_Xescala>0)	q2=pix2*m_Xescala;
			else q2=pix2/-m_Xescala; 
			q1+=(340+m_baseX);
			q2+=(340+m_baseX);
			CRect lRect;
			lRect.top=40;
			lRect.bottom=189;
			lRect.left=q1;
			lRect.right=q2;
			if(lRect.left<340)lRect.left=340;
			if(lRect.right>589)lRect.right=589;
			if(lRect.left>589)lRect.left=589;
			if(lRect.right<340)lRect.right=340;
			if(lRect.left!=lRect.right) {
				dc.InvertRect(lRect);
				m_redraw=TRUE;
			}
		}
	}
	ReleaseDC(&dc);	
	DrawEQ();
}

BOOL CCOOLWINDlg::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message) 
{
	// TODO: Add your message handler code here and/or call default
	if(m_cur!=ARROW) {
		Cursor(m_cur);
	    return TRUE;
	}
	return CDialog::OnSetCursor(pWnd, nHitTest, message);
}


HBRUSH CCOOLWINDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) 
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
	
	// TODO: Change any attributes of the DC here
		 // Set foreground and background colors only if this
         // is an edit control.         
	if (nCtlColor == CTLCOLOR_EDIT)
    {       // Set the edit control's foreground text color to
            // cyan and the text's background color to black.
            pDC->SetTextColor(RGB(0, 255, 255));
            pDC->SetBkColor(RGB(0, 0, 0));
			CBrush m_brBkgnd;
			m_brBkgnd.CreateSolidBrush( RGB(0, 0, 0) );
			return m_brBkgnd;
	}
	if(nCtlColor == CTLCOLOR_LISTBOX) {
			
            pDC->SetTextColor(RGB(120, 255, 0));
            pDC->SetBkColor(RGB(0, 0, 0));
			CBrush m_brBkgnd;
			m_brBkgnd.CreateSolidBrush( RGB(0, 0, 0) );
			return m_brBkgnd;
	}
	if(nCtlColor == CTLCOLOR_STATIC) {
            pDC->SetBkColor(RGB(0, 0, 0));
			CBrush m_brBkgnd;
			m_brBkgnd.CreateSolidBrush( RGB(0, 0, 0) );
			return m_brBkgnd;
	}
	// TODO: Return a different brush if the default is not desired
	return hbr;
}
void CCOOLWINDlg::OnActivate( UINT nState, CWnd* pWndOther, BOOL bMinimized)
{
	CClientDC dc(this);	
	CRect rcBARS;
	CRect rcDC;
	rcDC.top = rcDC.left = 0;
	rcDC.right = 299;
	rcDC.bottom = 15;

	rcBARS.top = 0;
	if(m_mined==TRUE) rcBARS.top = 32;
	if(nState==WA_INACTIVE) {
		m_desactivada=TRUE;
		m_olddes=TRUE;
		rcBARS.top+=16;
	}
	else m_desactivada=FALSE;
	if(nState==WA_ACTIVE) m_olddes=FALSE;

	rcBARS.left = 0;
	rcBARS.right = 299;
	rcBARS.bottom = rcBARS.top+15;
	::PaintDIB(dc.m_hDC, &rcDC, m_hBARS,
		&rcBARS, m_palDIB);
	ReleaseDC(&dc);
}

void CCOOLWINDlg::OnChangeLiminfEdit() 
{
	UpdateData(TRUE);
    pix1=atof(m_LimInf);
	pix2=atof(m_LimSup);

	if(m_gracur==ASK) {
		m_lined=TRUE;
		DrawGraf(A);
		DrawGraf(B,RGB(100,100,100),FALSE);
		m_lined=FALSE;
	
		CClientDC dc(this);
		int q1,q2;
		if(m_Xescala>0)	q1=pix1*m_Xescala;
		else q1=pix1/-m_Xescala; 
		if(m_Xescala>0)	q2=pix2*m_Xescala;
		else q2=pix2/-m_Xescala; 
		q1+=(340+m_baseX);
		q2+=(340+m_baseX);
		CRect lRect;
		lRect.top=40;
		lRect.bottom=189;
		lRect.left=q1;
		lRect.right=q2;
		if(lRect.left<340)lRect.left=340;
		if(lRect.right>589)lRect.right=589;
		if(lRect.left>589)lRect.left=589;
		if(lRect.right<340)lRect.right=340;

		if(lRect.left!=lRect.right) {
			dc.InvertRect(lRect);
			m_redraw=TRUE;
		}
		ReleaseDC(&dc);
	}
}

void CCOOLWINDlg::OnChangeLimsupEdit() 
{
	OnChangeLiminfEdit();	
}

void CCOOLWINDlg::OnBiseccion() 
{
	char Res[100];
	Acomoda(" i","   xn","   xl","   xu","error (%)",Res);
	m_iteracion.AddString(Res);
	m_iteracion.AddString("----------------------------------------------------------------------------");
	UpdateData(TRUE);
	double xerr=atof(m_MaxErr);
	double xl=pix1, xu=pix2, xr,xn,ea;
	double aa,bb;
	if(pix1>pix2) { xl=pix2; xu=pix1; }
	if(pix1==pix2) { m_iteracion.AddString("Los límites no pueden ser los mismos"); return; }
	aa=eval(A,xl);	 if(QERR) return;
	aa*=eval(A,xu); if(QERR) return;
	if(aa<=0) {
		xr=(xl+xu)/2;
		for(int ni=2;ni<MAXIT;ni++) {
			aa=eval(A,xl);	 if(QERR) return;
			aa*=eval(A,xr); if(QERR) return;
			if(aa!=0) {
				if(aa<0) xu=xr;
				if(aa>0) xl=xr;

				xn=(xl+xu)/2;
				if(xn!=0) {
					bb=(xn-xr);
					ea=bb/xn*100;
					if(ea<0) ea*=-1;
					Acomoda(ni,xn,xl,xu,ea,Res);
					m_iteracion.AddString(Res);
					if(ea<xerr) {  // RAIZ APROXIMADA:
						ftoa(xn,Res,10);
						m_resultado=Res;
						strcat(Res," (Aproximada)");
						m_iteracion.AddString(Res);
						UpdateData(FALSE);
						break;
					}
				}
				xr=xn;
			}
			else {
				ftoa(xr,Res,10);
				m_resultado=Res;
				strcat(Res," (Exacta)");
				m_iteracion.AddString(Res);
				UpdateData(FALSE);
				break;
			}
		}
		if(ni==MAXIT) m_iteracion.AddString(" -- No se encontro la raiz --");
	}
	else m_iteracion.AddString(" -- No se encontro una raiz en el intervalo --");
}
void CCOOLWINDlg::OnReglaFalsa() 
{
	char Res[100];
	Acomoda(" i","   xn","   xl","   xu","error (%)",Res);
	m_iteracion.AddString(Res);
	m_iteracion.AddString("----------------------------------------------------------------------------");
	UpdateData(TRUE);
	double xerr=atof(m_MaxErr);
	double xl=pix1, xu=pix2, xr,xn,ea;
	if(pix1>pix2) { xl=pix2; xu=pix1; }
	if(pix1==pix2) { m_iteracion.AddString("Los límites no pueden ser los mismos"); return; }
	double aa,bb;
	aa=eval(A,xl);	 if(QERR) return;
	aa*=eval(A,xu); if(QERR) return;
	if(aa<=0) {
		aa=eval(A,xu); if(QERR) return;
		bb=xl-xu;
		aa*=bb;
		bb=eval(A,xl); if(QERR) return;
		xr=eval(A,xu); if(QERR) return;
		bb-=xr;
		xr=xu-aa/bb;
		for(int ni=2;ni<MAXIT;ni++) {
			aa=eval(A,xl);	 if(QERR) return;
			aa*=eval(A,xr); if(QERR) return;
			if(aa!=0) {
				if(aa<0) xu=xr;
				if(aa>0) xl=xr;
				aa=eval(A,xu); if(QERR) return;
				bb=xl-xu;
				aa*=bb;
				bb=eval(A,xl); if(QERR) return;
				xn=eval(A,xu); if(QERR) return;
				bb-=xn;
				xn=xu-aa/bb;
				if(xn!=0) {
					bb=(xn-xr);
					ea=bb/xn*100;
					if(ea<0) ea*=-1;
					Acomoda(ni,xn,xl,xu,ea,Res);
					m_iteracion.AddString(Res);
					if(ea<xerr) {  // RAIZ APROXIMADA:
						ftoa(xn,Res,10);
						m_resultado=Res;
						strcat(Res," (Aproximada)");
						m_iteracion.AddString(Res);
						UpdateData(FALSE);
						break;
					}
				}
				xr=xn;
			}
			else {
				ftoa(xr,Res,10);
				m_resultado=Res;
				strcat(Res," (Exacta)");
				m_iteracion.AddString(Res);
				UpdateData(FALSE);
				break;
			}
		}
		if(ni==MAXIT) m_iteracion.AddString(" -- No se encontro la raiz --");
	}
	else m_iteracion.AddString(" -- No se encontro una raiz en el intervalo --");
}
void CCOOLWINDlg::OnPuntoFijo() 
{
	char Res[100];
	Acomoda(" i","       xi","   error (%)",Res);
	m_iteracion.AddString(Res);
	m_iteracion.AddString("------------------------------------------------------------");
	UpdateData(TRUE);
	double xerr=atof(m_MaxErr);
	double xn,xr=pix1,ea,bb;
	for(int ni=1;ni<MAXIT;ni++) {
		xn=eval(A,xr)+xr; if(QERR) return;
		if(xn!=0) {
			bb=(xn-xr);
			ea=bb/xn*100;
			if(ea<0) ea*=-1;
			bb=(xn-xr);
			ea=bb/xn*100;
			if(ea<0) ea*=-1;
			Acomoda(ni,xn,ea,Res);
			m_iteracion.AddString(Res);
			if(ea<xerr) {  // RAIZ APROXIMADA:
				ftoa(xn,Res,10);
				m_resultado=Res;
				strcat(Res," (Aproximada)");
				m_iteracion.AddString(Res);
				UpdateData(FALSE);
				break;
			}
		}
		else {
			ftoa(xn,Res,10);
			m_resultado=Res;
			strcat(Res," (Exacta)");
			m_iteracion.AddString(Res);
			UpdateData(FALSE);
			break;
		}
		xr=xn;
	}
	if(ni==MAXIT) m_iteracion.AddString(" -- No se encontro la raiz --");
}

void CCOOLWINDlg::OnNewton() 
{
	char Res[100];
	Acomoda(" i","       xi","   error (%)",Res);
	m_iteracion.AddString(Res);
	m_iteracion.AddString("------------------------------------------------------------");
	UpdateData(TRUE);
	double xerr=atof(m_MaxErr);
	double xn,xr=pix1,ea,aa,bb;
	for(int ni=1;ni<MAXIT;ni++) {
		aa=eval(B,xr);
		if(aa==0) QERR=DIV;
		if(QERR) return;	
		xn=xr-eval(A,xr)/aa;
		if(QERR) return;	
		if(xn!=0) {
			bb=(xn-xr);
			ea=bb/xn*100;
			if(ea<0) ea*=-1;
			Acomoda(ni,xn,ea,Res);
			m_iteracion.AddString(Res);
			if(ea<xerr) {  // RAIZ APROXIMADA:
				ftoa(xn,Res,10);
				m_resultado=Res;
				strcat(Res," (Aproximada)");
				m_iteracion.AddString(Res);
				UpdateData(FALSE);
				break;
			}
		}
		else {
			ftoa(xn,Res,10);
			m_resultado=Res;
			strcat(Res," (Exacta)");
			m_iteracion.AddString(Res);
			UpdateData(FALSE);
			break;
		}
		xr=xn;
	}
	if(ni==MAXIT) m_iteracion.AddString(" -- No se encontro la raiz --");
}
void CCOOLWINDlg::OnSecante() 
{
	char Res[100];
	Acomoda(" i","       xi","   error (%)",Res);
	m_iteracion.AddString(Res);
	m_iteracion.AddString("------------------------------------------------------------");
	UpdateData(TRUE);
	double xerr=atof(m_MaxErr);
	double xn,xo=pix1,xr=pix2,ea,aa,bb;
	if(pix1>pix2) { xo=pix2; xr=pix1; }
	if(pix1==pix2) { m_iteracion.AddString("Los límites no pueden ser los mismos"); return; }
	for(int ni=1;ni<MAXIT;ni++) {
		aa=eval(A,xr); if(QERR) return;
		bb=xo-xr;
		aa*=bb;
		bb=eval(A,xo); if(QERR) return;
		xn=eval(A,xr); if(QERR) return;
		bb-=xn;
		xn=xr-aa/bb;
		if(QERR) return;	
		if(xn!=0) {
			bb=(xn-xr);
			ea=bb/xn*100;
			if(ea<0) ea*=-1;
			Acomoda(ni,xn,ea,Res);
			m_iteracion.AddString(Res);
			if(ea<xerr) {  // RAIZ APROXIMADA:
				ftoa(xn,Res,10);
				m_resultado=Res;
				strcat(Res," (Aproximada)");
				m_iteracion.AddString(Res);
				UpdateData(FALSE);
				break;
			}
		}
		else {
			ftoa(xn,Res,10);
			m_resultado=Res;
			strcat(Res," (Exacta)");
			m_iteracion.AddString(Res);
			UpdateData(FALSE);
			break;
		}
		xr=xo;
		xo=xn;
	}
	if(ni==MAXIT) m_iteracion.AddString(" -- No se encontro la raiz --");
}
void CCOOLWINDlg::Acomoda(int s1, double s2, double s3, char *d)
{
	char A[10];
	char B[30];
	char C[30];
	itoa(s1,A,10);
	ftoa(s2,B,10,TRUE);
	ftoa(s3,C,10,TRUE);
	Acomoda(A,B,C,d);
}
void CCOOLWINDlg::Acomoda(int s1, double s2, double s3, double s4, double s5, char *d)
{
	char A[10];
	char B[30];
	char C[30];
	char D[30];
	char E[30];
	itoa(s1,A,10);
	ftoa(s2,B,6,TRUE);
	ftoa(s3,C,6,TRUE);
	ftoa(s4,D,6,TRUE);
	ftoa(s5,E,6,TRUE);
	Acomoda(A,B,C,D,E,d);
}
void CCOOLWINDlg::Acomoda(char *s1, char *s2, char *s3, char *d)
{
	strcpy(d,s1);
	strcat(d,"\t");
	strcat(d,s2);
	strcat(d,"\t");
	strcat(d,s3);
}
void CCOOLWINDlg::Acomoda(char *s1, char *s2, char *s3, char *s4, char *s5, char *d)
{
	strcpy(d,s1);
	strcat(d,"\t");
	strcat(d,s2);
	strcat(d,"\t");
	strcat(d,s3);
	strcat(d,"\t");
	strcat(d,s4);
	strcat(d,"\t");
	strcat(d,s5);
}
void CCOOLWINDlg::OnSolve()
{
	// TODO: Add your control notification handler code here
	m_resultado="";
	UpdateData(FALSE);
	m_iteracion.ResetContent();
	if(m_EQOK==FALSE) {
		m_iteracion.AddString(" La función es incorrecta!");
		return;
	}
	
	int tabs4[]={20,55,90,125};
	int tabs2[]={20,80};

	if(m_metodo==1||m_metodo==2||m_metodo==4)
		m_iteracion.SetTabStops(2,tabs2);
	if(m_metodo==3||m_metodo==5)
		m_iteracion.SetTabStops(4,tabs4);

	if(m_metodo==1) m_iteracion.AddString("Método de Newton Raphson");
	if(m_metodo==2) m_iteracion.AddString("Método de la Secante");
	if(m_metodo==3) m_iteracion.AddString("Método de la Bisección");
	if(m_metodo==4) m_iteracion.AddString("Método del Punto Fijo");
	if(m_metodo==5) m_iteracion.AddString("Método de la Regla Falsa");
	if(m_metodo==1) OnNewton();
	if(m_metodo==2) OnSecante();
	if(m_metodo==3) OnBiseccion();
	if(m_metodo==4) OnPuntoFijo();
	if(m_metodo==5) OnReglaFalsa();
	if(QERR) {
		m_iteracion.AddString(" No fue posible evaluar en un punto!");
		m_iteracion.AddString(" Intente otro intervalo o valor inicial.");
	}
}

void CCOOLWINDlg::OnChangeErrorEdit() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);	
}


BOOL CCOOLWINDlg::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	if(pMsg->message==WM_KEYDOWN&&pMsg->wParam==13) {
		OnSolve();
		return TRUE;
	}
	return CDialog::PreTranslateMessage(pMsg);
}
