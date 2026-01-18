#include <stdio.h>
#include <math.h>
#include <time.h>

#define RUNS 1000

/* Kalman filter parameters (1D) */
static double x = 0.0;   // state estimate
static double p = 1.0;   // estimate covariance
static const double q = 0.01;  // process noise
static const double r = 0.1;   // measurement noise

static double kernel_times[RUNS];

static inline double now_ms() {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (double)t.tv_sec * 1000.0 + (double)t.tv_nsec / 1e6;
}

/* Simulated sensor measurement */
double get_measurement(int i) {
    return sin(0.1 * i) + 0.05 * sin(2.0 * i);
}

/* Kalman filter update (kernel) */
void kalman_update(double z) {
    /* Prediction */
    p = p + q;

    /* Kalman gain */
    double k = p / (p + r);

    /* Update */
    x = x + k * (z - x);
    p = (1.0 - k) * p;
}

int main() {
    double t_init_start, t_init_end;
    double t1, t2;

    /* INIT phase */
    t_init_start = now_ms();
    x = 0.0;
    p = 1.0;
    t_init_end = now_ms();

    /* KERNEL phase (multi-run for jitter & WCET) */
    for (int i = 0; i < RUNS; i++) {
        double z = get_measurement(i);

        t1 = now_ms();
        kalman_update(z);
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
