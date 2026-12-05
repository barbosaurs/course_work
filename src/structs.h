#ifndef CW_STRUCTS_H
#define CW_STRUCTS_H

#include <wchar.h>

typedef struct Sentence {
    wchar_t* chars;
    size_t length;
    size_t capacity;
} Sentence;


typedef struct Text {
    Sentence* sentences;
    size_t length;
    size_t capacity;
} Text;

typedef struct Date{
    int day;
    int month;
    int year;
    Sentence string;
} Date;

typedef struct Dates{
    Date* arr;
    size_t length;
    size_t capacity;
} Dates;

#endif