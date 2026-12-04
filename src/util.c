#include "util.h"

#include <stdlib.h>
#include <stdint.h>
#include <wchar.h>
#include <wctype.h>

#include "structs.h"

int append_char(Sentence* sentence, wchar_t ch){
    if (sentence->length + 1 >= sentence->capacity){
        if (sentence->capacity > SIZE_MAX / (2 * sizeof(wchar_t))){
            return 0;
        }
        size_t new_capacity = sentence->capacity == 0 ? 16 : sentence->capacity * 2;
        wchar_t* new_chars = realloc(sentence->chars, new_capacity * sizeof(wchar_t));
        if (new_chars == NULL){
            return 0;
        }
        sentence->chars = new_chars;
        sentence->capacity = new_capacity;
    }
    sentence->chars[sentence->length++] = ch;
    sentence->chars[sentence->length] = L'\0';
    return 1;
}


int append_sentence(Text* text, Sentence* sentence){
    if (text->length >= text->capacity){
        if (text->capacity > SIZE_MAX / (2 * sizeof(Sentence))){
            return 0;
        }
        size_t new_capacity = text->capacity == 0 ? 4 : text->capacity * 2;
        Sentence* new_sentences = realloc(text->sentences, new_capacity * sizeof(Sentence));
        if (new_sentences == NULL){
            return 0;
        }
        text->sentences = new_sentences;
        text->capacity = new_capacity;
    }
    text->sentences[text->length++] = *sentence;
    return 1;
}

void free_text(Text* text){
    for(size_t i = 0; i < text->length; i++){
        free(text->sentences[i].chars);
    }
    free(text->sentences);
    text->sentences = NULL;
    text->capacity = 0;
    text->length = 0;
}


int wcsicmp(const wchar_t* a, const wchar_t* b){
    size_t len = wcslen(a);
    if (len != wcslen(b)){
        return 1;
    }
    for (int i = 0; i < len; i++){
        if (towlower(a[i]) != towlower(b[i])){
            return 1;
        }
    }
    return 0;
}


int sentence_is_same(const Sentence* a, const Sentence* b){
    if(wcsicmp(a->chars, b->chars)) {
        return 0;
    }
    return 1;
}