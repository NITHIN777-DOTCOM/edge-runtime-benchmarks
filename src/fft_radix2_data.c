#include <stdio.h>
#include <time.h>
#include <math.h>
#define MAXN 4096
#define RUNS 500

double data[MAXN], real[MAXN], imag[MAXN], times[RUNS];
int N;

double now_ms(){
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC,&t);
    return t.tv_sec*1000.0 + t.tv_nsec/1e6;
}

void load(){
    FILE *f=fopen("ecg.txt","r");
    N=0;
    while(N<MAXN && fscanf(f,"%lf",&data[N])==1) N++;
    fclose(f);
    for(int i=0;i<N;i++){ real[i]=data[i]; imag[i]=0; }
}

void fft(int n){
    if(n<=1) return;
    int h=n/2;
    for(int i=0;i<h;i++){
        double er=real[2*i], ei=imag[2*i];
        double or=real[2*i+1], oi=imag[2*i+1];
        real[i]=er; imag[i]=ei;
        real[i+h]=or; imag[i+h]=oi;
    }
    fft(h); fft(h);
    for(int k=0;k<h;k++){
        double t=-2*M_PI*k/n;
        double c=cos(t), s=sin(t);
        double tr=c*real[k+h]-s*imag[k+h];
        double ti=s*real[k+h]+c*imag[k+h];
        real[k+h]=real[k]-tr;
        imag[k+h]=imag[k]-ti;
        real[k]+=tr; imag[k]+=ti;
    }
}

int main(){
    double t1=now_ms(); load(); double t2=now_ms();
    for(int i=0;i<RUNS;i++){
        double a=now_ms(); fft(N); double b=now_ms();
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
