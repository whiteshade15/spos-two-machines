// hill-climb: minimise the number of orders whose SPE is optimal (2 unrelated machines)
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
int f(bool&anytie,double&minratio){ long long opt=LLONG_MAX; for(int m=0;m<(1<<n);m++) opt=min(opt,mk(m));
    for(int i=0;i<n;i++) ord[i]=i; int c=0; anytie=false; long long best=LLONG_MAX;
    do{ tieflag=false; int m=rec(0,0,0,0); if(tieflag) anytie=true; long long v=mk(m); best=min(best,v); if(v==opt) c++; }while(next_permutation(ord,ord+n));
    minratio=(double)best/opt; return c; }
int main(int argc,char**argv){ n=atoi(argv[1]); int K=atoi(argv[2]); long long iters=atoll(argv[3]); unsigned seed=atoi(argv[4]); int restarts=atoi(argv[5]);
    mt19937 rng(seed); int gbest=INT_MAX;
    for(int rs=0;rs<restarts;rs++){
        for(int j=0;j<n;j++){ p[0][j]=1+rng()%K; p[1][j]=1+rng()%K; }
        bool t; double r; int cur=f(t,r); if(t) cur+=1000000;
        for(long long it=0;it<iters&&cur>0;it++){
            int i=rng()%2,j=rng()%n; long long old=p[i][j];
            if(rng()%3==0) p[i][j]=1+rng()%K; else { long long d=(long long)(rng()%7)-3; p[i][j]=min<long long>(K,max<long long>(1,old+d)); }
            if(p[i][j]==old) continue;
            int v=f(t,r); if(t) v+=1000000;
            if(v<=cur) cur=v; else p[i][j]=old;
        }
        bool t2; double r2; int c=f(t2,r2);
        if(cur<gbest||cur==0){ gbest=min(gbest,cur); printf("restart %d: optimal_orders=%d tie=%d minratio=%.4f :",rs,c,(int)t2,r2); for(int j=0;j<n;j++) printf(" (%lld,%lld)",p[0][j],p[1][j]); printf("\n"); fflush(stdout); }
    }
}
