#ifndef IO_H
#define IO_H

typedef struct Text Text;

void print_header(void);

void print_help(void);

int read_text(Text* text);

void print_text(Text* text);

void clean_buf(void);

#endif