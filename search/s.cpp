// SPoS search, 2 unrelated machines. p[i][j] integer. For every order compute SPE (ties -> flagged).
#include <bits/stdc++.h>
using namespace std;
int n; long long p[2][12]; int ord[12]; bool tieflag;
// returns final assignment mask (bit j =1 if job j on machine 2)
int rec(int pos,int mask,long long l0,long long l1){
    if(pos==n) return mask;
    int j=ord[pos];
    int a=rec(pos+1,mask,l0+p[0][j],l1);
    int b=rec(pos+1,mask|(1<<j),l0,l1+p[1][j]);
    // cost of j in a: load of machine 0 at end
    long long ca=0,cb=0; for(int k=0;k<n;k++){ if(!((a>>k)&1)) ca+=p[0][k]; if((b>>k)&1) cb+=p[1][k]; }
    if(ca==cb){ tieflag=true; return a; }
    return ca<cb?a:b;
}
long long mk(int m){ long long a=0,b=0; for(int k=0;k<n;k++){ if((m>>k)&1) b+=p[1][k]; else a+=p[0][k]; } return max(a,b); }
// returns (best SPE makespan over orders, opt); tie-free orders only counted as certain
double eval(long long&best,long long&opt,bool&anytie){
    opt=LLONG_MAX; for(int m=0;m<(1<<n);m++) opt=min(opt,mk(m));
    for(int i=0;i<n;i++) ord[i]=i; best=LLONG_MAX; anytie=false;
    do{ tieflag=false; int m=rec(0,0,0,0); if(tieflag) anytie=true; best=min(best,mk(m)); if(best==opt) break; }while(next_permutation(ord,ord+n));
    return (double)best/opt;
}
int main(int argc,char**argv){ n=atoi(argv[1]); int K=atoi(argv[2]); long long iters=atoll(argv[3]); unsigned seed=atoi(argv[4]);
    mt19937 rng(seed); long long cnt=0; double top=1;
    for(long long it=0;it<iters;it++){
        for(int j=0;j<n;j++){ p[0][j]=1+rng()%K; p[1][j]=1+rng()%K; }
        long long b,o; bool t; double r=eval(b,o,t);
        if(r>1){ cnt++; if(r>top||cnt<=3){ top=max(top,r); printf("ratio %.4f best=%lld opt=%lld tie=%d :",r,b,o,(int)t); for(int j=0;j<n;j++) printf(" (%lld,%lld)",p[0][j],p[1][j]); printf("\n"); fflush(stdout);} }
    }
    printf("n=%d K=%d iters=%lld seed=%u instances_with_ratio>1: %lld\n",n,K,iters,seed,cnt); }
