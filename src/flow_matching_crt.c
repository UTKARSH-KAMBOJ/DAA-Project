#include "engine.h"
#include <stdio.h>
/* Flow, matching, number theory. */
static int bpm(int u,int seen[],int match[],int g[4][4])
{
    for(int v=0;v<4;v++)if(g[u][v]&&!seen[v])
    {
        seen[v]=1;
        if(match[v]<0||bpm(match[v],seen,match,g))
        {
            match[v]=u;
            return 1;
        }
    }
    return 0;
}
static int bipartite(void)
{
    int g[4][4]=
    {
        {
            1,1,0,0
        }
        ,
        {
            0,1,1,0
        }
        ,
        {
            0,0,1,1
        }
        ,
        {
            1,0,0,1
        }
    }
    ,m[4]=
    {
        -1,-1,-1,-1
    }
    ,ans=0;
    for(int u=0;u<4;u++)
    {
        int s[4]=
        {
            0
        }
        ;
        ans+=bpm(u,s,m,g);
    }
    return ans;
}
static int egcd(int a,int b,int*x,int*y)
{
    if(!b)
    {
        *x=1;
        *y=0;
        return a;
    }
    int x1,y1,g=egcd(b,a%b,&x1,&y1);
    *x=y1;
    *y=x1-(a/b)*y1;
    return g;
}
static int inv(int a,int m)
{
    int x,y;
    egcd(a,m,&x,&y);
    return (x%m+m)%m;
}
static int crt(void)
{
    int mod[]=
    {
        3,5,7
    }
    ,rem[]=
    {
        2,3,2
    }
    ,M=105,x=0;
    for(int i=0;i<3;i++)
    {
        int Mi=M/mod[i];
        x+=rem[i]*Mi*inv(Mi,mod[i]);
    }
    return x%M;
}
static void flow_number_demo(void)
{
    printf("\n=== FLOW, MATCHING & NUMBER THEORY ===\nFord-Fulkerson containment max flow = %d\n",ford_fulkerson_demo());
    printf("Maximum Bipartite Matching: %d analyst-to-alert assignments\n",bipartite());
    printf("Chinese Remainder Theorem: x=2(mod3),3(mod5),2(mod7) => x=%d\n",crt());
}

void cyber_flow_assignment_crt(void)
{
    flow_number_demo();
}
