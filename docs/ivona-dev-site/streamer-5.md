5. Streamer

Streamer is a basic virtual device. Using streamer, the user-programmer sends text to be synthesized and receives samples of generated speech.

It is not possible to operate on single streamer from multiple threads of control. However, it is possible to construct multiple streamers in multiple threads, all sharing a single voice.
5.1 Initialization

The function starting the streamer:

```c
tts_streamer *tts_streamer_start(tts_voice *v, const char *t, float speed);
```

where:

    v – voice to be used for synthesis,
    t – either SSML document or text to be converted to speech, in a user text encoding, as set with tts_voice_param(v, "set:text_encoding", ...),
    speed – speed of samples generation relative to their duration (CPU scaling). Use the value -1.f for maximum speed available.
    If certificate attribute "Thread-speed" is lower than demanded speed, the actual streamer speed will be reduced to that value.

The function returns a pointer to the streamer with the structure:

```c
struct tts_streamer_struct {
    tts_voice *voice_ptr; // pointer to the voice used
    void *data;
};
typedef struct tts_streamer_struct tts_streamer;
```

On success a new tts_streamer structure is returned. On failure NULL is returned and tts_errno() and tts_errmsg() may be used to get error code and error message string. Returned error code may be one of the following:

    TTS_STATUS_CERTIFICATE_EXPIRED – Certificate of tts_instance for given voice has expired.
    TTS_STATUS_CERTIFICATE_LIMIT – Cannot create another streamer, because certificate limit of maximum number of streamers would be exceeded.
    TTS_STATUS_FORMAT_ERROR – Fatal error occurred while parsing SSML input.
    TTS_STATUS_INTERNAL_ERROR – Either there are too many tts_instance structures running in the system, or some other internal error.
    TTS_STATUS_INVALID_ARGUMENT – Either v or t is NULL.
    TTS_STATUS_SYSTEM_ERROR – Some operating system routine failed.
    TTS_STATUS_USER_ABORTED – Operation aborted by client. Returned when a user provided fetch function returns TTS_FETCH_ABORT.

You should pay particular attention to the speed argument, which determines the streamer generation speed. To be more precise – setting speed to 1 will result in receiving the generated speech in real-time, i.e. the synthesis of 1 minute speech will take 1 minute to generate. This feature allows to scale computing power consumption. If the speed argument is negative, then the speed of speech synthesis will not be limited and will consume all computing power available.
5.2 Destruction

To finish streamer work the following function is used:

```c
int tts_streamer_stop(tts_streamer *st);
```

where:

    st – Pointer to the streamer to be stopped. May be NULL.

This function can be called at any time of streamer work. If st is NULL, this function does nothing and returns success.

Returns 1 on success and 0 on failure. In case of failure use tts_errno() and tts_errmsg() to get error code and error message string. Returned error code may be one of the following:

    TTS_STATUS_INTERNAL_ERROR – Either there are too many tts_instance structures running in the system, or some other internal error.
    TTS_STATUS_SYSTEM_ERROR – Some operating system routine failed.

5.3 Adding voices

IVONA Text-to-Speech allows using more than one voice with a streamer. This makes it possible to create recordings of SSML documents with multiple lectors (see 6).

By default, the streamer will use only the default voice, which has been passed to tts_streamer_start(). In order to let a streamer use other voices, calltts_streamer_add_voice() for each such voice.

```c
int tts_streamer_add_voice(tts_streamer *st, tts_voice *v);
```

where:

    st – Pointer to the streamer.
    v – Pointer to the voice to be added to the streamer. A special value TTS_ALL_VOICES may be used to add all available voices.

This function must be called before first call to tts_streamer_synth() on the streamer.

Note that voices must have the same sample rate and be associated with the same TTS instance in order to be used together.

On failure, tts_streamer_add_voice() returns 0. Returned error code may be one of the following:

    TTS_STATUS_INVALID_ARGUMENT – st or v is NULL
    TTS_STATUS_RANGE_ERROR – Either v has different sample rate from the voice specified on tts_streamer_start or uses another TTS instance.

The following speech synthesis parameters are always taken from the default voice, regardless of the currently speaking voice.

    input_type,
    text_encoding,
    base_uri,
    max_sentence_length,
    max_word_length,
    sentence_break,
    paragraph_break,
    fetch_function,
    fetch_user_data.

The global PLS lexicons and PCRE lexicons are used for each voice on the text the voice is reading.

Voices are prioritized in the order they were added to the streamer. This means that when there are two or more equal voices (according to the voice selection algorithm), the first one (added earlier) will be selected.

Note that switching voices during synthesis is only possible from within SSML documents. Calling tts_streamer_add_voice() on a streamer synthesising plain text does nothing. In such case, the default voice, specified in tts_streamer_start(), will be used.
5.4 Synthesis

There are two functions for receiving audio samples of synthesized speech. Call them repeatedly in a loop until there are no more samples available.
5.4.1 Quick and simple

The simpler one is as follows:

```c
int tts_streamer_synth0(tts_streamer *st, short *samples, int num_samples);
```

where:

    st – Points to the streamer in use.
    samples – Output buffer, of at least num_samples elements.
    num_samples – The number of samples to be obtained in a call. Must be positive or 0.

In standard mode, num_samples must be positive, and samples must be non-null. Then, synthesis is performed and at most num_samples samples (PCM 16-bit mono) will be written to buffer pointed to by samples.

On success the actual number of samples written will be returned. Short sample count or zero indicates that there are no more samples left. On failure -1 is returned and tts_errno() and tts_errmsg() may be used to get error code and error message string.

If tts_streamer_synth0() is called with num_samples equal 0 and samples is NULL, then no samples are generated. Still, input text is analyzed and presynthesis algorithms are run. This operation mode is useful only as the first tts_streamer_synth() or tts_streamer_synth0() call for a streamer. In this mode, 0 is returned on success, and -1 on error.

Returned error code may be one of the following:

    TTS_STATUS_INVALID_ARGUMENT – Any of the following conditions:
        st is NULL,
        num_samples is negative,
        num_samples is 0, but samples is not NULL,
        num_samples is positive, but samples is NULL.
    TTS_STATUS_INTERNAL_ERROR – Either there are too many tts_instance structures running in the system, or some other internal error.
    TTS_STATUS_SYSTEM_ERROR – Some operating system routine failed.
    TTS_STATUS_USER_ABORTED – Operation aborted by client. Returned when a user provided fetch function returns TTS_FETCH_ABORT.

5.4.2 Advanced

An advanced version of speech synthesis call is defined as follows:

```c
tts_wave *tts_streamer_synth(tts_streamer *st, int num_samples);
```

where:

    st – Points to the streamer in use.
    num_samples – The number of samples to be obtained in a call. If negative, then all samples left will be received. Note that setting num_samples to a negative value is dangerous as in case of very long input text it may use all available memory.

    If 0, presynthesis will be proceeded, but without generating any samples. In this mode tts_streamer_synth() always returns NULL.
    On success, tts_errno() will return TTS_STATUS_OK.

In standard mode, when num_samples is non-zero, on success, a new tts_wave structure with next piece of generated speech is returned.
In case of failure, or lack of samples left, a NULL value is returned. Use tts_errno() to find out, what really happened. It will be set to TTS_STATUS_OK when end of speech has been reached and there are no more samples available.

When num_samples is 0, then tts_streamer_synth() works in presynthesis mode: input text is analyzed and presynthesis algorithms are run, but no speech samples are generated. This operation mode is useful only as the first tts_streamer_synth() or tts_streamer_synth0() call for a streamer. In this mode NULL is always returned and tts_errno() returns TTS_STATUS_OK on success, or a different error code on failure.

Pleas use tts_errmsg() to get a corresponding error message.

Returned error code may be one of the following:

    TTS_STATUS_INTERNAL_ERROR – Either there are too many tts_instance structures running in the system, or some other internal error.
    TTS_STATUS_INVALID_ARGUMENT – st is NULL.
    TTS_STATUS_OK – There are no more samples available.
    TTS_STATUS_SYSTEM_ERROR – Some operating system routine failed.
    TTS_STATUS_USER_ABORTED – Operation aborted by client. Returned when a user provided fetch function returns TTS_FETCH_ABORT.

The function returns the address of the structure containing set of speech samples in PCM format ready for immediate playback, saving or sending to a communication port. (16-bit format, mono)

This function differs from tts_streamer_synth0() in that, apart from samples, also speech to text correlation is returned, as described later.

The part of synthesised speech written in tts_wave must be deleted using:

```c
void tts_wave_delete(tts_wave *w);
```

where:

    w – part of speech data to be deleted – tts_wave.

The tts_wave structure is defined as follows:

```c
struct tts_wave_struct {
    int sample_rate;         // sample rate, voice dependent
    unsigned int num_samples;// no. of samples in sample table
    short *samples;          // speech sample table

    unsigned int num_marks;  // number of marks (word and phoneme)
    struct tts_mark_struct {
        enum tts_mark_type type;       // mark type
        const char *name;              // phoneme mark: phoneme name
                                       // SSML mark: mark name
                                       // word mark: NULL
                                       // sentence mark: NULL
        unsigned int start_text_offset;// 0-based byte offset of first character
                                       // in input text.
                                       // (except phoneme marks)
        unsigned int end_text_offset;  // 0-based byte offset in input text
                                       // of character after last.
                                       // (except phoneme marks)
        unsigned int sample_offset;    // start offset within samples array
    } *marks; // marks array, having num_marks elements

    void *data;         // internals
};
typedef struct tts_wave_struct tts_wave;

enum tts_mark_type {
    TTS_MARK_PHONEME = 0,
    TTS_MARK_WORD,
    TTS_MARK_SENTENCE,
    TTS_MARK_SSML,
    TTS_MARK_VISEME
};
```

5.5 Jumps

It is possible to quickly move forward or backward in speech received from a streamer, to beginning of a selected sentence. To do that, the following function must be used:

```c
int tts_streamer_jump(tts_streamer *st, int length);
```

where:

    st – Points to the streamer in use.
    length – Relative jump length; number of sentences to be skipped in the jump. Positive value means a forward jump, negative value signifies a backward jump, zero causes the streamer to jump to the beginning of current sentence.

Performed jump length may be less (in absolute terms) than requested, when the requested jump length exceeds number of sentences provided to the streamer.

On success returns jump length of actually performed jump.

Returns 0 either on successful jump to beginning of current sentence, or on failure. In this case, use tts_errno() afterwards to check what has been really done. Returned error code may be one of the following:

    TTS_STATUS_OK – Successful jump to beginning of current sentence.
    TTS_STATUS_INVALID_ARGUMENT – st is NULL.
    TTS_STATUS_USER_ABORTED – Operation aborted by client. Returned when a user provided fetch function returns TTS_FETCH_ABORT.

Hint: Use length=INT_MIN to jump to the beginning of the first sentence. Use length=INT_MAX to jump to the end of stream.
5.6 Speech to text correlation

Apart from speech samples, the tts_wave structure contains additional data allowing to correlate the speech with text given as input to the streamer.

There are four mark types:

    sentence mark – Describes next sentence to be read.
    word mark – Describes next word to be read.
    phoneme mark – Describes next phoneme to be read (reported only in dedicated tts_engine releases).
    viseme mark – Describes viseme corresponding to next phoneme to be read.
    SSML mark – Is emitted for <mark> elements in SSML input.

The word marks let application developers to synchronize word highlighting with played speech samples.
Example of word marks usage

Input text: "Jane has a cat, and the cat has brown eyes."

To make it more clear, let’s assume that TTS does not produce phoneme nor viseme marks.

The marks array within tts_wave structure will contain 11 elements, listed in table 1.

Table 1: Example speech to text correlation marks
type name start_text_offset end_text_offset sample_offset
TTS_MARK_SENTENCE NULL 0 43 0
TTS_MARK_WORD NULL 0 4 2141
TTS_MARK_WORD NULL 5 8 9052
TTS_MARK_WORD NULL 9 10 13358
TTS_MARK_WORD NULL 11 14 14005
TTS_MARK_WORD NULL 16 19 30554
TTS_MARK_WORD NULL 20 23 34412
TTS_MARK_WORD NULL 24 27 36180
TTS_MARK_WORD NULL 28 31 42020
TTS_MARK_WORD NULL 32 37 46517
TTS_MARK_WORD NULL 38 42 54064

The correlative marks always relate to the input text passed by the client to tts_streamer_start().
Example of phoneme and viseme marks usage

Input text: “Hello world!” The marks array within tts_wave structure will contain 22 elements, listed in table 2.

Table 2: Example speech to text correlation marks
type name start_text_offset end_text_offset sample_offset
TTS_MARK_SENTENCE NULL 0 12 0
TTS_MARK_WORD NULL 0 5 2725
TTS_MARK_PHONEME “h” 0 0 2725
TTS_MARK_VISEME “k” 0 0 2725
TTS_MARK_PHONEME “@” 0 0 3725
TTS_MARK_VISEME “@” 0 0 3725
TTS_MARK_PHONEME “l” 0 0 4376
TTS_MARK_VISEME “t” 0 0 4376
TTS_MARK_PHONEME “oU” 0 0 5267
TTS_MARK_VISEME “ou” 0 0 5267
TTS_MARK_WORD NULL 6 11 9533
TTS_MARK_PHONEME “w” 0 0 9533
TTS_MARK_VISEME “u” 0 0 9533
TTS_MARK_PHONEME “3`” 0 0 11808
TTS_MARK_VISEME “E” 0 0 11808
TTS_MARK_PHONEME “r” 0 0 14397
TTS_MARK_VISEME “r” 0 0 14397
TTS_MARK_PHONEME “5″ 0 0 16168
TTS_MARK_VISEME “t” 0 0 16168
TTS_MARK_PHONEME “d” 0 0 18139
TTS_MARK_VISEME “t” 0 0 18139
TTS_MARK_VISEME “sil” 0 0 19984
5.7 Streamer example

At last, we are able to write the first piece of code synthesizing speech! First, we create the streamer, then we generate samples in 100 millisecond chunks:

```c
tts_streamer *s;
s = tts_streamer_start(v, "Jane has a cat, and the cat has brown eyes.", -1);

if(s) {
    tts_wave *w;
    const int num_samples = 0.1f * s->voice_ptr->voice->freq;
    while((w = tts_streamer_synth(s, num_samples))) {
        /* do samething */
        tts_wave_delete(w);
    }
    tts_streamer_stop(s);
}
```

Is it working OK? Sure, it is.
