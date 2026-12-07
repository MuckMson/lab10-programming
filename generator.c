#include "generator.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int utf8_strlen(const char *s) {
    int len = 0;
    while (*s) {
        if ((*s & 0xC0) != 0x80) {
            len++;
        }
        s++;
    }
    return len;
}

int load_otbor_t(otbor_t *dict, const char *filename, int target_len) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        return 0;
    }

    dict->words = NULL;
    dict->word_count = 0;
    dict->word_len = target_len;

    char buffer[128];
    int capacity = 64;
    dict->words = (char **)malloc(capacity * sizeof(char *));

    while (fscanf(f, "%127s", buffer) == 1) {
        if (utf8_strlen(buffer) == target_len) {
            if (dict->word_count >= capacity) {
                capacity *= 2;
                dict->words = (char **)realloc(dict->words, capacity * sizeof(char *));
            }
            dict->words[dict->word_count] = (char *)malloc(strlen(buffer) + 1);
            strcpy(dict->words[dict->word_count], buffer);
            dict->word_count++;
        }
    }

    fclose(f);
    return dict->word_count > 0;
}