// Exact-integer brute force of P(M): OPT, min over 120 orders of SPE makespan, tie-node count.
// Iterative DP over the 32 leaves (no recursion): level arrays indexed by partial assignment bitmask.
// Run under both tie-breaking rules (prefer machine 1 / prefer machine 2). If the tie count is 0
// under one rule, the rule was never invoked, so there is no indifferent player at any node.
#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <vector>
typedef __int128 I;
static const int N=5;
struct Res{ I opt, spe[2]; long ties[2]; int nmin; };
Res solve(I M, const long c[5][4]){
  I a[N],b[N];
  for(int j=0;j<N;j++){ a[j]=c[j][0]*M+c[j][1]; b[j]=c[j][2]*M+c[j][3]; }
  Res r; r.opt=-1;
  for(int m=0;m<32;m++){ I l1=0,l2=0; for(int j=0;j<N;j++){ if(m>>j&1) l2+=b[j]; else l1+=a[j]; }
    I mk=std::max(l1,l2); if(r.opt<0||mk<r.opt) r.opt=mk; }
  for(int rule=0;rule<2;rule++){
    int p[N]={0,1,2,3,4}; r.spe[rule]=-1; r.ties[rule]=0; int nmin=0;
    do{
      // leaves: index bits k=0..4, bit k set => k-th arriving player on machine 2
      I L1[32],L2[32];
      for(int m=0;m<32;m++){ I l1=0,l2=0; for(int k=0;k<N;k++){ int j=p[k]; if(m>>k&1) l2+=b[j]; else l1+=a[j]; } L1[m]=l1; L2[m]=l2; }
      // fold from last player to first: after folding level k, arrays have 2^k entries (prefix masks)
      for(int k=N-1;k>=0;k--){
        int sz=1<<k;
        for(int m=0;m<sz;m++){
          int c1=m, c2=m|sz;             // child: player k on machine 1 / machine 2
          I cost1=L1[c1], cost2=L2[c2];
          bool pick2;
          if(cost1==cost2){ r.ties[rule]++; pick2=(rule==1); } else pick2=cost2<cost1;
          if(pick2){ L1[m]=L1[c2]; L2[m]=L2[c2]; }
        }
      }
      I mk=std::max(L1[0],L2[0]);
      if(r.spe[rule]<0||mk<r.spe[rule]){ r.spe[rule]=mk; nmin=1; } else if(mk==r.spe[rule]) nmin++;
    }while(std::next_permutation(p,p+N));
    if(rule==0) r.nmin=nmin;
  }
  return r;
}
void pr(I x){ if(x<0){putchar('-');x=-x;} char s[50]; int n=0; do{ s[n++]='0'+(int)(x%10); x/=10; }while(x>0); while(n) putchar(s[--n]); }
int main(int argc,char**argv){
  long c[5][4]={{3,6,4,1},{4,1,4,5},{3,-2,3,7},{2,3,3,1},{2,3,3,0}};
  // optional mutation: job(0-4) field(0..3: a_alpha,a_beta,b_alpha,b_beta) delta
  if(argc==4){ c[atoi(argv[1])][atoi(argv[2])]+=atol(argv[3]); }
  std::vector<I> Ms; for(long m=1;m<=2000;m++) Ms.push_back(m);
  Ms.push_back(1000000L); Ms.push_back(1000000000L); Ms.push_back(1000000000000L); Ms.push_back((I)1000000000000L*1000000L);
  printf("M OPT minSPE(tie->m1) minSPE(tie->m2) ties(tie->m1) ties(tie->m2) orders_at_min OPT==7M+12 SPE==8M+6 ties==0 CLAIM\n");
  int fails=0;
  for(I M:Ms){ Res r=solve(M,c);
    bool o=r.opt==7*M+12, s=(r.spe[0]==8*M+6&&r.spe[1]==8*M+6), t=(r.ties[0]==0&&r.ties[1]==0);
    pr(M);putchar(' ');pr(r.opt);putchar(' ');pr(r.spe[0]);putchar(' ');pr(r.spe[1]);
    printf(" %ld %ld %d %d %d %d %s\n",r.ties[0],r.ties[1],r.nmin,o,s,t,(o&&s&&t)?"OK":"FAIL");
    if(!(o&&s&&t)) fails++; }
  printf("# total M tested: %zu, failures: %d\n",Ms.size(),fails);
}
