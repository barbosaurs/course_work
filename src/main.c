#include <locale.h>
#include <wchar.h>

#include "structs.h"
#include "io.h"
#include "util.h"

int main(void){
    setlocale(LC_ALL, "C.UTF-8");
    print_header();
    int command;
    Text text = {0};
    if(wscanf(L"%d", &command) != 1){
        wprintf(L"Error: wrong command\n");
        return 0;
    }
    clean_buf();
    switch (command){
        case 0:
            if(read_text(&text) == 0){
                wprintf(L"Error: reading text\n");
                return 0;
            }
            print_text(&text);
            break;
        case 1:
            break;
        case 2:
            break;
        case 3:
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