// Independent checker: sequential scheduling game on 2 unrelated machines.
// Fixed arrival order sigma. Leaves indexed by bitmask L over ORDER POSITIONS:
// bit k of L = 1 iff the k-th mover chooses machine 2.
// Bottom-up iterative DP: res[level][prefix] = leaf reached by SPE play from the node
// at depth `level` whose history is `prefix` (low `level` bits).
// Exact integer arithmetic (long long). Ties are counted at EVERY node (on and off path);
// when a tie occurs we record it and (for the reported value) break to machine 1, and also
// compute the min and max SPE makespan over all node-wise tie-breakings via a set-valued DP.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int n; vector<ll> A,B;
struct Res{ ll mk; int leaf; long ties; ll mingap; ll bestTie, worstTie; };
// loads of a leaf under order sig
inline void loads(const vector<int>&sig,int L,ll&l1,ll&l2){l1=l2=0;for(int k=0;k<n;k++){int j=sig[k]; if(L>>k&1)l2+=B[j]; else l1+=A[j];}}
Res solve(const vector<int>&sig){
  int N=1<<n; vector<ll> L1(N),L2(N);
  for(int L=0;L<N;L++)loads(sig,L,L1[L],L2[L]);
  vector<int> cur(N); iota(cur.begin(),cur.end(),0);
  // set-valued: for each node, set of leaves reachable under some tie-breaking (bitset over leaves, N<=64 supported up to n=6)
  vector<unsigned long long> curS(N); bool useS = (n<=6);
  if(useS) for(int L=0;L<N;L++)curS[L]=1ULL<<L;
  long ties=0; ll mingap=LLONG_MAX;
  for(int lev=n-1;lev>=0;lev--){
    int cnt=1<<lev; vector<int> nxt(cnt); vector<unsigned long long> nxtS(cnt);
    for(int p=0;p<cnt;p++){
      int c0=cur[p], c1=cur[p|(1<<lev)];
      // mover at depth lev: goes to M1 in c0 (cost L1[c0]), M2 in c1 (cost L2[c1])
      ll k0=L1[c0], k1=L2[c1];
      if(k0==k1) ties++;
      mingap=min(mingap, llabs(k0-k1));
      nxt[p]=(k0<=k1)?c0:c1;
      if(useS){
        // arbitrary tie-breaking: child outcome sets S0,S1. The mover's choice depends on which
        // outcome is realised in each child (rules are fixed and known). Any pair (x in S0,y in S1) is
        // realisable by independent tie-breaking in the two disjoint subtrees.
        unsigned long long S0=curS[p], S1=curS[p|(1<<lev)], out=0;
        for(int x=0;x<N;x++) if(S0>>x&1) for(int y=0;y<N;y++) if(S1>>y&1){
          if(L1[x]<L2[y]) out|=1ULL<<x; else if(L1[x]>L2[y]) out|=1ULL<<y; else out|=(1ULL<<x)|(1ULL<<y);
        }
        nxtS[p]=out;
      }
    }
    cur.swap(nxt); curS.swap(nxtS);
  }
  Res r; r.leaf=cur[0]; r.mk=max(L1[r.leaf],L2[r.leaf]); r.ties=ties; r.mingap=mingap;
  r.bestTie=r.worstTie=r.mk;
  if(useS){ r.bestTie=LLONG_MAX; r.worstTie=0; for(int x=0;x<N;x++) if(curS[0]>>x&1){ll m=max(L1[x],L2[x]); r.bestTie=min(r.bestTie,m); r.worstTie=max(r.worstTie,m);} }
  return r;
}
// OPT by plain enumeration of job subsets (separate from the order-indexed leaves)
ll opt(int*arg=nullptr){ ll best=LLONG_MAX; for(int S=0;S<(1<<n);S++){ ll l1=0,l2=0; for(int j=0;j<n;j++){ if(S>>j&1) l1+=A[j]; else l2+=B[j]; } ll m=max(l1,l2); if(m<best){best=m; if(arg)*arg=S;} } return best; }
// OPT second method: DP over reachable (load1 -> min load2)
ll opt2(){ map<ll,ll> f; f[0]=0; for(int j=0;j<n;j++){ map<ll,ll> g; for(auto&kv:f){ ll a=kv.first+A[j], b=kv.second; if(!g.count(a)||g[a]>b) g[a]=b; a=kv.first; b=kv.second+B[j]; if(!g.count(a)||g[a]>b) g[a]=b; } f.swap(g);} ll best=LLONG_MAX; for(auto&kv:f) best=min(best,max(kv.first,kv.second)); return best; }
struct Sum{ ll opt, minspe, minspeBestTie, maxspe; long ties; ll mingap; vector<int> argsig; };
Sum analyse(bool verbose){
  Sum s; int oS; s.opt=opt(&oS); ll o2=opt2(); if(o2!=s.opt){ printf("OPT MISMATCH %lld %lld\n",s.opt,o2); exit(1);} 
  vector<int> sig(n); iota(sig.begin(),sig.end(),0);
  s.minspe=LLONG_MAX; s.minspeBestTie=LLONG_MAX; s.maxspe=0; s.ties=0; s.mingap=LLONG_MAX;
  if(verbose){ printf("OPT=%lld  (jobs on M1 in an optimal schedule:",s.opt); for(int j=0;j<n;j++) if(oS>>j&1) printf(" %d",j+1); printf(")\n"); }
  do{
    Res r=solve(sig);
    s.ties+=r.ties; s.mingap=min(s.mingap,r.mingap);
    if(r.mk<s.minspe){s.minspe=r.mk; s.argsig=sig;}
    s.minspeBestTie=min(s.minspeBestTie,r.bestTie); s.maxspe=max(s.maxspe,r.worstTie);
    if(verbose){ printf("order"); for(int k=0;k<n;k++)printf(" %d",sig[k]+1); printf(" | M1:{"); ll l1,l2; loads(sig,r.leaf,l1,l2);
      vector<int> m1,m2; for(int k=0;k<n;k++) ((r.leaf>>k&1)?m2:m1).push_back(sig[k]+1); sort(m1.begin(),m1.end()); sort(m2.begin(),m2.end());
      for(int x:m1)printf("%d ",x); printf("} M2:{"); for(int x:m2)printf("%d ",x); printf("} loads %lld %lld makespan %lld ties %ld mingap %lld\n",l1,l2,r.mk,r.ties,r.mingap); }
  }while(next_permutation(sig.begin(),sig.end()));
  return s;
}
int main(int argc,char**argv){
  string mode=argv[1];
  if(mode=="inst"){ // inst a1 b1 a2 b2 ...
    n=(argc-2)/2; A.resize(n);B.resize(n); for(int j=0;j<n;j++){A[j]=atoll(argv[2+2*j]);B[j]=atoll(argv[3+2*j]);}
    Sum s=analyse(true);
    printf("SUMMARY n=%d OPT=%lld minSPE=%lld (best-case-tie minSPE=%lld) maxSPE=%lld total_tie_nodes=%ld min_gap_any_node=%lld ratio=%.6f upper_bound_n/2+1=%.2f\n",n,s.opt,s.minspe,s.minspeBestTie,s.maxspe,s.ties,s.mingap,(double)s.minspe/s.opt,n/2.0+1);
    // strong genericity: is any machine-1 load of any nonempty subset equal to any machine-2 load of any nonempty subset?
    long coll=0; for(int S=1;S<(1<<n);S++)for(int T=1;T<(1<<n);T++){ ll x=0,y=0; for(int j=0;j<n;j++){if(S>>j&1)x+=A[j]; if(T>>j&1)y+=B[j];} if(x==y)coll++; }
    printf("subset-sum collisions (M1-load of S == M2-load of T, S,T nonempty, any S,T): %ld\n",coll);
  } else if(mode=="perturb"){ // perturb D a1 b1 ... : all vectors in {-D..D}^{2n}? only D=1 full; also singles
    int D=atoi(argv[2]); n=(argc-3)/2; A.resize(n);B.resize(n); vector<ll> A0(n),B0(n); for(int j=0;j<n;j++){A0[j]=atoll(argv[3+2*j]);B0[j]=atoll(argv[4+2*j]);}
    // singles
    double worst=1e9; long tieinst=0, cnt=0;
    for(int e=0;e<2*n;e++)for(int d=-D;d<=D;d++){ if(!d)continue; A=A0;B=B0; if(e<n)A[e]+=d; else B[e-n]+=d; Sum s=analyse(false); double r=(double)s.minspeBestTie/s.opt; printf("single entry %d %+d: OPT=%lld minSPE=%lld bestTieMinSPE=%lld ties=%ld ratio=%.6f\n",e,d,s.opt,s.minspe,s.minspeBestTie,s.ties,r); worst=min(worst,r);}    
    printf("singles: min ratio (best-case ties) = %.6f\n",worst);
    // full cube {-1,0,1}^{2n}
    long tot=1; for(int i=0;i<2*n;i++)tot*=3; worst=1e9; long le1=0;
    for(long c=0;c<tot;c++){ long x=c; A=A0;B=B0; for(int e=0;e<2*n;e++){int d=(x%3)-1; x/=3; if(e<n)A[e]+=d; else B[e-n]+=d;} Sum s=analyse(false); cnt++; if(s.ties)tieinst++; double r=(double)s.minspeBestTie/s.opt; if(s.minspeBestTie<=s.opt)le1++; worst=min(worst,r);}    
    printf("cube {-1,0,1}^%d: instances=%ld with_any_tie=%ld ratio<=1 (even with best-case tie-breaking)=%ld min ratio=%.6f\n",2*n,cnt,tieinst,le1,worst);
  } else if(mode=="random"){ // random n trials maxval seed
    n=atoi(argv[2]); long trials=atol(argv[3]); ll mv=atoll(argv[4]); mt19937_64 rng(atoll(argv[5])); A.resize(n);B.resize(n);
    long eq=0,gt=0,tieinst=0,viol=0; double best=1; vector<ll> bA,bB;
    for(long t=0;t<trials;t++){ for(int j=0;j<n;j++){A[j]=1+rng()%mv;B[j]=1+rng()%mv;} Sum s=analyse(false); if(s.ties)tieinst++;
      if(s.minspeBestTie==s.opt)eq++; else if(s.minspeBestTie>s.opt){gt++; double r=(double)s.minspeBestTie/s.opt; if(r>best){best=r;bA=A;bB=B;}} else {printf("IMPOSSIBLE: SPE<OPT\n");exit(1);} 
      if(s.maxspe > (ll)((n/2.0+1)*s.opt+1e-9) && false) viol++;
      if(2*s.minspe > (n+2)*s.opt) viol++; }
    printf("random n=%d trials=%ld maxval=%lld: ratio==1: %ld, ratio>1: %ld, instances with a tie node: %ld, Thm5 violations (minSPE > (n/2+1)OPT): %ld, best ratio %.6f",n,trials,mv,eq,gt,tieinst,viol,best);
    if(gt){printf("  witness:"); for(int j=0;j<n;j++)printf(" (%lld,%lld)",bA[j],bB[j]);} printf("\n");
  }
}
