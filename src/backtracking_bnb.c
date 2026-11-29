#include "engine.h"
#include <stdio.h>
#include <stdlib.h>
/* Backtracking and Branch-and-Bound demonstrations. */
static int safeq(int q[],int row,int col)
{
    for(int r=0;r<row;r++)if(q[r]==col||abs(q[r]-col)==row-r)return 0;
    return 1;
}
static int nq(int q[],int row,int n)
{
    if(row==n)return 1;
    for(int c=0;c<n;c++)if(safeq(q,row,c))
    {
        q[row]=c;
        if(nq(q,row+1,n))return 1;
    }
    return 0;
}
static int subset_rec(const int a[],int n,int target,int i)
{
    if(target==0)return 1;
    if(i==n||target<0)return 0;
    return subset_rec(a,n,target-a[i],i+1)||subset_rec(a,n,target,i+1);
}
static int bkbest=0;
static void kbtrack(const int v[],const int w[],int n,int i,int cap,int val)
{
    if(i==n)
    {
        if(val>bkbest)bkbest=val;
        return;
    }
    kbtrack(v,w,n,i+1,cap,val);
    if(w[i]<=cap)kbtrack(v,w,n,i+1,cap-w[i],val+v[i]);
}
typedef struct
{
    int level,weight,value,bound;
}
BNode;
static int node_bound(BNode x,const int v[],const int w[],int n,int cap)
{
    if(x.weight>=cap)return x.value;
    int b=x.value,tw=x.weight,i=x.level;
    while(i<n&&tw+w[i]<=cap)
    {
        tw+=w[i];
        b+=v[i];
        i++;
    }
    if(i<n)b+=(cap-tw)*v[i]/w[i];
    return b;
}
static int bnb_knapsack(int mode)
{
    const int v[]=
    {
        25,40,30,50
    }
    ,w[]=
    {
        2,4,3,5
    }
    ;
    const int n=4,cap=7;
    BNode pool[128];
    int count=0,best=0;
    pool[count++]=(BNode)
    {
        0,0,0,0
    }
    ;
    pool[0].bound=node_bound(pool[0],v,w,n,cap);
    while(count)
    {
        int idx=0;
        if(mode==1)idx=count-1;
        else if(mode==2)
        {
            for(int i=1;i<count;i++)if(pool[i].bound>pool[idx].bound)idx=i;
        }
        BNode x=pool[idx];
        pool[idx]=pool[--count];
        if(x.bound<=best||x.level>=n)continue;
        int i=x.level;
        BNode take=
        {
            i+1,x.weight+w[i],x.value+v[i],0
        }
        ;
        if(take.weight<=cap&&take.value>best)best=take.value;
        take.bound=node_bound(take,v,w,n,cap);
        if(take.bound>best)pool[count++]=take;
        BNode skip=
        {
            i+1,x.weight,x.value,0
        }
        ;
        skip.bound=node_bound(skip,v,w,n,cap);
        if(skip.bound>best)pool[count++]=skip;
    }
    return best;
}
static void bnb_demo(void)
{
    printf("FIFO Branch & Bound : best response value = %d\n",bnb_knapsack(0));
    printf("LIFO Branch & Bound : best response value = %d\n",bnb_knapsack(1));
    printf("Least-Cost B&B      : best response value = %d\n",bnb_knapsack(2));
    printf("All three execute branch-and-bound on the same 0/1 response decision using different live-node policies.\n");
}
static void backtrack_demo(void)
{
    int q[4],a[]=
    {
        3,5,7,9
    }
    ,v[]=
    {
        25,40,30,50
    }
    ,w[]=
    {
        2,4,3,5
    }
    ;
    bkbest=0;
    kbtrack(v,w,4,0,7,0);
    printf("\n=== BACKTRACKING / BRANCH & BOUND ===\nN-Queens (4x4) solution exists: %s\n",nq(q,0,4)?"YES":"NO");
    printf("Sum of Subsets target 12 exists: %s\n",subset_rec(a,4,12,0)?"YES":"NO");
    printf("0/1 Knapsack by Backtracking best value = %d\n",bkbest);
    bnb_demo();
}

void cyber_response_exact_analysis(void)
{
    backtrack_demo();
}
