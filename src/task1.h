#include <stddef.h>

typedef struct Sentence Sentence;
typedef struct Text Text;

int replace_substring_in_sentence(Sentence *sentence, const wchar_t *from,
                                  const wchar_t *to);

int replace_substring_in_text(Text *text, const wchar_t *from,
                              const wchar_t *to);