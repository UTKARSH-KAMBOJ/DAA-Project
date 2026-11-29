#include "engine.h"
#include <stdio.h>
#include <string.h>
#include <limits.h>
#define INF 1000000000

typedef struct {
    int u;
    int v;
    int w;
} Edge;

static int max2(int a, int b)
{
    return a > b ? a : b;
}
/* Dynamic programming. */
static int matrix_chain(const int p[],int n)
{
    int dp[8][8]=
    {
        0
    }
    ;
    for(int L=2;L<n;L++)for(int i=1;i<n-L+1;i++)
    {
        int j=i+L-1;
        dp[i][j]=INF;
        for(int k=i;k<j;k++)
        {
            int q=dp[i][k]+dp[k+1][j]+p[i-1]*p[k]*p[j];
            if(q<dp[i][j])dp[i][j]=q;
        }
    }
    return dp[1][n-1];
}
static int lcs(const char*a,const char*b)
{
    int n=(int)strlen(a),m=(int)strlen(b),d[64][64]=
    {
        0
    }
    ;
    for(int i=1;i<=n;i++)for(int j=1;j<=m;j++)d[i][j]=a[i-1]==b[j-1]?d[i-1][j-1]+1:max2(d[i-1][j],d[i][j-1]);
    return d[n][m];
}
static int obst(void)
{
    int f[]=
    {
        0,4,2,6,3
    }
    ;
    int d[5][5]=
    {
        0
    }
    ,sum[5]=
    {
        0
    }
    ;
    for(int i=1;i<=4;i++)sum[i]=sum[i-1]+f[i];
    for(int len=1;len<=4;len++)for(int i=1;i+len-1<=4;i++)
    {
        int j=i+len-1;
        d[i][j]=INF;
        for(int r=i;r<=j;r++)
        {
            int c=(r>i?d[i][r-1]:0)+(r<j?d[r+1][j]:0)+sum[j]-sum[i-1];
            if(c<d[i][j])d[i][j]=c;
        }
    }
    return d[1][4];
}
static void bellman(void)
{
    Edge e[]=
    {
        {
            0,1,4
        }
        ,
        {
            0,2,5
        }
        ,
        {
            1,2,-2
        }
        ,
        {
            1,3,6
        }
        ,
        {
            2,3,3
        }
    }
    ;
    int d[4]=
    {
        0,INF,INF,INF
    }
    ;
    for(int k=0;k<3;k++)for(int i=0;i<5;i++)if(d[e[i].u]<INF&&d[e[i].u]+e[i].w<d[e[i].v])d[e[i].v]=d[e[i].u]+e[i].w;
    printf("Bellman-Ford distances from gateway: 0 %d %d %d\n",d[1],d[2],d[3]);
}
static void floyd(void)
{
    int d[4][4]=
    {
        {
            0,3,INF,7
        }
        ,
        {
            8,0,2,INF
        }
        ,
        {
            5,INF,0,1
        }
        ,
        {
            2,INF,INF,0
        }
    }
    ;
    for(int k=0;k<4;k++)for(int i=0;i<4;i++)for(int j=0;j<4;j++)if(d[i][k]<INF&&d[k][j]<INF&&d[i][k]+d[k][j]<d[i][j])d[i][j]=d[i][k]+d[k][j];
    printf("Floyd-Warshall all-host shortest cost 0->3 = %d, 3->2 = %d\n",d[0][3],d[3][2]);
}
static int tsp_rec(int g[4][4],int pos,int mask,int memo[4][16])
{
    if(mask==15)return g[pos][0];
    if(memo[pos][mask]>=0)return memo[pos][mask];
    int best=INF;
    for(int v=0;v<4;v++)if(!(mask&(1<<v)))
    {
        int q=g[pos][v]+tsp_rec(g,v,mask|(1<<v),memo);
        if(q<best)best=q;
    }
    return memo[pos][mask]=best;
}
static void dp_demo(void)
{
    int val[]=
    {
        25,40,30,50
    }
    ,wt[]=
    {
        2,4,3,5
    }
    ,p[]=
    {
        10,20,30,40,30
    }
    ;
    int g[4][4]=
    {
        {
            0,10,15,20
        }
        ,
        {
            10,0,35,25
        }
        ,
        {
            15,35,0,30
        }
        ,
        {
            20,25,30,0
        }
    }
    ,memo[4][16];
    memset(memo,-1,sizeof memo);
    printf("\n=== DYNAMIC PROGRAMMING MODULES ===\n0/1 Knapsack response value = %d\n",knapsack01(val,wt,4,7));
    printf("Matrix-Chain minimum multiplications = %d\n",matrix_chain(p,5));
    printf("LCS attack-sequence similarity length = %d\n",lcs("LOGIN-PORT-MALWARE","LOGIN-FILE-MALWARE"));
    printf("Optimal BST weighted search cost = %d\n",obst());
    bellman();
    floyd();
    printf("Bounded TSP minimum investigation tour = %d\n",tsp_rec(g,0,1,memo));
}

void cyber_dynamic_graph_analysis(void)
{
    dp_demo();
}
