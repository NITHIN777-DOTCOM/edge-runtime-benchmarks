#include <stdio.h>
#include <math.h>
#include <time.h>

#define SIGNAL_LEN 4096
#define FILTER_LEN 64
#define RUNS 1000

static double signal[SIGNAL_LEN];
static double filter[FILTER_LEN];
static double output[SIGNAL_LEN];
static double kernel_times[RUNS];

static inline double now_ms() {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (double)t.tv_sec * 1000.0 + (double)t.tv_nsec / 1e6;
}

/* Data preparation */
void init_data() {
    for (int i = 0; i < SIGNAL_LEN; i++) {
        signal[i] = sin(2.0 * M_PI * i / SIGNAL_LEN);
    }
    for (int i = 0; i < FILTER_LEN; i++) {
        filter[i] = 1.0 / FILTER_LEN;  // simple averaging FIR
    }
}

/* 1-D convolution kernel */
void conv_1d_kernel() {
    for (int i = 0; i < SIGNAL_LEN; i++) {
        double acc = 0.0;
        for (int j = 0; j < FILTER_LEN; j++) {
            int idx = i - j;
            if (idx >= 0)
                acc += signal[idx] * filter[j];
        }
        output[i] = acc;
    }
}

int main() {
    double t_init_start, t_init_end;
    double t1, t2;

    /* INIT phase */
    t_init_start = now_ms();
    init_data();
    t_init_end = now_ms();

    /* KERNEL phase (multi-run for jitter & WCET) */
    for (int i = 0; i < RUNS; i++) {
        t1 = now_ms();
        conv_1d_kernel();
        t2 = now_ms();
        kernel_times[i] = t2 - t1;
    }

    /* Statistics */
    double sum = 0.0, max = 0.0;
    for (int i = 0; i < RUNS; i++) {
        sum += kernel_times[i];
        if (kernel_times[i] > max)
            max = kernel_times[i];
    }

    double mean = sum / RUNS;

    double variance = 0.0;
    for (int i = 0; i < RUNS; i++) {
        double d = kernel_times[i] - mean;
        variance += d * d;
    }

    double jitter = sqrt(variance / RUNS);

    /* Output */
    printf("INIT_TIME_MS=%.3f\n", t_init_end - t_init_start);
    printf("EXEC_MEAN_MS=%.6f\n", mean);
    printf("EXEC_WCET_MS=%.6f\n", max);
    printf("EXEC_JITTER_MS=%.6f\n", jitter);

    return 0;
}
