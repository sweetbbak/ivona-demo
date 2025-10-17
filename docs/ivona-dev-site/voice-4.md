4. The Voice

Voice representation in TTS:

```c
struct tts_voice_lib_struct {
const char *name; // voice full name (UTF-8)
const char *language; // voice language name (in English, UTF-8)
const char *lang_codes; // supported languages (BCP 47 space-separated)
const char *gender; // voice gender "Male" or "Female"
const char *lector; // lector name (UTF-8)
const char *version; // voice version
const void *vox_internals;
const void *vox_data;
const char \*lector_ascii; // lector name (ASCII)
};
typedef struct tts_voice_lib_struct tts_voice_lib;

struct tts_dict_entry_struct {
char *rule;
char *change_with;
void *rule_data;
void *extra;
char \*dict_id;
};
typedef struct tts_dict_entry_struct tts_dict_entry;

struct tts_voice_struct {
tts_instance *tts; // instance in which the voice was created
const tts_voice_lib *voice; // pointer to voice library
const char *vox_name; // vox file name
int sample_rate; // voice sample rate [Hz]
tts_dict_entry \*\*dict; // lexicon rules
void *voice_feats;
void \*voice_specific;
};
typedef struct tts_voice_struct tts_voice;
```

The tts_voice_lib structure keeps data read from the voice library. The voice is required to create a streamer.

To load a voice library use the following thread-safe function:

```c
tts_voice *tts_load_voice(tts_instance *tts, const char *lib_path, const char *vox_path);
```

where:

    tts – TTS instance.
    lib_path – Path to voice library to be loaded.
    vox_path – Path to voice vox database to be loaded. The vox database contains audio related data. vox_path may be NULL, in which case a default vox file name for given voice library will be used.

The tts_load_voice() function creates in memory the tts_voice structure, including pointer to data loaded from the voice library. Using fields of tts_voice_lib different data can be read, including: voice name, version, and lector name. Most strings there are encoded in UTF-8. For convenience the lector name is stored twice: once in UTF-8 and once in ASCII. This will make a difference when the voice name contains non-ASCII characters, as for example Pen?©lope, for which the ASCII version would be stored without the accent as Penelope.

Apart from the two files, to which paths are passed directly to tts_load_voice(), there is also one more file that will be loaded, the language data file. It is not possible to pass directly the path to the language data file. The language data file’s name is fixed and will be generated from voice’s name and language code. Firstly, a name like lang_LANG_VOICE.dat will be tried. Secondly, a name like lang_LANG.dat will be tried. For example, for the American English voice called Kendra the searched files will be in order
lang_en_us_kendra.dat and lang_en_us.dat. Only the first file found will be loaded. This language database file will be searched for in the same directory as the voice vox database file.

In case of failure, the function returns NULL value, and error code and message string may be obtained by calls to tts_errno() and tts_errmsg(). Returned error code may be one of the following:

    TTS_STATUS_CERTIFICATE_EXPIRED – Certificate for given instance has already expired.
    TTS_STATUS_CERTIFICATE_LIMIT – Certificate for given instance does not allow using this voice.
    TTS_STATUS_INVALID_ARGUMENT – Either tts or lib_path is NULL.
    TTS_STATUS_LOAD_VOICE_ERROR – Failed to load the voice.
    TTS_STATUS_SYSTEM_ERROR – Some operating system routine failed.

When the voice is not needed any more, it should be unloaded using function:

```c
int tts_unload_voice(tts_voice \*v);
```

where:

    v – representation of the voice to be unloaded; may be NULL.

Returns 1 on success and 0 on failure. In case of failure use tts_errno() and tts_errmsg() to get error code and error message string. Returned error code may be one of the following:

    TTS_STATUS_SYSTEM_ERROR – Some operating system routine failed.

Remember to have the voice loaded as long as it is used by any streamer!

4.1 Speech synthesis parameters

The user-programmer is able to change some of the synthesis parameters with the function:

```c
int tts_voice_param(tts_voice *v, const char *command, void \*io_val);
```

where:

    v – voice instance of which parameter is to be changed,
    command – parameter change command,
    io_val – pointer to the value of the command to be set/get.

Returns 1 on success and 0 on failure. In case of failure use tts_errno() and tts_errmsg() to get error code and error message string. Returned error code may be one of the following:

    TTS_STATUS_CERTIFICATE_LIMIT – The certificate of authenticity constraints would be violated. Reported when setting input_type to "application/ssml+xml" and the certificate does not enable Extension-SSML.
    TTS_STATUS_INVALID_ARGUMENT – Either v or command is NULL, or value of command is invalid.
    TTS_STATUS_RANGE_ERROR – Attempted to set a value out of range.

This function is not thread-safe.

The most important parameter controlling the function tts_voice_param() is command parameter having the following syntax:

1

action:parameter_name:value_type

where:

    action – can have two values:
        "set" – set a new value for the parameter,
        "get" – read the current value of the parameter,
    parameter_name – is the parameter name to which action refers to (see list below),
    value_type – can have four distinct values:
        "min" – minimum value of the parameter,
        "max" – maximum value of the parameter,
        "def" – default value / value given in address passed in io_val parameter (action="set") or current value (action="get"),
        "" (empty) – get or set current current value of the parameter.

4.1.1 Integer parameters

The following parameters accept io_val of type const int* when setting and int* when getting the value.

    volume – Volume level of output speech. Changing this parameter affects only the voice, not the system sound mixer.
    dur_stretch – Enables change of generated speech duration stretch, i.e. speed change. The lower value provides the quicker speech.
    max_sentence_length – Maximum sentence length in characters. Sentences longer than this value will be broken into multiple sentences. The break point will chosen in the following order:

        at last soft break punctuation mark (a comma, colon, or semicolon) within limit,
        at last whitespace character within limit,
        a single word longer than max_sentence_length will be broken into multiple words, each in a separate sentence.


    The default value is 1000.
    max_word_length – Maximum length of a word in characters. Words longer than this value will be broken into multiple words. The default value is 100.

    The value of max_word_length is limited by the value of max_sentence_length voice parameter. When max_word_length is greater than max_sentence_length, then the value of max_word_length is discarded and max_sentence_length is used instead.
    sentence_break – Length of pauses between logical sentences in milliseconds. The default is 400ms.
    paragraph_break – Length of pauses between logical paragraphs in milliseconds. The default is 650ms.

    Use of the value of paragraph_break is limited by the value of sentence_break voice parameter. When paragraph_break is less than sentence_break, then the value of paragraph_break is discarded and sentence_break is used instead.

4.1.2 String parameters

The following parameters accept io_val of type const char\*\* when either setting or getting the value.

When setting, io_val must be a pointer to a zero-terminated const char\* string. Such strings are being copied, so client may dispose or overwrite his string immediately once tts_voice_param exits.

When getting, \*io_val will be set to a pointer to internal zero-terminated string buffer. This pointer is valid only until next call to any of tts_engine functions. Clients should copy the string if they intend to use it later.

    dict_insert_id – Regular expressions lexicon rule source identifier. Whenever a new rule is inserted either with tts_dict_insert() or tts_dict_load(), then this parameter will be used as a value for the rule’s dict_id attribute.
    input_type – MIME type of input text to be synthesized. Valid values are:
        "" (empty) – Autodetect (this is the default value).
        "text/plain" – Plain text in character encoding as specified by text_encoding voice parameter.
        "application/ssml+xml" – Speech Synthesis Markup Language (SSML).
    text_encoding – Define user text encoding. IVONA assumes, that this encoding is used for input passed to tts_streamer_start() and in lexicon rules created with tts_dict_insert().

    Valid values are: "UTF-8", "UTF-16", "UTF-16LE", "UTF-16BE", ISO 8859 encodings ("ISO-8859-1" up to "ISO-8859-16", except 12), Windows encodings ("WINDOWS-1250" up to "WINDOWS-1258"). Encoding names are case-insensitive.

    Some alternative encoding names are allowed, for example the ISO-8859-15 encoding may be specified as "ISO-8859-15", "ISO8859-15", "ISO_8859-15", "LATIN-9" or "LATIN9"; equivalents of "WINDOWS-1250" are "WINDOWS1250" and "CP1250"; "UTF-8" may be specified as "UTF8"; and so on. However, use of these alternative names is deprecated and might be removed in the future.

    The default user encoding is UTF-8.
    base_uri – (SSML input only) Default document base URI for documents which haven’t got the "xml:base" attribute on the root "speak" element.

    This is used for constructing absolute URI’s from relative URI’s of external resources such as audio files and lexicons.

4.1.3 Other parameters

    fetch_function – (SSML input only) Client-supported function used to fetch external audio and lexicon resources. Passed argument must be of type tts_fetch_func*. Use of this function is further explained in section 6.5.
    fetch_user_data – (SSML input only) The void* user data argument, which is passed to a fetch function. Passed argument must be of type void**. Use of this parameter is further explained in section 6.5.

Examples

Examples of tts_voice_param() function call:

```c
int p;
const char \*s;

/_ reading to the variable p the current volume level _/
tts_voice_param(voice, "get:volume", &p);

/_ reading to the variable p the maximum volume level allowed _/
tts_voice_param(voice, "get:volume:max", &p);

/_ default duration stretch setting _/
tts_voice_param(voice, "set:dur_stretch:def", 0);

/_ setting duration stretch to 50 _/
p = 50;
tts_voice_param(voice, "set:dur_stretch", &p);

/_ setting input text encoding to ISO 8859-2_/
s = "ISO-8859-2";
tts_voice_param(voice, "set:text_encoding", &s);
```

4.2 The IVONA regular expressions lexicon

The IVONA regular expressions lexicon is a complex text pre-parser enabling any text modification through the usage of Perl Compatible Regular Expressions (PCRE).

The lexicon is an ordered set of rules.

Each lexicon rule consists of a pattern string and a substitution string. Whenever the pattern matches a text fragment, then this text fragment will be replaced with the substitution string.
The rules are matched to whole of the input text one after another. This means that a substitution from one rule may be further changed by the following rules.

Please refer to lexicon.html for more information.

4.2.1 Structure

The pointer to the rules list is a part of tts_voice_struct structure and the elements of the list (the rules) are defined as follows:

```c
struct tts* dict_entry_struct {
    char *rule; /* the pattern string (always in UTF-8) */
    char *change_with; /* the substitution string (always in UTF-8) */
    void *rule_data;
    void *extra;
    char *dict_id;
};
typedef struct tts_dict_entry_struct tts_dict_entry;
```

The rule and change_with fields store the pattern string and the substitution string respectively.
The meaning of these strings is described in the previous subsection. The strings are null-terminated and always encoded in UTF-8.

The attributes rule_data and extra store internal data.

The dict_id attribute is assigned at rule insertion (either with tts_dict_load() or tts_dict_insert()) and is determined by the value of dict_insert_id parameter of the voice. This attribute is used only in tts_dict_save().

Clients may not modify attributes of a rule. If a rule is to be changed, then one should use tts_dict_remove() followed by tts_dict_insert().

There are five functions for managing the lexicon of a voice.

These functions are not thread-safe.

The function tts_dict_save() may be called anytime. However, all the other functions may be called only if there are no streamers synthesizing with given voice.

4.2.2 tts_dict_insert

```c
int tts_dict_insert(tts_voice *v, const char *rule, const char \*change_with,
int index);
```

The first one, allows to add rules to the lexicon of voice v. The last parameter index sets the position of the rule on the list. This is important, since the order of rules matters – they are executed sequentially form the list of voice v. If index is less than 0 or exceeds number of entries, then the rule is added at the end of list.

It is assumed that rule and change_with are in current user character encoding, as defined by text_encoding parameter of the voice.

The dict_id attribute of the new rule will be assigned as current value of the dict_insert_id parameter of the voice.

In case of success, the function returns the number of rules present on the voice list. Otherwise it returns -1, and tts_errno() and tts_errmsg() may be used to get error code and error message string.

Returned error code may be one of the following:

    TTS_STATUS_FORMAT_ERROR – Given rule does not compile as a valid regular expression.
    TTS_STATUS_INVALID_ARGUMENT – v is NULL.

4.2.3 tts_dict_remove

1

int tts_dict_remove(tts_voice \*v, int index);

This one removes the rule from the index position on the list of voice v. In case of success, the function returns the number of rules left on the voice list. Otherwise it returns -1, and tts_errno() and tts_errmsg() may be used to get error code and error message string.

Returned error code may be one of the following:

    TTS_STATUS_INVALID_ARGUMENT – v is NULL.
    TTS_STATUS_RANGE_ERROR – index is less than 0 or not less than number of entries.

4.2.4 tts_dict_save

```c
int tts_dict_save(tts_voice *v, const char *filename, const char *dict_id);
```

Writes the lexicon of the voice v to a text file.

The last parameter dict_id selects which rules to save. If dict_id is NULL or an empty string, then all regular expressions lexicon rules of the voice will be saved to the file. Otherwise, if dict_id is not NULL, then only those rules will be saved, for which the value of the attribute dict_id equals the parameter dict_id passed to this function.

Returns 1 on success and -1 on failure. In case of failure use tts_errno() and tts_errmsg() to get error code and error message string.

Returned error code may be one of the following:

    TTS_STATUS_INVALID_ARGUMENT – Either v or filename is NULL.
    TTS_STATUS_SYSTEM_ERROR – Failed opening or reading from file.

4.2.5 tts_dict_load

1

int tts_dict_load(tts_voice *v, const char *filename);

Reads a lexicon from a given file, and adds its entries to voice v.

If the file neither has byte order mark as the first character nor declares its character encoding in the first line, then the character encoding as defined by text_encoding parameter of the voice is used. tts_dict_load() will fail if specified character encoding is not understood.

For each rule loaded from a file the dict_id attribute will be assigned as current value of the dict_insert_id parameter of the voice.

In case of success, the function returns the number of rules loaded. Otherwise it returns -1, and tts_errno() and tts_errmsg() may be used to get error code and error message string.

Whenever tts_dict_load() encounters an invalid line, or the regular expression fails to compile, such information is recorded, but the function continues reading until the end of file or until at least 100 errors have occurred. Only then the function will signal error condition (return -1) and set error code to TTS_STATUS_FORMAT_ERROR. In this case, calling tts_dict_num_entries() before and after loading the lexicon may be used in order to obtain the number of valid rules, which have been added.

If given filename begins with "file://" or "http://", then this argument is interpreted as a URL and fetched using the same routines as for external SSML document resources, as described in section 6.5.

Otherwise, the filename is interpreted as a path to a local file, either relative to current working directory or absolute.

Returned error code may be one of the following:

    TTS_STATUS_FORMAT_ERROR – Either encoding defined in the first line of the lexicon file is not supported, or at least one incorrect line in lexicon file.
    TTS_STATUS_INVALID_ARGUMENT – Either v or filename is NULL.
    TTS_STATUS_SYSTEM_ERROR – Failed to fetch, open or read from a file.
    TTS_STATUS_USER_ABORTED – Operation aborted by client. Returned when a user provided fetch function returns TTS_FETCH_ABORT.

4.2.6 tts_dict_cleanup

```c
void tts_dict_cleanup(tts_voice \*v);
```

Removes all the rules from the lexicon of the voice v.

4.2.7 Convenience

The lexicon list of rules is always terminated with a NULL pointer, which allows the following piece of code to write to standard output the whole contents of a lexicon:

```c
tts_dict_entry **e;
for(e = v->dict; *e; ++e)
    printf("%s -> %s\n", (*e)->rule, (*e)->change_with);
```

For additional convenience, the following macro is defined:

```c
#define tts_dict_num_entries(V) tts_dict_insert(V, NULL, NULL, 0)
```

which returns the number of lexicon rules in a voice.

4.3 Permanent PLS lexicon

Apart from IVONA regular expressions lexicon, it is possible to use lexicons, as defined by the Pronunciation Lexicon Specification (PLS) Version 1.0, a W3C Recommendation. These lexicons may be used in two ways.

    They may be used on a per-document basis, if referenced from the synthesized SSML documents. Such lexicons are applied only to contents of the "<lookup>" elements.
    They may also be loaded for a voice, and then used globally for all documents synthesized with that voice. Such global PLS lexicons are applied to both plain text and SSML documents as if these were surrounded with "<lookup>"…"</lookup>".

This section explains the use of permanent PLS lexicons defined on a per-voice basis.

Please note, that PLS lexicons are accepted only if the certificate of authenticity enables Extension-SSML.

4.3.1 Load

In order to load a permanent PLS lexicon for a voice, please use the following function:

```c
int tts_pls_load(tts_voice *v, const char *filename);
```

where:

    v – Voice, for which the lexicon will be loaded.
    filename – Null-terminated string with either local filename or a URL.

    If filename begins with "file://" or "http://", then this argument is interpreted as a URL and fetched using the same routines as for external SSML document resources, as described in section 6.5.

    Otherwise, the filename is interpreted as a path to a local file, either relative to current working directory or absolute.

On success, this function returns a positive integer, which is a PLS lexicon identifier. This identifier is unique among all PLS lexicons loaded for the same voice. The returned identifier should be stored by the client if he or she would need to unload particular PLS lexicons at a later time.

It is possible, that only a part of the lexicon has been loaded, but not all of it because of some error. In this case the function returns a positive integer as after a successful load. However, tts_errno() will return a status other than TTS_STATUS_OK.

On failure, this function returns -1 and tts_errno() and tts_errmsg() may be used in order to get the error code and error message string. Returned error code may be one of the following:

    TTS_STATUS_CERTIFICATE_LIMIT – The certificate of authenticity does not enable Extension-SSML.
    TTS_STATUS_FORMAT_ERROR – The file is not a valid PLS lexicon file.
    TTS_STATUS_INVALID_ARGUMENT – Either v or filename is NULL.
    TTS_STATUS_SYSTEM_ERROR – Failed to fetch, open or read from a file.
    TTS_STATUS_USER_ABORTED – Operation aborted by client. Returned when a user provided fetch function returns TTS_FETCH_ABORT.

This function is not thread-safe. Call this function only if there are no streamers synthesizing with given voice.

The sooner a PLS lexicon is loaded for a voice, the higher priority it has while processing input documents.

4.3.2 Unload

In order to unload a PLS lexicon, previously loaded for a voice, please use the following function:

```c
int tts_pls_unload(tts_voice *v, int id);
```

where:

    v – Voice, from which the lexicon will be unloaded.
    id – PLS lexicon identifier, as returned from tts_pls_load().

The function returns 1 if referenced PLS lexicon has been unloaded.

It may return 0 if there is no PLS lexicon loaded for the voice, having given identifier.

On failure, this function returns -1 and tts_errno() and tts_errmsg() may be used in order to get the error code and error message string. The only possible error code is:

    TTS_STATUS_INVALID_ARGUMENT – v is NULL.

This function is not thread-safe. Call this function only if there are no streamers synthesizing with given voice.

All PLS lexicons are unloaded automatically at voice unload, so it is not necessary to explicitly unload them.
