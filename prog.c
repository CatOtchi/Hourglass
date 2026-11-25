// clang-format off
#include<stdlib.h>
#include<signal.h>
#include<stdio.h>
#include<curses.h>
#include<unistd.h>
#define A for(int k=0,j;j=i+D[k],k<4;k++)
#define B if(f)b(x,t(t))
#define F 2560
#define G (k==
#define M "\33["
#define P rand()
#define Q [i]
#define V for(int i=65;i<F-65;i++)
#define W [j]
#define i(m)T(m,m)
#define j(m)(i(m)&255)
#define m(i)(w[i]&31)
#define p(i)(j(m(i))+(!w[i]&&p[i]/5)*8)
#define s(x)signal(SIG##x,z)
#define t(t)(T(28,t)&31)
#define w Z[0]
#define O if(
#define S Q=
#define N ==
#define R printf(
#define U m(i
int T(int x,int y){
return ((x+37*y)%1072)[u"\
ǫ}*}}}    ƛ}     }} } C }Ā`ĀX0 o eSD\0 ҙȀ}}}     }     }  }   }   \
DA w1 m    Ã                         Cc dP oS   ਢȧ}\"  ƀĀ*     '  \
 \" `  # Ei4eu kp     γ                      FdRrl5ea   ȀBC׊  )*\
 $    :    ?   #  H o sS c       ñ                 ;   @ c8ee e   \
     b    \"           ;   K kI e9    BK @  M               ;   I1\
 c dAP   *J @   Ã*               # YS e2 s  R ਠ@C   BJǄ$    :    ?\
<     Ba  M h%   $  @    @Ϻ  =             On5 e  s        `    õ \
=             LdM t6                ñ              N o aW N   ᴀ   \
     DB â :        ## P s9lo     ᴀ        D   ǧ            T sW o%\
F   :@ @    @   ] ¬           U2 e d.                   ϰ         \
 JW l3 8C                   ӷ         Ra lS 0                     \
ô        Qt6 p sQ   >C                ͱ        eE a7\r    ?  @    \
@          ^       rr rF\nq V <U      @           v       a0kiTu  \
 '                    B      sC rai    @  FGH               ɰ\"   \
3eo ebt C    @        ]         [-   Lro4  \33 A ΠB     J    ]    \
       Ð  a lF W[ K                          ¦ v7 u AK           ʒ\
      ԀÌ  ĵҐ     aP s8S\n"
]; }
enum{E=64};

 int Z[3][F],*p=Z[1],*o=Z[2],C,u[F],I,m,D[5]={ 1,E,-1,-E} ,l;
char n[F/2 ]; volatile sig_atomic_t q;  void z(int s) { q=s; }
void X(int f){ C^=2*f; for(int k=0; k<3; k++)for(int i=0; i<F/
2; i++ ){ n S T                                (29 , i% 231) ;
int*x= Z[k],j=F                                -1-i,a=x Q,b=!k
&(i<E| (i+1)%E<                                2)?13:0; x S f?
x W:b; x W=f?a:                                b;  }  } void b
(int i ,int a){ int m=U),d=( (a&23)N 2?T(2,m)  >>(a^10) :m^a)&
31;  O a N 15)p S 512*(i (m)>255); else O  d)w S m^d; } void K
(void) { V{ int f=0,x=U); A{ int y=m(j),z=T(x,y),r=T(y, x) ; O
i(y)>> 8)f+=p W-p Q; O x<y&z>=E&!(u Q|u W)&&(z<96||U-E) *U+E)N
196)&& !(P%(r>>5))){ w S x^(z&31); w W=y^(r&31); u S z< 96;  u
W=1; } } o S i(x)>>8?(91*p Q-42*o Q+9*f)/50:0; } int*t= p; p=o
; o=t; } int c(int i){ return T(m,U))N 125; } int Y(int d, int
s )  { int i=I,j=i+d+s; O!c(j)||w W&&u W||!c(i+s)&!c(i+ d )  )
return  0; int t=w Q; w S w W; w W=t; return u S u W=1  ;    }
void L  (int i){ m=m(I=i); int a= T(m,28),g=i(m)>>8; O  m N 15
){ p Q   +=512; w S 18; return; } O a>32&&!(P%(a>>5))   ){ w S
a& 31;    return; } O g<2||g N 5&&P%3)return; int v=    w Q >>
13,f=4     ; O!v)A O!w W&&p Q-p W>f)f=p Q-p W,v=(f>     9?E:40
)+(k^C       ); w Q&=8191; int e=D[v%4^C]; O v&&!       w[i+e]
){ O v         >7) w Q+= (v- 4)<< 13; Y (e, 0);         return
;    }            int s=P%2?-1:1,d=g N 4?-E:            E; O m
N 1 ){               A O m(j)N 5)w S 1; O               (w Q+=
32 ) >                     3200){ w                     S  3 ;
return               ; } }  O Y(d,  0)||Y               (d, s)
||Y(d,            -s)||g N  3    )  return ;            O m  N
5&U-E)         !=5)return   ; O  g   !=4&w Q>31         )s=w Q
&32?1:       -1; O(Y(0,     s)||Y(     0,s=-s))&&       g!=4)w
[i+s]=    m+48-16*s;        } void        H(int  i){    O U)!=
3||u Q   >1)return;         u S 2          ; O!w[i-E]   &&i>l)
l=i; A  H( j ) ; }          void J          (void) { V  u S 0;
K( ) ; int b=0; V           { O i%           E N 1)b=P% 2* 63;
int j= F-1-i^b; O         !u W)L(j);         } V O!w[i- E]){ l
=i; H( i); O i/E+       1<l/E)w S 0,w        [l-E]=3,u[ l-E]=2
; }  } int main (      int c,char**v){       int x=672, t=1,k,
f=0,y= 0 ;   O  !      isatty(0))return      1; initscr ( )  ;
cbreak (); noecho     (); { } timeout(0)     ; curs_set (0); s
(INT); s(TERM); s    (HUP); X(0); while(!    q){ while( 1+(k=c
>1&&*v [1]?* v[1]   ++:getch())){ if G 9)    t=(t +10)% 20;  k
|=32 ; if G  113)   goto e; O k-48u<10)t+=   k-48-t%10; if   G
110&&y )J(); if G  99|k N 102)X G 102); f^=  k N 32 ; y ^=k  N
112  ; int j= x+G 100)-G  97)+E *(G  115)-G  119)); O w W!=13)
x=j; B ; } O!y)B; R M "H  " M "48;5;%dm  " M "0m  "     "%d %"
"."    "6s"M"K\r" "\n",j(t(t)),t%10,n+8*t+1) ; for (int i=0; i
<F; ){ int a=p(i) ,b=p(i+E),g=128,d=x-i; O!( d&~E))g=d? (b= a,
129+3*f):148-20*f,a=255; R M"38;5;%d;48;5;%dm\342\226%c",a,b,g
); O++i%E<1)puts(M"0m\r"),i+=E; } R n+160,n+t/10*80,y?"resume"
 :"pause");  O!y )J( ); napms (30) ; } e :return endwin (); }
