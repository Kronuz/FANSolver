// COOLWINDlg.h : header file
//

#if !defined(AFX_COOLWINDLG_H__18C26F2E_DEDD_11D2_B275_90D54BC10801__INCLUDED_)
#define AFX_COOLWINDLG_H__18C26F2E_DEDD_11D2_B275_90D54BC10801__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define MAXIT 150

#include "COOLWIN.h"
/////////////////////////////////////////////////////////////////////////////
// CCOOLWINDlg dialog
class CCOOLWINDlg : public CDialog
{
  void CheckSysButtons(int x, int y);
  void CheckButtons(int x, int y);
  void MinMaxi();
  void Cursor(int tipo);
  void escribe(int x, int d1, int d2);
  CSize EQsize(CClientDC *dc, int fs, arbol *A);
  void EQpaint(CClientDC *dc, int fs, int x, int y, arbol *A);
  void DrawEQ();
  void BShow();
  void Acomoda(int s1, double s2, double s3, char *d);
  void Acomoda(char *s1, char *s2, char *s3, char *d);
  void Acomoda(int s1, double s2, double s3, double s4, double s5, char *d);
  void Acomoda(char *s1, char *s2, char *s3, char *s4, char *s5, char *d);
  void termina();
  void OnBiseccion();
  void OnNewton();
  void OnPuntoFijo();
  void OnReglaFalsa();
  void OnSecante();
  void Activa();
  void ActivaG();
  void BShowG();

// Construction
public:
	//CCOOLWINDlg(UNIT nIDTemplate, CWnd *pParentWnd=NULL);
	CCOOLWINDlg(CWnd* pParent = NULL);	// standard constructor
	~CCOOLWINDlg();
	int m_cur, m_gracur;
	int m_olddx, m_olddy;
	int m_Grafica, m_lined, m_desactivada, m_olddes;
	int m_mined, oldpx, oldpy;
	int m_EQOK, m_lastzoom, m_asking;
	int m_baseX, m_baseY, m_onpan, m_tozoom, m_nomove, m_zoomed;
	int m_oldbaseX, m_oldbaseY;
	int m_Xescala, m_Yescala;
	int m_redraw, m_metodo;
	double pix1, pix2;
	arbol A, B;
	BotonP BM1, BM2, BM3, BM4, BM5;
	BotonP BMG,BGraZoom, BGraMove, BGraAsk;
	Boton BMin, BMax, BClose, BSys;
	Boton BGra,BSolve; 
	Boton BAGra,BASolve; 
	HDIB m_hDIB;
	HDIB m_hBARS;
	CPalette* m_palDIB;
	int m_moving, m_Mpressed;
	void OnSolve();
	void DrawAxes();
	void DrawGraf(arbol &EQ, COLORREF col = RGB(255,0,0), BOOL Axes=TRUE);
	void PutPixel(CClientDC *dc, int x, int y, COLORREF color);
//	void OnTrayCallback(WPARAM wParam, LPARAM lParam);
// Dialog Data
	//{{AFX_DATA(CCOOLWINDlg)
	enum { IDD = IDD_COOLWIN_DIALOG };
	CListBox	m_iteracion;
	CEdit	m_eqedit;
	CString	m_ecuacion;
	CString	m_resultado;
	CString	m_XValue;
	CString	m_YValue;
	CString	m_LimInf;
	CString	m_LimSup;
	CString	m_MaxErr;
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCOOLWINDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	HICON m_hIcon;
//	NOTIFYICONDATA tnd;

	// Generated message map functions
	//{{AFX_MSG(CCOOLWINDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg BOOL OnEraseBkgnd(CDC *dc);
	afx_msg void OnGraph();
	afx_msg void OnResult();
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnPaletteChanged( CWnd* pFocusWnd);
	afx_msg	BOOL OnQueryNewPalette();
	afx_msg void OnChangeEdit();
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnActivate( UINT nState, CWnd* pWndOther, BOOL bMinimized );
	afx_msg void OnChangeLiminfEdit();
	afx_msg void OnChangeLimsupEdit();
	afx_msg void OnChangeErrorEdit();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_COOLWINDLG_H__18C26F2E_DEDD_11D2_B275_90D54BC10801__INCLUDED_)
