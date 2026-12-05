#include "util.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include <wctype.h>

#include "structs.h"

int append_char(Sentence *sentence, wchar_t ch)
{
    if (sentence->length + 1 >= sentence->capacity) {
        if (sentence->capacity > SIZE_MAX / (2 * sizeof(wchar_t))) {
            return 0;
        }
        size_t new_capacity = sentence->capacity == 0 ? 16 : sentence->capacity * 2;
        wchar_t *new_chars = realloc(sentence->chars, new_capacity * sizeof(wchar_t));
        if (new_chars == NULL) {
            return 0;
        }
        sentence->chars = new_chars;
        sentence->capacity = new_capacity;
    }
    sentence->chars[sentence->length++] = ch;
    sentence->chars[sentence->length] = L'\0';
    return 1;
}

int append_sentence(Text *text, Sentence *sentence)
{
    if (text->length >= text->capacity) {
        if (text->capacity > SIZE_MAX / (2 * sizeof(Sentence))) {
            return 0;
        }
        size_t new_capacity = text->capacity == 0 ? 4 : text->capacity * 2;
        Sentence *new_sentences = realloc(text->sentences, new_capacity * sizeof(Sentence));
        if (new_sentences == NULL) {
            return 0;
        }
        text->sentences = new_sentences;
        text->capacity = new_capacity;
    }
    sentence->index = text->length;
    text->sentences[text->length++] = *sentence;
    return 1;
}

void free_text(Text *text)
{
    for (size_t i = 0; i < text->length; i++) {
        free(text->sentences[i].chars);
    }
    free(text->sentences);
    text->sentences = NULL;
    text->capacity = 0;
    text->length = 0;
}

int wcsicmp(const wchar_t *a, const wchar_t *b)
{
    size_t len = wcslen(a);
    if (len != wcslen(b)) {
        return 1;
    }
    for (size_t i = 0; i < len; i++) {
        if (towlower(a[i]) != towlower(b[i])) {
            return 1;
        }
    }
    return 0;
}

int sentence_is_same(const Sentence *a, const Sentence *b)
{
    if (wcsicmp(a->chars, b->chars)) {
        return 0;
    }
    return 1;
}

int append_string(Sentence *sentence, const wchar_t *str)
{
    if (wcslen(str) == 0) {
        return 1;
    }
    for (size_t i = 0; str[i] != L'\0'; i++) {
        if (append_char(sentence, str[i]) == 0) {
            return 0;
        }
    }
    return 1;
}

int is_del(wchar_t ch)
{
    if (ch >= L'A' && ch <= L'Z') {
        return 0;
    }
    if (ch >= L'a' && ch <= L'z') {
        return 0;
    }
    if (ch >= L'А' && ch <= L'Я') {
        return 0;
    }
    if (ch >= L'а' && ch <= L'я') {
        return 0;
    }
    if (ch == L'ё' || ch == L'Ё') {
        return 0;
    }
    if (ch >= L'0' && ch <= L'9') {
        return 0;
    }
    wchar_t other_allowed[] = L"@$#№%^*_-";
    for (size_t i = 0; other_allowed[i] != '\0'; i++) {
        if (ch == other_allowed[i]) {
            return 0;
        }
    }
    return 1;
}

void remove_sentence_from_text(Text *text, size_t index)
{
    free(text->sentences[index].chars);
    for (size_t i = index; i < text->length; i++) {
        if (i + 1 == text->length) {
            text->sentences[i] = (Sentence){0};
            break;
        }
        text->sentences[i] = text->sentences[i + 1];
    }
    text->length--;
}

void lstrip_chars(Sentence *sentence, size_t amount)
{
    memmove(sentence->chars, sentence->chars + amount, (sentence->length - amount + 1) * sizeof(wchar_t));
    sentence->length -= amount;
}