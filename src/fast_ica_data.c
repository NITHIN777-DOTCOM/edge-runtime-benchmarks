#include <stdio.h>
#include <time.h>
#include <math.h>
#define MAXN 4096
#define RUNS 200

double data[MAXN], w[MAXN], times[RUNS];
int N;

double now_ms(){ struct timespec t; clock_gettime(CLOCK_MONOTONIC,&t);
    return t.tv_sec*1000.0 + t.tv_nsec/1e6; }

void load(){
    FILE *f=fopen("input.txt","r"); N=0;
    while(N<MAXN && fscanf(f,"%lf",&data[N])==1) N++;
    fclose(f);
    for(int i=0;i<N;i++) w[i]=0.1;
}

void fastica(){
    double s=0;
    for(int i=0;i<N;i++) s+=w[i]*data[i];
    for(int i=0;i<N;i++) w[i]=tanh(s*data[i]);
}

int main(){
    double t1=now_ms(); load(); double t2=now_ms();
    for(int i=0;i<RUNS;i++){
        double a=now_ms(); fastica(); double b=now_ms();
        times[i]=b-a;
    }
    double mean=0,max=0,var=0;
    for(int i=0;i<RUNS;i++){ mean+=times[i]; if(times[i]>max)max=times[i]; }
    mean/=RUNS;
    for(int i=0;i<RUNS;i++){ double d=times[i]-mean; var+=d*d; }
    printf("INIT_TIME_MS=%.3f\n",t2-t1);
    printf("EXEC_MEAN_MS=%.6f\n",mean);
    printf("EXEC_WCET_MS=%.6f\n",max);
    printf("EXEC_JITTER_MS=%.6f\n",sqrt(var/RUNS));
}
