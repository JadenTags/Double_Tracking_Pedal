#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>
#include <complex.h>
#include <time.h>
#include "miniaudio.h"
#include "fourier_transform.h"
#include "graph.h"

int smallest_prime_factor(int samples) {
    if (samples % 2 == 0)
        return 2;

    for (int i = 3; i * i <= samples; i += 2)
        if (samples % i == 0)
            return i;

    return samples;
}

double* gen_freqs(int sample_rate, int samples) {
    double* frequencies = malloc(sizeof(double) * samples);

    for (int k = 0; k < samples; k++) {
        frequencies[k] = (double) k * sample_rate / samples;
    }

    return frequencies;
}

double complex* gen_w(int samples) {
    double complex* w = malloc(sizeof(double complex) * (samples));

    for (int i = 0; i < samples; i++) {
        w[i] = cexp(-2 * I * M_PI * i / samples);
    } 

    return w;
}

void arr(const double complex* in, double complex* out, int N, int s, double complex* w, double complex *restrict scratch) {
    if (N == 1) {
        out[0] = in[0];
        return;
    } if (N == 2) {
        out[0] = in[0] + in[s];
        out[1] = in[0] - in[s];
        return;
    } if (N == 3) {
        const double S = 0.86602540378443864676;
        double complex a = in[0], b = in[s], c = in[2 * s];
        double complex t1  = b + c;
        double complex t2  = a - 0.5 * t1;
        double complex d   = b - c;
        double complex rot = S * (cimag(d) - I * creal(d));

        out[0] = a + t1;
        out[1] = t2 + rot;
        out[2] = t2 - rot;
        return;
    } if (N == 5) {
        const double C1 =  0.30901699437494742;
        const double C2 = -0.80901699437494742;
        const double S1 =  0.95105651629515357;
        const double S2 =  0.58778525229247313;

        double complex a0 = in[0],  a1 = in[s], a2 = in[2 * s], a3 = in[3 * s], a4 = in[4 * s];

        double complex s1 = a1 + a4, d1 = a1 - a4;
        double complex s2 = a2 + a3, d2 = a2 - a3;

        double complex b1 = a0 + C1 * s1 + C2 * s2;
        double complex b2 = a0 + C2 * s1 + C1 * s2;

        double complex u1 = S1 * d1 + S2 * d2;
        double complex u2 = S2 * d1 - S1 * d2;
        double complex r1 = cimag(u1) - I * creal(u1);
        double complex r2 = cimag(u2) - I * creal(u2);

        out[0] = a0 + s1 + s2;
        out[1] = b1 + r1;
        out[4] = b1 - r1;
        out[2] = b2 + r2;
        out[3] = b2 - r2;
        return;
    }

    int p = smallest_prime_factor(N);
    int M = N / p;

    for (int r = 0; r < p; r++) {
        arr(in + s * r, out + M * r, M, s * p, w, scratch);
    }

    if (p == 2) {
        for (int k = 0; k < M; k++) {
            double complex e = out[k];
            double complex t = out[k + M] * w[k * s];

            out[k] = e + t;
            out[k + M] = e - t;
        }

        return;
    } if (p == 3) {
        const double S = 0.86602540378443864676;

        for (int k = 0; k < M; k++) {
            double complex a = out[k];
            double complex b = out[k + M] * w[k * s];
            double complex c = out[k + 2 * M] * w[2 * k * s];

            double complex t1 = b + c;
            double complex t2 = a - 0.5 * t1;
            double complex d = b - c;
            double complex rot = S * (cimag(d) - I * creal(d));

            out[k] = a + t1;
            out[k + M] = t2 + rot;
            out[k + 2 * M] = t2 - rot;
        }

        return;
    } if (p == 5) {
        for (int k = 0; k < M; k++) {
            const double C1 =  0.30901699437494742;
            const double C2 = -0.80901699437494742;
            const double S1 =  0.95105651629515357;
            const double S2 =  0.58778525229247313;

            double complex a = out[k];
            double complex b = out[k + M] * w[k * s];
            double complex c = out[k + 2 * M] * w[2 * k * s];
            double complex d = out[k + 3 * M] * w[3 * k * s];
            double complex e = out[k + 4 * M] * w[4 * k * s];

            double complex s1 = b + e, d1 = b - e;
            double complex s2 = c + d, d2 = c - d;

            double complex b1 = a + C1 * s1 + C2 * s2;
            double complex b2 = a + C2 * s1 + C1 * s2;

            double complex u1 = S1 * d1 + S2 * d2;
            double complex u2 = S2 * d1 - S1 * d2;
            double complex r1 = cimag(u1) - I * creal(u1);
            double complex r2 = cimag(u2) - I * creal(u2);

            out[k] = a + s1 + s2;
            out[k + M] = b1 + r1;
            out[k + 2 * M] = b2 + r2;
            out[k + 3 * M] = b2 - r2;
            out[k + 4 * M] = b1 - r1;
        }

        return;
    }

    for (int k = 0; 2 * k <= M; k++) {
        for (int r = 0; r < p; r++) {
            scratch[r] = out[k + r * M];
        }

        int self = (k == 0 || 2 * k == M);

        for (int r = 0; r < p; r++) {
            int b = k + r * M;
            if (self && 2 * b > N) continue;

            int idx = 0;
            double complex tot = scratch[0];
            
            for (int t = 1; t < p; t++) {
                idx += b;

                if (idx >= N)
                    idx -= N;

                tot += scratch[t] * w[idx * s];
            }

            out[b] = tot;
            if (b != 0 && 2 * b != N)
                out[N - b] = conj(tot);
        }
    }
}

void fft(double complex* signal, double complex* bins, int sample_rate, int samples) {
    double complex* w = gen_w(samples);
    double complex* scratch = malloc(sizeof(double complex) * samples);

    arr(signal, bins, samples, 1, w, scratch);

    free(w);
    free(scratch);
}

double* extract_frequencies(double complex* signal, int sample_rate, int samples) {
    double complex* bins = malloc(sizeof(double complex) * samples);
    double* frequencies = gen_freqs(sample_rate, samples);
    fft(signal, bins, sample_rate, samples);

    double* newFreqs = malloc(sizeof(double) * samples);
    int newFreqsLen = 0;
    double gap = sample_rate / samples;
    for (int i = 2; i < samples/10; i++) {
        double i0 = cabs(bins[i-2]), i1 = cabs(bins[i-1]), i2 = cabs(bins[i]);
        printf("%f | %f\n", frequencies[i], i2);

        if (i1 > i2 && i1 > i0) {
            if (i2 > i0) {
                newFreqs[newFreqsLen++] = frequencies[i-1] + gap * (i1 / (i1 + i2));
                // printf("Frequency at %f of magnitude %f\n", frequencies[i-1] + gap * (i1 / (i1 + i2)), i1);
            } else {
                newFreqs[newFreqsLen++] = frequencies[i-2] + gap * (i0 / (i0 + i1));
                // printf("Frequency at %f of magnitude %f\n", frequencies[i-2] + gap * (i0 / (i0 + i1)), i1);
            }
        }
    }

    return newFreqs;
}

void timed_fft(double complex* signal, int sample_rate, int samples, int epochs) {
    time_t boot_time = clock();
    double* frequencies = gen_freqs(sample_rate, samples);
    double complex* w = gen_w(samples);
    double complex* bins = malloc(sizeof *bins * samples);
    double complex* scratch = malloc(sizeof(double complex) * samples);
    double time = 0;

    printf("STARTUP TOOK %.3f MS\n", 1000 * (double)(clock() - boot_time) / CLOCKS_PER_SEC);

    for (int j = 0; j < epochs; j++) {
        time_t epoch_time = clock();

        arr(signal, bins, samples, 1, w, scratch);
        time += 1000 * 1000 * (double)(clock() - epoch_time) / CLOCKS_PER_SEC;

        if (epochs > 1)
            printf("%.3f%% DONE\n", (double) j * 100 / epochs);
        else {
            for (int i = 0; frequencies[i] <= 20000; i++) {
                printf("%.3f: %f + %fi, magnitude: %f\n", frequencies[i], creal(bins[i]), cimag(bins[i]), cabs(bins[i]));
            }
        }
    }

    printf("AVG IS %.3f MICROSECONDS\n", time / epochs);
}

void graph_fft(double complex* signal, int sample_rate, int samples, char* filename) {
    double complex* bins = malloc(sizeof(double complex) * samples);
    double* frequencies = gen_freqs(sample_rate, samples);
    fft(signal, bins, sample_rate, samples);

    FILE* fft_graph = fopen(filename, "w");

    for (int i = 0; frequencies[i] <= 20000; i++) {
        fprintf(fft_graph, "%.3f,%.3f,", frequencies[i], cabs(bins[i]));
    }

    fclose(fft_graph);

    graph(filename);
}