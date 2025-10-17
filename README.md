# IVONA TTS SDK demo's

extremely old TTS demos from the old Ivona SDK back when it was owned by the creators.
Good luck finding a linkable shared object though. There are old kindle apks that contain
shared objects that export the necessary functions, but they are extremely hard to link against
due to being built against an ancient Android BIONIC libc.

contains the `ivona_tts.h` which contains API definitions, the old developer docs explaining how
to use it, and some other random things.

example:

```c
tts_wave* wave;
float speech_length = 0.1f;

tts_instance* instance;
instance = tts_create();

tts_certificate* cert;
tts_load_certificate_file(instance, "");

tts_voice* voice;
voice = tts_load_voice(
    NULL,
    "../shared-objects/libvoice_en_gb_amy.so",
    "../shared-objects/amy/vox_en_gb_amy22i"
);

tts_streamer* streamer;
streamer = tts_streamer_start(voice, "Hello, world!", 1.0);

/* Compute samples count */
int num_samples = (int)(tts_voice_sample_rate(voice) * speech_length);

// wave file stuff
FILE* fd;
const char* output_file = "out.wav";
fd = wave_init(output_file, tts_voice_sample_rate(voice));

while ((wave = tts_streamer_synth(streamer, num_samples))) {
    /* TODO: Process samples here. */
    wave_write(fd, wave->samples, wave->num_samples);

    /* Delete TTS wave object */
    tts_wave_delete(wave);
}

if (tts_errno() != TTS_STATUS_OK) {
    fprintf(stderr, "Synthesis error: %s\n", tts_errmsg());
    exit(1);
}

// Cleanup needs to be extended by closing the file descriptor for the generated WAVE file.
fclose(fd);
```
