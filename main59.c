#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
int n,m,eid[12][12]; uint64_t cyc[20000]; int nc; long long nodes;
uint64_t ALL;
// count with inc/exc; component decomposition on undecided edges linked by live cycles
long long count(uint64_t inc,uint64_t exc){
 nodes++;
 while(1){
  uint64_t und=ALL&~inc&~exc; if(!und) return 1;
  int changed=0;
  for(int i=0;i<nc;i++){uint64_t c=cyc[i]; if(c&exc)continue; uint64_t u=c&und; if(!u)return 0; if(__builtin_popcountll(u)==1){exc|=u;changed=1;}}
  if(!changed)break;
 }
 uint64_t und=ALL&~inc&~exc; if(!und)return 1;
 // components: union undecided edges sharing a live cycle
 int parent[64]; for(int i=0;i<m;i++)parent[i]=i;
 // union-find inline via arrays and path halving in loops (small)
 for(int i=0;i<nc;i++){uint64_t c=cyc[i]; if(c&exc)continue; uint64_t u=c&und; int first=-1;
  while(u){int e=__builtin_ctzll(u);u&=u-1; if(first<0)first=e; else {int a=first,b=e; while(parent[a]!=a)a=parent[a]; while(parent[b]!=b)b=parent[b]; if(a!=b)parent[a]=b;}}}
 uint64_t comps[64]; int ncomp=0;
 uint64_t tmp=und;
 while(tmp){int e=__builtin_ctzll(tmp);tmp&=tmp-1;int r=e;while(parent[r]!=r)r=parent[r];
  int found=-1; for(int i=0;i<ncomp;i++){int e2=__builtin_ctzll(comps[i]);int r2=e2;while(parent[r2]!=r2)r2=parent[r2]; if(r2==r)found=i;}
  if(found<0)comps[ncomp++]=1ULL<<e; else comps[found]|=1ULL<<e;}
 if(ncomp>1){
  long long prod=1;
  for(int i=0;i<ncomp;i++){
   // subproblem: other undecided forced excluded
   prod*=count(inc,exc|(und&~comps[i]));
  }
  return prod;
 }
 // branch edge with max score: sum over live cycles containing e of 2^{-popcount(u)}
 int best=-1; double bs=-1;
 tmp=und;
 while(tmp){int e=__builtin_ctzll(tmp);tmp&=tmp-1;double s=0;
  for(int i=0;i<nc;i++){uint64_t c=cyc[i]; if(c&exc)continue; if(!(c>>e&1))continue; int pc=__builtin_popcountll(c&und); s+=1.0/(1<<pc);}
  if(s>bs){bs=s;best=e;}}
 return count(inc|(1ULL<<best),exc)+count(inc,exc|(1ULL<<best));
}
int main(int argc,char**argv){
 n=atoi(argv[1]);m=0;
 for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)eid[i][j]=eid[j][i]=m++;
 ALL=(m==64?~0ULL:((1ULL<<m)-1)); nc=0;
 for(int a=0;a<n;a++)for(int b=0;b<n;b++)if(b!=a)for(int c=0;c<n;c++)if(c!=a&&c!=b)for(int d=0;d<n;d++)if(d!=a&&d!=b&&d!=c)for(int e=0;e<n;e++)if(e!=a&&e!=b&&e!=c&&e!=d)for(int f=0;f<n;f++)if(f!=a&&f!=b&&f!=c&&f!=d&&f!=e){
  int v[6]={a,b,c,d,e,f};int mn=a;for(int i=0;i<6;i++)if(v[i]<mn)mn=v[i];
  if(a!=mn||b>f)continue;uint64_t mask=0;for(int i=0;i<6;i++)mask|=1ULL<<eid[v[i]][v[(i+1)%6]];cyc[nc++]=mask;}
 long long r=count(0,0);printf("n=%d count=%lld nodes=%lld\n",n,r,nodes); long long exp[9]={0,1,2,8,64,1024,22690,601864,18919640LL}; if(r!=exp[n]){printf("FAIL\n");return 1;} printf("PASS main59 n=%d\n",n); return 0;
}
