
#ifndef PROVERKA_H
#define PROVERKA_H

#define MAX_WORD_LEN 32

typedef enum {
    LETTER_ABSENT = 0,
    LETTER_PRESENT = 1,
    LETTER_CORRECT = 2
} bukvaStatus;

typedef struct
{ 
    char bukva[MAX_WORD_LEN][8];
    bukvaStatus status[MAX_WORD_LEN];
    int word_len;
    int win;
} proverka ;

proverka chek_guess(const char *sekret, const char *guess);


#endif