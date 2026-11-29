#include "structs.h"
#include <locale.h>
#include "io.h"

int main(void){
    setlocale(LC_ALL, "C.UTF-8");
    Text text = {0};
    read_text(&text);
    return 0;
}