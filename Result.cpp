// Result.cpp : implementation file
//

#include "stdafx.h"
#include "COOLWIN.h"
#include "Result.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Result dialog


Result::Result(CWnd* pParent /*=NULL*/)
	: CDialog(Result::IDD, pParent)
{
	//{{AFX_DATA_INIT(Result)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	ASSERT(pParent != NULL);

	m_pParent = pParent;
	m_nID = Result::IDD;
}


void Result::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(Result)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(Result, CDialog)
	//{{AFX_MSG_MAP(Result)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Result message handlers

BOOL Result::Create()
{
//	return CDialog::Create(m_nID, m_pParent);
	return CDialog::Create(m_nID, NULL);
}

void Result::OnCancel()
{
	((CCOOLWINDlg*)m_pParent)->OnBox();
	DestroyWindow();
}

void Result::PostNcDestroy()
{
	delete this;
}
