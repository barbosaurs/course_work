#include "task1.h"

#include <wchar.h>
#include <stdlib.h>

#include "util.h"
#include "structs.h"

int replace_substring_in_sentence(Sentence* sentence, const wchar_t* from, const wchar_t* to){
     Sentence new_sentence;
     new_sentence = (Sentence){0};
     size_t i = 0;
     size_t fromlen = wcslen(from);
     while(i < sentence->length){
        
        if(wcsstr(&sentence->chars[i], from) == &sentence->chars[i]){
            if(append_string(&new_sentence, to) == 0){
                free(new_sentence.chars);
                return 0;
            }
            i += fromlen;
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


int replace_substring_in_text(Text* text, const wchar_t* from, const wchar_t* to){
    for(size_t i = 0; i < text->length; i++){
        if(replace_substring_in_sentence(&text->sentences[i], from, to) == 0){
            return 0;
        }
    }
    return 1;
}