Lexicon Overview

1. Introduction

Before a text is ready to undergo the process of synthesis, it must first be pre-processed to remove the ambiguities of the natural spoken language and convert some non standard words into their standard word representations. TTS systems work with text in everyday uses. Therefore, one may expect to come across certain symbols such as $ and %, acronyms such as IBM and FBI, orthographic abbreviations such as Mr. and etc, ordinals such as 1st and 3rd, and many more.

When converting these texts to speech, one has to use the pronunciation of the words rather than the orthographic symbols so that Mr. will be pronounced mister, 1st will be pronounced first, and so on.

The IVONA 2 Text-To-Speech system deals with the problems mentioned above in two stages at two different levels. Firstly, the text to-be-synthesized is being pre-processed by the IVONA regular expressions lexicon, described in this document. Secondly, what comes out of the lexicon undergoes a process of normalization, which is described separately for each language. 2. The IVONA Lexicon

The IVONA Lexicon is a complex text pre-parser enabling any text modification through the usage of Perl Compatible Regular Expressions (PCRE). The user has full control over the lexicon.

The main tasks of the lexicon are spelling out acronyms, expanding abbreviations, transscripting foreign words, converting special expressions (such as address, date, time, telephone number, units of measurement, etc.) to plain text as well as correcting and discarding punctuation marks.

The lexicon is an ordered set of rules. Each lexicon rule consists of a pattern string and a substitution string. Whenever the pattern matches a text fragment, then this text fragment will be replaced with the substitution string. The rules are matched to whole of the input text one after another. This means that a substitution from one rule may be further changed by the following rules.
2.1. The pattern string

The pattern string should be a valid regular expression, as accepted by the PCRE library (Perl-compatible regular expressions).

By default the match is done case-insensitively. In order to turn matching to case-sensitive, the option setting (?-i) should be used. This makes the following part of the regular expression being matched case-sensitively. It may be turned back again to case-insensitive with (?i).

Before being matched, the input text is being split into paragraphs at empty lines. The empty line including the following newline character belongs to the preceding paragraph. Each paragraph is processed separately with all the regular expressions.

The ^ and the $ anchors will match before the first character of a paragraph and after the last character of a paragraph respectively.

The . pattern matches any character except newline.

The character escapes (\b, \B, \d, \D, \s, \S, \w, \W) as well as named POSIX character sets ([[:alnum:]], [[:alpha:]], [[:digit:]], [[:graph:]], [[:lower:]], [[:print:]], [[:punct:]], [[:upper:]], [[:word:]]) always match all Unicode characters, not only ASCII.

For more information on the patterns, please search the Web for the manpages “pcresyntax” (brief cheat-sheet) and “pcrepattern” (detailed description).
2.2. The substitution string

The substitution string may include special character sequences which will be replaced accordingly:

    \\ — The backslash character (\).
    \0 — The whole matched text (capturing group number 0).
    \1..\9 — Reference to capturing group number 1 to 9.
    \{n} — Reference to capturing group number n (0 ≤ n &lt; 20).
    \a — The bell character (hex 07).
    \b — The backspace character (hex 08).
    \e — The escape character (hex 1b).
    \f — The form feed character (hex 0c).
    \n — The line feed character (hex 0a).
    \r — The carriage return character (hex 0d).
    \t — The horizontal tab character (hex 09).
    \v — The vertical tab character (hex 0b).
    \x{hex} — A Unicode character having the hexadecimal code point hex.

If the substitution string begins with and ends in , then it will be treated as an SSML subdocument, which will be put in place of the matched text. All the following lexicon rules will still be applied to text nodes within this SSML subdocument. 3. The IVONA Lexicon File Format

A lexicon file is a plain text file, in which each line defines one lexicon rule. Such lines consist of a pattern string, followed by whitespace, followed by substitution string. If either pattern or substitution strings have any whitespace characters, they must be put within double quotation marks. All double quotation marks within pattern and substitution strings must be escaped by prepending a backslash: \".

Empty lines, lines containing only whitespace, and lines starting with a hash character (#) are skipped.

If the file contains a byte order mark (BOM) as the first character encoded in UTF-8, UTF-16LE or UTF-16BE, then this encoding will be used for reading the file.

Otherwise, the character encoding of a lexicon file may be explicitly declared by a special string in the first line. For example, in order to explicitly declare that a file uses WINDOWS-1250 encoding, the first line of that file must be:

1

#& encoding=WINDOWS-1250

Replace WINDOWS-1250 in the above example with whatever is needed. Valid encodings here are: UTF-8, ISO-8859-X encoding family and Windows-125X encoding family.

If there is no character encoding definition in the first line or no byte order mark, then the file will be read in the application default character encoding, which is usually either UTF-8 (ivonacl, IVONA Embedded) or UTF-16 (IVONA SAPI Voices, JIvonaTTS).
3.1. Example of a lexicon file

1
2
3
4

#& encoding=ISO-8859-1

# this is a comment line

"\bFBI\b" "F B I"
\bie\. "that is"

1
2

# Use case-sensitive match

(?-i)\bGDP\b "gross domestic product"

1
2

# Read all numbers slowly

"[0-9]+" "<speak><prosody rate='slow'>\0</prosody></speak>"

1
2

# Remove unwanted characters from text:

[!?@#$%*&()] ""
