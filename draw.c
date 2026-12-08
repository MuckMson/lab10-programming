#include "draw.h"

#include <stdio.h>
#include <string.h>

/* ---------- ANSI-цвета ---------- */
#define RESET       "\033[0m"
#define BOLD        "\033[1m"
#define DIM         "\033[2m"
#define CYAN        "\033[96m"
#define YELLOW      "\033[93m"
#define WHITE       "\033[97m"

#define BG_GREEN    "\033[42m\033[30m"
#define BG_YELLOW   "\033[43m\033[30m"
#define BG_GRAY     "\033[100m\033[97m"

Style Classic;

void DefineStyleClassic(void) {
    Classic.WRONG_GUESS  = BG_GRAY;
    Classic.ALMOST_GUESS = BG_YELLOW;
    Classic.GREAT_GUESS  = BG_GREEN;
    Classic.BORDERS      = '#';
}

/* ---------- UTF-8 ---------- */

static int utf8_char_len(unsigned char c) {
    if (c < 0x80)        return 1;
    if ((c >> 5) == 0x6) return 2;
    if ((c >> 4) == 0xE) return 3;
    return 4;
}

static int utf8_count(const char *s) {
    int n = 0;
    while (*s) {
        if (((unsigned char)*s & 0xC0) != 0x80) {
            n++;
        }
        s++;
    }
    return n;
}

static const char *status_color(int status) {
    switch (status) {
        case 1:  return Classic.WRONG_GUESS;
        case 2:  return Classic.ALMOST_GUESS;
        case 3:  return Classic.GREAT_GUESS;
        default: return "";
    }
}

/* ---------- Общие элементы ---------- */

void draw_clear(void) {
    printf("\033[2J\033[H");
}

static void box_line(const char *left, const char *middle,
                     const char *right, int width) {
    printf("  %s%s", CYAN, left);
    for (int i = 0; i < width; i++) {
        printf("%s", middle);
    }
    printf("%s%s\n", right, RESET);
}

static void box_text(const char *text, int width) {
    int len   = utf8_count(text);
    int left  = (width - len) / 2;
    int right = width - len - left;

    if (left < 0)  left = 0;
    if (right < 0) right = 0;

    printf("  %s║%s", CYAN, RESET);
    for (int i = 0; i < left; i++)  putchar(' ');
    printf("%s", text);
    for (int i = 0; i < right; i++) putchar(' ');
    printf("%s║%s\n", CYAN, RESET);
}

void draw_title(void) {
    const int width = 50;

    printf("\n");
    box_line("╔", "═", "╗", width);
    printf("  %s║%s", CYAN, RESET);
    printf("%*s%sW O R D L E%s%*s", 17, "", BOLD WHITE, RESET, 22, "");
    printf("%s║%s\n", CYAN, RESET);
    box_text("угадай слово из 5 букв за 6 попыток", width);
    box_line("╚", "═", "╝", width);
}

void draw_main_menu(const Score *stats) {
    int percent = stats->games > 0 ? stats->wins * 100 / stats->games : 0;

    draw_title();

    printf("\n  %sОчки:%s %-5d  %sПобед:%s %d/%d (%d%%)  %sСерия:%s %d %s(рекорд %d)%s\n\n",
           BOLD, RESET, stats->score,
           BOLD, RESET, stats->wins, stats->games, percent,
           BOLD, RESET, stats->streak, DIM, stats->best_streak, RESET);

    printf("   %s[1]%s  Играть\n",      CYAN, RESET);
    printf("   %s[2]%s  Статистика\n",  CYAN, RESET);
    printf("   %s[3]%s  Правила\n",     CYAN, RESET);
    printf("   %s[4]%s  Сбросить прогресс\n", CYAN, RESET);
    printf("   %s[0]%s  Выход\n\n",     CYAN, RESET);
}

void draw_game_header(int attempt, int max_attempts, int word_len) {
    draw_title();
    printf("\n  Слово из %s%d%s букв   %s|%s   попытка %s%d%s/%d   %s|%s   %sq%s — в меню\n\n",
           BOLD, word_len, RESET,
           DIM, RESET,
           BOLD, attempt, RESET, max_attempts,
           DIM, RESET,
           YELLOW, RESET);
}

void draw_rules(void) {
    draw_title();

    printf("\n  %sПРАВИЛА ИГРЫ%s\n", BOLD, RESET);
    printf("  %s──────────────────────────────────────────────%s\n\n", DIM, RESET);

    printf("   • Компьютер загадывает русское слово из 5 букв.\n");
    printf("   • У вас есть 6 попыток, чтобы его угадать.\n");
    printf("   • После каждой попытки буквы подсвечиваются:\n\n");
    printf("       %s ЗЕЛЁНЫЙ %s  — буква стоит на своём месте\n", BG_GREEN, RESET);
    printf("       %s ЖЁЛТЫЙ  %s  — буква есть, но в другом месте\n", BG_YELLOW, RESET);
    printf("       %s СЕРЫЙ   %s  — такой буквы в слове нет\n\n", BG_GRAY, RESET);
    printf("   • Принимаются только слова из словаря %swords.txt%s.\n", CYAN, RESET);
    printf("   • Введите %sq%s во время игры, чтобы вернуться в меню.\n", YELLOW, RESET);
}

void draw_stats(const Score *stats) {
    int percent = stats->games > 0 ? stats->wins * 100 / stats->games : 0;

    draw_title();

    printf("\n  %sСТАТИСТИКА%s\n", BOLD, RESET);
    printf("  %s──────────────────────────────────────────────%s\n\n", DIM, RESET);

    printf("   %sОчки:%s ................ %d\n", BOLD, RESET, stats->score);
    printf("   %sСыграно партий:%s ....... %d\n", BOLD, RESET, stats->games);
    printf("   %sПобед:%s ................ %d (%d%%)\n", BOLD, RESET, stats->wins, percent);
    printf("   %sТекущая серия:%s ........ %d\n", BOLD, RESET, stats->streak);
    printf("   %sЛучшая серия:%s ......... %d\n", BOLD, RESET, stats->best_streak);
    printf("   %sЛучший раунд:%s ......... %d очков\n", BOLD, RESET, stats->best_round);
}

void draw_notice(const char *message) {
    if (message != NULL && message[0] != '\0') {
        printf("\n   %s! %s%s\n", YELLOW, message, RESET);
    }
}

/* ---------- Игровое поле ---------- */

static void board_separator(const char *left, const char *middle,
                            const char *right, int cells) {
    printf("      %s%s", CYAN, left);
    for (int i = 0; i < cells; i++) {
        printf("───");
        if (i < cells - 1) {
            printf("%s", middle);
        }
    }
    printf("%s%s\n", right, RESET);
}

void draw_board(char guesses[][MAX_GUESS_BYTES],
                int checks[][MAX_WORD_LEN],
                int filled,
                int word_len,
                int max_attempts,
                int show_active) {
    board_separator("┌", "┬", "┐", word_len);

    for (int row = 0; row < max_attempts; row++) {
        printf("   %s%d%s  %s│%s", DIM, row + 1, RESET, CYAN, RESET);

        const char *p = guesses[row];

        for (int col = 0; col < word_len; col++) {
            int is_filled = row < filled;

            if (is_filled && p != NULL && *p != '\0') {
                int n = utf8_char_len((unsigned char)*p);
                const char *color = status_color(checks[row][col]);

                printf("%s %.*s %s", color, n, p, RESET);
                p += n;
            } else {
                printf("%s · %s", DIM, RESET);
                if (p != NULL && *p != '\0') {
                    p += utf8_char_len((unsigned char)*p);
                }
            }
            printf("%s│%s", CYAN, RESET);
        }

        int is_active = show_active && row == filled;
        if (is_active) {
            printf("  %s←%s", YELLOW, RESET);
        }
        printf("\n");

        if (row < max_attempts - 1) {
            board_separator("├", "┼", "┤", word_len);
        }
    }

    board_separator("└", "┴", "┘", word_len);
}

/* ---------- Клавиатура ---------- */

static const char *const KEYBOARD_ROWS[3][12] = {
    { "й", "ц", "у", "к", "е", "н", "г", "ш", "щ", "з", "х", "ъ" },
    { "ф", "ы", "в", "а", "п", "р", "о", "л", "д", "ж", "э", ""   },
    { "я", "ч", "с", "м", "и", "т", "ь", "б", "ю", "ё", "",  ""   }
};

static const int KEYBOARD_ROW_LEN[3] = { 12, 11, 10 };
static const int KEYBOARD_ROW_OFFSET[3] = { 0, 12, 23 };

int keyboard_index(const char *letter) {
    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < KEYBOARD_ROW_LEN[row]; col++) {
            if (strcmp(KEYBOARD_ROWS[row][col], letter) == 0) {
                return KEYBOARD_ROW_OFFSET[row] + col;
            }
        }
    }
    return -1;
}

void keyboard_reset(int status[KEYBOARD_LEN]) {
    for (int i = 0; i < KEYBOARD_LEN; i++) {
        status[i] = 0;
    }
}

void keyboard_update(int status[KEYBOARD_LEN], const char *guess,
                     const int check[], int len) {
    const char *p = guess;

    for (int i = 0; i < len && p != NULL && *p != '\0'; i++) {
        int n = utf8_char_len((unsigned char)*p);
        char letter[8] = {0};

        if (n >= (int)sizeof(letter)) {
            n = (int)sizeof(letter) - 1;
        }
        memcpy(letter, p, (size_t)n);

        int index = keyboard_index(letter);
        if (index >= 0 && index < KEYBOARD_LEN && check[i] > status[index]) {
            status[index] = check[i];
        }

        p += n;
    }
}

void draw_keyboard(const int status[KEYBOARD_LEN]) {
    printf("\n   %sКЛАВИАТУРА%s\n", DIM, RESET);

    for (int row = 0; row < 3; row++) {
        printf("    ");

        if (row == 1) {
            printf("  ");
        } else if (row == 2) {
            printf("    ");
        }

        for (int col = 0; col < KEYBOARD_ROW_LEN[row]; col++) {
            int index = KEYBOARD_ROW_OFFSET[row] + col;
            const char *letter = KEYBOARD_ROWS[row][col];
            const char *color  = status_color(status[index]);

            if (color[0] == '\0') {
                color = WHITE;
            }

            printf("%s %s %s ", color, letter, RESET);
        }
        printf("\n");
    }
}

/* ---------- Совместимость с первой версией ---------- */

void render(char word[], int wordLen, int check[], Style style) {
    const char *p = word;

    for (int i = 0; i < wordLen && p != NULL && *p != '\0'; i++) {
        int n = utf8_char_len((unsigned char)*p);
        const char *color;

        switch (check[i]) {
            case 1:  color = style.WRONG_GUESS;  break;
            case 2:  color = style.ALMOST_GUESS; break;
            case 3:  color = style.GREAT_GUESS;  break;
            default: color = "";
        }

        printf("%s%.*s%s ", color, n, p, RESET);
        p += n;
    }
    printf("\n");
}
