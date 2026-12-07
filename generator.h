#include <wchar.h>
#ifndef GENERATOR_H
#define GENERATOR_H

typedef struct
{ 
    char **words;
    int word_count;
    int word_len;
} otbor_t ;


int load_otbor_t(otbor_t *dict, const char *filename, int target_len);
char *get_random_word(const otbor_t *dict);
int bukva_v_slove(const otbor_t *dict, const char *guess);
void free_otbor_t(otbor_t *dict);

#endif