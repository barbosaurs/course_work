#include "task5.h"

#include <wchar.h>
#include <wctype.h>
#include <stdint.h>
#include <stdlib.h>

#include "util.h"
#include "structs.h"


int is_date_real(const Date* date){
    int day = date->day;
    int month = date->month;
    int year = date->year;

    char is_leap = 0;
    if(year % 4 == 0){
        is_leap = 1;
        if(year % 100 == 0){
            is_leap = 0;
            if (year % 400 == 0){
                is_leap = 1;
            }
        }
    }
    int max_days = 31;
    if(month == 2){
        if(is_leap){
            max_days = 29;
        }else{
            max_days = 28;
        }
    }
    if(month == 4 || month == 6 || month == 9 || month == 11){
        max_days = 30;
    }
    if(month >= 1 && month <= 12 && day <= max_days && year > 0 && day > 0){
        return 1;
    }
    return 0;
}


int parse_date(Sentence* word, Date* date){
    date->string = (Sentence){0};
    append_string(&date->string, word->chars);
    date->string.capacity = word->capacity;
    date->string.length = word->length;
    size_t len = wcslen(date->string.chars);
    
    if (len != 10){
        free(date->string.chars);
        return 0;
    }
    if(word->chars[4] == L'-' && word->chars[7] == L'-'){
        if(iswdigit(date->string.chars[0]) && iswdigit(date->string.chars[1]) && iswdigit(date->string.chars[2]) && iswdigit(date->string.chars[3]) 
        && iswdigit(date->string.chars[5]) && iswdigit(date->string.chars[6]) && iswdigit(date->string.chars[8]) && iswdigit(date->string.chars[9])){
            date->year += (date->string.chars[0] - L'0') * 1000;
            date->year += (date->string.chars[1] - L'0') * 100;
            date->year += (date->string.chars[2] - L'0') * 10;
            date->year += (date->string.chars[3] - L'0');
            
            date->month += (date->string.chars[5] - L'0') * 10;
            date->month += (date->string.chars[6] - L'0');

            date->day += (date->string.chars[8] - L'0') * 10;
            date->day += (date->string.chars[9] - L'0');
            if(is_date_real(date)){
                return 1;
            }
        }
    }

    if(word->chars[2] == L'/' && word->chars[5] == L'/'){
        if(iswdigit(word->chars[0]) && iswdigit(word->chars[1]) && iswdigit(word->chars[3]) && iswdigit(word->chars[4]) 
        && iswdigit(word->chars[6]) && iswdigit(word->chars[7]) && iswdigit(word->chars[8]) && iswdigit(word->chars[9])){
            date->year += (word->chars[6] - L'0') * 1000;
            date->year += (word->chars[7] - L'0') * 100;
            date->year += (word->chars[8] - L'0') * 10;
            date->year += (word->chars[9] - L'0');
            
            date->month += (word->chars[3] - L'0') * 10;
            date->month += (word->chars[4] - L'0');

            date->day += (word->chars[0] - L'0') * 10;
            date->day += (word->chars[1] - L'0');
            if(is_date_real(date)){
                return 1;
            }
        }
    }
    free(date->string.chars);
    return 0;
}


int append_date(Dates* dates, Date* date){
    if (dates->length >= dates->capacity){
        if (dates->capacity > SIZE_MAX / (2 * sizeof(Date))){
            return 0;
        }
        size_t new_capacity = dates->capacity == 0 ? 4 : dates->capacity * 2;
        Date* new_dates = realloc(dates->arr, new_capacity * sizeof(Date));
        if (new_dates == NULL){
            return 0;
        }
        dates->arr = new_dates;
        dates->capacity = new_capacity;
    }
    date->index = dates->length;
    dates->arr[dates->length++] = *date;
    return 1;
}


void free_dates(Dates* dates){
    for(size_t i = 0; i < dates->length; i++){
        free(dates->arr[i].string.chars);
    }
    free(dates->arr);
    dates->arr = NULL;
    dates->capacity = 0;
    dates->length = 0;
}


int find_dates(Text* text, Dates* dates){
    for(size_t i = 0; i < text->length; i++){
        Sentence word = {0};
        
        for(size_t j = 0; j < text->sentences[i].length; j++){
            if(!is_del(text->sentences[i].chars[j]) || text->sentences[i].chars[j] == L'/'){
                if(append_char(&word, text->sentences[i].chars[j]) == 0){
                    if(word.length > 0){
                        free(word.chars);
                    }
                    return 0;
                }
            }
            if((is_del(text->sentences[i].chars[j]) && text->sentences[i].chars[j] != L'/') && word.length > 0){
                Date date = {0};
                
                if(parse_date(&word, &date) == 1){
                    if(append_date(dates, &date) == 0){
                        free(word.chars);
                        free_dates(dates);
                        free(date.string.chars);
                        return 0;
                    }
                }
                free(word.chars);
                word = (Sentence){0};
            }
        }
        free(word.chars);
    }
    return 1;
}

int compare_dates(const void* a, const void* b){
    Date* date_a = (Date*)a;
    Date* date_b = (Date*)b;
    if(date_a->year > date_b->year){
        return 1;
    }
    if(date_a->year < date_b->year){
        return -1;
    }
    if(date_a->month > date_b->month){
        return 1;
    }
    if(date_a->month < date_b->month){
        return -1;
    }
    if(date_a->day > date_b->day){
        return 1;
    }
    if(date_a->day < date_b->day){
        return -1;
    }
    if(date_a->index > date_b->index){
        return 1;
    }
    if(date_a->index < date_b->index){
        return -1;
    }
    return 0;
}

void print_dates(Dates* dates){
    for(size_t i = 0; i < dates->length; i++){
        wprintf(L"%ls\n", dates->arr[i].string.chars);
    }
}
