#if !defined(AFX_RESULT_H__2B831421_DF64_11D2_B275_90D64BC10801__INCLUDED_)
#define AFX_RESULT_H__2B831421_DF64_11D2_B275_90D64BC10801__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Result.h : header file

#include "COOLWIN.h"
//

/////////////////////////////////////////////////////////////////////////////
// Result dialog

class Result : public CDialog
{
// Construction
public:
	Result(CWnd* pParent = NULL);   // standard constructor
	BOOL Create();

// Dialog Data
	//{{AFX_DATA(Result)
//	enum { IDD = IDD_DIALOG1 };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(Result)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	CWnd* m_pParent;
	int m_nID;

	// Generated message map functions
	//{{AFX_MSG(Result)
	virtual void OnCancel();
	virtual void PostNcDestroy();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_RESULT_H__2B831421_DF64_11D2_B275_90D64BC10801__INCLUDED_)
