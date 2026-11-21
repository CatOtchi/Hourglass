// clang-format off
#include<stdlib.h>
#include<signal.h>
#include<curses.h>
#include<unistd.h>
#define A for(int k=0,j;k<4&&(j=i+D[k]);k++)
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
int T(int x,int y){
return u"\
ǫ}*}}}    ƛ}     }} } C }Ā`ĀX0 o eSlp ҙȀ}}}     }     }  }   }   D\
A w1 ms   Ã                         Cc dP o F  ਢȧ}\"  ƀ\
Ā*     '   \" ` \233 # Ei4eu kW     γ     \200                 \
FdRrl5eAf  ȀBC\u05ca  )* $    :    ?   #  H o sS\
 Sl      ñ                 ;   @ c8ee Di       b                ; \
  K kI e9 p  BK @  M               ;   I1 c dAS   *J @   Ã\
*               # YS e2 spCR ਠ@C   BJǄ$    :    ?<     Ba  M ha \
  $  @    @Ϻ  =             On5 e  cc            õ =             L\
dM t6 el             ñ              N o aW  e  ᴀ       \
 DB â :        ## P s9lo da  ᴀ        D   ǧ            T sW o%r\
r  :@ @    @   ] ¬           U2 e d.a           \
       ϰ          JW l3 8wQ                  ӷ         Ra lS 0    \
                 ô        Qt6 p sPq  >C                ͱ  \
      eE a7\r u  ?  @    @          ^       rr rF\n%iV <U      @\
           v       a0kiTst  '                    B      sC ra \33 \
  @  FGH               ɰ\"   3eo ebN[C    @        ]   \
      [-   Lro4   KA ΠB     J    ]           Ð  a lF ts\nK     \
                     ¦ v7 u ot\0          ʒ   \
\223   ԀÌ  ĵҐ     aP s8oe"
[(x+37*y)%1072]; }

 int Z[3][F],*p=Z[1],*o=Z[2],C,u[F],I,m,D[]={ 1,64,-1,-64} ,l; char
n[F/2]; volatile sig_atomic_t q; void z(int s){ q=s; } void X(int f)
{ C^=2*f; for(int k=0; k<3; k++)for(int i=0; i<F/2; i++){ n Q=T(29,i
  %231);   int*x=Z[                              k],j=F-1   -i,a=x
  Q,b=!k   &&(i <64                              ||(i+1)%   64<2)?
  13: 0;   x Q= f?x                              W:b; x W   =f?a:b
  ; }  }   void b(int i,int a){ int m=m(i),d=((a&23)==2?T   (2, m)
  >>( a^   10):m^a)&31; if(a==15)p Q=512*(i(m)>255); else   if(d)w
  Q=m^d;   } void K(void){ V{ int f=0,x=m(i); A{ int y=m(   j),z=T
  (x,y),   r=T(y,x); if(i(y)>>8)f+=p W-p Q; if(x<y&&z>=64   &&!u Q
  &&!u W   &&!(P%(r>>5))){ w Q=x^ (z&31); w W=y^(r&31); u   Q=u W=
  1; } }   o Q=i(x)>>8?(91*p Q-42*o Q+9*f)/50:0; } int*t=   p; p=o
  ; o=t;   } int c(int i){ return T(m,m(i))==125; } int Y   (int d
  ,int s   ){ int i=I,j=i+d+s; if(!c(j)||w W&&u W||!c(i+s   )&&!c(
  i+d ))   return 0; int t=w Q; w Q =w W; w W=t; return u   Q=u W=
  1 ;  }    void L(int i){ m=m(I=i); int a=T(m,28),g=i(m    )>> 8;
  if(m==    15){ p Q+=512; w Q=18; return; } if(a>32&&!(    P%(a>>
  5)) ){     w Q=a& 31; return; }  if(g< 2||g==5 &&P%3)     return
  ;  int      v=w Q>>13,f=4; if(!v)A if(!w W&&p Q-p W>      f)f =p
  Q-p W,       v=(f>9?64:40)+(k^C); w Q&=8191; int e=       D[v%4^
  C]; if         (v&&!w[i+e]){ if( v>7)w Q+=(v-4)<<         13; Y(
  e,0 );           return; } int s=P%2?-1:1,d=g==           4?-64:
  64; if             (m==1){ A if(m(j)==5)w Q=1             ; if((
  w Q +=                 32)>3200){  w Q=3;                 return
  ; }  }                      if(Y(d,0                      )||Y(d
  ,s)||Y                 (d ,- s) || g== 3)                 return
  ; if(m             ==5&&m(i-64)!=5)return; if             (g !=4
  &&w Q>           31)s=      w Q&32?1      :- 1;           if((Y(
  0,s)||         Y(0,s      =-s))&&g!=4)      w[i+s         ]=m+48
  -16*s;       }          void H( int i ){      if(m(       i) !=3
  ||u  Q      ==2 )      return; u Q=2; if(      !w[i-      64]&&i
  >l)l=i     ; A H      (j); } void J(void){      V u Q     =0; K(
  ); int    b= 0;     V{ if(i%64==1 )b=P%2*63;     int j    =F-1-i
  ^b; if    (!u W     )L(j); } V if(!w[i-64]){     l= i;    H(i );
  if( i/   64+1<     l/64)w Q=0,w[ l-64]=3,u[l-     64]=2   ; }  }
  int      main(     void){ int x=672,t=1,k,f=0     ,y=0;   if ( !
  isatty   (0 ))    return 1; initscr(); cbreak(    )   ;   noecho
  ( )  ;   {  }     timeout(0); curs_set (0); s(    INT);   s(TERM
  );  s(   HUP);    X(0); while(!q){ while(1+(k=    getch   ()) ){
  if G 9   )t=(t    +10)% 20; k |=32;  if G 113)    goto    e; if(
  k-48u<   10) t   +=k-48-t%10; if  G 110&&y)J();   if  G   99|| k
  ==102)   X   G   102); f^=k==32; y^=k==112; int   j=x+G   100)-G
  97)+64   * ( G   115)-G 119)); if( w W!=13)x=j;   B;  }   if(!y)
  B    ;   printf( M "H  "M "48;5;%dm  " M "0m  %d %.6s"M   "K\r"
  "\n",j   (t(t)),t%10,n+8*t+1); for(int i=0; i<F; ){ int   a=p(i)
  ,b=p(i   +64),g=128,d=x-i; if(! d||d==64){ if(d)b=a; a=   255; g
=d?129+3*f:148-20*f ; } printf(M"38;5;%d;48;5;%dm\342\226%c",a,b,g);
if(++i%64<1)puts(M"0m\r"),i+=64; } printf(n+160,n+t/10*80,y?"resume"
 : "pause") ; if (!y )J () ; napms( 30) ; }  e:return  endwin( ); }
