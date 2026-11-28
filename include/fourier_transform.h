#ifndef FOURIER_TRANSFORM_H
#define FOURIER_TRANSFORM_H

#include <complex.h>
#include "miniaudio.h"

double* extract_frequencies(double complex* signal, int sample_rate, int samples);

void timed_fft(double complex* signal, int sample_rate, int samples, int epochs);

void graph_fft(double complex* signal, int sample_rate, int samples, char* filename);

#endif