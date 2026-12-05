#include "task3.h"

#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>

#include "structs.h"
#include "util.h"

size_t count_words_of_length(const Sentence *sentence, size_t length)
{
    size_t words = 0;
    size_t i = 0;
    while (i < sentence->length && is_del(sentence->chars[i])) {
        i++;
    }
    while (i < sentence->length) {
        size_t word_len = 0;
        while (i < sentence->length && !is_del(sentence->chars[i])) {
            word_len++;
            i++;
        }
        if (word_len == length) {
            words++;
        }
        i++;
    }
    // wprintf(L"%ls: %zu\n", sentence->chars, words);
    return words;
}

int compare_sentences(const void *a, const void *b)
{
    Sentence *sent_a = (Sentence *)a;
    Sentence *sent_b = (Sentence *)b;
    size_t words_a = count_words_of_length(sent_a, 3);
    size_t words_b = count_words_of_length(sent_b, 3);
    if (words_a < words_b) {
        return 1;
    }
    if (words_a > words_b) {
        return -1;
    }
    if (sent_a->index > sent_b->index) {
        return 1;
    }
    if (sent_a->index < sent_b->index) {
        return -1;
    }
    return 0;
}

void sort_by_three_char_words(Text *text)
{
    qsort(text->sentences, text->length, sizeof(Sentence), compare_sentences);
}