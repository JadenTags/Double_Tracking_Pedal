#include "fourier_transform.h"
#include "miniaudio.h"

int main() {
    const ma_uint32 SAMPLE_RATE = 48000;
    const ma_uint32 CHANNELS = 1;
    const ma_uint64 SAMPLES = 48000 * 4;
    ma_uint64 frames_read;  

    double complex* signal = to_complex(read_audio("assets/g-strum.mp3", SAMPLE_RATE, CHANNELS, SAMPLES, &frames_read), frames_read);

    graph_fft(signal, SAMPLE_RATE, SAMPLES, "graphing/test_graph.txt");
}