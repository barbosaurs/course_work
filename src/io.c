#include "io.h"

#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>
#include <wctype.h>

#include "structs.h"
#include "util.h"

void print_header(void)
{
    wprintf(L"Course work for option 4.19, created by Arseniy Zinovev.\n");
}

void print_help(void)
{
    wprintf(L"0 - Print processed text\n");
    wprintf(L"1 - Replace \"Robin\" substring with \"I am Batman\"\n");
    wprintf(L"2 - Remove first word from each sentence\n");
    wprintf(L"3 - Sort by amount of three-letter words\n");
    wprintf(L"4 - Replace digits with input string\n");
    wprintf(L"5 - Sort DD/MM/YYYY and YYYY-MM-DD dates\n");
    wprintf(L"6 - Print help\n");
}

int read_text(Text *text)
{
    wint_t ch;
    wint_t prev_ch = L'\0';
    Sentence curr_sent = {0};
    while ((ch = getwchar()) != WEOF) {
        wchar_t char_to_append = ch;
        if (ch == L'\n' && prev_ch == L'\n') {
            break;
        }
        prev_ch = ch;
        if (curr_sent.length == 0 && iswspace(ch)) {
            continue;
        }
        if (ch == L'\n') {
            char_to_append = L' ';
        }
        if (append_char(&curr_sent, char_to_append) == 0) {
            free_text(text);
            free(curr_sent.chars);
            return 0;
        }

        if (ch == L'.' || ch == L'!' || ch == L'?') {
            if (curr_sent.length == 1) {
                free(curr_sent.chars);
                curr_sent = (Sentence){0};
                continue;
            }
            char is_same = 0;
            for (size_t i = 0; i < text->length; i++) {
                if (sentence_is_same(&text->sentences[i], &curr_sent)) {
                    is_same = 1;
                    break;
                }
            }
            if (is_same) {
                free(curr_sent.chars);
                curr_sent = (Sentence){0};

                continue;
            }
            if (append_sentence(text, &curr_sent) == 0) {
                free_text(text);
                free(curr_sent.chars);
                return 0;
            }
            curr_sent = (Sentence){0};
        }
    }
    if (curr_sent.chars != NULL) {
        free_text(text);
        free(curr_sent.chars);
        return 0;
    }
    if (text->length == 0) {
        free_text(text);
        return 0;
    }
    return 1;
}

void print_text(Text *text)
{
    for (size_t i = 0; i < text->length; i++) {
        wprintf(L"%ls\n", text->sentences[i].chars);
    }
}

int clean_buf(void)
{
    wint_t ch;
    while ((ch = getwchar()) != L'\n' && ch != WEOF) {
        if (!iswblank(ch)) {
            return 0;
        }
    }
    return 1;
}