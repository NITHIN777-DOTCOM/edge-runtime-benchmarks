
#include <stdio.h>
#include <time.h>
#include <math.h>

#define N 4096
#define RUNS 1000

double ecg[N];
double diff[N];
double sq[N];
double mw[N];
double kernel_times[RUNS];

double now_ms() {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec * 1000.0 + t.tv_nsec / 1e6;
}

void load_ecg() {
    FILE *fp = fopen("ecg.txt", "r");
    if (!fp) {
        printf("Dataset file ecg.txt not found\n");
        return;
    }
    for (int i = 0; i < N; i++)
        fscanf(fp, "%lf", &ecg[i]);
    fclose(fp);
}

/* Pan–Tompkins kernel */
void pan_kernel() {
    for (int i = 1; i < N; i++)
        diff[i] = ecg[i] - ecg[i-1];

    for (int i = 0; i < N; i++)
        sq[i] = diff[i] * diff[i];

    for (int i = 2; i < N-2; i++)
        mw[i] = (sq[i] + sq[i-1] + sq[i-2] + sq[i+1] + sq[i+2]) / 5.0;
}

int main() {
    double t_init1 = now_ms();
    load_ecg();
    double t_init2 = now_ms();

    for (int i = 0; i < RUNS; i++) {
        double t1 = now_ms();
        pan_kernel();
        double t2 = now_ms();
        kernel_times[i] = t2 - t1;
    }

    double sum = 0, max = 0;
    for (int i = 0; i < RUNS; i++) {
        sum += kernel_times[i];
        if (kernel_times[i] > max)
            max = kernel_times[i];
    }
    double mean = sum / RUNS;

    double var = 0;
    for (int i = 0; i < RUNS; i++) {
        double d = kernel_times[i] - mean;
        var += d * d;
    }
    double jitter = sqrt(var / RUNS);

    printf("INIT_TIME_MS=%.3f\n", t_init2 - t_init1);
    printf("EXEC_MEAN_MS=%.6f\n", mean);
    printf("EXEC_WCET_MS=%.6f\n", max);
    printf("EXEC_JITTER_MS=%.6f\n", jitter);

    return 0;
}
