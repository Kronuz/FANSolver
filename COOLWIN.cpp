// COOLWIN.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"

#include "COOLWIN.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CCOOLWINApp

BEGIN_MESSAGE_MAP(CCOOLWINApp, CWinApp)
	//{{AFX_MSG_MAP(CCOOLWINApp)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG
	ON_COMMAND(ID_HELP, CWinApp::OnHelp)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCOOLWINApp construction

CCOOLWINApp::CCOOLWINApp()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CCOOLWINApp object

CCOOLWINApp theApp;

//////////////////////////////////////////////////////////////////////
int QERR;
int TOADD;
double VALS[MAXO];
char TXTVALS[MAXO][MAXNUM];

BOOL hay_ecuacion=FALSE;
BOOL hay_matriz=FALSE;

arbol::arbol(char op, arbol *A, arbol *B) {
  valor=op;
  left=A;
  right=B;
}
void arbol::kill()
{
  if(left) {
    left->kill();
    left=0;
  }
  if(right) {
    right->kill();
    right=0;
  }
  delete this;
}
arbol::arbol() {
  valor='0';
  left=0;
  right=0;
}
arbol::arbol(char op) {
  valor=op;
  left=0;
  right=0;
}
arbol::arbol(arbol &A)
{
  valor=A.valor;
  left = 0;
  right= 0;
  if(A.left) left=new arbol(*A.left);
  if(A.right) right=new arbol(*A.right);
}
arbol& arbol::operator= (arbol &A) {
  valor=A.valor;
  if(left) left->kill();
  if(right) right->kill();
  left = 0;
  right= 0;
  if(A.left) left=new arbol(*A.left);
  if(A.right) right=new arbol(*A.right);
  return *this;
}
arbol& arbol::operator= (char &A) {
  valor=A;
  if(left) left->kill();
  if(right) right->kill();
  left = 0;
  right= 0;
  return *this;
}
arbol& arbol::operator*= (arbol &Q) {
  arbol *C = new arbol(valor, left, right);
  right=new arbol(Q);
  left=C;
  valor='*';
  return *this;
}
arbol& arbol::operator/= (arbol &Q) {
  arbol *C = new arbol(valor, left, right);
  right=new arbol(Q);
  left=C;
  valor='/';
  return *this;
}
arbol& arbol::operator+= (arbol &Q) {
  arbol *C = new arbol(valor, left, right);
  right=new arbol(Q);
  left=C;
  valor='+';
  return *this;
}
arbol& arbol::operator-= (arbol &Q) {
  arbol *C = new arbol(valor, left, right);
  right=new arbol(Q);
  left=C;
  valor='-';
  return *this;
}
arbol operator* (arbol &A,  arbol &B) {
  arbol C('*',(arbol *) &A, (arbol *) &B);
  return C;
}
arbol operator/ (arbol &A,  arbol &B) {
  arbol C('/',(arbol *) &A, (arbol *) &B);
  return C;
}
arbol operator+ (arbol &A,  arbol &B) {
  arbol C('+',(arbol *) &A, (arbol *) &B);
  return C;
}
arbol operator- (arbol &A,  arbol &B) {
 arbol C('-',(arbol *) &A, (arbol *) &B);
 return C;
}
arbol mpow(arbol &A,  arbol &B) {
 arbol C=0;
 if(A.valor=='e') {
   C.valor='e';
   C.left=(arbol *) &B;
   C.right=NULL;
 }
 else {
   C.valor='^';
   C.left=(arbol *) &A;
   C.right=(arbol *) &B;
}
 return C;
}
arbol mexp(arbol &A) {
 arbol C('e',(arbol *) &A, NULL);
 return C;
}
arbol mlog(arbol &A) {
 arbol C('l',(arbol *) &A, NULL);
 return C;
}
arbol mln(arbol &A) {
 arbol C('n',(arbol *) &A, NULL);
 return C;
}
arbol msen(arbol &A) {
 arbol C('s',(arbol *) &A, NULL);
 return C;
}
arbol mcos(arbol &A) {
 arbol C('c',(arbol *) &A, NULL);
 return C;
}
arbol mtg(arbol &A) {
 arbol C('t',(arbol *) &A, NULL);
 return C;
}
arbol mneg(arbol &A) {
 arbol C('g',(arbol *) &A, NULL);
 return C;
}
chk(char *inc)
{
  int level=0, open=0;
  char *str=inc;
  while(*str) {
    if(*str=='(') {
      open++;
      if(level==0) level=OP1;
    }
    if(*str==')') open--;
    if(open==0) {
      switch(*str) {
        case '+':
        case '-': level=OP2;
                  break;
        case 'l':
        case 'n':
        case 's':
        case 'c':
        case 't': if(level==0||level>OP3) level=OP3;
                  break;
        case '*': if(level==0||level>OP4) level=OP4;
                  break;
        case '/': if(level==0||level>OP5) level=OP5;
                  break;
        case '^': if(level==0||level>OP6) level=OP6;
                  break;
        case 'g': if(level==0||level>OP7) level=OP7;
                  break;
      }
    }
    if(level==OP2) break;
    str++;
  }
  if(level==OP1) {
    char *str=inc;
    char *tmp;
	tmp=new char[MAXL];
    char *aux=tmp;
    str++;
    while(*str) {
      *aux++=*str;
      str++;
    }
    aux--;
    *aux=0;
    strcpy(inc,tmp);
    level=chk(inc);
	delete []tmp;
  }
  return level;
}

arbol org(char *str)
{
  char *s[MAXO];
  char *ops;
  ops=new char[MAXO-1];
  int i;
  for(i=0;i<MAXO;i++)
    s[i]=new char[strlen(str)+2];
  for(i=0;i<MAXO-1;i++) ops[i]=0;
  for(i=0;i<MAXO;i++) s[i][0]=0;

  char *aux=str;
  int t0=0, t1=0, t2=0, open=0;
  char chr1=1, chr2=1, chr3=1, chr4=1, chr5=1, chr6=1;
  int level=chk(str);
  if(level==OP2) {
    chr1='+';
    chr2='-';
  }
  if(level==OP4)
    chr1='*';
  if(level==OP5)
    chr1='/';
  if(level==OP3) {
    chr1='l';
    chr2='n';
    chr3='s';
    chr4='c';
    chr5='t';
  }
  if(level==OP6)  chr1='^';
  if(level==OP7)  chr1='g';
  while(*aux) {
    if(*aux=='(') open++;
    if(*aux==')') open--;
    if(open==0) {
      if(*aux==chr1||*aux==chr2||*aux==chr3||*aux==chr4||*aux==chr5||*aux==chr6) {
        s[t2++][t0]=0;
        if(level==OP3) t2--;
        if(level==OP7) t2--;
        ops[t1++]=*aux;
        t0=0;
      }
      else s[t2][t0++]=*aux;
    }
    else s[t2][t0++]=*aux;
    aux++;
  }
  s[t2][t0]=0;
  i=8;
  while(!ops[i]&&i>=0) i--;
  arbol C='þ';
  if(chk(s[i+1])!=0)
    C=org(s[i+1]);
  else
    C=s[i+1][0];
  while(ops[i]&&i>=0) {
    switch(ops[i]) {
      case '+': C=org(s[i])+C; break;
      case '-': C=org(s[i])-C; break;
      case '*': C=org(s[i])*C; break;
      case '/': C=org(s[i])/C; break;
      case '^': C=mpow(org(s[i]),C); break;
      case 'l': C=mlog(org(s[i])); break;
      case 'n': C=mln(org(s[i])); break;
      case 's': C=msen(org(s[i])); break;
      case 'c': C=mcos(org(s[i])); break;
      case 't': C=mtg(org(s[i])); break;
      case 'g': C=mneg(org(s[i])); break;
    }
    i--;
  }
  for(i=0;i<MAXO;i++)
    delete [](s[i]);
  delete []ops;
  return C;
}
arbol obten(double num)
{
	int neg=FALSE;
	double numB=num;
	char Nume[MAXNUM];
	arbol C=0;
	if(num<0) {
		neg=TRUE;
		num*=(-1);
	}
	if(num<=9&&num-(double)((int)num)==0) {
		if(neg==FALSE) C.valor=num+'0';
		else {
			C.valor='g';
			C.left=new arbol(num+'0',NULL,NULL);
			}
	}
	else {
		ftoa(numB,Nume,4);
		C.valor=TOADD+'A';
		VALS[TOADD]=(double)numB;
		strcpy(TXTVALS[TOADD],Nume);
		TOADD++;
	}
	return C;
}
int simp(arbol *A)
{
  int n=0;
  arbol *auxr;
  arbol *auxl;
  double q;
  if(A->left) n+=simp(A->left);
  if(n) return n;
  if(A->right) n+=simp(A->right);
  if(n) return n;
  switch(A->valor) {
    case '*':
		 if(A->left->valor==A->right->valor)
			if(A->left->valor=='x') {
				A->right->valor='2';
				A->valor='^';
				n++;
				break;
			}
		 if(A->left->left)
		 if(A->left->left->valor==A->right->valor&&A->left->valor=='^')
			if(((A->left->right->valor>='0'&&A->left->right->valor<='9')||
			    (A->left->right->valor>='A'&&A->left->right->valor<='Z'))&&
				A->right->valor=='x') {
				if(A->left->right->valor>='0'&&A->left->right->valor<='9')
					q=A->left->right->valor-'0'+1;
				else q=VALS[A->left->right->valor-'A']+1;
				delete A->left->right;
				delete A->left->left;
				A->left->left=0;
				A->left->right=0;
				*A->right=obten(q);
				A->left->valor='x';
				A->valor='^';
				n++;
				break;
			}
		 if(A->right->left)
		 if(A->right->left->valor==A->left->valor&&A->right->valor=='^')
			if(((A->right->right->valor>='0'&&A->right->right->valor<='9')||
			    (A->right->right->valor>='A'&&A->right->right->valor<='Z'))&&
				A->left->valor=='x') {
				if(A->right->right->valor>='0'&&A->right->right->valor<='9')
					q=A->right->right->valor-'0'+1;
				else q=VALS[A->right->right->valor-'A']+1;
				delete A->right->right;
				delete A->right->left;
				A->right->left=0;
				A->right->right=0;
				*A->right=obten(q);
				A->left->valor='x';
				A->valor='^';
				n++;
				break;
			}
		 if(A->right->left&&A->left->left)
		 if(A->right->left->valor==A->left->left->valor&&A->right->valor=='^'&&A->left->valor=='^')
			if(((A->right->right->valor>='0'&&A->right->right->valor<='9')||
				(A->right->right->valor>='A'&&A->right->right->valor<='Z'))&&
				A->right->left->valor=='x') {
				if(((A->left->right->valor>='0'&&A->left->right->valor<='9')||
					(A->left->right->valor>='A'&&A->left->right->valor<='Z'))
					&&A->left->left->valor=='x') {
					if(A->right->right->valor>='0'&&A->right->right->valor<='9')
						q=(A->right->right->valor-'0');
					else q=VALS[A->right->right->valor-'A'];
					if (A->left->right->valor>='0'&&A->left->right->valor<='9')
						q+=(A->left->right->valor-'0');
					else q+=VALS[A->left->right->valor-'A'];
					delete A->left->left;
					delete A->left->right;
					delete A->right->left;
					delete A->right->right;
					A->left->left=0;
					A->left->right=0;
					A->right->left=0;
					A->right->right=0;
					*A->right=obten(q);
					A->left->valor='x';
					A->valor='^';
					n++;
					break;
				}
			}
		 if(A->left->valor=='f'||A->right->valor=='f') {
			 if(A->left) A->left->kill();
			 if(A->right) A->right->kill();
			 A->left=0;
			 A->right=0;
			 A->valor='f';
			 n++;
			 break;
		 }
         if(A->left->valor=='/'&&A->right->valor=='/') {
           auxl=A->right->left;
		   A->right->left=A->left->right;
		   A->left->right=auxl;
		   A->valor='/';
		   A->left->valor='*';
		   A->right->valor='*';
		   n++;
		   break;
		 }
         if(A->left->valor=='1') {
           auxr=A->right;
           auxl=A->left;
           A->valor=auxr->valor;
           A->left=auxr->left;
           A->right=auxr->right;
           if(auxr) delete auxr;
           if(auxl) delete auxl;
           n++;
           break;
         }
         if(A->right->valor=='1') {
           auxr=A->right;
           auxl=A->left;
           A->valor=auxl->valor;
           A->left=auxl->left;
           A->right=auxl->right;
           if(auxr) delete auxr;
           if(auxl) delete auxl;
           n++;
           break;
         }
         if(A->left->valor=='0') {
           auxr=A->right;
           auxl=A->left;
           A->valor='0';
           A->left=0;
           A->right=0;
           if(auxr) auxr->kill();
           if(auxl) auxl->kill();
           n++;
           break;
         }
         if(A->right->valor=='0') {
           auxr=A->right;
           auxl=A->left;
           A->valor='0';
           A->left=0;
           A->right=0;
           if(auxr) auxr->kill();
           if(auxl) auxl->kill();
           n++;
           break;
         }
 		 if(A->left->valor=='g'&&A->right->valor=='g') {
			 auxl=A->left->left;
			 auxr=A->right->left;
			 delete A->left;
			 delete A->right;
			 A->left=auxl;
			 A->right=auxr;
			 n++;
			 break;
		 }
		 if(A->right->valor=='g') {
			if(A->right->left->valor=='1') {
				delete A->right->left;
				delete A->right;
				A->right=0;
				A->valor='g';
				n++;
				break;
			}
			else {
				A->right->right=A->right->left;
				A->right->left=A->left;
				A->left=A->right;
				A->right=0;
				A->valor='g';
				A->left->valor='*';
				n++;
				break;
			}
         }
 		 if(A->left->valor=='g') {
			if(A->left->left->valor=='1') {
				delete A->left->left;
				delete A->left;
				A->left=A->right;
				A->right=0;
				A->valor='g';
				n++;
				break;
			}
			else {
				A->left->right=A->right;
				A->right=0;
				A->valor='g';
				A->left->valor='*';
				n++;
				break;
			}
         }
         break;
    case '/':
		 if(A->left->valor==A->right->valor)
			if(A->left->valor=='x') {
				delete A->left;
				delete A->right;
				A->left=0;
				A->right=0;
				A->valor='1';
				n++;
				break;
			}
		 if(A->left->left)
		 if(A->left->left->valor==A->right->valor&&A->left->valor=='^')
			if(((A->left->right->valor>='0'&&A->left->right->valor<='9')||
			    (A->left->right->valor>='A'&&A->left->right->valor<='Z'))&&
				A->right->valor=='x') {
				if(A->left->right->valor>='0'&&A->left->right->valor<='9')
					q=A->left->right->valor-'0'-1;
				else q=VALS[A->left->right->valor-'A']-1;
				delete A->left->right;
				delete A->left->left;
				A->left->left=0;
				A->left->right=0;
				*A->right=obten(q);
				A->left->valor='x';
				A->valor='^';
				n++;
				break;
			}
		 if(A->right->left)
		 if(A->right->left->valor==A->left->valor&&A->right->valor=='^')
			if(((A->right->right->valor>='0'&&A->right->right->valor<='9')||
			    (A->right->right->valor>='A'&&A->right->right->valor<='Z'))&&
				A->left->valor=='x') {
				if(A->right->right->valor>='0'&&A->right->right->valor<='9')
					q=-(A->right->right->valor-'0')+1;
				else q=-(VALS[A->right->right->valor-'A'])+1;
				delete A->right->right;
				delete A->right->left;
				A->right->left=0;
				A->right->right=0;
				*A->right=obten(q);
				A->left->valor='x';
				A->valor='^';
				n++;
				break;
			}
		 if(A->right->left&&A->left->left)
		 if(A->right->left->valor==A->left->left->valor&&A->right->valor=='^'&&A->left->valor=='^')
			if(((A->right->right->valor>='0'&&A->right->right->valor<='9')||
				(A->right->right->valor>='A'&&A->right->right->valor<='Z'))&&
				A->right->left->valor=='x') {
				if(((A->left->right->valor>='0'&&A->left->right->valor<='9')||
					(A->left->right->valor>='A'&&A->left->right->valor<='Z'))
					&&A->left->left->valor=='x') {
					if (A->left->right->valor>='0'&&A->left->right->valor<='9')
						q=(A->left->right->valor-'0');
					else q=VALS[A->left->right->valor-'A'];
					if(A->right->right->valor>='0'&&A->right->right->valor<='9')
						q-=(A->right->right->valor-'0');
					else q-=VALS[A->right->right->valor-'A'];
					delete A->left->left;
					delete A->left->right;
					delete A->right->left;
					delete A->right->right;
					A->left->left=0;
					A->left->right=0;
					A->right->left=0;
					A->right->right=0;
					*A->right=obten(q);
					A->left->valor='x';
					A->valor='^';
					n++;
					break;
				}
			}
		 if(A->left->valor=='f'||A->right->valor=='f') {
			 if(A->left) A->left->kill();
			 if(A->right) A->right->kill();
			 A->left=0;
			 A->right=0;
			 A->valor='f';
			 n++;
			 break;
		 }
         if(A->left->valor=='/'&&A->right->valor=='/') { 
           auxr=A->right;
           auxl=A->left;
		   A->left=auxl->left;
		   A->right=auxl;
		   auxl->left=auxl->right;
		   auxl->right=auxr;
		   auxl->valor='*';
		   n++;
		   break;
		 }
         if(A->left->valor=='/') { 
           auxr=A->right;
           auxl=A->left;
		   A->right=auxl;
		   A->left=auxl->left;
		   auxl->left=auxl->right;
		   auxl->right=auxr;
		   A->right->valor='*';
		   n++;
		   break;
		 }
         if(A->right->valor=='/') { 
           auxr=A->right;
           auxl=A->left;
		   A->left=auxr;
		   A->right=auxr->left;
		   auxr->left=auxl;
		   A->left->valor='*';
		   n++;
		   break;
		 }
         if(A->left->valor=='*') {
           auxr=A->right;
           auxl=A->left;
		   A->left=auxl->left;
		   auxl->left=auxl->right;
		   auxl->right=auxr;
		   A->right=auxl;
		   auxl=A->left->left;
		   A->left->left=A->left->right;
		   A->left->right=auxl;
		   A->valor='*';
		   A->right->valor='/';
		   n++;
		   break;
		 }
         /*if(A->right->valor=='*') {
           auxr=A->right;
           auxl=A->left;
		   A->right=auxr->right;
		   auxr->right=auxr->left;
		   auxr->left=auxl;
		   A->left=auxr;
		   auxl=A->right->left;
		   A->right->left=A->right->right;
		   A->right->right=auxl;
		   A->valor='*';
		   A->left->valor='/';
		   n++;
		   break;
		 }*/
		 if(A->right->valor=='1') {
           auxr=A->right;
           auxl=A->left;
           A->valor=auxl->valor;
           A->left=auxl->left;
           A->right=auxl->right;
           if(auxr) delete auxr;
           if(auxl) delete auxl;
           n++;
           break;
         }
         if(A->left->valor=='0') {
           auxr=A->right;
           auxl=A->left;
           A->valor='0';
           A->left=0;
           A->right=0;
           if(auxr) auxr->kill();
           if(auxl) auxl->kill();
           n++;
           break;
         }
         if(A->right->valor=='0') {
           auxr=A->right;
           auxl=A->left;
           A->valor='f';
           A->left=0;
           A->right=0;
           if(auxr) auxr->kill();
           if(auxl) auxl->kill();
           n++;
           break;
         }
 		 if(A->left->valor=='g'&&A->right->valor=='g') {
			 auxl=A->left->left;
			 auxr=A->right->left;
			 delete A->left;
			 delete A->right;
			 A->left=auxl;
			 A->right=auxr;
			 n++;
			 break;
		 }
		 if(A->right->valor=='g') {
			A->right->right=A->right->left;
			A->right->left=A->left;
			A->left=A->right;
			A->right=0;
			A->valor='g';
			A->left->valor='/';
			n++;
			break;
         }
 		 if(A->left->valor=='g') {
			A->left->right=A->right;
			A->right=0;
			A->valor='g';
			A->left->valor='/';
			n++;
			break;
         }
         break;
    case '+':
		 if(A->left->valor==A->right->valor) {
			if((A->right->valor>='0'&&A->right->valor<='9')||
			   (A->right->valor>='A'&&A->right->valor<='Z')||
			    A->right->valor=='x') {
				A->left->valor='2';
				A->valor='*';
				n++;
				break;
			}
		 }
		 if(A->left->valor=='f'||A->right->valor=='f') {
			 if(A->left) A->left->kill();
			 if(A->right) A->right->kill();
			 A->left=0;
			 A->right=0;
			 A->valor='f';
			 n++;
			 break;
		 }
         if(A->left->valor=='0') {
           auxr=A->right;
           auxl=A->left;
           A->valor=auxr->valor;
           A->left=auxr->left;
           A->right=auxr->right;
           if(auxr) delete auxr;
           if(auxl) delete auxl;
           n++;
           break;
         }
         if(A->right->valor=='0') {
           auxr=A->right;
           auxl=A->left;
           A->valor=auxl->valor;
           A->left=auxl->left;
           A->right=auxl->right;
           if(auxr) delete auxr;
           if(auxl) delete auxl;
           n++;
           break;
         }
         break;
    case '-':
		auxr=A->right;
		A->right=new arbol('g',auxr,NULL);
		A->valor='+';
		n++;
		break;
    /*case '-':
         if(A->left->valor=='0') {
           auxr=A->right;
           auxl=A->left;
           A->left=auxr;
           A->right=0;
           A->valor='g';
           if(auxl) delete auxl;
           n++;
           break;
         }
         if(A->right->valor=='0') {
           auxr=A->right;
           auxl=A->left;
           A->valor=auxl->valor;
           A->left=auxl->left;
           A->right=auxl->right;
           if(auxr) delete auxr;
           if(auxl) delete auxl;
           n++;
           break;
         }
         break;*/
    case '^':
		 if(A->left->valor=='f'||A->right->valor=='f') {
			 if(A->left) A->left->kill();
			 if(A->right) A->right->kill();
			 A->left=0;
			 A->right=0;
			 A->valor='f';
			 n++;
			 break;
		 }
        if(A->left->valor=='^') {
           auxr=A->right;    
           auxl=A->left;     
		   A->right=A->left; 
		   A->left=auxl->left;
		   auxl->left=auxl->right;
		   auxl->right=auxr;
		   auxl->valor='*';
           n++;
           break;
        } 
        if(A->right->valor=='g') {
			A->right->right=A->right->left;
			A->right->left=A->left;
			A->left=new arbol('1');
			A->valor='/';
			A->right->valor='^';
			n++;
			break;
		}
        /*if(A->right->valor=='^') {
		   A->right->valor='*';  // No funciona porque
           n++;					// si se quere (((x^a)^b)^c)^d
           break;				// esto lo hecha a perder todo.. :)
         }*/
         if(A->right->valor=='0') {
           auxr=A->right;
           auxl=A->left;
           A->valor=1;
           A->left=0;
           A->right=0;
           if(auxl) auxl->kill();
           if(auxr) auxr->kill();
           n++;
           break;
         }
         /*if(A->right->valor=='2'&&A->left->valor=='g') {
           auxl=A->left;
           A->left=auxl->left;
           if(auxl) delete auxl;
           n++;
           break;
         }*/
         if(A->right->valor=='1') {
           auxr=A->right;
           auxl=A->left;
           A->valor=auxl->valor;
           A->left=auxl->left;
           A->right=auxl->right;
           if(auxr) delete auxr;
           if(auxl) delete auxl;
           n++;
           break;
         }
         /*if(A->right->valor=='/') {
			 if(A->right->left->valor!='1') {
				arbol *D, *E;
				D=new arbol('^',A->left,A->right->left);
				E=new arbol('1');
				A->right->left=E;
				A->left=D;
				break;
			 }
         }*/
         break;
    case 'g':
		 if(A->left->valor=='f') {
			 if(A->left) A->left->kill();
			 A->left=0;
			 A->valor='f';
			 n++;
			 break;
		 }
         if(A->left->valor=='0') {
           auxl=A->left;
           A->valor='0';
           A->left=0;
           A->right=0;
           if(auxl) auxl->kill();
           n++;
           break;
         }
         if(A->left->valor=='g') {
           auxl=A->left;
           A->valor=auxl->left->valor;
           A->left=auxl->left->left;
           A->right=auxl->left->right;
           if(auxl&&auxl->left) delete auxl->left;
           if(auxl) delete auxl;
           n++;
           break;
         }
  }
  //simplificacion numerica:
  if(A->left&&A->right&&(A->valor=='+'||A->valor=='*'||A->valor=='-'||A->valor=='/'||A->valor=='^')) {
	  double iA,iB;
	  int nop=FALSE;
	  int savel=0, saver=0;
	  auxl=0;
	  auxr=0;
	  if(A->valor=='*'||A->valor=='/') {
		  if(A->left->valor=='*'||A->left->valor=='/') {
			  if(A->left->left->valor>='A'&&A->left->left->valor<='Z') {
				  iA=VALS[A->left->left->valor-'A'];
				  auxl=A->left->right;
				  savel=2;
			  }
			  else if(A->left->left->valor>='0'&&A->left->left->valor<='9') {
				iA=(double)A->left->left->valor-'0';
				auxl=A->left->right;
				savel=2;
			  }
			  else if(A->left->right->valor>='A'&&A->left->right->valor<='Z') {
				  iA=VALS[A->left->right->valor-'A'];
				  auxl=A->left->left;
				  savel=1;
			  }
			  else if(A->left->right->valor>='0'&&A->left->right->valor<='9') {
				iA=(double)A->left->right->valor-'0';
				auxl=A->left->left;
				savel=1;
			  }
			  else nop=TRUE;
		  }
		  else {
			  if(A->left->valor>='0'&&A->left->valor<='9')
				iA=(double)A->left->valor-'0';
			  else if(A->left->valor>='A'&&A->left->valor<='Z')
				iA=VALS[A->left->valor-'A'];
			  else nop=TRUE;
		  }
		  if(A->right->valor=='*'||A->right->valor=='/') {
			  if(A->right->left->valor>='A'&&A->right->left->valor<='Z') {
				  iB=VALS[A->right->left->valor-'A'];
				  auxr=A->right->right;
				  saver=2;
			  }
			  else if(A->right->left->valor>='0'&&A->right->left->valor<='9') {
				iB=(double)A->right->left->valor-'0';
				auxr=A->right->right;
				saver=2;
			  }
			  else if(A->right->right->valor>='A'&&A->right->right->valor<='Z') {
				  iB=VALS[A->right->right->valor-'A'];
				  auxr=A->right->left;
				  saver=1;
			  }
			  else if(A->right->right->valor>='0'&&A->right->right->valor<='9') {
				iB=(double)A->right->right->valor-'0';
				auxr=A->right->left;
				saver=1;
			  }
			  else nop=TRUE;
		  }
		  else {
			  if(A->right->valor>='0'&&A->right->valor<='9')
				iB=(double)A->right->valor-'0';
			  else if(A->right->valor>='A'&&A->right->valor<='Z')
				iB=VALS[A->right->valor-'A'];
			  else nop=TRUE;
		  }
		  if(A->valor=='/'&&iB==0) nop=TRUE;
		  if(nop==FALSE) {
			  if(A->valor=='*') {
				  if(A->left->valor=='*') {
					  if(A->right->valor=='*') {
						  iA*=iB;
						  if(savel==1) delete A->left->right;
						  else delete A->left->left;
						  if(saver==1) delete A->right->right;
						  else delete A->right->left;
						  A->left->left=0;
						  A->left->right=0;
						  *A->left=obten(iA);
						  A->right->valor='*';
						  A->right->left=auxl;
						  A->right->right=auxr;
						  n++;
					  }
					  else if(A->right->valor=='/') {
						  if(saver==2) {
							  iA*=iB;
							  if(savel==1) delete A->left->right;
							  else delete A->left->left;
							  delete A->right->left;
							  A->left->left=0;
							  A->left->right=0;
							  *A->left=obten(iA);
							  A->valor='/';
							  A->right->valor='*';
							  A->right->left=auxl;
							  A->right->right=auxr;
							  n++;
						  }
						  else {
							  iA/=iB;
							  if(savel==1) delete A->left->right;
							  else delete A->left->left;
							  delete A->right->right;
							  A->left->left=0;
							  A->left->right=0;
							  *A->left=obten(iA);
							  A->right->valor='*';
							  A->right->left=auxl;
							  A->right->right=auxr;
							  n++;
						  }
					  }
					  else {
						  iA*=iB;
						  delete A->right;
						  A->right=auxl;
						  if(savel==1) delete A->left->right;
						  else delete A->left->left;
						  A->left->left=0;
						  A->left->right=0;
						  *A->left=obten(iA);
						  n++;
					  }
				  }
				  else if(A->left->valor=='/') {
					  if(A->right->valor=='*') {
						  if(savel==2) {
							  iA*=iB;
							  if(saver==1) delete A->right->right;
							  else delete A->right->left;
							  delete A->left->left;
							  A->left->left=0;
							  A->left->right=0;
							  *A->left=obten(iA);
							  A->right->valor='/';
							  A->right->left=auxr;
							  A->right->right=auxl;
							  n++;
						  }
						  else {
							  iA=iB/iA;
							  if(saver==1) delete A->right->right;
							  else delete A->right->left;
							  delete A->left->right;
							  A->left->left=0;
							  A->left->right=0;
							  *A->left=obten(iA);
							  A->right->valor='*';
							  A->right->left=auxl;
							  A->right->right=auxr;
							  n++;
						  }
					  }
					  else if(A->right->valor=='/') {
						  if(savel==2){
							  if(saver==2) {
								  iA*=iB;
								  delete A->right->left;
								  delete A->left->left;
								  A->left->left=0;
								  A->left->right=0;
								  *A->left=obten(iA);
								  A->right->valor='*';
								  A->right->left=auxl;
								  A->right->right=auxr;
								  A->valor='/';
								  n++;
							  }
							  else {
								  iA/=iB;
								  delete A->right->right;
								  delete A->left->left;
								  A->left->left=0;
								  A->left->right=0;
								  *A->left=obten(iA);
								  A->right->valor='/';
								  A->right->left=auxr;
								  A->right->right=auxl;
								  n++;
							  }
						  }
						  else {
							  if(saver==2) {
								  iA=iB/iA;
								  delete A->right->left;
								  delete A->left->right;
								  A->left->left=0;
								  A->left->right=0;
								  *A->left=obten(iA);
								  A->right->valor='/';
								  A->right->left=auxl;
								  A->right->right=auxr;
								  n++;
							  }
							  else {
								  iA*=iB;
								  delete A->right->right;
								  delete A->left->right;
								  A->right->left=0;
								  A->right->right=0;
								  *A->right=obten(iA);
								  A->left->valor='*';
								  A->left->left=auxl;
								  A->left->right=auxr;
								  A->valor='/';
								  n++;
							  }
						  }
					  }
					  else {
						  if(savel==2) {
							  iA*=iB;
							  delete A->left->left;
							  delete A->right;
							  A->right=auxl;
							  A->left->left=0;
							  A->left->right=0;
							  *A->left=obten(iA);
							  A->valor='/';
							  n++;
						  }
						  else {
							  iA=iB/iA;
							  delete A->left->right;
							  delete A->left;
							  A->left=auxl;
							  *A->right=obten(iA);
							  A->valor='/';
							  n++;
						  }
					  }
				  }
				  else {
					  if(A->right->valor=='*') {
						  iA*=iB;
						  *A->left=obten(iA);
						  if(saver==1) delete A->right->right;
						  else delete A->right->left;
						  delete A->right;
						  A->right=auxr;
						  n++;
					  }
					  else if(A->right->valor=='/') {
						  if(saver==2){
							  iA*=iB;
							  *A->left=obten(iA);
							  delete A->right->left;
							  delete A->right;
							  A->right=auxr;
							  A->valor='/';
							  n++;
						  }
						  else {
							  iA/=iB;
							  *A->left=obten(iA);
							  delete A->right->right;
							  delete A->right;
							  A->right=auxr;
							  n++;
						  }
					  }
					  else {
						  iA*=iB;
						  *A=obten(iA);
						  n++;
					  }
				  }
			  }
			  else {  // Comienzan las diviciones:
				  if(A->left->valor=='*') {
					  if(A->right->valor=='*') {
						  iA/=iB;
						  if(savel==1) delete A->left->right;
						  else delete A->left->left;
						  if(saver==1) delete A->right->right;
						  else delete A->right->left;
						  A->left->left=0;
						  A->left->right=0;
						  *A->left=obten(iA);
						  A->right->valor='/';
						  A->right->left=auxl;
						  A->right->right=auxr;
						  A->valor='*';
						  n++;
					  }
					  else if(A->right->valor=='/') {
						  if(saver==2) {
							  iA/=iB;
							  if(savel==1) delete A->left->right;
							  else delete A->left->left;
							  delete A->right->left;
							  A->left->left=0;
							  A->left->right=0;
							  *A->left=obten(iA);
							  A->right->valor='*';
							  A->right->left=auxl;
							  A->right->right=auxr;
							  n++;
						  }
						  else {
							  iA*=iB;
							  if(savel==1) delete A->left->right;
							  else delete A->left->left;
							  delete A->right->right;
							  A->left->left=0;
							  A->left->right=0;
							  *A->left=obten(iA);
							  A->right->valor='/';
							  A->right->left=auxl;
							  A->right->right=auxr;
							  n++;
						  }
					  }
					  else {
						  iA/=iB;
						  if(savel==1) delete A->left->right;
						  else delete A->left->left;
						  delete A->right;
						  A->left->left=0;
						  A->left->right=0;
						  *A->left=obten(iA);
						  A->right=auxl;
						  A->valor='*';
						  n++;
					  }
				  }
				  else if(A->left->valor=='/') {
					  if(A->right->valor=='*') {
						  if(savel==2) {
							  iA/=iB;
							  if(savel==1) delete A->left->right;
							  else delete A->left->left;
							  delete A->right->left;
							  A->left->left=0;
							  A->left->right=0;
							  *A->left=obten(iA);
							  A->right->valor='*';
							  A->right->left=auxl;
							  A->right->right=auxr;
							  n++;
						  }
						  else {
							  iA*=iB;
							  if(savel==1) delete A->left->right;
							  else delete A->left->left;
							  delete A->right->right;
							  A->left->left=0;
							  A->left->right=0;
							  *A->left=obten(iA);
							  A->right->valor='/';
							  A->right->left=auxl;
							  A->right->right=auxr;
							  A->valor='*';
							  n++;
						  }
					  }
					  /*else if(A->right->valor=='/') {
						  if(savel==2) {
							  if(saver==2) {
								  iA/=iB;
							  }
							  else {
								  iA*=iB;
							  }
						  }
						  else {
							  if(saver==2) {
								  iA*=iB;
							  }
							  else {
								  iA=iB/iA;
							  }
						  }
					  }
					  else {
						  if(savel==2) {
							  iA/=iB;
						  }
						  else {
							  iA=iB/iA;
						  }
					  }*/
				  }
				  else {
					  if(A->right->valor=='*') {
						  iA/=iB;
						  if(saver==1) delete A->right->right;
						  else delete A->right->left;
						  delete A->right;
						  *A->left=obten(iA);
						  A->right=auxr;
						  n++;
					  }
					  else if(A->right->valor=='/') {
						  if(saver==2) {
							  iA/=iB;
							  if(saver==1) delete A->right->right;
							  else delete A->right->left;
							  delete A->right;
							  *A->left=obten(iA);
							  A->right=auxr;
							  A->valor='*';
							  n++;
						  }
						  else {
							  iA*=iB;
							  if(saver==1) delete A->right->right;
							  else delete A->right->left;
							  delete A->right;
							  *A->left=obten(iA);
							  A->right=auxr;
							  n++;
						  }
					  }
					  else {
						  iA/=iB;
						  *A=obten(iA);
						  n++;
					  }
				  }
			  }
		  }
	  } /**/
	  else if((A->left->valor>='0'&&A->left->valor<='9')||
		 (A->left->valor>='A'&&A->left->valor<='Z')||A->left->valor=='g')
		  if((A->right->valor>='0'&&A->right->valor<='9')||
			 (A->right->valor>='A'&&A->right->valor<='Z')||A->right->valor=='g') { 
			  int neg=FALSE;
			  char Num[MAXNUM];
			  nop=FALSE;
			  if(A->left->valor=='g'||A->right->valor=='g') {
				  if(A->left->valor=='g') {
					  if(A->left->left->valor>='0'&&A->left->left->valor<='9')
						iA=-((double)A->left->left->valor-'0');
					  else if(A->left->left->valor>='A'&&A->left->left->valor<='Z')
						iA=-(VALS[A->left->left->valor-'A']);
					  else nop=TRUE;
				  }
				  else {
					  if(A->left->valor>='A'&&A->left->valor<='Z')
						  iA=VALS[A->left->valor-'A'];
					  else if(A->left->valor>='0'&&A->left->valor<='9')
						iA=(double)A->left->valor-'0';
					  else nop=TRUE;
				  }
				  if(A->right->valor=='g') {
					  if(A->right->left->valor>='0'&&A->right->left->valor<='9')
						iB=-((double)A->right->left->valor-'0');
					  else if(A->right->left->valor>='A'&&A->right->left->valor<='Z')
						iB=-(VALS[A->right->left->valor-'A']);
					  else nop=TRUE;
				  }
				  else {
					  if(A->right->valor>='0'&&A->right->valor<='9')
						iB=(double)A->right->valor-'0';
					  else if(A->right->valor>='A'&&A->right->valor<='Z')
						iB=VALS[A->right->valor-'A'];
					  else nop=TRUE;
				  }
			  }
			  else {
				  if(A->left->valor>='A'&&A->left->valor<='Z')
					  iA=VALS[A->left->valor-'A'];
				  else if(A->left->valor>='0'&&A->left->valor<='9')
					iA=(double)A->left->valor-'0';
				  else nop=TRUE;
				  if(A->right->valor>='0'&&A->right->valor<='9')
					iB=(double)A->right->valor-'0';
				  else if(A->right->valor>='A'&&A->right->valor<='Z')
					iB=VALS[A->right->valor-'A'];
				  else nop=TRUE;
			  }
			  double tA=iA, tB=iB;
			  if(A->valor=='/'&&iB==0) nop=TRUE;
			  if(A->valor=='^') {
			    if(tA<0) tA*=(-1);
			    if(tB<0) tB*=(-1);
				if(tA-(double)((int)tA)!=0) nop=TRUE;
				else if(tB-(double)((int)tB)!=0) nop=TRUE;
				else if(tA==0&&tB==0) nop=TRUE;
				else if(iA<0) nop=TRUE;
			  }
			  if(nop==FALSE) {
				if(A->valor=='+') iA+=iB;
				else if(A->valor=='-') iA-=iB;
				else if(A->valor=='*') iA*=iB;
				else if(A->valor=='/') iA/=iB;
				else if(A->valor=='^') iA=pow(iA,iB);
				iB=iA;
				if(iA<0) {
					neg=TRUE;
					iA*=(-1);
				}
				if(A->valor=='^') 
					if(iA-(double)((int)iA)!=0) nop=TRUE; // ||iA>9

				if(nop==FALSE) {
					n++;
					A->left->kill();
					A->right->kill();
					A->left=0;
					A->right=0;
					if(iA<=9&&iA-(double)((int)iA)==0) {
						if(neg==FALSE) A->valor=iA+'0';
						else {
							A->valor='g';
							A->left=new arbol(iA+'0',NULL,NULL);
						}
					}
					else {
						ftoa(iB,Num,4);
						A->valor=TOADD+'A';
						VALS[TOADD]=(double)iB;
						strcpy(TXTVALS[TOADD],Num);
						TOADD++;
					}
				}
			  }
		  }
  }
  return n;
}
arbol deriva(arbol &A)
{
 arbol R='0', Q='0', S='0', UNIT='1', EULER='e';
 arbol u='1', v='1', du='0', dv='0';
 if(A.left)  {
   u=*(A.left);
   du=deriva(u);
 }
 if(A.right) {
   v=*(A.right);
   dv=deriva(v);
 }
switch(A.valor) {
   case '*': R=u;
             Q=v;
             R=R*dv;
             Q=Q*du;
             R=R+Q;
             break;
   case '/': R=u;
             Q=v;
             R=R*dv;
             Q=Q*du;
             R=Q-R;
             S.valor='2';
             Q=v;
             Q=mpow(Q,S);
             Q=UNIT/Q;
             R=Q*R;
             break;
   case '+': R=du;
             Q=dv;
             R=R+Q;
             break;
   case '-': R=du;
             Q=dv;
             R=R-Q;
             break;
   case 'l': R=mlog(EULER);
             R=R/u;
             Q=du;
             R=R*Q;
             break;
   case 'n': R=UNIT/u;
             Q=du;
             while(simp(&R));
             R=R*Q;
             break;
   case 's': R=mcos(u);
             Q=du;
             R=R*Q;
             break;
   case 'c': R=msen(u);
             R=mneg(R);
             Q=du;
             R=R*Q;
             break;
   case 't': R=mcos(u);
             R=UNIT/R;
             S.valor='2';
             R=mpow(R,S);
             Q=du;
             R=R*Q;
             break;
   case 'g': R=mneg(du);
             break;
   case 'e': R=mexp(u);
             Q=du;
             R=R*Q;
             break;
   case '^':   S=v;
               Q=S-UNIT;
               R=mpow(u,Q);
               S=v;
               Q=S*R;
               S=Q*du;
               R=mpow(u,v);
               Q=mln(u);
               R=R*Q;
               Q=R*dv;
               R=S+Q;
             break;
   case 'x': R.valor='1'; break;
   case 'f': R.valor='f'; break;
 }
 return R;
}
void change(char *expr, char *from, char to)
{
  char *aux=expr, *aux2;
  while(*aux) {
    if(!strncmp(aux, from, strlen(from))) {
      aux2=aux+strlen(from);
      *aux++=to;
      while(*aux2) *aux++=*aux2++;
      *aux=0;
    }
    aux++;
  }
}
int rect(char *expr)
{
  char *aux=expr, *aux2, *aux3;
  char num[MAXNUM];
  int open=0, c, lastop=1, point, oldlastop;
  TOADD=0;
  double tmp;
  while(*aux) {
    switch(*aux) {
      case '*':
      case '/':
      case '+': 
      case '-': 
      case '^': break;
      case 's': if(*(aux+1)!='e'||*(aux+2)!='n') 
					if(*(aux+1)!='i'||*(aux+2)!='n') return 3; 
				aux+=2;
				break;
      case 'c': if(*(aux+1)!='o'||*(aux+2)!='s') return 3; 
				aux+=2;
				break;
      case 't': if(*(aux+1)!='a'||*(aux+2)!='n') 
					if(*(aux+1)!='g') return 3; 
					else aux--;
				aux+=2;
				break;
      case 'l': if(*(aux+1)!='o'||*(aux+2)!='g') 
					if(*(aux+1)!='n') return 3; 
				aux+=2;
      case '(': break;
      case ')': if(*(aux-1)=='(') return 3;
				break;
      case 'p': if(*(aux+1)!='i') return 3;
				aux++;
      case '.':
	  case 'e': break;
	  case 'x': break;
	  case ' ': break;
      default:
        if(*aux>='0'&&*aux<='9') break;
        return 3;
    }
    aux++;
  }
  aux=expr;
  while(*aux) {
    if(*aux==' ') {
      aux2=aux;
      while(*aux2) {
        *aux2=*(aux2+1);
        aux2++;
      }
    }
    else aux++;
  }
  aux=expr;
  while(*aux) {
    if(*aux=='(') open++;
    if(*aux==')'){
		if(open==0) return 1;
		open--;
	}
    aux++;
  }
  if(open) return 1;
  aux=expr;
  while(*aux) {
    if((*aux>='0'&&*aux<='9')||*aux=='.') {
      c=0;
      point=0;
      if(*aux=='.') point=1;
      aux2=aux;
      num[c++]=*aux2++;
      while(*aux2&&((*aux2>='0'&&*aux2<='9')||*aux2=='.')) {
        if(*aux2=='.') {
          if(point==1) return 2;
          point=1;
        }
        num[c++]=*aux2;
        aux2++;
      }
      num[c]=0;
      if(num[0]=='.'&&num[1]==0) return 2;
	  tmp=atof(num);
	  if(tmp-(double)((int)tmp)!=0||tmp>9) {
		aux2=aux+c;
		aux++;
		aux3=aux;
		*(aux-1)='A'+TOADD;
		while(*aux2) *aux3++=*aux2++;
		*aux3=0;
		strcpy(TXTVALS[TOADD],num);
		VALS[TOADD++]=tmp;
	  }
	  else aux++;
    }
    else aux++;
  }
  change(expr,"neg",'g');
  change(expr,"sen",'s');
  change(expr,"sin",'s');
  change(expr,"cos",'c');
  change(expr,"tan",'t');
  change(expr,"tg",'t');
  change(expr,"log",'l');
  change(expr,"ln",'n');
  change(expr,"pi",'p');
  aux=expr;
  while(*aux) {
	/////// CORRECCION:
    if(*aux=='-') {
	  if(*(aux+1)==0||*(aux+1)==')') return 3;
	  if(lastop) 
        *aux='g';
      else {
        c=strlen(expr);
        aux2=expr+c;
        while(aux2!=aux) {
          *(aux2+2)=*aux2;
          aux2--;
        }
        *(aux2+1)='g';
        *(aux2+2)='(';
		if(*(aux2+3)=='+'||*(aux2+3)=='-'||
		   *(aux2+3)=='*'||*(aux2+3)=='/'||
		   *(aux2+3)=='^') return 3;
        *aux++='+';
        aux2=aux+2;
        open=0;
        while(*aux2&&open>=0) {
          if(*aux2=='(') open++;
          if(*aux2==')') open--;
          if(open==0&&(*aux2=='+'||*aux2=='-')) break;
          aux2++;
        }
        c=strlen(expr);
        aux3=expr+c;
        while(aux3!=aux2) {
          *(aux3+1)=*aux3;
          aux3--;
        }
        *(aux3+1)=*aux3;
        *aux2=')';
      }
      continue;
    }
    ////////////// YA NO SE NECESITA EL '-'
    oldlastop=lastop;
    lastop=0;
    switch(*aux) {
      case '*':
      case '/':
      case '+': if(oldlastop) return 4;
      case '-':
      case 'g': lastop=1; break;
      case '^':
      case 's':
      case 'c':
      case 't':
      case 'l':
      case 'n':
      case '(': lastop=2;
      default:
			if(*aux=='s'||*aux=='c'||*aux=='t'||*aux=='l'||*aux=='n'||*aux=='^') {
				if(*(aux+1)==0||*(aux+1)==')') return 3;
				c=strlen(expr);
				aux2=expr+c;
				while(aux2!=aux) {
					*(aux2+1)=*aux2;
					aux2--;
				}
				*(aux2+1)='(';
				aux2=aux+2;
				open=0;
				while(*aux2&&open>=0) {
					if(*aux2=='(') open++;
					if(*aux2==')') open--;
					if(open==0&&(*aux2=='+'||*aux2=='-')) break;
					aux2++;
				}
				c=strlen(expr);
				aux3=expr+c;
				while(aux3!=aux2) {
					*(aux3+1)=*aux3;
					aux3--;
				}
				*(aux3+1)=*aux3;
				*aux2=')';
				if(*aux=='^') lastop=1;
			}
		   else if(*aux=='(') {
             if(!oldlastop) {
               c=strlen(expr);
               aux2=expr+c;
               while(aux2!=aux) {
                 *(aux2+1)=*aux2;
                 aux2--;
               }
               *(aux2+1)=*aux2;
               *aux++='*';
             }
             break;
           }
           if(oldlastop==1&&*aux==')') return 4;
           if(oldlastop==1&&*aux==0) return 4;
		   if(oldlastop==0&&lastop!=1&&*aux!=')') {
             c=strlen(expr);
             aux2=expr+c;
             while(aux2!=aux) {
               *(aux2+1)=*aux2;
               aux2--;
             }
             *(aux2+1)=*aux2;
             *aux++='*';
           }
    }
    aux++;
  }
  if(lastop) return 6;
  aux=expr;
  while(*aux) {
    switch(*aux) {
      case '*':
      case '/':
      case '+':
      case '-':
      case '^':
      case 's':
      case 'c':
      case 't':
      case 'l':
      case 'n':
      case 'g':
      case '(':
      case ')':
      case 'p':
      case 'x':
      case 'e': break;
      default:
        if(*aux>='A'&&*aux<='Z') break;
        if(*aux>='0'&&*aux<='9') break;
        return 3;
    }
    aux++;
  }
  return 0;
}
complejo nsin(complejo &op)
{
  op*=PI;
  op/=180;
  return std::sin(op);
}
complejo ncos(complejo &op)
{
  op*=PI;
  op/=180;
  return std::cos(op);
}
complejo ntan(complejo &op)
{
  op*=PI;
  op/=180;
  return std::sin(op)/std::cos(op);
}
BOOL busca(double n, int *a, int *b)
{
  if(n<0) return FALSE;
  int c=(int)n;
  double d=n-(double)c;
  if(d==0) {
	  *a=c;
	  *b=1;
	  return TRUE;
  }
  for(int ib=2;ib<10;ib++)
	for(int ia=1;ia<ib;ia++) 
		if((double)ia/(double)ib==d) {
			*a=ia+(c*ib);
			*b=ib;
			return TRUE;
		}
  return FALSE;
}
complejo npow(complejo &A, complejo &B)
{
  complejo C(0,0);
  int a,b;
  if(B.imag()==0&&A.imag()==0&&A.real()<0) {
	  if(B.real()<0) 
		  C=complejo(1,0)/npow(A,complejo((-1.0)*B.real(),0));
	  else if(busca(B.real(),&a, &b)){
		  double rC;
		  rC=std::pow( A,complejo((double)a,0)  ).real();
		  if(rC<0) {
			if(!(b%2)) 
				C=complejo(0,std::pow( complejo(rC*(-1.0),0), complejo(1/((double)b),0) ).real());
			else 
				C=complejo(std::pow( complejo(rC*(-1.0),0), complejo(1/((double)b),0) ).real()*(-1.0),0);
		  }
		  else {
			  C=std::pow( complejo(rC,0), complejo(1/((double)b),0) );
		  }
		  
	  }
	  else {
		  QERR=DIV;
		  C=0;
	//	  C=std::pow(A,B);
	  }
  }
  else {
	  C=std::pow(A,B);
  }
  return C;
}

complejo eval(arbol &T, complejo &x)
{
  complejo cA(0,0);
  complejo cB(0,0);
  complejo cC(0,0);
  complejo cEU(EU,0);
  complejo cPI(PI,0);
  complejo NULO(0,0);
  if(T.left)  cA=eval(*T.left, x);
  if(QERR) return NULO;
  if(T.right) cB=eval(*T.right, x);
  if(QERR) return NULO;
  switch(T.valor) {
    case '*': cC=cA*cB;
			  return cC;
    case '/': if(cB.real()==0&&cB.imag()==0) {
                QERR=DIV;
                return NULO;
              }
              cC=cA/cB;
			  return cC;
    case '+': cC=cA+cB;
			  return cC;
    case '-': cC=cA-cB;
			  return cC;
    case 'e': if(!T.left) return cEU;
			  cC=std::exp(cA);
			  return cC;
	case '^': /*if(cA.real()==0&&cB.real()==0&&cA.imag()==0&&cB.imag()==0) {
                QERR=POW;
                return NULO;
			  }*/
			  cC=npow(cA,cB);
			  return cC;
    case 's': cC=nsin(cA);
			  return cC;
    case 'c': cC=ncos(cA);
			  return cC;
	case 't': cC=ntan(cA);
			  return cC;
    case 'l': cC=std::log10(cA);
			  return cC;
    case 'n': cC=std::log(cA);
			  return cC;
    case 'g': cC=cA*(-1.0);
			  return cC;
    case 'p': return cPI;
    case 'x': return x;
  }
  if(T.valor>='A'&&T.valor<='Z') {
    cC=complejo(VALS[T.valor-'A'],0);
	return cC;
  }
  if(T.valor>='0'&&T.valor<='9') {
    cC=complejo( (double) (T.valor-'0'), 0 );
	return cC;
  }
  return NULO;
}
double eval(arbol &T, double x)
{
  complejo cC(0,0);
  complejo cX(x,0);
  QERR=0;
  cC=eval(T,cX);
  if(cC.imag()) QERR=IMA;
  return cC.real();
}
////////////////////////////////////////////////////////////////////////////
// CCOOLWINApp initialization

BOOL CCOOLWINApp::InitInstance()
{
	AfxEnableControlContainer();
    // Standard initialization
	// If you are not using these features and wish to reduce the size
	//  of your final executable, you should remove from the following
	//  the specific initialization routines you do not need.

	//CCOOLWINDlg dlg;
	CMaster dlg;
	
	m_pMainWnd = &dlg;
	//WS_EX_TOOLWINDOW 
	int nResponse = dlg.DoModal();
	if (nResponse == IDOK)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with OK
	}
	else if (nResponse == IDCANCEL)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with Cancel
	} /**/

	// Since the dialog has been closed, return FALSE so that we exit the
	//  application, rather than start the application's message pump.
	return FALSE;
}

void ftoa(double n, char *d, int p, BOOL ap)
{
  int  decimal, sign, l=0, max=10;
  char *buffer;
  buffer = _ecvt( n, p, &decimal, &sign );
  char *dest=d;
  char *orig=buffer;
  int i, aprox=FALSE;
  if(sign==1) *dest++='-';
  
  if(decimal<0) {
	/*if(-decimal>=p) {
	  *d='~';
	  *(d+1)='0';
	  *(d+2)=0;
	  return;
	}/**/
	  *dest++='.';
	  l++;
	  for(i=decimal;i<0;i++) {
		  *dest++='0';
		  if(++l>max) break;
	  }
  }
  else {
	for(i=0;i<decimal;i++) {
	  *dest++=*orig++;
	  if(++l>max) break;
	}
    *dest++='.';
	l++;
  }
  while(*orig&&l<=max) {
	  *dest++=*orig++;
	  if(++l>max) break;
  }
  *dest=0;
  max=strlen(d);
  if(max>p+1+sign) {
	  dest=d;
	  i=TRUE;
	  while(*dest) 
		  if(*dest++=='.') { i=FALSE; break; }
	  if(i==TRUE) { strcpy(d,"INF!"); return; }
	  dest=d+max-1;
	  while(dest>=(d+p+1+sign)) {
		  if(*dest=='.') break;
		  if((*dest)-'0'>5&&(*(dest-1))-'0'<9)
			  *(dest-1)=*(dest-1)+1;
		  *dest=0;
		  dest--;
	  }


  }
  max=strlen(d);
  dest=d+max-1;
  for(i=0;i<max;i++) {
	  if(*dest!='0') break;
	  *dest--=0;
	  aprox=TRUE;
  }
  if(*dest=='.') {
	  *dest=0;
	  if(strlen(d)==1&&*d=='-') *d='0';
	  if(strlen(d)==0) {
		*d='0';
		*(d+1)=0;
	  }
  }
  if(aprox==TRUE&&ap==TRUE) {
	  dest=d+max+1;
	  while(dest!=d) { 
		  *dest=*(dest-1);
		  dest--;
	  }
	  *d='~';
  }
}

Boton::Boton()
{
  activo=FALSE;
  selected=FALSE;
}
BotonP::BotonP()
{
  activo=FALSE;
  selected=FALSE;
  presion=FALSE;
}
void Boton::Inicia(CRect *lpACTIVORect, CRect *lpINACTIVORect, CRect *lpDCRect, BOOL oval)
{
  lACTIVORect.top=   lpACTIVORect->top;
  lACTIVORect.bottom=lpACTIVORect->bottom+1;
  lACTIVORect.left=  lpACTIVORect->left;
  lACTIVORect.right= lpACTIVORect->right+1;

  lINACTIVORect.top=   lpINACTIVORect->top;
  lINACTIVORect.bottom=lpINACTIVORect->bottom+1;
  lINACTIVORect.left=  lpINACTIVORect->left;
  lINACTIVORect.right= lpINACTIVORect->right+1;

  lDCRect.top=   lpDCRect->top;
  lDCRect.bottom=lpDCRect->bottom+1;
  lDCRect.left=  lpDCRect->left;
  lDCRect.right= lpDCRect->right+1;
  ovalo=oval;
}
void Boton::Inicia(CRect *lpFIRSTRect, CRect *lpDCRect, BOOL oval)
{
  int alto=lpFIRSTRect->bottom-lpFIRSTRect->top;

  lACTIVORect.top=   lpFIRSTRect->top;
  lACTIVORect.bottom=lpFIRSTRect->bottom+1;
  lACTIVORect.left=  lpFIRSTRect->left;
  lACTIVORect.right= lpFIRSTRect->right+1;
  
  lINACTIVORect.top=   lpFIRSTRect->top+alto;
  lINACTIVORect.bottom=lpFIRSTRect->bottom+alto+1;
  lINACTIVORect.left=  lpFIRSTRect->left;
  lINACTIVORect.right= lpFIRSTRect->right+1;

  lDCRect.top=   lpDCRect->top;
  lDCRect.bottom=lpDCRect->bottom+1;
  lDCRect.left=  lpDCRect->left;
  lDCRect.right= lpDCRect->right+1;
  ovalo=oval;
}
void BotonP::Inicia(CRect *lpFIRSTRect, CRect *lpDCRect, BOOL same)
{
  int alto=lpFIRSTRect->bottom-lpFIRSTRect->top;

  lACTIVORect.top=   lpFIRSTRect->top-1;
  lACTIVORect.bottom=lpFIRSTRect->bottom;
  lACTIVORect.left=  lpFIRSTRect->left;
  lACTIVORect.right= lpFIRSTRect->right+1;
  
  lINACTIVORect.top=   lpFIRSTRect->top+alto;
  lINACTIVORect.bottom=lpFIRSTRect->bottom+alto+1;
  lINACTIVORect.left=  lpFIRSTRect->left;
  lINACTIVORect.right= lpFIRSTRect->right+1;
  if(same==TRUE) {
	lACTIVOPRect.top=   lpFIRSTRect->top-1;
	lACTIVOPRect.bottom=lpFIRSTRect->bottom;
	lACTIVOPRect.left=  lpFIRSTRect->left;
	lACTIVOPRect.right= lpFIRSTRect->right+1;

	lSELECTEDRect.top=   lpFIRSTRect->top+alto+alto+1;
	lSELECTEDRect.bottom=lpFIRSTRect->bottom+alto+alto+2;
	lSELECTEDRect.left=  lpFIRSTRect->left;
	lSELECTEDRect.right= lpFIRSTRect->right+1;
  }
  else {
	lACTIVOPRect.top=   lpFIRSTRect->top+alto+alto+1;
	lACTIVOPRect.bottom=lpFIRSTRect->bottom+alto+alto+2;
	lACTIVOPRect.left=  lpFIRSTRect->left;
	lACTIVOPRect.right= lpFIRSTRect->right+1;

	lSELECTEDRect.top=   lpFIRSTRect->top+alto+alto+alto+2;
	lSELECTEDRect.bottom=lpFIRSTRect->bottom+alto+alto+alto+3;
	lSELECTEDRect.left=  lpFIRSTRect->left;
	lSELECTEDRect.right= lpFIRSTRect->right+1;
  }

  lDCRect.top=   lpDCRect->top;
  lDCRect.bottom=lpDCRect->bottom+1;
  lDCRect.left=  lpDCRect->left;
  lDCRect.right= lpDCRect->right+1;
  
}
void Boton::Actualiza(CClientDC *dc, HDIB &m_hBARS, CPalette* m_palDIB, int x, int y)
{
  POINT point;
  point.x=x;
  point.y=y;
  CRgn Region;
  BOOL ishere=FALSE;
  if(ovalo==TRUE) {
    Region.CreateEllipticRgnIndirect(lDCRect);
	if(Region.PtInRegion(point)==TRUE) ishere=TRUE;
  }
  else {
    if(x>=lDCRect.left && x<lDCRect.right &&
  	   y>=lDCRect.top && y<lDCRect.bottom) ishere=TRUE;
  }

  if(ishere==TRUE) {
	  if(activo==FALSE) {
		::PaintDIB(dc->m_hDC, &lDCRect, m_hBARS,
			&lACTIVORect, m_palDIB);
		activo=TRUE;
	  }
  }
  else {
	  if(activo==TRUE) {
		::PaintDIB(dc->m_hDC, &lDCRect, m_hBARS,
			&lINACTIVORect, m_palDIB);
		activo=FALSE;
	  }
  }
  if(ovalo==TRUE) Region.DeleteObject();
}

void BotonP::Actualiza(CClientDC *dc, HDIB &m_hBARS, CPalette* m_palDIB, int x, int y, BOOL press, BOOL ignore, BOOL hip)
{
  if(selected==FALSE||hip==TRUE) {
	if(x>=lDCRect.left && x<lDCRect.right &&
		y>=lDCRect.top && y<lDCRect.bottom) {
			if(press==TRUE)	presion=TRUE;
			if(activo==FALSE&&hip==FALSE) {
			  if(press==TRUE) {
			  	::PaintDIB(dc->m_hDC, &lDCRect, m_hBARS,
					&lACTIVOPRect, m_palDIB);
			  }
			  else {
				::PaintDIB(dc->m_hDC, &lDCRect, m_hBARS,
					&lACTIVORect, m_palDIB);
			  }
			}
			activo=TRUE;
	}
	else {
		if(activo==TRUE||ignore==TRUE) {
		  if(hip==FALSE)
			::PaintDIB(dc->m_hDC, &lDCRect, m_hBARS,
				&lINACTIVORect, m_palDIB);
			activo=FALSE;
			presion=FALSE;
		}
	}
  }
  else {
	  if(activo==FALSE) {
	    ::PaintDIB(dc->m_hDC, &lDCRect, m_hBARS,
	  		&lSELECTEDRect, m_palDIB);
	   activo=TRUE;
	}
  }
}
