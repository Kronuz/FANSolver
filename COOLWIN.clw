; CLW file contains information for the MFC ClassWizard

[General Info]
Version=1
LastClass=CMatrixDlg
LastTemplate=CDialog
NewFileInclude1=#include "stdafx.h"
NewFileInclude2=#include "COOLWIN.h"

ClassCount=6
Class1=CCOOLWINApp
Class2=CCOOLWINDlg

ResourceCount=6
Resource2=IDD_COOLWIN_DIALOG
Resource1=IDR_MAINFRAME
Class3=Result
Resource3=IDD_COOLWIN_DIALOG (Spanish (Modern))
Class4=Acerca
Resource4=IDD_ABOUT (Spanish (Modern))
Resource5=IDD_MAIN_DIALOG
Class5=CMaster
Class6=CMatrixDlg
Resource6=IDD_MATRIZ (Spanish (Modern))

[CLS:CCOOLWINApp]
Type=0
HeaderFile=COOLWIN.h
ImplementationFile=COOLWIN.cpp
Filter=N
LastObject=CCOOLWINApp

[CLS:CCOOLWINDlg]
Type=0
HeaderFile=COOLWINDlg.h
ImplementationFile=COOLWINDlg.cpp
Filter=D
BaseClass=CDialog
VirtualFilter=dWC
LastObject=CCOOLWINDlg



[DLG:IDD_COOLWIN_DIALOG]
Type=1
ControlCount=3
Control1=IDOK,button,1342242817
Control2=IDCANCEL,button,1342242816
Control3=IDC_STATIC,static,1342308352
Class=CCOOLWINDlg

[DLG:IDD_COOLWIN_DIALOG (Spanish (Modern))]
Type=1
Class=CCOOLWINDlg
ControlCount=8
Control1=IDC_EDIT1,edit,1342242960
Control2=IDC_ITERACION,listbox,1342177665
Control3=IDC_EDIT2,edit,1476395152
Control4=IDC_LIMINF_EDIT,edit,1342242961
Control5=IDC_LIMSUP_EDIT,edit,1342242961
Control6=IDC_ERROR_EDIT,edit,1342251153
Control7=IDC_XVALUE,edit,1476403329
Control8=IDC_YVALUE,edit,1476403329

[CLS:Result]
Type=0
HeaderFile=Result.h
ImplementationFile=Result.cpp
BaseClass=CDialog
Filter=D
LastObject=Result
VirtualFilter=dWC

[CLS:Acerca]
Type=0
HeaderFile=Acerca.h
ImplementationFile=Acerca.cpp
BaseClass=CDialog
Filter=D
LastObject=Acerca

[DLG:IDD_ABOUT (Spanish (Modern))]
Type=1
Class=Acerca
ControlCount=14
Control1=IDOK,button,1342242817
Control2=IDC_STATIC,static,1342181390
Control3=IDC_STATIC,static,1342308352
Control4=IDC_STATIC,static,1342308353
Control5=IDC_STATIC,static,1342308353
Control6=IDC_STATIC,static,1342308353
Control7=IDC_STATIC,static,1342308353
Control8=IDC_STATIC,static,1342308353
Control9=IDC_STATIC,static,1342308353
Control10=IDC_STATIC,static,1342308352
Control11=IDC_STATIC,static,1342177294
Control12=IDC_STATIC,static,1342308352
Control13=IDC_STATIC,static,1342308352
Control14=IDC_STATIC,static,1342308353

[DLG:IDD_MATRIZ (Spanish (Modern))]
Type=1
Class=CMatrixDlg
ControlCount=5
Control1=IDC_MSFLEXGRID2,{6262D3A0-531B-11CF-91F6-C2863C385E30},1342242816
Control2=IDC_EDIT1,edit,1073807490
Control3=IDC_XVALUE,edit,1476403329
Control4=IDC_YVALUE,edit,1476403329
Control5=IDC_EDIT2,edit,1342242944

[DLG:IDD_MAIN_DIALOG]
Type=1
Class=CMaster
ControlCount=0

[CLS:CMaster]
Type=0
HeaderFile=Master.h
ImplementationFile=Master.cpp
BaseClass=CDialog
Filter=D
LastObject=CMaster
VirtualFilter=dWC

[CLS:CMatrixDlg]
Type=0
HeaderFile=MatrixDlg.h
ImplementationFile=MatrixDlg.cpp
BaseClass=CDialog
Filter=D
LastObject=IDC_EDIT2
VirtualFilter=dWC

