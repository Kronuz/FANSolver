// MatrixDlg.cpp : implementation file
//

#include "stdafx.h"
#include "COOLWIN.h"
#include "MatrixDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//
#define ID_COPIAR						1030
#define ID_CORTAR						1031
#define ID_PEGAR						1032
#define ID_RESOLVER						1033

/////////////////////////////////////////////////////////////////////////////
// CMatrixDlg dialog


CMatrixDlg::CMatrixDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CMatrixDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CMatrixDlg)
	m_EditCellTxt = _T("");
	m_XValue = _T("");
	m_YValue = _T("");
	m_opciones = 1;
	m_YANO=0;
	//}}AFX_DATA_INIT
	hay_matriz=TRUE;
}
void CMatrixDlg::termina()
{
	if (m_hDIB != NULL)
		::GlobalFree((HGLOBAL) m_hDIB);
	if (m_palDIB != NULL)
		delete m_palDIB;
//  Shell_NotifyIcon (NIM_DELETE, &tnd);
	exit(1);
}
BOOL CMatrixDlg::OnEraseBkgnd(CDC *dc)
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
 
BOOL CMatrixDlg::OnInitDialog()
{
	CDialog::OnInitDialog();
    CRect lRect;
    GetWindowRect(&lRect);
	MoveWindow(	lRect.left,
				lRect.top,
				600, 400);
	CFile file;
	CFile fileB;
	char arch[10];
	strcpy(arch,"IMBACK.BMP");
	if (!file.Open((LPCTSTR)arch, CFile::modeRead)) 
		exit(1);
	strcpy(arch,"IMBARS.BMP");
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

	m_mined=FALSE;
    m_desactivada=FALSE;
	m_moving=FALSE;
	m_EditCell.Init(&m_grid);
	Editando=FALSE;
 m_baseX=125;
 m_baseY=75;
 m_Yescala=3;
 m_Xescala=3;
 oldpx=oldpy=0;
 m_lined=FALSE;
 pix1=pix2=0;
 m_redraw=FALSE;
 m_Metodo=2;
 m_onpan=FALSE;
 m_tozoom=FALSE;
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
	lActivo.top=82;
	lDC.left=350;

	lActivo.bottom=lActivo.top+22;
	lInactivo.top=lActivo.bottom+1;
	lInactivo.bottom=lInactivo.top+22;
	lActivoB.top=lInactivo.bottom+1;
	lActivoB.bottom=lActivoB.top+22;
	lDC.right=lDC.left+44;
	
	lActivo.top=160;
	lDC.left=107;
	lActivo.bottom=lActivo.top+24;
	lInactivo.top=lActivo.bottom+1;
	lInactivo.bottom=lInactivo.top+24;
	lActivoB.top=lInactivo.bottom+1;
	lActivoB.bottom=lActivoB.top+24;
	lDC.right=lDC.left+79;
	
	lActivo.left=231;
	lDC.top=160;
	lActivo.right=lActivo.left+79;
	lInactivo.left=lActivo.left;
	lInactivo.right=lActivo.right;
	lActivoB.left=lActivo.left;
	lActivoB.right=lActivo.right;
	lDC.bottom=lDC.top+24;
	BASolve.Inicia(&lActivoB,&lInactivo,&lDC);
	BSolve.Inicia(&lActivo,&lInactivo,&lDC);
///////////////////////////////////////////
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


	lActivo.top=65;
	lActivo.left=141;
	lActivo.bottom=lActivo.top+15;
	lActivo.right=lActivo.left+89;
	lDC.top=66;
	lDC.left=40;
	lDC.bottom=lDC.top+15;
	lDC.right=lDC.left+89;
	BM1.Inicia(&lActivo,&lDC); 

	lActivo.top=lActivo.top+48;
	lActivo.left=141;
	lActivo.bottom=lActivo.top+15;
	lActivo.right=lActivo.left+89;
	lDC.top=lDC.top+16;
	lDC.left=40;
	lDC.bottom=lDC.top+15;
	lDC.right=lDC.left+89;
	BM2.Inicia(&lActivo,&lDC);

	lActivo.top=lActivo.top+48;
	lActivo.left=141;
	lActivo.bottom=lActivo.top+15;
	lActivo.right=lActivo.left+89;
	lDC.top=lDC.top+17;
	lDC.left=40;
	lDC.bottom=lDC.top+15;
	lDC.right=lDC.left+89;
	BM3.Inicia(&lActivo,&lDC);

	lActivo.top=65;
	lActivo.left=231;
	lActivo.bottom=lActivo.top+15;
	lActivo.right=lActivo.left+89;
	lDC.top=lDC.top+16;
	lDC.left=39;
	lDC.bottom=lDC.top+15;
	lDC.right=lDC.left+89;
	BM4.Inicia(&lActivo,&lDC);

	lActivo.top=lActivo.top+48;
	lActivo.left=231;
	lActivo.bottom=lActivo.top+15;
	lActivo.right=lActivo.left+89;
	lDC.top=65;
	lDC.left=173;
	lDC.bottom=lDC.top+15;
	lDC.right=lDC.left+89;
	BM5.Inicia(&lActivo,&lDC);

	lActivo.top=224;
	lActivo.left=0;
	lActivo.bottom=lActivo.top+15;
	lActivo.right=lActivo.left+135;
	lDC.top=82;
	lDC.left=150;
	lDC.bottom=lDC.top+15;
	lDC.right=lDC.left+135;
	BM6.Inicia(&lActivo,&lDC);

	lActivo.top=lActivo.top+48;
	lActivo.bottom=lActivo.top+15;
	lActivo.right=lActivo.left+135;
	lDC.top=98;
	lDC.left=149;
	lDC.bottom=lDC.top+15;
	lDC.right=lDC.left+135;
	BM7.Inicia(&lActivo,&lDC);

	
	BM2.selected=TRUE;



	char num[10];
	for(int i=0;i<100;i++)
	  m_grid.SetColWidth(i,500);
	m_grid.SetRow(0);
	for(i=0;i<100;i++) {
	  m_grid.SetCol(i);
	  m_grid.SetText(itoa(i,num,10));
	}
	m_grid.SetCol(0);
	for(i=0;i<100;i++) {
	  m_grid.SetRow(i);
	  m_grid.SetText(itoa(i,num,10));
	}
	m_grid.SetCol(0);
	m_grid.SetRow(0);
	m_grid.SetText("");
	m_grid.SetCol(1);
	m_grid.SetRow(1);
	//A=org("3*x^2+5*x-3");
	A=org("3");
	while(simp(&A));
	m_EQOK=TRUE;
	m_lined=TRUE;
 m_cur=0;
 m_gracur=ASK;
 BGraAsk.selected=TRUE;

	return TRUE;
}
void CMatrixDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CMatrixDlg)
	DDX_Control(pDX, IDC_EDIT1, m_EditCell);
	DDX_Control(pDX, IDC_MSFLEXGRID2, m_grid);
	DDX_Text(pDX, IDC_EDIT1, m_EditCellTxt);
	DDX_Text(pDX, IDC_XVALUE, m_XValue);
	DDX_Text(pDX, IDC_YVALUE, m_YValue);
	DDX_Text(pDX, IDC_EDIT2, m_opciones);
	DDV_MinMaxLong(pDX, m_opciones, 1, 100);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CMatrixDlg, CDialog)
	//{{AFX_MSG_MAP(CMatrixDlg)
	ON_COMMAND(ID_COPIAR,   OnCopiar)
	ON_COMMAND(ID_CORTAR,   OnCortar)
	ON_COMMAND(ID_PEGAR,    OnPegar)
	ON_COMMAND(ID_RESOLVER, OnResolver)
	ON_WM_PALETTECHANGED()
	ON_WM_QUERYNEWPALETTE()
	ON_EN_KILLFOCUS(IDC_EDIT1, OnKillfocusEdit1)
	ON_WM_KEYDOWN()
	ON_WM_GETDLGCODE()
	ON_WM_CTLCOLOR()
	ON_EN_CHANGE(IDC_EDIT1, OnChangeEdit1)
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_ERASEBKGND()
	ON_WM_SETCURSOR()
	ON_WM_PAINT()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

BEGIN_MESSAGE_MAP(CEdicion, CEdit)
	//{{AFX_MSG_MAP(CEdicion)
	ON_WM_KEYDOWN()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

BEGIN_EVENTSINK_MAP(CEdicion, CEdit)
    //{{AFX_EVENTSINK_MAP(CEdicion)
	//}}AFX_EVENTSINK_MAP
END_EVENTSINK_MAP()

/////////////////////////////////////////////////////////////////////////////
// CMatrixDlg message handlers

BEGIN_EVENTSINK_MAP(CMatrixDlg, CDialog)
    //{{AFX_EVENTSINK_MAP(CMatrixDlg)
	ON_EVENT(CMatrixDlg, IDC_MSFLEXGRID2, -603 /* KeyPress */, OnKeyPressMsflexgrid2, VTS_PI2)
	ON_EVENT(CMatrixDlg, IDC_MSFLEXGRID2, -602 /* KeyDown */, OnKeyDownMsflexgrid2, VTS_PI2 VTS_I2)
	ON_EVENT(CMatrixDlg, IDC_MSFLEXGRID2, 70 /* RowColChange */, OnRowColChangeMsflexgrid2, VTS_NONE)
	ON_EVENT(CMatrixDlg, IDC_MSFLEXGRID2, 73 /* Scroll */, OnScrollMsflexgrid2, VTS_NONE)
	ON_EVENT(CMatrixDlg, IDC_MSFLEXGRID2, -605 /* MouseDown */, OnMouseDownMsflexgrid2, VTS_I2 VTS_I2 VTS_I4 VTS_I4)
	//}}AFX_EVENTSINK_MAP
END_EVENTSINK_MAP()

void CMatrixDlg::OnKeyPressMsflexgrid2(short FAR* KeyAscii) 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	CClientDC dc(this);
	CRect rect, rectW;
	
	long XPixelsPorPulgada=dc.GetDeviceCaps(LOGPIXELSX);
	long YPixelsPorPulgada=dc.GetDeviceCaps(LOGPIXELSY);

	long TwipsPorPixelX=1440/XPixelsPorPulgada;
	long TwipsPorPixelY=1440/YPixelsPorPulgada;

	long x=0;
	long y=0;

	if(m_grid.GetBorderStyle()==1) {
		x+=TwipsPorPixelX;
		y+=TwipsPorPixelY;
	}
	// salta las columnas y renglones fijos
	for(int i=0; i<m_grid.GetFixedCols();i++) {
		x+=m_grid.GetColWidth(i);
	}
	for(i=0; i<m_grid.GetFixedRows();i++) {
		y+=m_grid.GetRowHeight(i);
	}
	// encuentra la celda actual
	for(i=m_grid.GetLeftCol();i<m_grid.GetCol();i++) {
		x+=m_grid.GetColWidth(i);
	}
	for(i=m_grid.GetTopRow();i<m_grid.GetRow();i++) {
		y+=m_grid.GetRowHeight(i);
	}
	
	long ancho=(m_grid.GetColWidth(m_grid.GetCol()) -2) / TwipsPorPixelX;
	long alto =(m_grid.GetRowHeight(m_grid.GetRow()) -2) / TwipsPorPixelY;
	
	// mueve el editbox
	long xx=x/TwipsPorPixelX;
	long yy=y/TwipsPorPixelY;

	m_grid.GetWindowRect(rect);
	GetWindowRect(rectW);
	rect.top-=rectW.top;
	rect.left-=rectW.left;
	xx+=rect.left;
	yy+=rect.top;

	m_EditCell.MoveWindow( xx, yy, ancho, alto );
	
	//m_EditCellTxt=m_grid.GetText();
	m_EditCellTxt="";
	UpdateData(FALSE);
	
	m_EditCell.ShowWindow(SW_SHOW);
	m_EditCell.BringWindowToTop();
	m_EditCell.SetFocus();
	Editando=TRUE;
	m_EditCell.OnKeyDown(*KeyAscii,0,0);	
}

void CMatrixDlg::OnKillfocusEdit1() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	if(Editando==TRUE) {
	  Editando=FALSE;
	  m_grid.SetText(m_EditCellTxt);
	}
    m_EditCell.ShowWindow(SW_HIDE);
    m_EditCellTxt="";
	UpdateData(FALSE);
}
CEdicion::Init(CMSFlexGrid *grid)
{
	m_grid=grid;
}
void CEdicion::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	if(nChar==37&&nFlags==2379) {
		m_grid->SetFocus();
		if(m_grid->GetCol()>1)
		  m_grid->SetCol(m_grid->GetCol()-1);
	}
	else if(nChar==39&&nFlags==2381) {
		m_grid->SetFocus();
		if(m_grid->GetCol()<99)
		  m_grid->SetCol(m_grid->GetCol()+1);
	}
	else if(nChar==38&&nFlags==2376) {
		m_grid->SetFocus();
		if(m_grid->GetRow()>1)
		  m_grid->SetRow(m_grid->GetRow()-1);
	}
	else if(nChar==40&&nFlags==2384) {
		m_grid->SetFocus();
		if(m_grid->GetRow()<99)
		  m_grid->SetRow(m_grid->GetRow()+1);
	}
	else {
		if(((nChar<'0'||nChar>'9')&&nChar!='.'&&nChar!='-')) {
			nChar=0;
			nFlags=0;
			nRepCnt=0;
		}
	  CEdit::OnKeyDown(nChar, nRepCnt, nFlags);
	}
}
void CMatrixDlg::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	// TODO: Add your message handler code here and/or call default
	
	CDialog::OnKeyDown(nChar, nRepCnt, nFlags);
}

BOOL CMatrixDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	// TODO: Add your specialized code here and/or call the base class
	
	return CDialog::OnCommand(wParam, lParam);
}

void CMatrixDlg::OnKeyDownMsflexgrid2(short FAR* KeyCode, short Shift) 
{
	// TODO: Add your control notification handler code here
	
}

void CMatrixDlg::OnRowColChangeMsflexgrid2() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	long row=m_grid.GetRow();
	long col=m_grid.GetCol();
	
	if(m_grid.GetTopRow()>row){
		m_grid.SetTopRow(row);
		
	}
	if(row>m_grid.GetTopRow()+7) {
		m_grid.SetTopRow(row-7);
		
	}
	
	if(m_grid.GetLeftCol()>col) {
		m_grid.SetLeftCol(col);
		
	}
	if(col>m_grid.GetLeftCol()+5) {
		m_grid.SetLeftCol(col-5);
		
	}
	UpdateData(FALSE);
}

void CMatrixDlg::OnScrollMsflexgrid2() 
{
	// TODO: Add your control notification handler code here
	OnKillfocusEdit1();	
}
UINT CMatrixDlg::OnGetDlgCode()
{
  return DLGC_WANTALLKEYS;
}

HBRUSH CMatrixDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) 
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
	
	// TODO: Change any attributes of the DC here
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

void CMatrixDlg::OnMouseDownMsflexgrid2(short Button, short Shift, long x, long y) 
{
	// TODO: Add your control notification handler code here
	if(Button==2) {
		CMenu popup;
		CRect rect;
		m_grid.GetWindowRect(rect);
		long xx=x+rect.left;
		long yy=y+rect.top;
		popup.CreatePopupMenu();
		popup.AppendMenu(MF_STRING,ID_CORTAR,"Cor&tar");
		popup.AppendMenu(MF_STRING,ID_COPIAR,"&Copiar");
		popup.AppendMenu(MF_STRING,ID_PEGAR,"&Pegar");
		popup.AppendMenu(MF_SEPARATOR);
		popup.AppendMenu(MF_STRING,ID_RESOLVER,"&Resolver");
		popup.TrackPopupMenu(TPM_LEFTALIGN|TPM_RIGHTBUTTON|TPM_LEFTBUTTON,xx,yy,this);
	}
	
}
void CMatrixDlg::OnCopiar()
{
//	MessageBox("Copiar");
}
void CMatrixDlg::OnCortar()
{
//	MessageBox("Cortar");
}
void CMatrixDlg::OnPegar()
{
//	MessageBox("Pegar");
}
long double eleva(long double valor, int num){
	int i;
	int val = valor;
	for(i = 1; i < num; i++)
		valor = valor * val;
	return valor;
}

void CMatrixDlg::OnResolver()
{
	if(m_YANO!=m_Metodo&&m_YANO>4) {
		MessageBeep(0);
		return;
	}
	MainMatrix.Reajusta();
	if(MainMatrix.XSize==0||MainMatrix.YSize==0) return;
	switch(m_Metodo) {
	  case 1: Grafico(); break;
	  case 2: Gauss_Simple(); break;
	  case 3: Gauss_Jordan(); break;
	  case 4: Inversa(); break;
	  case 5: MinCuad(); break;
	  case 6: Polinomial(); break;
	  case 7: Interpola(); break;
//	  case 7: InterNewton(); break;
	}
	if(m_Metodo>4) m_YANO=m_Metodo;
}
/*
void CMatrixDlg::InterNewton() 
{
	CString Polinomio, Polis;
	int i,j,n, r=0;
	long double xi, yi, xj, den;
	long double dd[100];
	n=MainMatrix.YSize;
    for(i=0;i<n;i++)
	  dd[i]=MainMatrix.Get(1,i);
	for(i=0;i<n-1;i++) {
		xi=MainMatrix.Get(0,i);
		xj=MainMatrix.Get(0,i+1);
		yi=dd[i];
		yj=dd[i+1];
		dd[i]=(yj-yi)/(xj-xi);
	}
	char *pol = new char[strlen(Polinomio)+1];
	strcpy(pol,Polinomio);
//	MessageBox(pol);
	if(rect(pol)) MessageBeep(0);
	else {
	  A.kill();
	  A=org(pol);
	  while(simp(&A));
	  DrawGraf(A);
	}
	delete []pol;
} /**/
void CMatrixDlg::pivotea(int k, Matrix *Mat)
{
  long double b, bp, te, td;
  int i, j, jj=k, n;
  n=Mat->YSize;
  b=abs(Mat->Get(k,k));
  for(i=k+1;i<n;i++) {
    bp=abs(Mat->Get(k,i));
    if(b-bp<0) {
      b=bp;
      jj=i;
    }
  }
  if(jj!=k) {
    for(j=0;j<=n;j++) {
      te=Mat->Get(j,jj);
      td=Mat->Get(j,k);
      Mat->Set(j,jj,td);
      Mat->Set(j,k,te);
    }
  }

}

void CMatrixDlg::Interpola() 
{
	CString Polinomio, Polis;
	int i,j,n, r=0;
	char num[50];
	long double xi, yi, xj, den;
	n=MainMatrix.YSize;
	for(i=0;i<n;i++) {
		xi=MainMatrix.Get(0,i);
		yi=MainMatrix.Get(1,i);
		if(yi) {
		  if(r!=0) Polinomio+="+";
		  else r=1;
		  den=1;
		  for(j=0;j<n;j++) if(j!=i) {
			xj=MainMatrix.Get(0,j);
			if(xj<0) ftoa(-xj,num,40);
			else ftoa(xj,num,40);
			if(xj<0) Polis.Format("(x+%s)",num);
			else  Polis.Format("(x-%s)",num);
			den*=(xi-xj);
			Polinomio+=Polis;
		  }
		  yi/=den;
		  ftoa(yi,num,40);
		  if(yi<0) Polis.Format("(%s)",num);
		  else  Polis.Format("%s",num);

/*  if(yi-(long double)((long)yi))
		    if(yi<0) Polis.Format("(%.40lf)",yi);
			else Polis.Format("%.40lf",yi);
		  else
			if(yi<0) Polis.Format("(%d)",(long)yi);
			else Polis.Format("%d",(long)yi);*/
		  Polinomio+=Polis;
		}
	}
	char *pol = new char[strlen(Polinomio)+1];
	strcpy(pol,Polinomio);
/*	CString sz;
	sz.Format("%d",strlen(Polinomio)); 
	MessageBox(pol,sz); */
	if(rect(pol)) MessageBeep(0);
	else {
	  A=org(pol);
	  while(simp(&A));
	  DrawGraf(A);
	}
	delete []pol;
}
void CMatrixDlg::MinCuad() 
{
	int i,n;
	long double xx, yy, sx, sy, x2;
	long double xy, ym, xm, a1, a0;
	sx=sy=x2=xy=0;
	n=MainMatrix.YSize;
	for(i=0; i<n; i++)
	{
		xx=MainMatrix.Get(0,i);
		yy=MainMatrix.Get(1,i);
		sx = sx+xx;
		sy = sy+yy;
		x2 = x2+(xx * xx);
		xy = xy+(xx * yy);
	}
	xm = sx / n;
	ym = sy / n;
	a1 = (n * xy - sx * sy) / (n * x2 - sx * sx);
	a0 = ym - a1 * xm;
	CString Polinomio;
	if(a0) {
		if(a1<0) {
			if(a0-(long double)((long)a0)) {
				if(a1-(long double)((long)a1)) 
				  Polinomio.Format("%.40lf-%.40lfx",a0,-a1);
				else
				  Polinomio.Format("%.40lf-%dx",a0,(long)-a1);
			}
			else {
				if(a1-(long double)((long)a1)) 
				  Polinomio.Format("%d-%.40lfx",(long)a0,-a1);
				else
				  Polinomio.Format("%d-%dx",(long)a0,(long)-a1);
			}
		}
		else {
			if(a0-(long double)((long)a0)) {
				if(a1-(long double)((long)a1)) 
				  Polinomio.Format("%.40lf+%.40lfx",a0,a1);
				else
				  Polinomio.Format("%.40lf+%dx",a0,(long)a1);
			}
			else {
				if(a1-(long double)((long)a1)) 
				  Polinomio.Format("%d+%.40lfx",(long)a0,a1);
				else
				  Polinomio.Format("%d+%dx",(long)a0,(long)a1);
			}
		}
	}
	else {
		if(a1) {
			if(a1-(long double)((long)a1)) Polinomio.Format("%.40lfx",a1);
			else Polinomio.Format("%dx",(long)a1);
		}
	  else Polinomio.Format("0");
	}
	char *pol = new char[strlen(Polinomio)+1];
	strcpy(pol,Polinomio);
	//MessageBox(pol);
	if(rect(pol)) MessageBeep(0);
	else {
	  A=org(pol);
	  while(simp(&A));
	  DrawGraf(A);
	}
	delete []pol;
}
void CMatrixDlg::Polinomial() 
{
	Matrix *Mat= new Matrix;
	int m, n, i, j, k;
	char num[50];
	long double sx[100], sxy[100];
	long double temp;
	UpdateData(TRUE);
	m=(int)m_opciones;
	
	n=MainMatrix.YSize;
	if(m>n-1) m=n-1;
	m_opciones=m;
	if(m_opciones<1) m_opciones=1;
	UpdateData(FALSE);

	for(j=0;j<100;j++)
		sx[j] = sxy[j] = 0;
	sx[0] = n;
	for(i=0; i< n+1; i++){
		sxy[0] = sxy[0] + MainMatrix.Get(1,i);
	}
	for(i=1; i < 2*m+1; i++){
		for(j=0;j<n;j++){
			sx[i] = sx[i] + eleva(MainMatrix.Get(0,j),i);
		}
	}
	for(i=1; i< m+1; i++){
		for(j=0; j<=n; j++){
			sxy[i] = sxy[i] + MainMatrix.Get(1,j) * eleva(MainMatrix.Get(0,j),i);
		}
	}
	for(i=0; i<m+1; i++){
		for(j=0; j<m+1;j++){
			  Mat->Set(j,i,sx[i+j]);
		}
		Mat->Set(m+1,i,sxy[i]);
	}
	n=Mat->YSize;
  
  for(k=0;k<n;k++) {
    pivotea(k, Mat);
    temp=Mat->Get(k,k);
    if(temp) {
      for(j=0;j<=n;j++)
        Mat->Set(j,k,Mat->Get(j,k)/temp);
    }
    for(i=0;i<n;i++) {
      if(i!=k) {
        temp=Mat->Get(k,i);
        for(j=0;j<=n;j++)
          Mat->Set( j, i, Mat->Get(j,i) - ( Mat->Get(j,k)*temp ) );
      }
    }
  }

	m=Mat->XSize-1;
	CString Polinomio, Polis;
	for(i=0;i<n;i++) {
		temp=Mat->Get(m,i);
		if(temp) {
		  if(temp<0) ftoa(-temp,num,40);
		  else ftoa(temp,num,40);
		  if(i==0) {
		    if(temp<0) Polis.Format("-%s", num);
			else Polis.Format("%s", num);
		  }
		  else if(i==1) {
			if(temp<0) Polis.Format("-%sx", num);
			else Polis.Format("+%s", num);
		  }
		  else {
			if(temp<0) Polis.Format( "-%sx^%d",num, i);
			else Polis.Format( "+%sx^%d",num, i);
		  }

		  Polinomio+=Polis;
		}
	}
	char *pol = new char[strlen(Polinomio)+1];
	strcpy(pol,Polinomio);
	//MessageBox(pol);
	if(rect(pol)) MessageBeep(0);
	else {
	  A=org(pol);
	  while(simp(&A));
	  DrawGraf(A);
	}
	delete []pol;
	delete Mat;
}
void CMatrixDlg::Inversa() 
{
	char num[50];
	int i, j, k, n;
	long double temp;
	n=MainMatrix.YSize;

	for(i=0;i<n;i++)
		for(j=n;j<(2*n);j++)
			MainMatrix.Set(j,i,0);
	for(i=0,j=n;i<n;i++,j++)
		MainMatrix.Set(j,i,1);

	for(k=0;k<n;k++) {
		pivotea(k,&MainMatrix);
		temp=MainMatrix.Get(k,k);
		if(temp) {
		  for(j=0;j<(2*n);j++)
	        MainMatrix.Set(j,k,MainMatrix.Get(j,k)/temp);
	    }
	    for(i=0;i<n;i++) {
		if(i!=k) {
	        temp=MainMatrix.Get(k,i);
			for(j=0;j<(2*n);j++)
			  MainMatrix.Set( j, i, MainMatrix.Get(j,i) - ( MainMatrix.Get(j,k)*temp ) );
		}
		}
	}
	for(int y=0;y<MainMatrix.YSize;y++)
		for(int x=0;x<MainMatrix.XSize;x++) {
			ftoa(MainMatrix.Get(x,y),num,20);
			m_grid.SetTextMatrix(y+1,x+1,num);
		}
}
void CMatrixDlg::Grafico() 
{
	char num[50];
	for(int y=0;y<MainMatrix.YSize;y++)
		for(int x=0;x<MainMatrix.XSize;x++) {
			ftoa(MainMatrix.Get(x,y),num,20);
			m_grid.SetTextMatrix(y+1,x+1,num);
		}
}
void CMatrixDlg::Gauss_Jordan() 
{
	char num[50];
	int i, j, k, n;
	long double temp;
	n=MainMatrix.YSize;

  for(k=0;k<n;k++) {
	pivotea(k,&MainMatrix);
    temp=MainMatrix.Get(k,k);
    if(temp) {
      for(j=0;j<=n;j++)
        MainMatrix.Set(j,k,MainMatrix.Get(j,k)/temp);
    }
    for(i=0;i<n;i++) {
      if(i!=k) {
        temp=MainMatrix.Get(k,i);
        for(j=0;j<=n;j++)
          MainMatrix.Set( j, i, MainMatrix.Get(j,i) - ( MainMatrix.Get(j,k)*temp ) );
      }
    }
  }
  
	for(int y=0;y<MainMatrix.YSize;y++)
		for(int x=0;x<MainMatrix.XSize;x++) {
			ftoa(MainMatrix.Get(x,y),num,20);
			m_grid.SetTextMatrix(y+1,x+1,num);
		}
}
void CMatrixDlg::Gauss_Simple() 
{
	char num[50];
	int i, j, k, n, nx, last=MainMatrix.XSize;
	long double qt, pt, sum, temp;
	n=MainMatrix.YSize;
	OnKillfocusEdit1();
	//Aliminacion hacia adelante:
    for(k=1;k<n;k++) {
		pivotea(k-1,&MainMatrix);
		temp=MainMatrix.Geti(k,k);
		if(temp) {
			for(i=k+1;i<=n;i++) {
				qt=MainMatrix.Geti(i,k)/temp;
				for(j=k+1;j<=n+1;j++) {
					pt=MainMatrix.Geti(i,j)-qt*MainMatrix.Geti(k,j);
					MainMatrix.Seti(i,j,pt);
				}
			}
			for(i=k+1;i<=n;i++) {
				MainMatrix.Seti(i,k,0);
			}
		}
	}
	//Sustraccion hacia atras:
	pt=MainMatrix.Geti(n,n+1)/MainMatrix.Geti(n,n);
	MainMatrix.Seti(n,last+1,pt);
	for(nx=1;nx<n;nx++) {
		sum=0;
		i=n-nx;
		for(j=i+1;j<=n;j++) {
			sum=sum+MainMatrix.Geti(i,j)*MainMatrix.Geti(j,last+1);
		}
		pt=(MainMatrix.Geti(i,n+1)-sum)/MainMatrix.Geti(i,i);
		MainMatrix.Seti(i,last+1,pt);
	} 

	// Lo dibuja:
	for(int y=0;y<MainMatrix.YSize;y++)
		for(int x=0;x<MainMatrix.XSize;x++) {
			ftoa(MainMatrix.Get(x,y),num,20);
			m_grid.SetTextMatrix(y+1,x+1,num);
		}
}
void CMatrixDlg::En_Matriz(long double xx, long double yy) 
{
  char num[50];
  unsigned long y=m_grid.GetRow();
  unsigned long x=m_grid.GetCol();
  MainMatrix.Set(x-1,y-1,xx);
  MainMatrix.Set(x,y-1,yy);
  ftoa(xx,num,20);
  m_grid.SetTextMatrix(y,x,num);
  ftoa(yy,num,20);
  m_grid.SetTextMatrix(y,x+1,num);
  m_grid.SetRow(y+1);
  m_opciones=MainMatrix.YSize-1;
  if(m_opciones<1) m_opciones=1;
  UpdateData(FALSE);
}
void CMatrixDlg::OnChangeEdit1() 
{

	// TODO: Add your control notification handler code here
	
	int x=m_grid.GetCol()-1;
	int y=m_grid.GetRow()-1;
	UpdateData(TRUE);
	long double num=atof(m_EditCellTxt);
	MainMatrix.Set(x,y,num);
  m_opciones=MainMatrix.YSize-1;
  if(m_opciones<1) m_opciones=1;
  UpdateData(FALSE);
}
void Matrix::Resize(int x, int y)
{
	if(x<XSize) x=XSize;
	if(y<YSize) y=YSize;
	int xx,yy;
	for(yy=0;yy<y;yy++) 
		for(xx=0;xx<x;xx++) {
			if(xx>=XSize||yy>=YSize)
			  contenido[xx][yy]=0;
		}
	YSize=y;
	XSize=x;
}
long double Matrix::Seti(int x, int y, long double num)
{
	return Set(y-1,x-1,num);
}
long double Matrix::Geti(int x, int y)
{
	return Get(y-1,x-1);
}
long double Matrix::Get(int x, int y)
{
	if(y+1>YSize||x+1>XSize) return 0;
	return contenido[x][y];
	/*long offset=y*XSize+x;
	return *(contenido+offset);*/
}
long double Matrix::Set(int x, int y, long double num)
{
	if(y+1>YSize||x+1>XSize) Resize(x+1,y+1);
	long double oldnum=contenido[x][y];
	contenido[x][y]=num;
	//Reajusta();

	/*long offset=y*XSize+x;
	long double oldnum=*(contenido+offset);
	*(contenido+offset)=num; */
	return oldnum;
}
void Matrix::Reajusta()
{
	int x,y,p;
	for(y=YSize;y>=0;y--) {
		p=0;
		for(x=0;x<XSize;x++) {
			if(Get(x,y)!=0) {
				p++;
				break;
			}
		}
		if(p==0&&YSize>0) YSize=y;
		else break;
	}
	for(x=XSize;x>=0;x--) {
		p=0;
		for(y=0;y<YSize;y++) {
			if(Get(x,y)!=0) {
				p++;
				break;
			}
		}
		if(p==0&&XSize>YSize+1) XSize=x;
		else break;
	}
}
Matrix::Matrix()
{
  XSize=0;
  YSize=0;
  for(int y=0; y<100; y++)
    for(int x=0; x<100; x++)
      contenido[x][y]=0;
}
Matrix::~Matrix()
{
}

BOOL CMatrixDlg::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	if(pMsg->message==WM_KEYDOWN) {
		BOOL iq=FALSE;
		
		if(pMsg->wParam>='0'&&pMsg->wParam<='9') iq=TRUE;
		if(pMsg->wParam>=96&&pMsg->wParam<=105) iq=TRUE;
		if(pMsg->wParam==189||pMsg->wParam==190) iq=TRUE;
		if(pMsg->wParam==109||pMsg->wParam==110) iq=TRUE;
		if(pMsg->wParam<32) iq=TRUE;
		if(pMsg->wParam==13) {
			pMsg->wParam=39;
			pMsg->lParam=156041217L;
		}
		if(pMsg->wParam==46&&pMsg->lParam==156434433L) {
			long colsel=m_grid.GetColSel();
			long rowsel=m_grid.GetRowSel();
			
			long currow=m_grid.GetRow();
			long curcol=m_grid.GetCol();
			long ix, iy, ex, ey, x, y;
			if(colsel>curcol) {
				ix=curcol;
				ex=colsel;
			}
			else {
				ix=colsel;
				ex=curcol;
			}
			if(rowsel>currow) {
				iy=currow;
				ey=rowsel;
			}
			else {
				iy=rowsel;
				ey=currow;
			}
			for(y=iy; y<=ey; y++)
				for(x=ix; x<=ex; x++) {
					m_grid.SetTextMatrix(y,x,"");
					MainMatrix.Set(x-1,y-1,0);
				}
			MainMatrix.Reajusta();
		}
		if(pMsg->wParam==38&&pMsg->lParam==155713537L) iq=TRUE;
		if(pMsg->wParam==40&&pMsg->lParam==156237825L) iq=TRUE;
		if(pMsg->wParam==39&&pMsg->lParam==156041217L) iq=TRUE;
		if(pMsg->wParam==37&&pMsg->lParam==155910145L) iq=TRUE;

		if(pMsg->wParam==34&&pMsg->lParam==156303361L) iq=TRUE;
		if(pMsg->wParam==33&&pMsg->lParam==155779073L) iq=TRUE;
		if(pMsg->wParam==35&&pMsg->lParam==156172289L) iq=TRUE;
		if(pMsg->wParam==36&&pMsg->lParam==155648001L) iq=TRUE;
		if(iq==FALSE) return TRUE;
	}
	return CDialog::PreTranslateMessage(pMsg);
}

void CMatrixDlg::OnLButtonDown(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	SetCapture();
	if(point.y<16) m_moving=TRUE;
	else m_moving=FALSE;
	CRect lRect;
	GetWindowRect(&lRect);
    m_olddx=point.x+lRect.left;
    m_olddy=point.y+lRect.top;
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
			m_lined=FALSE;
		}
		if(m_cur==ZOOM) {
			m_lastzoom=TRUE;
			m_tozoom=TRUE;
			m_zoomed=FALSE;
			m_lined=FALSE;
		}
	}
	if(m_cur==ASK&&m_EQOK==TRUE&&m_Metodo>4/*&&(m_grid.GetRow()<6||m_Metodo==5)/**/) {
		if(point.x>340&&point.x<589&&point.y>40&&point.y<189) {
			m_asking=TRUE;
			long double xx=point.x-340-m_baseX, nx;
			long double yy=m_baseY-(point.y-40), ny;
			if(m_Xescala>0) nx=(double)xx/(double)m_Xescala;
			else nx=(double)xx*(double)-m_Xescala;
			if(m_Yescala>0) ny=(double)yy/(double)m_Yescala;
			else ny=(double)yy*(double)-m_Yescala; /**/
			En_Matriz(nx,ny);
			OnResolver();
		}
	}
	
	CDialog::OnLButtonDown(nFlags, point);
}

void CMatrixDlg::OnLButtonUp(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	m_Mpressed=FALSE;
	if(BM1.presion||BM2.presion||BM3.presion||BM4.presion||BM5.presion||BM6.presion||BM7.presion)
		Activa();
	if(BGraMove.presion||BGraAsk.presion||BGraZoom.presion)
		ActivaG();
	if(BClose.activo==TRUE) OnOK();
	if(BMin.activo==TRUE) {
		BMin.activo=FALSE;
		ShowWindow(SW_HIDE);
	}
	if(BSys.activo==TRUE) {
		Acerca AC(this);
		AC.DoModal();
	}
	if(BSolve.activo==TRUE) {
		OnResolver();
	}
	if(m_onpan==TRUE||m_tozoom==TRUE||m_moving==TRUE) {
		m_lined=TRUE;
		DrawGraf(A);
	}
	if(BAGra.activo==TRUE) {
		m_Xescala=3;
		m_Yescala=3;
		m_baseX=125;
		m_baseY=75;
		UpdateData(FALSE);
		pix1=0;
		pix2=0;
		m_lined=TRUE;
		DrawGraf(A);
	}
	m_moving=FALSE;
	m_onpan=FALSE;
	m_tozoom=FALSE;
	ReleaseCapture();
	CheckSysButtons(-1,-1);
	CheckButtons(-1,-1);
	CDialog::OnLButtonUp(nFlags, point);
}

void CMatrixDlg::OnMouseMove(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
		CRect lRect;
		GetWindowRect(&lRect);
	    int m_dx=point.x+lRect.left;
	    int m_dy=point.y+lRect.top;
	    int difx=m_dx-m_olddx;
	    int dify=m_dy-m_olddy;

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
	}
		else {
		  CheckSysButtons(point.x,point.y);
	      CheckButtons(point.x,point.y);
		  if(point.y<16&&point.x<269&&point.x>16) Cursor(MOVE);
		  else if(point.x>=340&&point.x<590&&point.y>=40&&point.y<190) {
			escribe(point.x-340-m_baseX,0,0);
			Cursor(m_gracur);
		  }
		  else Cursor(ARROW);
		}
	CDialog::OnMouseMove(nFlags, point);
}
CMatrixDlg::~CMatrixDlg()
{
	if (m_hDIB != NULL)
		::GlobalFree((HGLOBAL) m_hDIB);
	if (m_palDIB != NULL)
		delete m_palDIB;
	hay_matriz=FALSE;

}
void CMatrixDlg::OnPaletteChanged( CWnd* pFocusWnd)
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
BOOL CMatrixDlg::OnQueryNewPalette() 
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

void CMatrixDlg::PutPixel(CClientDC *dc, int x, int y, COLORREF color)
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
void CMatrixDlg::DrawAxes()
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
void CMatrixDlg::DrawGraf(arbol &EQ, COLORREF col, BOOL Axes)
{
//  if(m_Grafica==FALSE) return;
//  if(m_mined==TRUE) return;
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
void CMatrixDlg::escribe(int x, int d1, int d2)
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
	UpdateData(FALSE); 
	ReleaseDC(&dc);
}

void CMatrixDlg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	// TODO: Add your message handler code here
	DrawGraf(A);
	BShow();
	BShowG();

	// Do not call CDialog::OnPaint() for painting messages
}
void CMatrixDlg::Cursor(int tipo)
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
BOOL CMatrixDlg::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message) 
{
	// TODO: Add your message handler code here and/or call default
	if(m_cur!=ARROW) {
		Cursor(m_cur);
	    return TRUE;
	}
	return CDialog::OnSetCursor(pWnd, nHitTest, message);
}
void CMatrixDlg::CheckSysButtons(int x, int y)
{
	if(m_desactivada==TRUE) return;
	CClientDC dc(this);
	BSys.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
	//if(BSys.activo==TRUE) 
	BMin.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
	BMax.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
	BClose.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
	BASolve.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
	BAGra.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
	ReleaseDC(&dc);
}
void CMatrixDlg::CheckButtons(int x, int y)
{
	if(m_desactivada==TRUE) return;
	CClientDC dc(this);
    if(m_Mpressed) {
		BGraMove.Actualiza(&dc, m_hBARS, m_palDIB, x, y,TRUE);
		BGraZoom.Actualiza(&dc, m_hBARS, m_palDIB, x, y,TRUE);
		BGraAsk.Actualiza(&dc, m_hBARS, m_palDIB, x, y,TRUE);
		BM1.Actualiza(&dc, m_hBARS, m_palDIB, x, y, TRUE);
		BM2.Actualiza(&dc, m_hBARS, m_palDIB, x, y, TRUE);
		BM3.Actualiza(&dc, m_hBARS, m_palDIB, x, y, TRUE);
		BM4.Actualiza(&dc, m_hBARS, m_palDIB, x, y, TRUE);
		BM5.Actualiza(&dc, m_hBARS, m_palDIB, x, y, TRUE);
		BM6.Actualiza(&dc, m_hBARS, m_palDIB, x, y, TRUE);
		BM7.Actualiza(&dc, m_hBARS, m_palDIB, x, y, TRUE);
		//if(BMG.selected==TRUE) BMG.Actualiza(&dc, m_hBARS, m_palDIB, x, y, TRUE,FALSE,TRUE);
		//else BMG.Actualiza(&dc, m_hBARS, m_palDIB, x, y, TRUE);
	}
	else {
		BGraMove.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
		BGraZoom.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
		BGraAsk.Actualiza(&dc, m_hBARS, m_palDIB, x, y);

		BGra.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
		BSolve.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
		BM1.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
		BM2.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
		BM3.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
		BM4.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
		BM5.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
		BM6.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
		BM7.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
		//BMG.Actualiza(&dc, m_hBARS, m_palDIB, x, y);
	}
	ReleaseDC(&dc);
}
void CMatrixDlg::Activa()
{
		CClientDC dc(this);
		BM1.activo=FALSE;
		BM2.activo=FALSE;
		BM3.activo=FALSE;
		BM4.activo=FALSE;
		BM5.activo=FALSE;
		BM6.activo=FALSE;
		BM7.activo=FALSE;
		if(BM1.selected!=BM1.presion) {
			BM1.selected=BM1.presion;
			if(BM1.selected==TRUE) m_Metodo=1;
			BM1.Actualiza(&dc, m_hBARS, m_palDIB, -1, -1,FALSE,TRUE);
		}
		if(BM2.selected!=BM2.presion) {
			BM2.selected=BM2.presion;
			if(BM2.selected==TRUE) m_Metodo=2;
			BM2.Actualiza(&dc, m_hBARS, m_palDIB, -1, -1,FALSE,TRUE);
		}
		if(BM3.selected!=BM3.presion) {
			BM3.selected=BM3.presion;
			if(BM3.selected==TRUE) m_Metodo=3;
			BM3.Actualiza(&dc, m_hBARS, m_palDIB, -1, -1,FALSE,TRUE);
		}
		if(BM4.selected!=BM4.presion) {
			BM4.selected=BM4.presion;
			if(BM4.selected==TRUE) m_Metodo=4;
			BM4.Actualiza(&dc, m_hBARS, m_palDIB, -1, -1,FALSE,TRUE);
		}
		if(BM5.selected!=BM5.presion) {
			BM5.selected=BM5.presion;
			if(BM5.selected==TRUE) m_Metodo=5;
			BM5.Actualiza(&dc, m_hBARS, m_palDIB, -1, -1,FALSE,TRUE);
		}
		if(BM6.selected!=BM6.presion) {
			BM6.selected=BM6.presion;
			if(BM6.selected==TRUE) m_Metodo=6;
			BM6.Actualiza(&dc, m_hBARS, m_palDIB, -1, -1,FALSE,TRUE);
		}
		if(BM7.selected!=BM7.presion) {
			BM7.selected=BM7.presion;
			if(BM7.selected==TRUE) m_Metodo=7;
			BM7.Actualiza(&dc, m_hBARS, m_palDIB, -1, -1,FALSE,TRUE);
		}

		BM1.presion=FALSE;
		BM2.presion=FALSE;
		BM3.presion=FALSE;
		BM4.presion=FALSE;
		BM5.presion=FALSE;
		BM6.presion=FALSE;
		BM7.presion=FALSE;
		ReleaseDC(&dc);
}
void CMatrixDlg::ActivaG()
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
void CMatrixDlg::BShow()
{
  CClientDC dc(this);
  BM1.activo=FALSE;
  BM2.activo=FALSE;
  BM3.activo=FALSE;
  BM4.activo=FALSE;
  BM5.activo=FALSE;
  BM6.activo=FALSE;
  BM7.activo=FALSE;

  BM1.Actualiza(&dc, m_hBARS, m_palDIB, -1, -1,FALSE,TRUE);
  BM2.Actualiza(&dc, m_hBARS, m_palDIB, -1, -1,FALSE,TRUE);
  BM3.Actualiza(&dc, m_hBARS, m_palDIB, -1, -1,FALSE,TRUE);
  BM4.Actualiza(&dc, m_hBARS, m_palDIB, -1, -1,FALSE,TRUE);
  BM5.Actualiza(&dc, m_hBARS, m_palDIB, -1, -1,FALSE,TRUE);
  BM6.Actualiza(&dc, m_hBARS, m_palDIB, -1, -1,FALSE,TRUE);
  BM7.Actualiza(&dc, m_hBARS, m_palDIB, -1, -1,FALSE,TRUE);
  ReleaseDC(&dc);
}
void CMatrixDlg::BShowG()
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
