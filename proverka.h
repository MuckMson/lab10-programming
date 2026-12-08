#ifndef PROVERKA_H
#define PROVERKA_H

#define MAX_WORD_LEN 32

typedef enum {
    LETTER_ABSENT = 0,   /* буквы нет в слове */
    LETTER_PRESENT = 1,  /* буква есть, но в другом месте */
    LETTER_CORRECT = 2   /* буква на своём месте */
} bukvaStatus;

typedef struct proverka {
    char bukva[MAX_WORD_LEN][8];
    bukvaStatus status[MAX_WORD_LEN];
    int word_len;
    int win;
} proverka;

proverka chek_guess(const char *sekret, const char *guess);

#endif
