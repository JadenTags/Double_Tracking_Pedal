// AUDIO CAPTURING USING MINIAUDIO AND AUDIO INTERFACE ON MAC

#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"
#include <complex.h>

// void get_devices() {
//     ma_context context;
//     if (ma_context_init(NULL, 0, NULL, &context) != MA_SUCCESS) {
//         printf("ERROR\n");
//         return;
//     }

//     ma_device_info* pPlaybackInfos;
//     ma_uint32 playbackCount;
//     ma_device_info* pCaptureInfos;
//     ma_uint32 captureCount;
//     if (ma_context_get_devices(&context, &pPlaybackInfos, &playbackCount, &pCaptureInfos, &captureCount) != MA_SUCCESS) {
//         printf("ERROR\n");
//         return;
//     }

//     for (ma_uint32 iDevice = 0; iDevice < captureCount; iDevice += 1) {
//         printf("%d - %s\n", iDevice, pCaptureInfos[iDevice].name);
//     }
// }

double complex* to_complex(ma_float* signal, int length, int new_length) {
    double complex* new_signal = malloc(sizeof(double complex) * new_length);

    for (int i = 0; i < new_length; i++) {
        if (i < length)
            new_signal[i] = (double complex) signal[i];
        else
            new_signal[i] = 0;
    }

    return new_signal;
}

ma_float* to_ma_float(double complex* signal, int length, int new_length) {
    ma_float* new_signal = malloc(sizeof(ma_float) * new_length);

    for (int i = 0; i < new_length; i++) {
        if (i < length)
            new_signal[i] = (ma_float) signal[i];
        else
            new_signal[i] = 0;
    }

    return new_signal;
}

ma_float* read_audio(char* filename, ma_uint32 sample_rate, ma_uint32 channels, ma_uint64 samples, ma_uint64* frames_read) {
    ma_decoder decoder;
    ma_decoder_config config = ma_decoder_config_init(ma_format_f32, channels, sample_rate);

    if (ma_decoder_init_file(filename, &config, &decoder) != MA_SUCCESS) {
        printf("Accessing file failed.\n");
        return NULL;
    }

    ma_float* frames = malloc(samples * channels * sizeof *frames);
    ma_decoder_read_pcm_frames(&decoder, frames, samples, frames_read);
    ma_decoder_uninit(&decoder);

    return to_complex(frames, samples, samples);
}

int write_audio(double complex* signal, char* filename, ma_uint32 sample_rate, ma_uint32 channels, ma_uint64 samples, ma_uint64* frames_written) {
    ma_encoder encoder;
    ma_encoder_config config = ma_encoder_config_init(ma_encoding_format_wav, ma_format_f32, channels, sample_rate);

    if (ma_encoder_init_file(filename, &config, &encoder) != MA_SUCCESS) {
        printf("Accessing file failed.\n");
        return -1;
    }

    if (ma_encoder_write_pcm_frames(&encoder, to_ma_float(signal, samples, samples), samples, frames_written) != MA_SUCCESS) {
        printf("Writing to file failed.\n");
        return -1;
    }

    ma_encoder_uninit(&encoder);
}

// void data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount) {
//     if (pDevice->capture.format != pDevice->playback.format || pDevice->capture.channels != pDevice->playback.channels) {
//         return;
//     }

//     const ma_int16* in = (const ma_int16*)pInput;
    
//     for (int i = 0; i < frameCount; i++) {
//         printf("%d\n", frameCount);
//     }

//     MA_COPY_MEMORY(pOutput, pInput, frameCount * ma_get_bytes_per_frame(pDevice->capture.format, pDevice->capture.channels));
// }

// int main(int argc, char** argv) {
//     // ma_result result;
//     // ma_device_config deviceConfig;
//     // ma_device device;

//     // deviceConfig = ma_device_config_init(ma_device_type_duplex);
//     // deviceConfig.capture.pDeviceID  = NULL;
//     // deviceConfig.capture.format     = ma_format_s16;
//     // deviceConfig.capture.channels   = 1;
//     // deviceConfig.capture.shareMode  = ma_share_mode_shared;
//     // deviceConfig.playback.pDeviceID = NULL;
//     // deviceConfig.playback.format    = ma_format_s16;
//     // deviceConfig.playback.channels  = 1;
//     // deviceConfig.dataCallback       = data_callback;
//     // result = ma_device_init(NULL, &deviceConfig, &device);
//     // if (result != MA_SUCCESS) {
//     //     return result;
//     // }

//     // ma_device_start(&device);

//     // printf("Press Enter to quit...\n");
//     // getchar();

//     // ma_device_uninit(&device);

//     // (void)argc;
//     // (void)argv;
// }