#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define MAXN 256
static int N; static unsigned long long adj[MAXN][4];
static int best; static int bestclique[MAXN]; static int curclique[MAXN];
static long nodes;
static int px[MAXN],py[MAXN];
// MCQ expand: cand[0..sz-1] vertices, color[i] color number (nondecreasing)
static void expand(int rsize,int *cand,int *color,int sz){
  for(int i=sz-1;i>=0;i--){
    if(rsize+color[i]<=best) return;
    int v=cand[i];
    // new candidates: cand[0..i-1] intersect N(v)
    int ncand[MAXN]; int nsz=0;
    for(int j=0;j<i;j++){int u=cand[j]; if(adj[v][u>>6]>>(u&63)&1ULL) ncand[nsz++]=u;}
    // greedy coloring of ncand -> reorder with colors nondecreasing
    int ncolor[MAXN];
    // color classes via simple greedy: assign smallest color not used by neighbor earlier with that color
    // To get MCQ ordering, do standard: iterate, build color classes
    int order[MAXN]; int ocolor[MAXN]; int osz=0;
    int remaining[MAXN]; memcpy(remaining,ncand,nsz*sizeof(int)); int rsz=nsz;
    int c=0;
    while(rsz>0){
      c++;
      int next[MAXN]; int nrsz=0;
      // vertices that can take color c: greedy independent set in order
      int chosen[MAXN]; int ch=0;
      for(int j=0;j<rsz;j++){
        int u=remaining[j]; int conflict=0;
        for(int t=0;t<ch;t++){int w=chosen[t]; if(adj[u][w>>6]>>(w&63)&1ULL){conflict=1;break;}}
        if(!conflict){chosen[ch++]=u; order[osz]=u; ocolor[osz]=c; osz++;}
        else next[nrsz++]=u;
      }
      memcpy(remaining,next,nrsz*sizeof(int)); rsz=nrsz;
    }
    curclique[rsize]=v;
    if(osz==0){
      if(rsize+1>best){best=rsize+1;memcpy(bestclique,curclique,(rsize+1)*sizeof(int));}
    } else {
      nodes++;
      expand(rsize+1,order,ocolor,osz);
    }
    // remove v from candidates (loop continues with smaller i)
  }
}
static int max_clique_with_origin(int target){
  // origin is vertex 0; candidates = all others (neighbors of origin by construction)
  int cand[MAXN]; int sz=0;
  for(int i=1;i<N;i++) cand[sz++]=i;
  // order by degree descending
  for(int i=0;i<sz;i++)for(int j=i+1;j<sz;j++){
    int di=0,dj=0; for(int w=0;w<4;w++){di+=__builtin_popcountll(adj[cand[i]][w]);dj+=__builtin_popcountll(adj[cand[j]][w]);}
    if(dj>di){int t=cand[i];cand[i]=cand[j];cand[j]=t;}
  }
  // initial coloring
  int order[MAXN]; int ocolor[MAXN]; int osz=0;
  int remaining[MAXN]; memcpy(remaining,cand,sz*sizeof(int)); int rsz=sz; int c=0;
  while(rsz>0){c++;int next[MAXN];int nrsz=0;int chosen[MAXN];int ch=0;
    for(int j=0;j<rsz;j++){int u=remaining[j];int conflict=0;for(int t=0;t<ch;t++){int w=chosen[t];if(adj[u][w>>6]>>(w&63)&1ULL){conflict=1;break;}}
      if(!conflict){chosen[ch++]=u;order[osz]=u;ocolor[osz]=c;osz++;}else next[nrsz++]=u;}
    memcpy(remaining,next,nrsz*sizeof(int));rsz=nrsz;}
  best=target-1; curclique[0]=0; nodes=0;
  expand(1,order,ocolor,osz);
  return best;
}
int main(int argc,char**argv){
 if(argc<4){fprintf(stderr,"usage: m K target [limit]\n");return 1;}
 int m=atoi(argv[1]); int K=atoi(argv[2]); int target=atoi(argv[3]);
 long limit=argc>4?atol(argv[4]):-1;
 int vals[100]; int nv=0;
 for(int v=1;v<500&&nv<100;v++){int ok=0;for(int a=-25;a<=25&&!ok;a++)for(int b=-25;b<=25;b++)if(a*a+a*b+b*b==v){ok=1;break;}if(ok)vals[nv++]=v;}
 printf("m=%d K=%d target=%d universe max=%d\n",m,K,target,vals[K-1]); fflush(stdout);
 int idx[30]; for(int i=0;i<m;i++)idx[i]=i;
 long count=0,found=0; long totalnodes=0;
 struct timespec ts; clock_gettime(CLOCK_MONOTONIC,&ts); double t0=ts.tv_sec+ts.tv_nsec/1e9;
 while(1){
   // palette
   char inpal[500]={0}; for(int i=0;i<m;i++)inpal[vals[idx[i]]]=1;
   // pool: origin first
   N=0; px[N]=0;py[N]=0;N++;
   int R=10;
   for(int a=-R;a<=R;a++)for(int b=-R;b<=R;b++){int v=a*a+a*b+b*b; if(v>0&&v<500&&inpal[v]){px[N]=a;py[N]=b;N++;}}
   memset(adj,0,sizeof(adj));
   for(int i=0;i<N;i++)for(int j=0;j<N;j++){if(i==j)continue;int da=px[i]-px[j],db=py[i]-py[j];int v=da*da+da*db+db*db;if(v<500&&inpal[v])adj[i][j>>6]|=1ULL<<(j&63);}
   int bc=max_clique_with_origin(target);
   totalnodes+=nodes;
   count++;
   if(bc>=target){
     found++;
     printf("FOUND palette="); for(int i=0;i<m;i++)printf("%d ",vals[idx[i]]);
     printf("clique=%d points:",bc);
     for(int i=0;i<bc;i++)printf(" (%d,%d)",px[bestclique[i]],py[bestclique[i]]);
     printf("\n"); fflush(stdout);
   }
   if(count%20000==0){clock_gettime(CLOCK_MONOTONIC,&ts);double el=ts.tv_sec+ts.tv_nsec/1e9-t0;printf("checkpoint count=%ld found=%ld nodes=%ld elapsed=%.1f\n",count,found,totalnodes,el);fflush(stdout);}
   if(limit>0&&count>=limit)break;
   // next combination
   int i; for(i=m-1;i>=0;i--){if(idx[i]<K-m+i){idx[i]++;for(int j=i+1;j<m;j++)idx[j]=idx[j-1]+1;break;}}
   if(i<0)break;
 }
 clock_gettime(CLOCK_MONOTONIC,&ts);double el=ts.tv_sec+ts.tv_nsec/1e9-t0;
 printf("DONE m=%d K=%d target=%d palettes=%ld found=%ld nodes=%ld elapsed=%.2f\n",m,K,target,count,found,totalnodes,el);
 return 0;
}
