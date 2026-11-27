#ifndef FOURIER_TRANSFORM_H
#define FOURIER_TRANSFORM_H

#include <complex.h>
#include "miniaudio.h"

double complex* to_complex(ma_uint16* signal, int length);

void timed_fft(double complex* signal, int sample_rate, int samples, int epochs);

void graph_fft(double complex* signal, int sample_rate, int samples, char* filename);

struct wave {
    double amplitude;
    double frequency;
};

#endif