#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>

#include "io.h"
#include "structs.h"
#include "util.h"

#include "task1.h"
#include "task2.h"
#include "task3.h"
#include "task4.h"
#include "task5.h"

int main(void)
{
    setlocale(LC_ALL, "C.UTF-8");
    print_header();
    int command;
    Text text = {0};
    Dates dates = {0};
    Sentence string = {0};
    if (wscanf(L"%d", &command) != 1) {
        fprintf(stderr, "Error: wrong command\n");
        return 0;
    }
    if (clean_buf() == 0) {
        fprintf(stderr, "Error: wrong command\n");
        return 0;
    }
    switch (command) {
        case 0:
            if (read_text(&text) == 0) {
                fprintf(stderr, "Error: reading text\n");
                return 0;
            }
            print_text(&text);
            break;
        case 1:
            if (read_text(&text) == 0) {
                fprintf(stderr, "Error: reading text\n");
                return 0;
            }
            if (replace_substring_in_text(&text, L"Robin", L"I am Batman") == 0) {
                fprintf(stderr, "Error: replacing substring\n");
                free_text(&text);
                return 0;
            }
            print_text(&text);
            break;
        case 2:
            if (read_text(&text) == 0) {
                fprintf(stderr, "Error: reading text\n");
                return 0;
            }
            remove_first_words_in_text(&text);
            print_text(&text);
            break;
        case 3:
            if (read_text(&text) == 0) {
                fprintf(stderr, "Error: reading text\n");
                return 0;
            }
            sort_by_three_char_words(&text);
            print_text(&text);
            break;
        case 4:
            if (read_string(&string) == 0) {
                fprintf(stderr, "Error: reading string\n");
                return 0;
            }
            if (read_text(&text) == 0) {
                free(string.chars);
                fprintf(stderr, "Error: reading text\n");
                return 0;
            }
            if (replace_numbers_text(&text, string.chars) == 0) {
                fprintf(stderr, "Error: replacing numbers\n");
                free(string.chars);
                free_text(&text);
                return 0;
            }
            print_text(&text);
            free(string.chars);
            break;
        case 5:
            if (read_text(&text) == 0) {
                fprintf(stderr, "Error: reading text\n");
                return 0;
            }
            if (find_dates(&text, &dates) == 0) {
                fprintf(stderr, "Error: finding dates\n");
                free_text(&text);
                return 0;
            }
            qsort(dates.arr, dates.length, sizeof(Date), compare_dates);
            print_dates(&dates);
            free_dates(&dates);
            break;
        case 6:
            print_help();
            break;
        default:
            fprintf(stderr, "Error: wrong command\n");
    }
    free_text(&text);
    return 0;
}