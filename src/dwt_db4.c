#include <stdio.h>
#include <math.h>
#include <time.h>

#define N 4096          // signal length
#define LEVELS 4        // decomposition levels
#define RUNS 500        // multi-run for jitter/WCET

static double signal[N];
static double temp[N];
static double kernel_times[RUNS];

/* Daubechies-4 coefficients */
static const double h[4] = {
    0.4829629131,  0.8365163037,
    0.2241438680, -0.1294095226
};
static const double g[4] = {
   -0.1294095226, -0.2241438680,
    0.8365163037, -0.4829629131
};

static inline double now_ms() {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (double)t.tv_sec * 1000.0 + (double)t.tv_nsec / 1e6;
}

/* INIT: generate input signal */
void init_signal() {
    for (int i = 0; i < N; i++) {
        signal[i] = sin(2.0 * M_PI * i / N) + 0.2 * sin(10.0 * i);
    }
}

/* One level of DWT */
void dwt_level(double *in, double *out, int len) {
    int half = len / 2;
    for (int i = 0; i < half; i++) {
        double a = 0.0, d = 0.0;
        for (int k = 0; k < 4; k++) {
            int idx = (2*i + k) % len;
            a += h[k] * in[idx];
            d += g[k] * in[idx];
        }
        out[i] = a;            // approximation
        out[i + half] = d;     // detail
    }
}

/* DWT kernel: multi-level decomposition */
void dwt_db4_kernel() {
    int len = N;
    for (int l = 0; l < LEVELS; l++) {
        dwt_level(signal, temp, len);
        for (int i = 0; i < len; i++)
            signal[i] = temp[i];
        len /= 2;
    }
}

int main() {
    double t_init_start, t_init_end;
    double t1, t2;

    /* INIT */
    t_init_start = now_ms();
    init_signal();
    t_init_end = now_ms();

    /* KERNEL (multi-run) */
    for (int i = 0; i < RUNS; i++) {
        t1 = now_ms();
        dwt_db4_kernel();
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
