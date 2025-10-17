3. TTS instance

TTS instance is an opaque structure declared as follows:

```c
typedef struct tts_instance_struct tts_instance;
```

3.1 Initialization

In the beginning, before any other calls to IVONA TTS, at least one instance must be created, using the following function:

```c
tts_instance *tts_create(void);
```

Concurrently as many instances as needed may be used. However, there is a limit on the total number of loaded certificates in the system, which is a few hundred.

On success a new tts_instance structure is returned. Once it is not used any more, it must be destroyed using tts_destroy().

On failure NULL is returned and appropriate error code and message string may be obtained by calls to tts_errno() and tts_errmsg(). Returned error code may be one of the following:

    TTS_STATUS_INTERNAL_ERROR – An internal error.

3.2 Loading certificates

Before using an instance, at least one certificate of authenticity must be loaded. The certificates may be loaded with tts_load_certificate_file() or tts_load_certificate(), declared as follows:

```c
typedef struct tts_certificate_struct tts_certificate;

const tts_certificate *tts_load_certificate_file(tts_instance *tts, const char *cert_path);
const tts_certificate *tts_load_certificate(tts_instance *tts, const char *cert_text);
```

where:

    tts – A valid TTS instance, created with tts_create().
    cert_path – Path to a signed certificate of authenticity.
    cert_text – Zero-terminated string with a signed certificate of authenticity.

tts_load_certificate() may be used if the certificate is already loaded in the memory. Otherwise, tts_load_certificate_file() is recommended.

It is possible to load more than one certificate to an instance. However, all of the certificates loaded to a single instance must match each other. Two certificates match if:

    they have different values of the Certificate-ID attribute,
    they may have different values of the Expiration-date, Num-threads and Voices attributes,
    all other certificate attributes are equal.

There is a limit on the total number of certificates loaded in the system, which is a few hundred.

It is not possible to unload individual certificates. All the certificates are unloaded automatically at tts_destroy().

On success, a pointer to an opaque structure is returned. This pointer may be later used as an argument to tts_certificate_get_single().

On failure NULL is returned and appropriate error code and message string may be obtained by calls to tts_errno() and tts_errmsg(). Returned error code may be one of the following:

    TTS_STATUS_CERTIFICATE_EXPIRED – Given certificate has already expired or system date is invalid.
    TTS_STATUS_INTERNAL_ERROR – Either there are too many tts_certificate structures running in the system, or some other error.
    TTS_STATUS_INVALID_ARGUMENT – Either passed tts or cert_text is NULL, or tts is not a valid tts_instance.
    TTS_STATUS_INVALID_CERTIFICATE – Missing certificate obligatory attribute, duplicate certificate attribute, invalid certificate attribute value, invalid certificate line, unsupported certificate comments, invalid certificate signature size or format, unexpected data after signature, missing certificate signature, signature does not match certificate text.
    TTS_STATUS_RANGE_ERROR – The certificate is valid, however it does not match one of the certificates already loaded to the instance.
    TTS_STATUS_SYSTEM_ERROR – Some operating system routine failed.

3.2.1 The old ways

There is a deprecated function, which both creates an instance and loads one certificate into it.

1

tts_instance *tts_init(const char *cert_text);

where:

    cert_text – string with a signed certificate of authenticity.

This function simply creates an instance with tts_create() and loads given certificate to that instance with tts_load_certificate().

On success, the new instance is returned.

On failure, this function returns NULL and ensures that the possibly created instance gets destroyed. Appropriate error code and message string may be obtained by calls to tts_errno() and tts_errmsg(). Returned error code may be one of the ones described in either tts_create() or tts_load_certificate().

3.3 Destruction

To destroy a TTS instance use the following function:

1

int tts_destroy(tts_instance \*tts);

where:

    tts – TTS instance to be destroyed. May be NULL.

This call frees all memory associated with given tts_instance. The instance must not be used any more.

If tts is null, this function does nothing.

An instance may be destroyed only after all voices and streamers using it have been destroyed.

On failure 0 is returned and appropriate error code and message string may be obtained by calls to tts_errno() and tts_errmsg(). Returned error code may be one of the following:

    TTS_STATUS_SYSTEM_ERROR – Some operating system routine failed.

3.4 Certificate attributes

Once a TTS instance is created and certificates have been loaded, it is possible to retrieve string values of all certificate attributes. These values may be easily obtained by the following functions:

```c
const char *tts_certificate_get(tts_instance *tts, const char *attr);
const char *tts_certificate_get_single(const tts_certificate *cert, const char *attr);
```

where:

    tts – TTS instance with at least one certificate loaded.
    cert – Handle to a certificate, returned from tts_load_certificate() or tts_load_certificate_file().
    attr – Name of a certificate attribute, case-sensitive.

Use tts_certificate_get_single() in order to get attribute values directly from a certificate. Use tts_certificate_get() in order to get attribute values from a merged certificate composed of all the certificates loaded to an instance. Actually, the caller may get different values only if there are at least two certificates loaded and only for those attributes, which may stay different in two matching certificates (see definition of matching certificates in 3.2). In those cases, tts_certificate_get() will return the following values:

    Certificate-ID – A space separated list of Certificate-ID‘s of all loaded certificates.
    Expiration-date – The soonest Expiration-date of all loaded certificates.
    Num-threads – The sum of all values of Num-threads in all loaded certificates. If any certificate has UNLIMITED, than that value will be used.
    Voices – A space separated list of all voices allowed by all the loaded certificates, without duplicates.

The caller must know the names of attributes he/she wants to get, as there is no way of retrieving a list of attribute names used. Also it is not possible to find the order of attributes in the certificate.

Attribute names are case-sensitive.

In case of failure, the functions returns NULL value, and error code and message string may be obtained by calls to tts_errno() and tts_errmsg(). Returned error code may be one of the following:

    TTS_STATUS_INVALID_ARGUMENT – Either tts is NULL or param_name is NULL or given attribute has not been set in the certificate.
