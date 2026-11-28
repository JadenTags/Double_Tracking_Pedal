#include "fourier_transform.h"
#include "graph.h"
#include "miniaudio.h"

int main() {
    const ma_uint32 SAMPLE_RATE = 48000;
    const ma_uint32 CHANNELS = 2;
    const ma_uint64 SAMPLES = 48000 * 4;
    ma_uint64 frames_read;  
    ma_uint64 frames_written;  

    write_audio(read_audio("assets/g-strum.mp3", SAMPLE_RATE, CHANNELS, SAMPLES, &frames_read), "assets/g-out.wav", SAMPLE_RATE, CHANNELS, frames_read, &frames_written);
    // graph_fft(signal, SAMPLE_RATE, SAMPLES, "graphing/test_graph.txt");

    // graph("graphing/test_graph.txt");

    // extract_frequencies(signal, SAMPLE_RATE, SAMPLES);
}