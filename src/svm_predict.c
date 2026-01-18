#include <stdio.h>
#include <math.h>
#include <time.h>

#define FEATURES 64
#define SAMPLES  1024
#define RUNS     1000

static double weights[FEATURES];
static double bias = -0.3;
static double samples[SAMPLES][FEATURES];
static int predictions[SAMPLES];
static double kernel_times[RUNS];

static inline double now_ms() {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (double)t.tv_sec * 1000.0 + (double)t.tv_nsec / 1e6;
}

/* INIT: prepare model + feature vectors */
void init_data() {
    for (int i = 0; i < FEATURES; i++) {
        weights[i] = sin(0.1 * i);
    }

    for (int s = 0; s < SAMPLES; s++) {
        for (int f = 0; f < FEATURES; f++) {
            samples[s][f] = cos(0.05 * (s + f));
        }
    }
}

/* SVM prediction kernel */
void svm_predict_kernel() {
    for (int s = 0; s < SAMPLES; s++) {
        double sum = bias;
        for (int f = 0; f < FEATURES; f++) {
            sum += weights[f] * samples[s][f];
        }
        predictions[s] = (sum >= 0.0) ? 1 : -1;
    }
}

int main() {
    double t_init_start, t_init_end;
    double t1, t2;

    /* INIT phase */
    t_init_start = now_ms();
    init_data();
    t_init_end = now_ms();

    /* KERNEL phase (multi-run for WCET & jitter) */
    for (int i = 0; i < RUNS; i++) {
        t1 = now_ms();
        svm_predict_kernel();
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
