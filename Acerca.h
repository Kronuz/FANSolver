#if !defined(AFX_ACERCA_H__E2191C81_EE95_11D2_B275_B0ED4BC10801__INCLUDED_)
#define AFX_ACERCA_H__E2191C81_EE95_11D2_B275_B0ED4BC10801__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Acerca.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// Acerca dialog
#include "COOLWIN.h"

class Acerca : public CDialog
{
// Construction
public:
	Acerca(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(Acerca)
	enum { IDD = IDD_ABOUT };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(Acerca)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(Acerca)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_ACERCA_H__E2191C81_EE95_11D2_B275_B0ED4BC10801__INCLUDED_)
