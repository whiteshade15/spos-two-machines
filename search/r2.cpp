// hill-climb: maximise min_order SPE/OPT (2 unrelated machines), tie-free instances only
#include <bits/stdc++.h>
using namespace std;
int n; long long p[2][12]; int ord[12]; bool tieflag;
int rec(int pos,int mask,long long l0,long long l1){
    if(pos==n) return mask;
    int j=ord[pos];
    int a=rec(pos+1,mask,l0+p[0][j],l1);
    int b=rec(pos+1,mask|(1<<j),l0,l1+p[1][j]);
    long long ca=0,cb=0; for(int k=0;k<n;k++){ if(!((a>>k)&1)) ca+=p[0][k]; if((b>>k)&1) cb+=p[1][k]; }
    if(ca==cb){ tieflag=true; return a; }
    return ca<cb?a:b;
}
long long mk(int m){ long long a=0,b=0; for(int k=0;k<n;k++){ if((m>>k)&1) b+=p[1][k]; else a+=p[0][k]; } return max(a,b); }
// score: ratio - (#optimal orders) if any optimal; -1e9 if tie
double f(){ long long opt=LLONG_MAX; for(int m=0;m<(1<<n);m++) opt=min(opt,mk(m));
    for(int i=0;i<n;i++) ord[i]=i; int c=0; long long best=LLONG_MAX;
    do{ tieflag=false; int m=rec(0,0,0,0); if(tieflag) return -1e9; long long v=mk(m); best=min(best,v); if(v==opt) c++; }while(next_permutation(ord,ord+n));
    if(c) return -c; return (double)best/opt; }
long long I[5][2]={{306,401},{401,405},{298,307},{203,301},{203,300}};
int main(int argc,char**argv){ n=atoi(argv[1]); int K=atoi(argv[2]); long long iters=atoll(argv[3]); unsigned seed=atoi(argv[4]); int restarts=atoi(argv[5]);
    mt19937 rng(seed); double g=-1e18;
    for(int rs=0;rs<restarts;rs++){
        for(int j=0;j<n;j++){ p[0][j]=1+rng()%K; p[1][j]=1+rng()%K; } for(int j=0;j<5;j++){ p[0][j]=I[j][0]; p[1][j]=I[j][1]; }
        double cur=f();
        for(long long it=0;it<iters;it++){
            int i=rng()%2,j=rng()%n; long long old=p[i][j]; int s=K/ (1<<(rng()%10)); if(s<1) s=1;
            long long d=(long long)(rng()%(2*s+1))-s; p[i][j]=min<long long>(K,max<long long>(1,old+d));
            if(p[i][j]==old) continue;
            double v=f(); if(v>=cur) cur=v; else p[i][j]=old;
        }
        if(cur>g){ g=cur; printf("restart %d: score=%.6f :",rs,cur); for(int j=0;j<n;j++) printf(" %lld,%lld",p[0][j],p[1][j]); printf("\n"); fflush(stdout); }
    }
}
