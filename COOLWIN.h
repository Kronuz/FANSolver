// COOLWIN.h : main header file for the COOLWIN application
//
//#include "COOLWINDlg.h"
#include "Acerca.h"
#include "dibapi.h"
#include "Master.h"
//#include "MatrixDlg.h"

#if !defined(AFX_COOLWIN_H__18C26F2C_DEDD_11D2_B275_90D54BC10801__INCLUDED_)
#define AFX_COOLWIN_H__18C26F2C_DEDD_11D2_B275_90D54BC10801__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols

#define TRAY_CALLBACK   (WM_USER + 0)

/////////////////////////////////////////////////////////////////////////////
#include <complex>

#include <math.h>
#define PI 3.1415926535897932384626433
#define EU 2.7182818284590452353602874
#define MAXL 150    // 150
#define MAXO 50		// 30
#define MAXNUM 50		// 30


#define POW 1
#define DIV 2
#define LOG 4
#define IMA 5

#define OP1 10		// (     debe ser el mas alto
#define OP2 1		// +, -
#define OP3 8		// sen, cos, tan, logs
#define OP4 5		// *
#define OP5 4		// /
#define OP6 6		// ^
#define OP7 7		//g

#define ARROW 1
#define MOVE 2
#define PAN 3
#define ZOOM 4
#define ASK 5

typedef std::complex<double> complejo;

extern BOOL hay_ecuacion;
extern BOOL hay_matriz;
extern int QERR;
extern int TOADD;
extern double VALS[MAXO];
extern char TXTVALS[MAXO][MAXNUM];

class Boton 
{
public:
    CRect lDCRect;
    CRect lACTIVORect;
    CRect lINACTIVORect;
	BOOL ovalo;
	int selected;
	int activo;
	Boton();
	void Inicia(CRect *lpACTIVORect, CRect *lpINACTIVORect, CRect *lpDCRect, BOOL oval=FALSE);
	void Inicia(CRect *lpFIRST, CRect *lpDCRect, BOOL oval=FALSE);
	void Actualiza(CClientDC *dc, HDIB &m_hBARS, CPalette* m_palDIB, int x, int y);
};
class BotonP:public Boton
{
public:
	int presion;
	CRect lACTIVOPRect;
	CRect lSELECTEDRect;
	BotonP();
	void Inicia(CRect *lpFIRST, CRect *lpDCRect,BOOL same=TRUE);
	void Actualiza(CClientDC *dc, HDIB &m_hBARS, CPalette* m_palDIB, int x, int y, BOOL press=FALSE, int ignore=FALSE, BOOL hip=FALSE);
};

struct arbol {
  char valor;
  arbol *left;
  arbol *right;
  arbol();
  arbol(char op);
  arbol( arbol &A);
  arbol(char op, arbol *A, arbol *B);
  void kill();
  arbol& operator= (arbol &A);
  arbol& operator= (char &A);
  arbol& operator*= (arbol &A);
  arbol& operator/= (arbol &A);
  arbol& operator+= (arbol &A);
  arbol& operator-= (arbol &A);
  friend arbol operator* (arbol &A,  arbol &B);
  friend arbol operator/ (arbol &A,  arbol &B);
  friend arbol operator+ (arbol &A,  arbol &B);
  friend arbol operator- (arbol &A,  arbol &B);
  friend arbol deriva(arbol &A);
  friend arbol obten(double num);
  friend int simp(arbol *A);
};

arbol operator* (arbol &A,  arbol &B);
arbol operator/ (arbol &A,  arbol &B);
arbol operator+ (arbol &A,  arbol &B);
arbol operator- (arbol &A,  arbol &B);

int rect(char *expr);
arbol org(char *str);
int simp(arbol *A);
double eval(arbol &T, double x);
void ftoa(double n, char *d, int p, BOOL ap=FALSE);

////////////////////////////////////////////////////////////////////
// CCOOLWINApp:
// See COOLWIN.cpp for the implementation of this class
//

class CCOOLWINApp : public CWinApp
{
public:
	CCOOLWINApp();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCOOLWINApp)
	public:
	virtual BOOL InitInstance();
	//}}AFX_VIRTUAL

// Implementation

	//{{AFX_MSG(CCOOLWINApp)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_COOLWIN_H__18C26F2C_DEDD_11D2_B275_90D54BC10801__INCLUDED_)
