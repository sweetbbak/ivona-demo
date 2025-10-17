7. Version
   tts_engine library enables returning its own version string:

```c
const char *tts_vendor_tag();
```

A pointer to a static string is returned. Do not try to free it.

Also, there is a convenience macrodefinition to use at compile time, as in the following example for version 1.4.17:

```c
#define IVONA_TTS_VERSION 0x00010411
```

It is an unsigned number with least significant byte holding revision number, second least significant byte holding minor version number, and third least significant byte holding major version number.
