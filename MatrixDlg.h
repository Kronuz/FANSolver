//{{AFX_INCLUDES()
#include "msflexgrid1.h"
//}}AFX_INCLUDES
#if !defined(AFX_MATRIXDLG_H__92C766FE_09D2_11D3_B275_C0094DC1F509__INCLUDED_)
#define AFX_MATRIXDLG_H__92C766FE_09D2_11D3_B275_C0094DC1F509__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "COOLWINDlg.h"
// MatrixDlg.h : header file
//
/////////////////////////////////////////////////////////////////////////////
struct Matrix {
	int XSize;
	int YSize;
	//long double *contenido;
	long double contenido[100][100];
	long double Get(int x, int y);
	long double Set(int x, int y, long double num);
	long double Geti(int x, int y);
	long double Seti(int x, int y, long double num);
	void Resize(int x, int y);
	void Reajusta();
	Matrix();
	~Matrix();
};

class CEdicion : public CEdit
{
	CMSFlexGrid	*m_grid;
public:
	Init(CMSFlexGrid *grid);
	// Generated message map functions
	//{{AFX_MSG(CEdicion)
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	DECLARE_EVENTSINK_MAP()
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
// CMatrixDlg dialog

class CMatrixDlg : public CDialog
{
// Construction
public:
	CMatrixDlg(CWnd* pParent = NULL);   // standard constructor
	~CMatrixDlg();
	Matrix MainMatrix;
	BOOL Editando;
	BOOL m_moving;
	int m_olddx, m_olddy, m_metodo, m_olddes;
	int m_gracur, m_cur, m_Grafica, m_Mpressed, m_onpan, m_tozoom, m_asking;
	
	int m_baseX, m_baseY, m_EQOK;
	int m_oldbaseX, m_oldbaseY,m_YANO;
	int m_Xescala, m_Yescala, oldpx, oldpy, m_lined;

	arbol A;

	HDIB m_hDIB;
	HDIB m_hBARS;
	CPalette* m_palDIB;
	BOOL m_mined, m_Metodo;
    BOOL m_desactivada, m_redraw;
	int m_zoomed, m_lastzoom;
	double pix1, pix2;


	BotonP BM1, BM2, BM3, BM4, BM5, BM6, BM7;
	BotonP BMG,BGraZoom, BGraMove, BGraAsk;
	Boton BMin, BMax, BClose, BSys;
	Boton BGra,BSolve; 
	Boton BAGra,BASolve; 
	void CheckSysButtons(int x, int y);
	void CheckButtons(int x, int y);
    void Activa();
    void ActivaG();
	void BShow();
	void BShowG();
	void Cursor(int tipo);

	void DrawAxes();
	void DrawGraf(arbol &EQ, COLORREF col = RGB(255,0,0), BOOL Axes=TRUE);
	void PutPixel(CClientDC *dc, int x, int y, COLORREF color);
	void En_Matriz(long double xx, long double yy);

    void termina();
	void escribe(int x, int d1, int d2);

	void Grafico();
	void Gauss_Simple();
	void Gauss_Jordan();
	void Inversa();
	void Polinomial();
	void MinCuad();
	void Interpola();
	void pivotea(int k, Matrix *Mat);

// Dialog Data
	//{{AFX_DATA(CMatrixDlg)
	enum { IDD = IDD_MATRIZ };
	CEdicion m_EditCell;
	CMSFlexGrid	m_grid;
	CString	m_EditCellTxt;
	CString	m_XValue;
	CString	m_YValue;
	long	m_opciones;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMatrixDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CMatrixDlg)
	afx_msg void OnCopiar();
	afx_msg void OnCortar();
	afx_msg void OnPegar();
	afx_msg void OnResolver();
	virtual BOOL OnInitDialog();
	afx_msg void OnPaletteChanged( CWnd* pFocusWnd);
	afx_msg	BOOL OnQueryNewPalette();
	afx_msg void OnKeyPressMsflexgrid2(short FAR* KeyAscii);
	afx_msg void OnKillfocusEdit1();
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnKeyDownMsflexgrid2(short FAR* KeyCode, short Shift);
	afx_msg void OnRowColChangeMsflexgrid2();
	afx_msg void OnScrollMsflexgrid2();
	afx_msg UINT OnGetDlgCode();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnMouseDownMsflexgrid2(short Button, short Shift, long x, long y);
	afx_msg void OnChangeEdit1();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg BOOL OnEraseBkgnd(CDC *dc);
	afx_msg void OnPaint();
    afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
	DECLARE_EVENTSINK_MAP()
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MATRIXDLG_H__92C766FE_09D2_11D3_B275_C0094DC1F509__INCLUDED_)
