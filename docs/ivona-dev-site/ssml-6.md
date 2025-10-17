6. SSML Support

tts_engine accepts a subset of Speech Synthesis Markup Language (SSML) version 1.1. To use this feature, the certificate must set the attribute "Extension-SSML: TRUE", and the input_type voice parameter must be either "" (empty – autodetection) or "application/ssml+xml".

The input SSML document should be passed to tts_streamer_start() function, just as with ordinary text input.
6.1 Document character encoding

The character encoding of an SSML document is determined by the value of text_encoding voice parameter. The encoding attribute of an XML declaration in the beginning of an SSML document is ignored.
6.2 Accepted SSML subset

This version of tts_engine supports most of SSML 1.0 and SSML 1.1. Please refer to SSML support in IVONA for more information.
6.3 PLS support

This version of tts_engine supports external lexicons conforming to the Pronunciation Lexicon Specification (PLS) Version 1.0.
6.4 Warnings

In the process of parsing an SSML document, plenty of warnings may arise, if the document is not conforming to the standards, or because of other reasons. All such warnings are collected during processing of the document in either tts_streamer_start(), tts_streamer_synth() or tts_streamer_synth0(). In order to retrieve one warning, please use the following function:

```c
enum tts_input_warning_code tts_get_input_warning(tts_streamer *st,
        int *byte_offset, int *line, const char **msg);
```

where:

    st – Pointer to a streamer.
    byte_offset – If not NULL, the pointed integer will be set to a zero-based byte offset in the streamer input, at which the warning was identified. A negative value means that the warning is independent of the input SSML document.
    line – If not NULL, the pointed integer will be set to a one-based line number in the streamer input, at which the warning was identified. A negative value means that the warning is independent of the input SSML document.
    msg – If not NULL, the pointed character pointer will be set to an internal buffer, containing zero-terminated human-readable UTF-8-encoded message in the English language. This message is in most cases generated dynamically and may contain additional information for end users. The pointer returned is valid only until next call to any of the tts_engine functions, so the buffer should be copied by clients if they intend to use it at a later time.

In order to retrieve all stacked warnings and be informed as soon as possible, please call this function repeatedly in a loop until TTS_INPUT_WARNING_NONE is returned, after each function which may generate warnings (tts_streamer_start(), tts_streamer_synth() or tts_streamer_synth0()).

With each call to tts_get_input_warning() an internal counter is incremented and it is not possible to get back to some previous warning.

In general, the warnings returned by tts_streamer_get_warning() function come in order as they were detected. However, the end user will most likely expect such warnings to come in the order of the document. For that, client code should synthesize all text, retrieve all warnings and sort them on its own.

This function returns a warning code which may be tested programmatically in order to find out what the problem was. When there are no more warnings, this function returns TTS_INPUT_WARNING_NONE. The other values, which might get returned are the following:

    TTS_INPUT_WARNING_ATTR_INVALID – Invalid value of an attribute.
    TTS_INPUT_WARNING_ATTR_MISSING – A required attribute is missing.
    TTS_INPUT_WARNING_FETCH_FAILED – Fetching of an external resource has failed.
    TTS_INPUT_WARNING_INVALID_URI – Invalid or unsupported URI specified.
    TTS_INPUT_WARNING_LOOKUP_IGNORED – Not using lexicon lookup.
    TTS_INPUT_WARNING_SSML_STRUCTURE – Invalid document structure (does not conform to SSML or PLS schema).
    TTS_INPUT_WARNING_UNSUPPORTED_ALPHABET – Unsupported alphabet attribute in a phoneme element.
    TTS_INPUT_WARNING_UNSUPPORTED_AUDIO – Unsupported audio file format.
    TTS_INPUT_WARNING_UNSUPPORTED_LANG – Language not supported by current voice.
    TTS_INPUT_WARNING_UNSUPPORTED_LEXICON – Unsupported lexicon format.
    TTS_INPUT_WARNING_UNSUPPORTED_VERSION – Unsupported SSML or PLS document version.
    TTS_INPUT_WARNING_XML – XML parse error (input is not a well formed XML document).
    TTS_INPUT_WARNING_UNSUPPORTED_VOICE – None of the voices match required criteria.

6.5 Fetching of external resources

An SSML document may refer to external documents, such as audio files or lexicons. These may be fetched either by clients, or internally by tts_engine which is the default.

There might be a few reasons, why clients would want to have their own fetching function. They might want to implement caching, proxy, security or filter mechanisms, or even non-standard protocols.
A default fetch function is also provided in order to ease the usage of tts_engine for non-restrictive clients.

Clients, who wants to provide their own fetching mechanisms should implement a function having signature as in the following definition:

```c
typedef enum tts_fetch_code (*tts_fetch_func)(const tts_fetch_request *req,
        tts_fetch_result *res);
```

where:

    req – Pointer to fetch request data.
    res – Pointer to fetch result data.

Such a user function should fetch a resource described in the request data (req) and fill all fields in the provided result data structure.

The function should return one of the following codes:

    TTS_FETCH_SUCCEEDED – Fetching of the resource has succeeded and the result data was filled appropriately.
    TTS_FETCH_USE_DEFAULT – The user function has failed to fetch the resource, but still internal tts_engine fetch routines should be used.
    TTS_FETCH_FAILED – Fetching of the resource has failed. This resource should not be fetched any more.
    TTS_FETCH_ABORT – Stop processing of the document immediately and return failure from currently called tts_streamer_start() or tts_streamer_synth().

A pointer to client fetching function must be passed as a fetch_function voice parameter, as described in section 4.1. Clients may also set their private data by means of fetch_user_data parameter, which will be passed as user_data field in tts_fetch_request structure.

The request data structure is defined as follows:

```c
typedef struct tts_fetch_request_struct
{
    void *user_data;
    int maxage;
    int maxstale;
    float timeout;
    const char *original_uri;
    const char *base_uri;
    const char *absolute_uri;
} tts_fetch_request;
```

where:

    user_data – Value of fetch_user_data voice parameter.
    maxage – Value of maxage SSML attribute, or -1 if unspecified.
    maxstale – Value of maxstale SSML attribute, or -1 if unspecified.
    timeout – Timeout in seconds. Read from timeout SSML attribute, or a default value.
    original_uri – URI of a resource, as specified in the document.
    base_uri – Base URI of the document, or value of base_uri voice parameter. Null if both these values are not set.
    absolute_uri – Value equal to original_uri if it is an absolute URI; or an absolute URI computed from base_uri and original_uri if base_uri is not Null and original_uri is a relative URI. Otherwise Null.

The result data structure is defined as follows:

```c
typedef struct tts_fetch_result_struct
{
    void *ptr;
    size_t length;
    char *mime_type;
    void (*free_func)(struct tts_fetch_result_struct *res);
    void *free_func_data;
} tts_fetch_result;
```

where:

    ptr – Pointer to a buffer with contents of the fetched resource.
    length – Length of the resource in bytes.
    mime_type – MIME type of the resource, or NULL if unknown or unspecified.
    free_func – Either NULL, or a pointer to a function, which will be called, once the result structure has been used. Pointer to the result structure will be passed as the sole argument to this function. That function should free all resources associated with all fields in this structure.
    free_func_data – Store here any additional data which might be needed while calling the user provided free function free_func.
