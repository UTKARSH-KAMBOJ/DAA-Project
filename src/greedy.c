#include "engine.h"
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#define INF 1000000000
/* Greedy algorithms. */
typedef struct
{
    int s,e;
}
Interval;
static void activity_demo(void)
{
    Interval a[]=
    {
        {
            1,3
        }
        ,
        {
            2,5
        }
        ,
        {
            4,7
        }
        ,
        {
            6,9
        }
        ,
        {
            8,10
        }
    }
    ;
    int last=-1,c=0;
    printf("Selected non-overlapping incident-response windows: ");
    for(int i=0;i<5;i++)if(a[i].s>=last)
    {
        printf("[%d,%d] ",a[i].s,a[i].e);
        last=a[i].e;
        c++;
    }
    printf("=> %d selected\n",c);
}
static void interval_partition_demo(void)
{
    Interval a[]=
    {
        {
            1,4
        }
        ,
        {
            2,5
        }
        ,
        {
            3,6
        }
        ,
        {
            5,7
        }
        ,
        {
            6,8
        }
    }
    ;
    int end[5]=
    {
        0
    }
    ,rooms=0;
    for(int i=0;i<5;i++)
    {
        int r;
        for(r=0;r<rooms;r++)if(end[r]<=a[i].s)break;
        if(r==rooms)rooms++;
        end[r]=a[i].e;
    }
    printf("Interval Partitioning: minimum parallel analyst channels = %d\n",rooms);
}
typedef struct
{
    char ch;
    int f,l,r;
}
HNode;
static void huffman_demo(void)
{
    int f[]=
    {
        5,9,12,13,16,45
    }
    ,n=6,total=0;
    int used[16]=
    {
        0
    }
    ,freq[16];
    for(int i=0;i<n;i++)freq[i]=f[i];
    int count=n;
    while(count<11)
    {
        int a=-1,b=-1;
        for(int i=0;i<count;i++)if(!used[i]&&(a<0||freq[i]<freq[a]))a=i;
        used[a]=1;
        for(int i=0;i<count;i++)if(!used[i]&&(b<0||freq[i]<freq[b]))b=i;
        used[b]=1;
        freq[count]=freq[a]+freq[b];
        total+=freq[count];
        count++;
    }
    printf("Huffman Coding: weighted merge/compression cost = %d (lower-frequency log symbols get longer codes).\n",total);
}
typedef struct
{
    int u,v,w;
}
Edge;
static int fp(int p[],int x)
{
    return p[x]==x?x:(p[x]=fp(p,p[x]));
}
static int kruskal_demo(void)
{
    Edge e[]=
    {
        {
            0,1,4
        }
        ,
        {
            0,2,2
        }
        ,
        {
            1,2,1
        }
        ,
        {
            1,3,5
        }
        ,
        {
            2,3,8
        }
        ,
        {
            3,4,2
        }
        ,
        {
            2,4,9
        }
    }
    ;
    int p[5]=
    {
        0,1,2,3,4
    }
    ,cost=0,taken=0;
    for(int i=0;i<7;i++)for(int j=i+1;j<7;j++)if(e[j].w<e[i].w)
    {
        Edge t=e[i];
        e[i]=e[j];
        e[j]=t;
    }
    for(int i=0;i<7&&taken<4;i++)
    {
        int a=fp(p,e[i].u),b=fp(p,e[i].v);
        if(a!=b)
        {
            p[a]=b;
            cost+=e[i].w;
            taken++;
        }
    }
    return cost;
}
static void greedy_demo(void)
{
    printf("\n=== GREEDY MODULES ===\n");
    activity_demo();
    interval_partition_demo();
    huffman_demo();
    int par[5];
    printf("Dijkstra shortest attack path cost = %d\n",dijkstra_demo(par));
    printf("Prim monitoring MST cost          = %d\n",prim_demo());
    printf("Kruskal monitoring MST cost       = %d\n",kruskal_demo());
    printf("These demonstrate scheduling, compression, routing and minimum-cost infrastructure.\n");
}

void cyber_greedy_operations(void)
{
    greedy_demo();
}
