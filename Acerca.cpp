// Acerca.cpp : implementation file
//

#include "stdafx.h"
#include "COOLWIN.h"
#include "Acerca.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Acerca dialog


Acerca::Acerca(CWnd* pParent /*=NULL*/)
	: CDialog(Acerca::IDD, pParent)
{
	//{{AFX_DATA_INIT(Acerca)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void Acerca::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(Acerca)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(Acerca, CDialog)
	//{{AFX_MSG_MAP(Acerca)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Acerca message handlers
