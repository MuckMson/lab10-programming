#include "proverka.h"

#include <string.h>

static int utf8_char_bytes(unsigned char c) {
    if ((c & 0xE0) == 0xC0) return 2;
    if ((c & 0xF0) == 0xE0) return 3;
    if ((c & 0xF8) == 0xF0) return 4;
    return 1;
}

static int split_utf8_letters(const char *str,
                              char out_letters[MAX_WORD_LEN][8]) {
    int count = 0;
    int i = 0;

    while (str[i] != '\0' && count < MAX_WORD_LEN) {
        int char_bytes = utf8_char_bytes((unsigned char)str[i]);

        /* Не выходим за границу строки на случай битого UTF-8. */
        for (int k = 1; k < char_bytes; k++) {
            if (str[i + k] == '\0') {
                char_bytes = k;
                break;
            }
        }

        if (char_bytes > 7) {
            char_bytes = 7;
        }

        memcpy(out_letters[count], &str[i], (size_t)char_bytes);
        out_letters[count][char_bytes] = '\0';

        i += char_bytes;
        count++;
    }
    return count;
}

proverka chek_guess(const char *sekret, const char *guess) {
    proverka res;
    char secret_letters[MAX_WORD_LEN][8];
    int secret_used[MAX_WORD_LEN] = {0};

    memset(&res, 0, sizeof res);

    int len = split_utf8_letters(sekret, secret_letters);
    int guess_len = split_utf8_letters(guess, res.bukva);

    res.word_len = len;
    res.win = (len > 0 && guess_len == len);

    for (int i = 0; i < len; i++) {
        res.status[i] = LETTER_ABSENT;

        if (i < guess_len && strcmp(res.bukva[i], secret_letters[i]) == 0) {
            res.status[i] = LETTER_CORRECT;
            secret_used[i] = 1;
        } else {
            res.win = 0;
        }
    }

    for (int i = 0; i < len && i < guess_len; i++) {
        if (res.status[i] == LETTER_CORRECT) {
            continue;
        }

        for (int j = 0; j < len; j++) {
            if (!secret_used[j] &&
                strcmp(res.bukva[i], secret_letters[j]) == 0) {
                res.status[i] = LETTER_PRESENT;
                secret_used[j] = 1;
                break;
            }
        }
    }

    return res;
}
