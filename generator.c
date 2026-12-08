#include "generator.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int utf8_strlen(const char *s) {
    int len = 0;
    while (*s) {
        if (((unsigned char)*s & 0xC0) != 0x80) {
            len++;
        }
        s++;
    }
    return len;
}

int load_otbor_t(otbor_t *dict, const char *filename, int target_len) {
    if (dict == NULL || filename == NULL || target_len <= 0) {
        return 0;
    }

    dict->words = NULL;
    dict->word_count = 0;
    dict->word_len = target_len;

    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        return 0;
    }

    int capacity = 64;
    dict->words = (char **)malloc((size_t)capacity * sizeof(char *));
    if (dict->words == NULL) {
        fclose(f);
        return 0;
    }

    char buffer[128];
    while (fscanf(f, "%127s", buffer) == 1) {
        if (utf8_strlen(buffer) != target_len) {
            continue;
        }

        if (dict->word_count >= capacity) {
            int new_capacity = capacity * 2;
            char **grown = (char **)realloc(dict->words,
                                            (size_t)new_capacity * sizeof(char *));
            if (grown == NULL) {
                break;
            }
            dict->words = grown;
            capacity = new_capacity;
        }

        size_t size = strlen(buffer) + 1;
        dict->words[dict->word_count] = (char *)malloc(size);
        if (dict->words[dict->word_count] == NULL) {
            break;
        }

        memcpy(dict->words[dict->word_count], buffer, size);
        dict->word_count++;
    }

    fclose(f);

    if (dict->word_count == 0) {
        free(dict->words);
        dict->words = NULL;
        return 0;
    }

    return 1;
}

char *get_random_word(const otbor_t *dict) {
    if (dict == NULL || dict->word_count == 0) {
        return NULL;
    }
    return dict->words[rand() % dict->word_count];
}

int bukva_v_slove(const otbor_t *dict, const char *guess) {
    if (dict == NULL || guess == NULL) {
        return 0;
    }

    for (int i = 0; i < dict->word_count; i++) {
        if (strcmp(dict->words[i], guess) == 0) {
            return 1;
        }
    }
    return 0;
}

void free_otbor_t(otbor_t *dict) {
    if (dict == NULL) {
        return;
    }

    for (int i = 0; i < dict->word_count; i++) {
        free(dict->words[i]);
    }
    free(dict->words);

    dict->words = NULL;
    dict->word_count = 0;
    dict->word_len = 0;
}
