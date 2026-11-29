#include "engine.h"
#include <stdio.h>
#include <time.h>
int main(int argc,char**argv){static LogEntry l[MAX_LOGS];static Alert a[MAX_ALERTS];if(argc!=3)return 2;clock_t s=clock();int n=load_logs(argv[2],l,MAX_LOGS);int c=n>0?detect_threats(l,n,a,MAX_ALERTS):0;clock_t e=clock();int cr=0,hi=0,me=0;for(int i=0;i<c;i++){if(a[i].score>=75)cr++;else if(a[i].score>=50)hi++;else me++;}printf("%-16s records=%-5d alerts=%-4d critical=%-4d high=%-4d medium=%-4d detection_ms=%.3f\n",argv[1],n,c,cr,hi,me,1000.0*(double)(e-s)/CLOCKS_PER_SEC);return n>0?0:1;}
