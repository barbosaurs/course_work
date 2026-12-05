#include "task4.h"

#include <wchar.h>
#include <wctype.h>
#include <stdlib.h>

#include "structs.h"
#include "util.h"

int read_string(Sentence* string){
    wint_t ch;
    while ((ch = getwchar()) != WEOF){
        if (ch == L'\n'){
            if(string->length == 0){
                string->chars = calloc(1, sizeof(wchar_t));
            }
            break;
        }
        if(append_char(string, ch) == 0){
            free(string->chars);
            return 0;
        }
    }
    return 1;
}

void strip_spaces(Sentence* sentence){
    size_t i = 0;
    while(iswspace(sentence->chars[i])){
        i++;
    }
    lstrip_chars(sentence, i);
}

int replace_numbers_in_sentence(Sentence* sentence, const wchar_t* to){
     Sentence new_sentence;
     new_sentence = (Sentence){0};
     size_t i = 0;
     while(i < sentence->length){
        
        if(sentence->chars[i] >= L'0' && sentence->chars[i] <= L'9'){
            if(append_string(&new_sentence, to) == 0){
                free(new_sentence.chars);
                return 0;
            }
            i++;
            continue;
        }
        if(append_char(&new_sentence, sentence->chars[i]) == 0){
            free(new_sentence.chars);
            return 0;
        }
        i++;
     }
     free(sentence->chars);
     *sentence = new_sentence;
     return 1;
}

void replace_numbers_text(Text* text, const wchar_t* to){
    for(size_t i = 0; i < text->length; i++){
        replace_numbers_in_sentence(&text->sentences[i], to);
        strip_spaces(&text->sentences[i]);
    }
}