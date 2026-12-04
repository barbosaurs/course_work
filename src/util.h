#ifndef UTIL_H
#define UTIL_H
#include <stddef.h>

typedef struct Sentence Sentence;
typedef struct Text Text;

int append_char(Sentence* sentence, wchar_t ch);

int append_sentence(Text* text, Sentence* sentence);

void free_text(Text* text);

int sentence_is_same(const Sentence* a, const Sentence* b);

#endif