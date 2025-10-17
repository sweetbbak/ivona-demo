
#include <errno.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "ivona_tts.h"

// Introduction
// In the previous section of the IVONA TTS tutorial, we described how to synthesize text using C and send it to loudspeakers. In the case of multithreaded synthesis we will probably be more interested in storing results as WAVE files.
// Structure of a WAVE file using C
// The C programming language does not have a standard API for handling WAVE files. However, we do not need anything sophisticated, so we can write our own code.

/* FILE* wave_init(const char* filename, int sample_rate); */
/* void wave_write(FILE* fd, const short* samples, int num_samples); */

// Create some wrappers around FILE functions to simplify implementation.

/*!
 * \brief This function calls fopen functions and terminates application
 * on fopen error.
 * \param path C string containing the name of the file to be opened.
 * This parameter must follow the file name specifications of the running
 * environment and can include a path if the system supports it.
 * \param mode C string containing a file access modes.
 * \return Pointer to a FILE object that specifies a stream.
 */
/* static FILE* fopen_or_die(const char* path, const char* mode) { */
FILE* fopen_or_die(const char* path, const char* mode) {
    FILE* handle;
    handle = fopen(path, mode);
    if (handle == NULL)
        exit(EXIT_FAILURE);
    return handle;
}

/*!
 * \brief This function calls fwrite functions and terminates application
 * on fwrite error.
 * \param ptr Pointer to the array of elements to be written.
 * \param size Size in bytes of each element to be written.
 * \param nmemb Number of elements, each one with a size of size bytes.
 * \param stream Pointer to a FILE object that specifies an output stream.
*/
/* static void */
void fwrite_or_die(const void* ptr, size_t size, size_t nmemb, FILE* stream) {
    size_t total_size = size * nmemb;

    if (fwrite(ptr, size, nmemb, stream) != total_size) {
        fprintf(stderr, "Error writing to file\n");
        exit(EXIT_FAILURE);
    }
}

/*!
 * \brief This function calls fread functions and terminates application
 * on fseek error.
 * \param ptr  Pointer to a block of memory with a minimum
 * size of (size*count) bytes.
 * \param size Size in bytes of each element to be read.
 * \param nmemb Number of elements, each one with a size of size bytes.
 * \param FILE Pointer to a FILE object that specifies an input stream.
 */
/* static void fread_or_die(void* ptr, size_t size, size_t nmemb, FILE* stream) { */
void fread_or_die(void* ptr, size_t size, size_t nmemb, FILE* stream) {
    size_t total_size = size * nmemb;

    // Read data from the file
    size_t bytes_read = fread(ptr, 1, total_size, stream);

    // Check if the read was successful
    if (bytes_read != total_size) {
        fprintf(stderr, "Error reading %zu bytes from file\n", total_size);
        exit(EXIT_FAILURE);
    }
};

/*!
 * \brief This function calls fseek functions and terminates program
 * on fseek error.
 * \param stream Pointer to a FILE object that identifies the stream.
 * \param offset Number of bytes to offset from origin.
 * \param whence Position from where offset is added.
 */
/* static void fseek_or_die(FILE* stream, long offset, int whence) { */
void fseek_or_die(FILE* stream, long offset, int whence) {
    if (fseek(stream, offset, whence) != 0) {
        fprintf(stderr, "Error seeking file: %s\n", strerror(errno));
        exit(EXIT_FAILURE);
    }
}

// Define some constants which will make the code easier to understand

#define WAVE_HEADER_SIZE (8 + 16 + 12)
#define WAVE_FMT_HEADER_SIZE 16
#define WAVE_FORMAT_PCM 0x001
#define WAVE_NUM_CHANNELS 0x001
#define WAVE_SAMPLE_SIZE sizeof(short)
#define WAVE_BLOCK_ALIGN (WAVE_NUM_CHANNELS * WAVE_SAMPLE_SIZE)
#define WAVE_BITS_PER_SAMPLE (WAVE_SAMPLE_SIZE * 8)

// Now let’s implement the initialization of a WAVE file.Every
//         WAVE file consists of a WAVE header and one
//     or more data sections.In this step,
//     we shall initialize and write the WAVE header
//         .Data will be written using wave_write()
//         .

int write_str(FILE* fd, char* string) {
    // Check if the file pointer is valid
    if (fd == NULL) {
        return -1;  // Error: Invalid file pointer
    }

    // Write the string to the file
    return fprintf(fd, "%s", string);
}

int write_int(FILE* fd, int i) {
    // Check if the file pointer is valid
    if (fd == NULL) {
        return -1;  // Error: Invalid file pointer
    }

    // Convert integer to string and write it to the file
    return fprintf(fd, "%d", i);
}

int write_short(FILE* fd, int i) {
    short s = (short)i;
    fwrite(&s, sizeof(short), 1, fd);
    return 0;
}

int read_int(FILE* fd) {
    int32_t value;
    // Read 4 bytes (sizeof(int32_t)) from the file
    size_t bytes_read = fread(&value, sizeof(value), 1, fd);

    if (bytes_read != 1) {
        return EOF;
    }

    return value;
}

FILE* wave_init(const char* filename, int sample_rate) {
    FILE* fd;

    fd = fopen_or_die(filename, "w+b");

    /* Write RIFF header. */
    write_str(fd, "RIFF");
    write_int(fd, WAVE_HEADER_SIZE);
    write_str(fd, "WAVE");

    /* Write fmt header. */
    write_str(fd, "fmt ");
    write_int(fd, WAVE_FMT_HEADER_SIZE);
    write_short(fd, WAVE_FORMAT_PCM);
    write_short(fd, WAVE_NUM_CHANNELS);
    write_int(fd, sample_rate);
    write_int(fd, sample_rate * WAVE_BLOCK_ALIGN);
    write_short(fd, WAVE_BLOCK_ALIGN);
    write_short(fd, WAVE_BITS_PER_SAMPLE);

    /* Write empty data header. */
    write_str(fd, "data");
    write_int(fd, 0);

    return fd;
}

// Here is the implementation of wave_write().

void wave_write(FILE* fd, const short* samples, int num_samples) {
    int size;

    /* Write samples. */
    fwrite_or_die(samples, sizeof(short), num_samples, fd);

    /* Update file size. */
    fseek_or_die(fd, 4L, SEEK_SET);
    size = read_int(fd);
    fseek_or_die(fd, 4L, SEEK_SET);
    write_int(fd, num_samples * WAVE_BLOCK_ALIGN + size);

    /* Update data size. */
    fseek_or_die(fd, 40L, SEEK_SET);
    size = read_int(fd);
    fseek_or_die(fd, 40L, SEEK_SET);
    write_int(fd, num_samples * WAVE_BLOCK_ALIGN + size);

    /* Jump to the end of the file. */
    fseek_or_die(fd, 0L, SEEK_END);
}

int main() {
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
    // t is text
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
}
