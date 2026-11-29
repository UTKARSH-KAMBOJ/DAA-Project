#include "engine.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define INF 1000000000
static int max2(int a,int b)
{
    return a>b?a:b;
}
/* Divide and Conquer: O(n log n) demonstration. */
static int cross_sum(const int a[],int l,int m,int r)
{
    int s=0,bl=INT_MIN,br=INT_MIN;
    for(int i=m;i>=l;i--)
    {
        s+=a[i];
        if(s>bl)bl=s;
    }
    s=0;
    for(int i=m+1;i<=r;i++)
    {
        s+=a[i];
        if(s>br)br=s;
    }
    return bl+br;
}
static int max_subarray_dc(const int a[],int l,int r)
{
    if(l==r)return a[l];
    int m=(l+r)/2;
    return max2(max2(max_subarray_dc(a,l,m),max_subarray_dc(a,m+1,r)),cross_sum(a,l,m,r));
}
static long long fast_power(long long a,unsigned int n)
{
    if(n==0)return 1;
    long long h=fast_power(a,n/2);
    return n%2?h*h*a:h*h;
}
static int celebrity(int k[4][4])
{
    int c=0;
    for(int i=1;i<4;i++)if(k[c][i])c=i;
    for(int i=0;i<4;i++)if(i!=c&&(k[c][i]||!k[i][c]))return -1;
    return c;
}
static void matmul2(int A[2][2],int B[2][2],int C[2][2])
{
    for(int i=0;i<2;i++)for(int j=0;j<2;j++)
    {
        C[i][j]=0;
        for(int k=0;k<2;k++)C[i][j]+=A[i][k]*B[k][j];
    }
}
static void strassen2(int A[2][2],int B[2][2],int C[2][2])
{
    int p1=(A[0][0]+A[1][1])*(B[0][0]+B[1][1]),p2=(A[1][0]+A[1][1])*B[0][0],p3=A[0][0]*(B[0][1]-B[1][1]),p4=A[1][1]*(B[1][0]-B[0][0]),p5=(A[0][0]+A[0][1])*B[1][1],p6=(A[1][0]-A[0][0])*(B[0][0]+B[0][1]),p7=(A[0][1]-A[1][1])*(B[1][0]+B[1][1]);
    C[0][0]=p1+p4-p5+p7;
    C[0][1]=p3+p5;
    C[1][0]=p2+p4;
    C[1][1]=p1-p2+p3+p6;
}
static void divide_conquer_demo(void)
{
    int risk[]=
    {
        -2,5,-1,6,-3,2
    }
    ;
    int K[4][4]=
    {
        {
            0,1,1,1
        }
        ,
        {
            0,0,0,0
        }
        ,
        {
            0,1,0,1
        }
        ,
        {
            0,1,0,0
        }
    }
    ;
    int A[2][2]=
    {
        {
            1,2
        }
        ,
        {
            3,4
        }
    }
    ,B[2][2]=
    {
        {
            5,6
        }
        ,
        {
            7,8
        }
    }
    ,C[2][2],S[2][2];
    printf("\n=== DIVIDE & CONQUER MODULES ===\nMaximum Subarray: peak suspicious-window score = %d\n",max_subarray_dc(risk,0,5));
    printf("Fast Exponentiation: 3^10 = %lld\n",fast_power(3,10));
    printf("Celebrity Identification: central trusted host/user index = %d\n",celebrity(K));
    matmul2(A,B,C);
    strassen2(A,B,S);
    printf("Classical Matrix Multiply result: [[%d,%d],[%d,%d]]\n",C[0][0],C[0][1],C[1][0],C[1][1]);
    printf("Strassen Matrix Multiply result : [[%d,%d],[%d,%d]]\n",S[0][0],S[0][1],S[1][0],S[1][1]);
    printf("Complexity notes: max-subarray O(n log n), fast-power O(log n), classical O(n^3), Strassen ~O(n^2.807).\n");
}

void cyber_divide_conquer_analysis(void)
{
    divide_conquer_demo();
}
