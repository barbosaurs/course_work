#include <locale.h>
#include <stdio.h>
#include <wchar.h>

#include "structs.h"
#include "io.h"
#include "util.h"

#include "task1.h"
#include "task2.h"
#include "task3.h"


int main(void){
    setlocale(LC_ALL, "C.UTF-8");
    print_header();
    int command;
    Text text = {0};
    if(wscanf(L"%d", &command) != 1){
        fprintf(stderr, "Error: wrong command\n");
        return 0;
    }
    clean_buf();
    switch (command){
        case 0:
            if(read_text(&text) == 0){
                fprintf(stderr, "Error: reading text\n");
                return 0;
            }
            print_text(&text);
            break;
        case 1:
            if(read_text(&text) == 0){
                fprintf(stderr, "Error: reading text\n");
                return 0;
            }
            replace_substring_in_text(&text, L"Robin", L"I am Batman");
            print_text(&text);
            break;
        case 2:
            if(read_text(&text) == 0){
                fprintf(stderr, "Error: reading text\n");
                return 0;
            }
            remove_first_words_in_text(&text);
            print_text(&text);
            break;
        case 3:
            if(read_text(&text) == 0){
                fprintf(stderr, "Error: reading text\n");
                return 0;
            }
            sort_by_three_char_words(&text);
            print_text(&text);
            break;
        case 4:
            break;
        case 5:
            break;
        case 6:
            print_help();
            break;
        default:
            wprintf(L"Error: wrong command\n");
    }
    free_text(&text);
    return 0;
}