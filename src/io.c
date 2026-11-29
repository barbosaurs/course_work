#include "io.h"
#include <stdio.h>
#include "structs.h"
#include <stdlib.h>
#include <limits.h>
#include <stdint.h>
#include <wctype.h>

void print_header(){
    wprintf(L"Course work for option 5.19, created by Arseniy Zinovev.\n");
}

void print_help(){
    wprintf(L"0 - Print text\n");
    wprintf(L"1 - Print text\n");
    wprintf(L"2 - Print text\n");
    wprintf(L"3 - Print text\n");
    wprintf(L"0 - Print text\n");
    wprintf(L"0 - Print text\n");
    wprintf(L"0 - Print text\n");
}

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
    if (text->length == text->capacity){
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


int read_text(Text* text){
    wint_t ch;
    wchar_t prev_ch = L'\0';
    Sentence curr_sent = {0};
    while ((ch = getwchar()) != WEOF){
        wchar_t char_to_append = ch;
        if (ch == L'\n' && prev_ch == L'\n'){
            break;
        }
        prev_ch = ch;
        if (curr_sent.length == 0 && iswspace(ch)){
            continue;
        }
        if(ch == L'\n'){
            char_to_append = L' ';
        }
        if(append_char(&curr_sent, char_to_append) == 0){
            free_text(text);
            free(curr_sent.chars);
            return 0;
        }
        
        if (ch == L'.' || ch == L'!' || ch == L'?'){
            if(curr_sent.length == 1){
                free(curr_sent.chars);
                curr_sent = (Sentence){0};
                continue;
            }
            if(append_sentence(text, &curr_sent) == 0){
                free_text(text);
                free(curr_sent.chars);
                return 0;
            }
            curr_sent = (Sentence){0};
        }
    }
    if (curr_sent.chars != NULL){
        free(curr_sent.chars);
    }
    return 1;
}