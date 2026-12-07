#include "proverka.h"
#include <string.h>

static int split_utf8_letters(const char *str, char out_latters[MAX_WORD_LEN][8]) {
    int count = 0;
    int i = 0;

    while (str[i] != '\0' && count < MAX_WORD_LEN) {
        int char_bytes  =1;
        unsigned char c = (unsigned char)str[i];

        if ((c & 0xE0) == 0xC0) char_bytes = 2;
        else if ((c & 0xF0) == 0xE0) char_bytes = 3;
        else if ((c & 0xF8) == 0xF0) char_bytes = 4;

        strncpy(out_latters[count], &str[i], char_bytes);
        out_latters[count][char_bytes] = '\0';

        i += char_bytes;
        count++;
    }
    return count;
}

proverka chek_guess(const char *sekret, const char *guess) {
    proverka res;
    char secret_letters[MAX_WORD_LEN][8];
    int secret_used[MAX_WORD_LEN] = {0};

    int len = split_utf8_letters(sekret, secret_letters);
    split_utf8_letters(guess, res.bukva);
    res.word_len = len;
    res.win = 1;

    for (int i = 0; i < len; i++) {
        res.status[i] = LETTER_ABSENT;
        if (strcmp(res.bukva[i], secret_letters[i]) == 0) {
            res.status[i] = LETTER_CORRECT;
            secret_used[i] = 1;
        } else {
            res.win = 0;
        }
    }

    for (int i = 0; i < len; i++) {
        if (res.status[i] == LETTER_CORRECT) {
            continue;
        }
        for (int j = 0; j < len; j++) {
            if (!secret_used[j] && strcmp(res.bukva[i], secret_letters[j]) == 0) {
                res.status[i] = LETTER_PRESENT;
                secret_used[j] = 1;
                break;
            }
        }
    }

    return res;
}