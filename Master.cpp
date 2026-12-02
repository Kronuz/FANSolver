// Master.cpp : implementation file
//

#include "stdafx.h"
#include "COOLWIN.h"
#include "Master.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMaster dialog


CMaster::CMaster(CWnd* pParent /*=NULL*/)
	: CDialog(CMaster::IDD, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	//{{AFX_DATA_INIT(CMaster)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}
void CMaster::Cursor(int tipo)
{
	//if(m_Mpressed==TRUE) return;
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

void CMaster::termina()
{
	if (m_hDIB != NULL)
		::GlobalFree((HGLOBAL) m_hDIB);
	if (m_palDIB != NULL)
		delete m_palDIB;
  Shell_NotifyIcon (NIM_DELETE, &tnd);
	exit(1);
}
CMaster::~CMaster()
{
	if (m_hDIB != NULL)
		::GlobalFree((HGLOBAL) m_hDIB);
	if (m_palDIB != NULL)
		delete m_palDIB;
	Shell_NotifyIcon (NIM_DELETE, &tnd);
}
BOOL CMaster::OnInitDialog()
{
    CRect lRect;
    GetWindowRect(&lRect);
	MoveWindow(	lRect.left,
				lRect.top,
				350, 200);
	lstrcpyn (tnd.szTip, "Programa de Fundamentos de Análisis Numérico", sizeof (tnd.szTip));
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

	ModifyStyleEx(WS_EX_APPWINDOW, WS_EX_TOOLWINDOW);	

	CDialog::OnInitDialog();

	CFile file;
	CFile fileB;
	char arch[10];
	strcpy(arch,"MAINBACK.BMP");
	if (!file.Open((LPCTSTR)arch, CFile::modeRead)) 
		exit(1);
	strcpy(arch,"MAINBARS.BMP");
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
	
	m_cur=0;
	m_mined=FALSE;
    m_desactivada=FALSE;
	m_Mpressed=FALSE;
	m_olddes=FALSE;

    CRgn MyRgn, MyRgnX;
	tagPOINT puntos[11];
	puntos[0].x=50,  puntos[0].y=50;
	puntos[1].x=240, puntos[1].y=50;
	puntos[2].x=240, puntos[2].y=80;
	puntos[3].x=300, puntos[3].y=80;
	puntos[4].x=300, puntos[4].y=50;
	puntos[5].x=325, puntos[5].y=50;
	puntos[6].x=350, puntos[6].y=75;
	puntos[7].x=350, puntos[7].y=150;
	puntos[8].x=300, puntos[8].y=200;
	puntos[9].x=0,   puntos[9].y=200;
   puntos[10].x=0,  puntos[10].y=100;

    MyRgn.CreatePolygonRgn(puntos,11,ALTERNATE);

	MyRgnX.CreateEllipticRgn(300,50,350,100);
	MyRgn.CombineRgn(&MyRgn, &MyRgnX, RGN_OR);
	
	MyRgnX.CreateEllipticRgn(250,0,290,40);
	MyRgn.CombineRgn(&MyRgn, &MyRgnX, RGN_OR);

	MyRgnX.CreateRectRgn(250,20,290,70);
	MyRgn.CombineRgn(&MyRgn, &MyRgnX, RGN_OR);

	MyRgnX.CreateRectRgn(50,0,270,40);
	MyRgn.CombineRgn(&MyRgn, &MyRgnX, RGN_OR);

    /*MyRgn.CreateEllipticRgn(0, 0, 100, 100);
	MyRgnX.CreateEllipticRgn(100, 50, 200, 150);
	MyRgn.CombineRgn(&MyRgn, &MyRgnX, RGN_OR);
	MyRgnX.CreateRectRgn(50, 50, 150, 100);
	MyRgn.CombineRgn(&MyRgn, &MyRgnX, RGN_OR);
	MyRgnX.CreateRectRgn(20, 120, 80, 150);
	MyRgn.CombineRgn(&MyRgn, &MyRgnX, RGN_OR);*/
    SetWindowRgn(MyRgn, TRUE);
	MyRgn.DeleteObject();
	MyRgnX.DeleteObject();

/*	lstrcpyn (tnd.szTip, "Programa de Fundamentos de Análisis Numérico", sizeof (tnd.szTip));
	tnd.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP;
	tnd.uID = (UINT)IDI_WINLOGO;
	tnd.cbSize = sizeof (NOTIFYICONDATA);
	tnd.hWnd = this->GetSafeHwnd();
	tnd.uCallbackMessage = TRAY_CALLBACK;
	tnd.hIcon = m_hIcon;
	Shell_NotifyIcon (NIM_ADD, &tnd);
	ModifyStyleEx(WS_EX_APPWINDOW, WS_EX_TOOLWINDOW);	
	APPBARDATA appbar;
	appbar.cbSize=sizeof(APPBARDATA);
	appbar.hWnd = this->GetSafeHwnd();
	SHAppBarMessage(ABM_REMOVE, &appbar); */

/////// BOTONES:
	CRect lActivo;
	CRect lActivoB;
	CRect lInactivo;
	CRect lDC;

	lActivo.top=0;
	lActivo.bottom=lActivo.top+49;

	lInactivo.top=lActivo.bottom+1;
	lInactivo.bottom=lInactivo.top+49;

	lActivoB.top=lInactivo.bottom+1;
	lActivoB.bottom=lActivoB.top+49;

//Ecuacines:
	lDC.left=40;
	lDC.top=70;
	lActivo.left=0;

	lDC.right=lDC.left+89;
	lDC.bottom=lDC.top+49;

	lActivo.right=lActivo.left+89;
	lInactivo.left=lActivo.left;
	lInactivo.right=lActivo.right;
	lActivoB.left=lActivo.left;
	lActivoB.right=lActivo.right;

	BAEcuacion.Inicia(&lActivoB,&lInactivo,&lDC,TRUE);
	BEcuacion.Inicia(&lActivo,&lInactivo,&lDC,TRUE);
//Integracion:
	lDC.left=144;
	lDC.top=74;
	lActivo.left=90;

	lDC.right=lDC.left+89;
	lDC.bottom=lDC.top+49;

	lActivo.right=lActivo.left+89;
	lInactivo.left=lActivo.left;
	lInactivo.right=lActivo.right;
	lActivoB.left=lActivo.left;
	lActivoB.right=lActivo.right;

	BAIntegra.Inicia(&lActivoB,&lInactivo,&lDC,TRUE);
	BIntegra.Inicia(&lActivo,&lInactivo,&lDC,TRUE);
//Matrices:
	lDC.left=84;
	lDC.top=135;
	lActivo.left=180;

	lDC.right=lDC.left+89;
	lDC.bottom=lDC.top+49;

	lActivo.right=lActivo.left+89;
	lInactivo.left=lActivo.left;
	lInactivo.right=lActivo.right;
	lActivoB.left=lActivo.left;
	lActivoB.right=lActivo.right;

	BAMatriz.Inicia(&lActivoB,&lInactivo,&lDC,TRUE);
	BMatriz.Inicia(&lActivo,&lInactivo,&lDC,TRUE);

////////////////
	return TRUE;  // return TRUE  unless you set the focus to a control
	
}
void CMaster::CheckSysButtons(int x, int y)
{
	if(m_desactivada==TRUE) return;
	CClientDC dc(this);
	if(m_Mpressed) {
	  BAEcuacion.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
	  BAIntegra.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
	  BAMatriz.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
	}
	else {
	  BEcuacion.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
	  BIntegra.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
	  BMatriz.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
	}
	ReleaseDC(&dc);
}

void CMaster::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CMaster)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CMaster, CDialog)
	//{{AFX_MSG_MAP(CMaster)
	ON_WM_PALETTECHANGED()
	ON_WM_QUERYNEWPALETTE()
	ON_BN_CLICKED(IDC_MatrixSolve, OnMatrixSolve)
	ON_BN_CLICKED(IDC_EqSolve, OnEqSolve)
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_ERASEBKGND()
	ON_WM_ACTIVATE()
	ON_WM_LBUTTONDBLCLK()
	ON_WM_SETCURSOR()
	ON_MESSAGE(TRAY_CALLBACK, OnTrayCallback)
	ON_WM_RBUTTONUP()
	ON_COMMAND(IDD_POPUP_A, OnPopUp_A)
	ON_COMMAND(IDD_POPUP_B, OnPopUp_B)
	ON_COMMAND(IDD_POPUP_C, OnPopUp_C)
	ON_COMMAND(IDD_POPUP_D, OnPopUp_D)
	ON_COMMAND(IDD_POPUP_E, OnPopUp_E)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CMaster message handlers
void CMaster::OnTrayCallback(WPARAM wParam, LPARAM lParam)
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
			if(hay_matriz==TRUE) {
			  MatrixSolver->ShowWindow(SW_SHOW);
			  MatrixSolver->SetForegroundWindow();
			}
			if(hay_ecuacion==TRUE) {
			  EqSolver->ShowWindow(SW_SHOW);
			  EqSolver->SetForegroundWindow();
			}
			
		}
		
	}
	/*if (uMouseMsg == WM_RBUTTONDOWN) {
		if (uID == (UINT)IDI_WINLOGO) {
			CMenu popup;
			popup.CreatePopupMenu();
			popup.AppendMenu(MF_STRING,IDD_POPUP_A,"&Activa...");
			popup.AppendMenu(MF_STRING,IDD_POPUP_B,"&Cancelar");
			popup.AppendMenu(MF_SEPARATOR);
			popup.AppendMenu(MF_STRING,IDD_POPUP_C,"&Salir");
			
			popup.TrackPopupMenu(TPM_LEFTBUTTON|TPM_RIGHTBUTTON|TPM_RIGHTALIGN,0,0,this);
		}
		
	}*/
}

void CMaster::OnMatrixSolve() 
{
	// TODO: Add your control notification handler code here
	CMatrixDlg MatrixSolve(this);
	MatrixSolver=&MatrixSolve;
	MatrixSolve.DoModal();
}

void CMaster::OnEqSolve() 
{
	// TODO: Add your control notification handler code here
    CCOOLWINDlg EqSolve(this);
	EqSolver=&EqSolve;
	EqSolve.DoModal();
}
void CMaster::OnLButtonDblClk(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	OnLButtonDown(nFlags, point);
	//CDialog::OnLButtonDblClk(nFlags, point);
}

void CMaster::OnLButtonDown(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	//if(rect.PtInRect(point))
	SetCapture();
	m_moving=FALSE;
	//if(point.y<16) m_moving=TRUE;
	//else m_moving=FALSE;
	CRect lRect;
	GetWindowRect(&lRect);
    m_olddx=point.x+lRect.left;
    m_olddy=point.y+lRect.top;

	CRgn MyRgn, MyRgnX;
	MyRgn.CreateEllipticRgn(250,0,290,40);
	MyRgnX.CreateRectRgn(250,20,290,70);
	MyRgn.CombineRgn(&MyRgn, &MyRgnX, RGN_OR);

	MyRgnX.CreateRectRgn(50,0,270,40);
	MyRgn.CombineRgn(&MyRgn, &MyRgnX, RGN_OR);
	if(MyRgn.PtInRegion(point))
		m_moving=TRUE;
	MyRgn.DeleteObject();
	MyRgnX.DeleteObject();

	if(m_moving==FALSE) {
		m_Mpressed=TRUE;
		if(m_olddes==FALSE)
		  CheckSysButtons(point.x,point.y);
	}
	m_olddes=FALSE;

	CDialog::OnLButtonDown(nFlags, point);
}

void CMaster::OnLButtonUp(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	m_moving=FALSE;
	ReleaseCapture();
	if(BAEcuacion.activo==TRUE) {
		CheckSysButtons(-1,-1);
		OnEqSolve();
	}
	else if(BAIntegra.activo==TRUE) {
		CheckSysButtons(-1,-1);
		//OnEqSolve();
	}
	else if(BAMatriz.activo==TRUE) {
		CheckSysButtons(-1,-1);
		OnMatrixSolve();
	}
	m_Mpressed=FALSE;
	CheckSysButtons(-1,-1);

	CDialog::OnLButtonUp(nFlags, point);
}

void CMaster::OnMouseMove(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
		CRect lRect;
		GetWindowRect(&lRect);
	    int m_dx=point.x+lRect.left;
	    int m_dy=point.y+lRect.top;
	    int difx=m_dx-m_olddx;
	    int dify=m_dy-m_olddy;
		

		if(m_moving==TRUE) {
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
			CheckSysButtons(point.x,point.y);
			CRgn MyRgn, MyRgnX;
			MyRgn.CreateEllipticRgn(250,0,290,40);
			MyRgnX.CreateRectRgn(250,20,290,70);
			MyRgn.CombineRgn(&MyRgn, &MyRgnX, RGN_OR);
		
			MyRgnX.CreateRectRgn(50,0,270,40);
			MyRgn.CombineRgn(&MyRgn, &MyRgnX, RGN_OR);
			if(MyRgn.PtInRegion(point))	Cursor(MOVE);
			else Cursor(ARROW);
			MyRgn.DeleteObject();
			MyRgnX.DeleteObject();
	
		}

	CDialog::OnMouseMove(nFlags, point);
}
BOOL CMaster::OnEraseBkgnd(CDC *dc)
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
		CRect rcDC;

		rcDIB.top = rcDIB.left = 0;
		rcDIB.right = cxDIB;
		rcDIB.bottom = cyDIB;
		::PaintDIB(dc->m_hDC, &rcDIB, m_hDIB,
			&rcDIB, m_palDIB);

		rcDIB.top = rcDIB.left = 0;
		rcDIB.right = 299;
		rcDIB.bottom = 15;

		rcDC.top = 0;
		rcDC.left = 50;
		rcDC.right = 290;
		rcDC.bottom = 70;

		rcBARS.top = 0;  //96
		rcBARS.bottom = rcBARS.top+70;
		if(m_desactivada==TRUE) {
			rcBARS.top=rcBARS.top+71;
			rcBARS.bottom = rcBARS.top+70;
		}
		rcBARS.left = 270;  //270
		rcBARS.right = 510;

		::PaintDIB(dc->m_hDC, &rcDC, m_hBARS,
			&rcBARS, m_palDIB);

	}
	return TRUE;
}
void CMaster::OnPaletteChanged( CWnd* pFocusWnd)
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
BOOL CMaster::OnQueryNewPalette() 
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
void CMaster::OnActivate( UINT nState, CWnd* pWndOther, BOOL bMinimized)
{
	CClientDC dc(this);	
	CRect rcBARS;
	CRect rcDC;
	rcDC.top = 0;
	rcDC.left = 50;
	rcDC.right = 290;
	rcDC.bottom = 70;

	rcBARS.top = 0;  //96
	rcBARS.bottom = rcBARS.top+70;
	if(nState==WA_INACTIVE) {
		m_desactivada=TRUE;
		m_olddes=TRUE;
		rcBARS.top=rcBARS.top+71;
		rcBARS.bottom = rcBARS.top+70;
	}
	else m_desactivada=FALSE;
	if(nState==WA_ACTIVE) m_olddes=FALSE;

	rcBARS.left = 270;  //270
	rcBARS.right = 510;
	

	::PaintDIB(dc.m_hDC, &rcDC, m_hBARS,
		&rcBARS, m_palDIB);
	ReleaseDC(&dc);
}

BOOL CMaster::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message) 
{
	// TODO: Add your message handler code here and/or call default
	if(m_cur!=ARROW) {
		Cursor(m_cur);
	    return TRUE;
	}
	return CDialog::OnSetCursor(pWnd, nHitTest, message);
}

void CMaster::OnRButtonUp(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
  if(m_cur==MOVE) {
	CRect rect;
	int x=point.x;
	int y=point.y;
	GetWindowRect(&rect);
	x+=rect.left;
	y+=rect.top;
	CMenu popup;
	popup.CreatePopupMenu();
	popup.AppendMenu(MF_STRING,IDD_POPUP_A,"&Recuperar");
	popup.AppendMenu(MF_STRING,IDD_POPUP_B,"&Encoger");
	popup.AppendMenu(MF_STRING,IDD_POPUP_C,"&Minimizar");
	popup.AppendMenu(MF_SEPARATOR);
	popup.AppendMenu(MF_STRING,IDD_POPUP_D,"&Cerrar");
	popup.AppendMenu(MF_SEPARATOR);
	popup.AppendMenu(MF_STRING,IDD_POPUP_E,"&Acerca de...");
	popup.TrackPopupMenu(TPM_LEFTBUTTON|TPM_RIGHTBUTTON|TPM_LEFTALIGN,x,y,this);
	popup.DestroyMenu();
	CDialog::OnRButtonUp(nFlags, point);
  }
}
void CMaster::OnPopUp_A()
{
}
void CMaster::OnPopUp_B()
{
}
void CMaster::OnPopUp_C()
{
	ShowWindow(SW_HIDE);
}
void CMaster::OnPopUp_D()
{
	OnOK();
}
void CMaster::OnPopUp_E()
{
	Acerca AC(this);
	AC.DoModal();
}

