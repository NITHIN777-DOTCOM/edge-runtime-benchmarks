#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define N 3600        // ECG samples (~10 sec @ 360 Hz)
#define MA_WIN 30     // Moving average window

/* Fixed-size buffers (edge-friendly) */
static double ecg[N];
static double diff[N];
static double squared[N];
static double ma[N];

/* Monotonic timer (portable across Native, Docker, WASI) */
static inline double now_ms() {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (double)t.tv_sec * 1000.0 + (double)t.tv_nsec / 1e6;
}

/* Synthetic ECG signal generation */
void generate_ecg() {
    for (int i = 0; i < N; i++) {
        ecg[i] =
            sin(2.0 * M_PI * 1.0 * i / 360.0) +     // heart rhythm
            0.05 * sin(2.0 * M_PI * 50.0 * i / 360.0); // noise
    }
}

/* Pan–Tompkins core kernel */
void pan_tompkins_kernel() {
    /* Derivative */
    for (int i = 1; i < N; i++) {
        diff[i] = ecg[i] - ecg[i - 1];
    }

    /* Squaring */
    for (int i = 0; i < N; i++) {
        squared[i] = diff[i] * diff[i];
    }

    /* Moving average */
    for (int i = 0; i < N; i++) {
        double sum = 0.0;
        int count = 0;
        for (int j = i; j > i - MA_WIN && j >= 0; j--) {
            sum += squared[j];
            count++;
        }
        ma[i] = sum / count;
    }
}

int main() {
    double t_init_start, t_init_end;
    double t_kernel_start, t_kernel_end;

    /* Initialization phase */
    t_init_start = now_ms();
    generate_ecg();
    t_init_end = now_ms();

    /* Kernel execution phase */
    t_kernel_start = now_ms();
    pan_tompkins_kernel();
    t_kernel_end = now_ms();

    /* Output timings (CSV-friendly) */
    printf("INIT_TIME_MS=%.3f\n", t_init_end - t_init_start);
    printf("KERNEL_TIME_MS=%.3f\n", t_kernel_end - t_kernel_start);

    return 0;
}

