#include <stdio.h>
#include <math.h>
#include <time.h>

#define SAMPLES   1024
#define CHANNELS  8
#define RUNS      200
#define ITERS     50

static double X[SAMPLES][CHANNELS];
static double w[CHANNELS];
static double w_new[CHANNELS];
static double kernel_times[RUNS];

static inline double now_ms() {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (double)t.tv_sec * 1000.0 + (double)t.tv_nsec / 1e6;
}

/* INIT: synthetic EEG data */
void init_data() {
    for (int i = 0; i < SAMPLES; i++) {
        for (int c = 0; c < CHANNELS; c++) {
            X[i][c] = sin(0.01 * i * (c + 1)) + 0.05 * cos(0.03 * i);
        }
    }

    for (int c = 0; c < CHANNELS; c++)
        w[c] = 1.0 / sqrt(CHANNELS);
}

/* FastICA kernel (1 component, fixed iterations) */
void fast_ica_kernel() {
    for (int iter = 0; iter < ITERS; iter++) {

        /* Compute new weight vector */
        for (int c = 0; c < CHANNELS; c++)
            w_new[c] = 0.0;

        for (int i = 0; i < SAMPLES; i++) {
            double dot = 0.0;
            for (int c = 0; c < CHANNELS; c++)
                dot += w[c] * X[i][c];

            double g = tanh(dot);
            double g_prime = 1.0 - g * g;

            for (int c = 0; c < CHANNELS; c++)
                w_new[c] += X[i][c] * g;
        }

        /* Normalize */
        double norm = 0.0;
        for (int c = 0; c < CHANNELS; c++) {
            w_new[c] /= SAMPLES;
            norm += w_new[c] * w_new[c];
        }

        norm = sqrt(norm);
        for (int c = 0; c < CHANNELS; c++)
            w[c] = w_new[c] / norm;
    }
}

int main() {
    double t_init_start, t_init_end;
    double t1, t2;

    /* INIT phase */
    t_init_start = now_ms();
    init_data();
    t_init_end = now_ms();

    /* KERNEL phase (multi-run) */
    for (int i = 0; i < RUNS; i++) {
        t1 = now_ms();
        fast_ica_kernel();
        t2 = now_ms();
        kernel_times[i] = t2 - t1;
    }

    /* Stats */
    double sum = 0.0, max = 0.0;
    for (int i = 0; i < RUNS; i++) {
        sum += kernel_times[i];
        if (kernel_times[i] > max)
            max = kernel_times[i];
    }
    double mean = sum / RUNS;

    double var = 0.0;
    for (int i = 0; i < RUNS; i++) {
        double d = kernel_times[i] - mean;
        var += d * d;
    }
    double jitter = sqrt(var / RUNS);

    /* Output */
    printf("INIT_TIME_MS=%.3f\n", t_init_end - t_init_start);
    printf("EXEC_MEAN_MS=%.6f\n", mean);
    printf("EXEC_WCET_MS=%.6f\n", max);
    printf("EXEC_JITTER_MS=%.6f\n", jitter);

    return 0;
}
