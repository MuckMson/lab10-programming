#ifndef DRAW_H
#define DRAW_H

#include "proverka.h"
#include "scores.h"

/* Максимальная длина слова в байтах UTF-8 (с запасом). */
#define MAX_GUESS_BYTES 64

/* Количество букв на виртуальной клавиатуре. */
#define KEYBOARD_LEN 33

typedef struct Style {
    const char *WRONG_GUESS;
    const char *ALMOST_GUESS;
    const char *GREAT_GUESS;

    char BORDERS;
} Style;

extern Style Classic;

void DefineStyleClassic(void);

/* Вспомогательные экранные функции. */
void draw_clear(void);
void draw_title(void);
void draw_main_menu(const Score *stats);
void draw_game_header(int attempt, int max_attempts, int word_len);
void draw_rules(void);
void draw_stats(const Score *stats);
void draw_notice(const char *message);

/* Игровое поле и клавиатура. */
void draw_board(char guesses[][MAX_GUESS_BYTES],
                int checks[][MAX_WORD_LEN],
                int filled,
                int word_len,
                int max_attempts,
                int show_active);

void draw_keyboard(const int status[KEYBOARD_LEN]);

/* Работа со статусами клавиатуры. */
int keyboard_index(const char *letter);
void keyboard_reset(int status[KEYBOARD_LEN]);
void keyboard_update(int status[KEYBOARD_LEN], const char *guess,
                     const int check[], int len);

/* Совместимость с первой версией модуля отрисовки. */
void render(char word[], int wordLen, int check[], Style style);

#endif
