#include <stdio.h>
#include <stdlib.h>

#include "ivona_tts.h"

const char* certificate_path = "certificate.txt";
tts_instance* tts;

// extern FILE* stderr;
// extern FILE* stdin;
// extern FILE* stdout;

void Play(void) {
    /* Create TTS instance */
    tts = tts_create();
    if (!tts) {
        fprintf(stderr, "Could not create TTS instance: %s\n", tts_errmsg());
        exit(1);
    }

    /* TTS instance was properly created */
    // Create TTS instance
    //
    // Before loading a voice, we need to create a TTS instance.
    // The TTS instance needs to be fed with the Certificate of Authenticity for it to know which voices may be loaded,
    // how many threads may be running and how fast the synthesis should be.

    /* Load certificate */
    if (!tts_load_certificate_file(tts, certificate_path)) {
        fprintf(stderr, "Could not load certificate: %s\n", tts_errmsg());
        exit(1);
    }
    /* Certificate was properly loaded */

    // Load a voice library and database
    const char* libvoice = "libvoice_en_gb_amy.so";
    const char* voxdb = "vox_us_amy22v";

    tts_voice* voice;

    voice = tts_load_voice(tts, libvoice, voxdb);
    if (!voice) {
        fprintf(stderr, "Could not load voice: %s\n", tts_errmsg());
        exit(1);
    }

    // Create a TTS streamer
    //
    // Create a single TTS streamer from the TTS instance and the voice.
    // The streamer synthesizes the text using the provided voice.
    // The speed specifies how long it should take to generate the speech.
    // In this example, we do not set any limits on the synthesis speed.

    float speed = -1.0f;
    const char* text = "hello world";
    tts_streamer* streamer;

    streamer = tts_streamer_start(voice, text, speed);
    if (!streamer) {
        fprintf(stderr, "Could not create streamer: %s\n", tts_errmsg());
        exit(1);
    }

    // Generate speech samples
    // Generate speech in a loop.

    tts_wave* wave;
    float speech_length = 0.1f;
    int num_samples = (int)(tts_voice_sample_rate(voice) * speech_length);

    while ((wave = tts_streamer_synth(streamer, num_samples))) {
        /* TODO: Process samples here. */
        /* Delete TTS wave object */
        tts_wave_delete(wave);
    }

    if (tts_errno() != TTS_STATUS_OK) {
        fprintf(stderr, "Synthesis error: %s\n", tts_errmsg());
        exit(1);
    }

    // In every iteration, we generate 100 ms of speech (we set speech_length to 0.1f and multiply it by the voice sample rate.
    // We do not want to get all samples in one go.
    // If text is very long, it is possible that we will not be able to store all speech samples in the memory.
    // Instead of that, we generate only a small portion of speech.
    // Lastly, we check why we left the loop. tts_streamer_synth() returns NULL if both an error occurs and when there are no more samples left.
    // In the latter case, tts_errno() returns TTS_STATUS_OK.

    // Cleanup
    // We must remember to free resources.
    tts_streamer_stop(streamer);
    tts_unload_voice(voice);
    tts_destroy(tts);
}

int main() {
    Play();
    return 0;
}
