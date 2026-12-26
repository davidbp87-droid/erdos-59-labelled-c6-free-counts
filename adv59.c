#include <stdio.h>
#include <stdlib.h>
int n; int adj[12]; long long nodes;
// add vertex v, neighbors subset of [0,v)
int creates_c6(int v){
 // any C6 including v: paths v-a-b-c-d-e-v distinct a..e<v, edges among old + v-a,v-e
 for(int a=0;a<v;a++) if(adj[v]>>a&1)
  for(int e=0;e<v;e++) if(e!=a && (adj[v]>>e&1))
   for(int b=0;b<v;b++) if(b!=a&&b!=e&&(adj[a]>>b&1))
    for(int d=0;d<v;d++) if(d!=a&&d!=e&&d!=b&&(adj[e]>>d&1))
     for(int c=0;c<v;c++) if(c!=a&&c!=e&&c!=b&&c!=d&&(adj[b]>>c&1)&&(adj[c]>>d&1)) return 1;
 return 0;
}
long long rec(int v){
 nodes++;
 if(v==n) return 1;
 long long total=0;
 for(int mask=0;mask<(1<<v);mask++){
  adj[v]=mask;
  for(int u=0;u<v;u++){ if(mask>>u&1) adj[u]|=1<<v; else adj[u]&=~(1<<v); }
  if(!creates_c6(v)) total+=rec(v+1);
 }
 adj[v]=0; for(int u=0;u<v;u++) adj[u]&=~(1<<v);
 return total;
}
int main(int argc,char**argv){n=atoi(argv[1]);long long r=rec(0);printf("adv n=%d count=%lld nodes=%lld\n",n,r,nodes); long long exp[9]={0,1,2,8,64,1024,22690,601864,18919640LL}; if(r!=exp[n]){printf("FAIL\n");return 1;} printf("PASS adv59 n=%d\n",n); return 0;}
