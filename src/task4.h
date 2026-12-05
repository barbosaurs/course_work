#include <stddef.h>

typedef struct Sentence Sentence;
typedef struct Text Text;

int read_string(Sentence* string);

void replace_numbers_text(Text* text, const wchar_t* to);