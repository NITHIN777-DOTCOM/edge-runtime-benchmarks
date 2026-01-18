#include <stdio.h>
#include <math.h>
#include <time.h>

#define N 1024          // Must be power of 2
#define RUNS 500        // FFT is heavier, fewer runs is enough

static double real[N];
static double imag[N];
static double kernel_times[RUNS];

static inline double now_ms() {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (double)t.tv_sec * 1000.0 + (double)t.tv_nsec / 1e6;
}

/* Bit-reversal permutation */
static void bit_reverse() {
    unsigned int j = 0;
    for (unsigned int i = 1; i < N; i++) {
        unsigned int bit = N >> 1;
        while (j & bit) {
            j ^= bit;
            bit >>= 1;
        }
        j |= bit;

        if (i < j) {
            double tr = real[i];
            double ti = imag[i];
            real[i] = real[j];
            imag[i] = imag[j];
            real[j] = tr;
            imag[j] = ti;
        }
    }
}

/* Radix-2 FFT kernel */
void fft_radix2_kernel() {
    bit_reverse();

    for (unsigned int len = 2; len <= N; len <<= 1) {
        double ang = -2.0 * M_PI / len;
        double wlen_r = cos(ang);
        double wlen_i = sin(ang);

        for (unsigned int i = 0; i < N; i += len) {
            double wr = 1.0;
            double wi = 0.0;

            for (unsigned int j = 0; j < len / 2; j++) {
                unsigned int u = i + j;
                unsigned int v = i + j + len / 2;

                double tr = wr * real[v] - wi * imag[v];
                double ti = wr * imag[v] + wi * real[v];

                real[v] = real[u] - tr;
                imag[v] = imag[u] - ti;
                real[u] += tr;
                imag[u] += ti;

                double next_wr = wr * wlen_r - wi * wlen_i;
                wi = wr * wlen_i + wi * wlen_r;
                wr = next_wr;
            }
        }
    }
}

void init_signal() {
    for (int i = 0; i < N; i++) {
        real[i] = sin(2.0 * M_PI * i / N);
        imag[i] = 0.0;
    }
}

int main() {
    double t_init_start, t_init_end;
    double t1, t2;

    /* INIT phase */
    t_init_start = now_ms();
    init_signal();
    t_init_end = now_ms();

    /* KERNEL phase (multi-run) */
    for (int i = 0; i < RUNS; i++) {
        t1 = now_ms();
        fft_radix2_kernel();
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
