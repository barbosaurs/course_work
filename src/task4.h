#include <stddef.h>

typedef struct Sentence Sentence;
typedef struct Text Text;

int read_string(Sentence *string);

int replace_numbers_text(Text *text, const wchar_t *to);