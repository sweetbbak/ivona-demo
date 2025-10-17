2. Error codes and messages

If any function fails (it returned NULL, 0, or -1, according to its specification), the reason for the failure may be obtained by a call to tts_errno(), defined as follows:

tts_status tts_errno(void);

This function returns thread-specific error code. Errors in subsequent calls within the same thread of control overwrite this value. Therefore, it is best to call this function immediately after a call that failed. There is a finite number of error codes, which are defined as an enumeration enum tts_status.

These are defined enumeration values and their description:

    TTS_STATUS_CERTIFICATE_EXPIRED – Certificate has expired.
    TTS_STATUS_CERTIFICATE_LIMIT – The certificate of authenticity constraints would be violated.
    TTS_STATUS_FORMAT_ERROR – Lexicon file in invalid format, or wrong lexicon regular expressions.
    TTS_STATUS_INTERNAL_ERROR – tts_engine internal error. Please contact support@ivona.com..
    TTS_STATUS_INVALID_ARGUMENT – Invalid function argument.
    TTS_STATUS_INVALID_CERTIFICATE – Invalid certificate.
    TTS_STATUS_LOAD_VOICE_ERROR – Failed to load the voice.
    TTS_STATUS_OK – Synthesis did not generate any samples.
    TTS_STATUS_RANGE_ERROR – Value out of range.
    TTS_STATUS_SYSTEM_ERROR – System routine error. Inform the user, as in most cases she/he is responsible for this error and might know how to cope with it.
    TTS_STATUS_USER_ABORTED – Operation aborted by client.

In descriptions of all functions in this document a list of possible error codes and their explanations is given. The error code TTS_STATUS_INTERNAL_ERROR is never explicitly listed, but it should be assumed, that this error code may be returned for every function specified.

Please notice, that all tts_engine functions update tts_errno only on failure. That means, that the error code is never updated on success (except for tts_streamer_synth() and tts_streamer_jump()). Do not blindly check tts_errno() at some arbitrary places. The only reasonable place to call tts_errno() is immediately after calling a tts_engine function if its return value informs of an error condition.

In order to obtain a message string corresponding to the current error use the following function:

```c
const char *tts_errmsg(void);
```

This returns pointer to a string allocated as thread-specific data. As in tts_errno(), errors in subsequent calls to IVONA within the same thread of control overwrite the value returned by tts_errmsg().

The returned message is error-specific, with as much detail as possible. On errors in system calls, the received error code (errno for POSIX or GetLastError() for Windows) is also displayed, along with corresponding description.
