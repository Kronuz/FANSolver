#if !defined(AFX_MASTER_H__92C766FD_09D2_11D3_B275_C0094DC1F509__INCLUDED_)
#define AFX_MASTER_H__92C766FD_09D2_11D3_B275_C0094DC1F509__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Master.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMaster dialog
#include "COOLWIN.h"
#include "COOLWINDlg.h"
#include "MatrixDlg.h"

class CMaster : public CDialog
{
// Construction
public:
	CMaster(CWnd* pParent = NULL);   // standard constructor
	~CMaster();
	CMatrixDlg *MatrixSolver;
    CCOOLWINDlg *EqSolver;
	void termina();
	void Cursor(int tipo);
	BOOL m_moving;
	int m_cur, m_gracur;
	int m_olddx, m_olddy;
	HDIB m_hDIB;
	HDIB m_hBARS;
	CPalette* m_palDIB;
	BOOL m_mined;
	BOOL m_Mpressed;
    BOOL m_desactivada;
	BOOL m_olddes;

	Boton BEcuacion,BAEcuacion; 
	Boton BIntegra,BAIntegra; 
	Boton BMatriz, BAMatriz;
	void CheckSysButtons(int x, int y);
	

// Dialog Data
	//{{AFX_DATA(CMaster)
	enum { IDD = IDD_MAIN_DIALOG };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
protected:
	HICON m_hIcon;
	NOTIFYICONDATA tnd;
	afx_msg void OnTrayCallback(WPARAM wParam, LPARAM lParam);
	afx_msg void OnPopUp_A();
	afx_msg void OnPopUp_B();
	afx_msg void OnPopUp_C();
	afx_msg void OnPopUp_D();
	afx_msg void OnPopUp_E();


	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMaster)
	virtual BOOL OnInitDialog();
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CMaster)
	afx_msg void OnPaletteChanged( CWnd* pFocusWnd);
	afx_msg	BOOL OnQueryNewPalette();
	afx_msg void OnMatrixSolve();
	afx_msg void OnEqSolve();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg BOOL OnEraseBkgnd(CDC *dc);
	afx_msg void OnActivate( UINT nState, CWnd* pWndOther, BOOL bMinimized );
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MASTER_H__92C766FD_09D2_11D3_B275_C0094DC1F509__INCLUDED_)
