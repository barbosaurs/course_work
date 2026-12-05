#include "task2.h"

#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include <stdio.h>

#include "util.h"
#include "structs.h"


void remove_first_word(Sentence* sentence){
    char past_first_word = 0;
    size_t i = 0;
    while (i < sentence->length && is_del(sentence->chars[i])) {
        i++;
    }

    for(; i < sentence->length; i++){
        if (is_del(sentence->chars[i])){
            past_first_word = 1;
        }
        if ((past_first_word && !is_del(sentence->chars[i])) || (past_first_word && i + 1 == sentence->length)){
            memmove(sentence->chars, sentence->chars + i, (sentence->length - i + 1) * sizeof(wchar_t));
            sentence->length -= i;
            break;
        }
    }
}

void remove_first_words_in_text(Text* text){
    size_t i = 0;
    while(i < text->length){
        remove_first_word(&text->sentences[i]);
        if(text->sentences[i].length == 1){
            remove_sentence_from_text(text, i);
            continue;
        }
        i++;
    }
}