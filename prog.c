// clang-format off
#define U if(f)b(x,V(t))
#include <stdlib.h>
#include <signal.h>
#include <curses.h>
#include <unistd.h>
#define E "\33["
#define w Z[0]
#define M(i) (w[i]&31)
#define N 2560
#define R rand()
#define F for(int k=0,j;k<4&&(j=i+D[k],1);k++)
#define B for(int i=65;i<N-65;i++)
#define V(t) ("XDCEFH@KIYBOLNPTUJRQ"[t]&31)
#define A(m) T(m,m)
#define P(m) (A(m)&255)
#define G(i) (P(M(i))+(!w[i]&&p[i]/5)*8)
#define S(x) signal(SIG##x,z)
#define O [i]
#define Q [j]
#define W (k==
char*n=
"0Acid   1Sand   2Water  3Lava   4Rock   "
"5Moss   6Eraser 7Powder 8Ice    9Well   "
"0Cool   1Pulse  2Metal  3Spark  4Fuse   "
"5Seed   6Wood   7Fire   8Smoke  9Ash    ";
int T(int x,int y){
return u"\
ǫ         R           V  CAK }ҙ                           *ȀÃਢ Ȁ  \
B*ਠ$  ᴀᴀ:   >?<'  Π  }} ȧ B  KJ@     @   C U @ B  }} }γC    C     \
             }} \" \u05ca  @@ @    @    @   @         ñ           \
      F           b                G       ƀ )  M B             H \
      Ā *   ÃJ               J  ƛ  *\200    *Ǆ@    @    @@     ʒ}}\
   $    $Ϻ  DD                         õ B                        \
   ñ                          == â ]        ]] \223               \
ǧ                ' :    :   : ¬            }}               ϰ     \
      }                 ӷ         Ԁ                   ô        Ì}}\
 \"                ͱ             ?    ?          ^       C  `     \
 <           v     ĵ                       B    Ґ}} \233  ;;;     \
          ɰ[   Ā    #        #         \"-   `  #     #    #      \
     Ð  Ā                          ¦ "
[29*x+y]; }
int Z[3][N],*p=Z[1],*o=Z[2],C,u[N],I,m,D[]={ 1,64,-1,-64} ,l;  volatile sig_atomic_t q; void z(int s){ q=s; } void X(int f){ C^=2*f; for(int k=0; k<3; k++)for(int i=0; i<N/2; i++){ int*x=Z[k],j=N-1-i,a=x O,b=!k&&(i<64||(i+1)%64<2)?13:0; x O=f?x Q:b; x Q=f?a:b; } }  void b(int i,int a){ int m=M(i),d=((a&23)==2?T(2,m)>>(a^10):m^a)&31; if(a==15)p O=512*(A(m)>255); else if(d)w O=m^d; } void K(void){ B{ int f=0,x=M(i); F{ int y=M(j),z=T(x,y),r=T(y,x); if(A(y)>>8)f+=p Q-p O; if(x<y&&z>=64&&!u O&&!u Q&&!(R%(r>>5))){ w O=x^(z&31); w Q=y^(r&31); u O=u Q=1; } } o O=A(x)>>8?(91*p O-42*o O+9*f)/50:0; } int*t=p; p=o; o=t; } int c(int i){ return T(m,M(i))==125; } int Y(int d,int s){ int i=I,j=i+d+s; if(!c(j)||w Q&&u Q||!c(i+s)&&!c(i+d))return 0; int t=w O; w O=w Q; w Q=t; return u O=u Q=1; } void L(int i){ m=M(I=i); int a=T(m,28),g=A(m)>>8; if(m==15){ p O+=512; w O=18; return; } if(a>32&&!(R%(a>>5))){ w O=a&31; return; } if(g<2||g==5&&R%3)return; int v=w O>>13,f=4; if(!v)F if(!w Q&&p O-p Q>f)f=p O-p Q,v=(f>9?64:40)+(k^C); w O&=8191; int e=D[v%4^C]; if(v&&!w[i+e]){ if(v>7)w O+=(v-4)<<13; Y(e,0); return; } int s=1-2*(R%2),d=g==4?-64:64; if(m==1){ F if(M(j)==5)w O=1; if((w O+=32)>3200){ w O=3; return; } } if(Y(d,0)||Y(d,s)||Y(d,-s)||g==3)return; if(m==5&&M(i-64)!=5)return; if(g!=4&&w O>31)s=w O&32?1:-1; if((Y(0,s)||Y(0,s=-s))&&g!=4)w[i+s]=m+(s>0?32:64); } void H(int i){ if(M(i)!=3||u O==2)return; u O=2; if(!w[i-64]&&i>l)l=i; F H(j); } void J(void){ B u O=0; K(); int b=0; B{ if(i%64==1)b=R%2*63; int j=N-1-i^b; if(!u Q)L(j); } B if(!w[i-64]){ l=i; H(i); if(i/64+1<l/64)w O=0,w[l-64]=3,u[l-64]=2; } } int main(void){ int x=672,t=1,k,f=0,y=0; if(!isatty(0))return 1; initscr(); cbreak(); noecho(); timeout(0); curs_set(0); S(INT); S(TERM); S(HUP); X(0); while(!q){ while((k=getch())>=0){ if W 9)t=(t+10)%20; k|=32; if W 113)goto e; if(k-48u<10)t+=k-48-t%10; if W 110&&y)J(); if W 99||k==102)X W 102); f^=k==32; y^=k==112; int j=x+W 100)-W 97)+64*(W 115)-W 119)); if(w Q!=13)x=j; U; } if(!y)U; printf(E"H  "E"48;5;%dm  "E"0m  %d %.6s"E"K\r\n",P(V(t)),t%10,n+8*t+1); for(int i=0; i<N; i++){ int a=G(i),b=G(i+64),g=128; if(i==x||i+64==x){ if(i!=x)b=a; a=255; g=i==x?148-20*f:129+3*f; } printf(E"38;5;%d;48;5;%dm\342\226%c",a,b,g); if(i%64==63){ puts(E"0m\r"); i+=64; } } printf("%.80s\r\nTab tools WASD Space draw P %s N step F flip C clear Q quit"E"K\n",n+t/10*80,y?"resume":"pause");  if(!y)J(); napms(30); } e:return endwin(); }
