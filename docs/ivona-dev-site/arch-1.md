IVONA SDK embeds IVONA Text-to-Speech engine and provides all its functionality through IVONA proprietary API. SDK itself contains only logic of TTS. Voices and languages are delivered as external database files.

IVONA SDK uses voice and language database on the basis of user rights that are defined in certificate of authenticity file. This certificate is delivered independently from IVONA SDK installer. Certificate contains all information about functionalities available for end-user such as voices, maximum amount of threads, validity date etc.

In order to convert text to speech with the IVONA Text-to-Speech SDK, one must first create a tts_instance from a certificate of authenticity.
Then a tts_voice must be loaded from a dynamically loaded library and a database file. Various options may be set for the voice, depending on user needs. Finally, for each text to be synthesized, a tts_streamer must be created. The streamer does the synthesis and returns speech samples on the fly as soon as they are available.
