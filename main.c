#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#include "draw.h"
#include "generator.h"
#include "proverka.h"
#include "scores.h"

#define WORDS_FILE      "words.txt"
#define SCORES_FILE     "scores.txt"
#define WORD_LEN        5       /* длина слова в буквах */
#define MAX_ATTEMPTS    6
#define WIN_POINTS      100     /* очки за победу */
#define BONUS_PER_LEFT  10      /* бонус за каждую неиспользованную попытку */
#define STRICT_DICT     1       /* 1 — принимать только слова из words.txt */
#define INPUT_SIZE      128

#define ROUND_QUIT  (-1)
#define ROUND_LOSE  0
#define ROUND_WIN   1

/* ---------- Работа со строками ---------- */

static int count_letters(const char *s) {
    int n = 0;
    for (; *s; s++) {
        if (((unsigned char)*s & 0xC0) != 0x80) {
            n++;
        }
    }
    return n;
}

/* Приводит русский текст к нижнему регистру, ё -> е. */
static void normalize_guess(char *s) {
    for (unsigned char *p = (unsigned char *)s; *p; p++) {
        if (*p == 0xD0 && p[1]) {
            unsigned char n = p[1];

            if (n == 0x81) {
                p[1] = 0xB5;                 /* Ё -> е */
            } else if (n >= 0x90 && n <= 0x9F) {
                p[1] = n + 0x20;             /* А-П -> а-п */
            } else if (n >= 0xA0 && n <= 0xAF) {
                p[0] = 0xD1;                 /* Р-Я -> р-я */
                p[1] = n - 0x20;
            }
            p++;
        } else if (*p == 0xD1 && p[1]) {
            if (p[1] == 0x91) {              /* ё -> е */
                p[0] = 0xD0;
                p[1] = 0xB5;
            }
            p++;
        }
    }
}

/* Только строчные русские буквы а-я (после normalize_guess). */
static int is_russian(const char *s) {
    const unsigned char *p = (const unsigned char *)s;

    if (*p == '\0') {
        return 0;
    }

    while (*p) {
        if (p[0] == 0xD0 && p[1] >= 0xB0 && p[1] <= 0xBF) {
            p += 2;
        } else if (p[0] == 0xD1 && p[1] >= 0x80 && p[1] <= 0x8F) {
            p += 2;
        } else {
            return 0;
        }
    }
    return 1;
}

/* Читает строку, убирает пробелы по краям и хвост слишком длинной строки.
   Возвращает 0 при EOF. */
static int read_line(char *buf, size_t size) {
    if (size == 0 || fgets(buf, (int)size, stdin) == NULL) {
        return 0;
    }

    size_t len = strlen(buf);

    if (len > 0 && buf[len - 1] == '\n') {
        buf[--len] = '\0';
    } else {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
            /* выбрасываем остаток строки */
        }
    }

    while (len > 0 &&
           (buf[len - 1] == '\r' || buf[len - 1] == ' ' || buf[len - 1] == '\t')) {
        buf[--len] = '\0';
    }

    char *start = buf;
    while (*start == ' ' || *start == '\t') {
        start++;
    }
    if (start != buf) {
        memmove(buf, start, strlen(start) + 1);
    }

    return 1;
}

static int already_guessed(char guesses[][MAX_GUESS_BYTES],
                           int count, const char *word) {
    for (int i = 0; i < count; i++) {
        if (strcmp(guesses[i], word) == 0) {
            return 1;
        }
    }
    return 0;
}

/* ---------- Один раунд ---------- */

static int play_round(const otbor_t *dict, const char *secret,
                      int *attempts_used, int interactive) {
    char guesses[MAX_ATTEMPTS][MAX_GUESS_BYTES] = {{0}};
    int  checks[MAX_ATTEMPTS][MAX_WORD_LEN] = {{0}};
    int  keyboard[KEYBOARD_LEN];
    char input[INPUT_SIZE];
    char error[256] = "";

    keyboard_reset(keyboard);

    int result = ROUND_LOSE;
    int attempt = 1;

    while (attempt <= MAX_ATTEMPTS) {
        if (interactive) {
            draw_clear();
        }

        draw_game_header(attempt, MAX_ATTEMPTS, WORD_LEN);
        draw_board(guesses, checks, attempt - 1,
                   WORD_LEN, MAX_ATTEMPTS, 1);
        draw_keyboard(keyboard);
        draw_notice(error);

        printf("\n  Ваш вариант: ");
        fflush(stdout);

        if (!read_line(input, sizeof input)) {
            *attempts_used = attempt - 1;
            return ROUND_QUIT;
        }

        if (strcmp(input, "q") == 0 || strcmp(input, "Q") == 0 ||
            strcmp(input, "й") == 0 || strcmp(input, "Й") == 0) {
            *attempts_used = attempt - 1;
            return ROUND_QUIT;
        }

        normalize_guess(input);

        if (!is_russian(input) || count_letters(input) != WORD_LEN) {
            snprintf(error, sizeof error,
                     "Нужно слово ровно из %d русских букв.", WORD_LEN);
            continue;
        }

        if (already_guessed(guesses, attempt - 1, input)) {
            snprintf(error, sizeof error,
                     "Это слово вы уже вводили — попытка не тратится.");
            continue;
        }

        if (STRICT_DICT && !bukva_v_slove(dict, input)) {
            snprintf(error, sizeof error,
                     "Такого слова нет в словаре — попытка не тратится.");
            continue;
        }

        proverka res = chek_guess(secret, input);

        snprintf(guesses[attempt - 1], MAX_GUESS_BYTES, "%s", input);

        for (int i = 0; i < res.word_len; i++) {
            checks[attempt - 1][i] = (int)res.status[i] + 1;
        }

        keyboard_update(keyboard, guesses[attempt - 1],
                        checks[attempt - 1], res.word_len);

        error[0] = '\0';

        if (res.win) {
            *attempts_used = attempt;
            result = ROUND_WIN;
            break;
        }

        attempt++;
    }

    if (result == ROUND_LOSE) {
        *attempts_used = MAX_ATTEMPTS;
    }

    /* Показываем итоговое поле с последней попыткой. */
    if (interactive) {
        draw_clear();
    }
    draw_game_header(*attempts_used, MAX_ATTEMPTS, WORD_LEN);
    draw_board(guesses, checks, *attempts_used,
               WORD_LEN, MAX_ATTEMPTS, 0);
    draw_keyboard(keyboard);

    return result;
}

/* ---------- Пауза между экранами ---------- */

static void wait_enter(int interactive) {
    if (!interactive) {
        return;
    }

    char tmp[16];

    printf("\n  %sНажмите Enter, чтобы продолжить...%s", "\033[2m", "\033[0m");
    fflush(stdout);
    (void)read_line(tmp, sizeof tmp);
}

/* ---------- Главное меню ---------- */

int main(void) {
    otbor_t dict = {0};
    char input[INPUT_SIZE];
    char notice[256] = "";

    srand((unsigned)time(NULL));
    DefineStyleClassic();

    if (!load_otbor_t(&dict, WORDS_FILE, WORD_LEN)) {
        fprintf(stderr,
                "Не удалось загрузить слова из %s.\n"
                "Проверьте, что файл существует и содержит слова из %d букв.\n",
                WORDS_FILE, WORD_LEN);
        free_otbor_t(&dict);
        return 1;
    }

    Score score = load_scores(SCORES_FILE);

    int interactive = isatty(fileno(stdin)) && isatty(fileno(stdout));
    int running = 1;

    while (running) {
        if (interactive) {
            draw_clear();
        }

        draw_main_menu(&score);
        draw_notice(notice);

        printf("\n  Выбор: ");
        fflush(stdout);

        if (!read_line(input, sizeof input)) {
            break;
        }

        notice[0] = '\0';

        if (strcmp(input, "1") == 0) {
            const char *secret = get_random_word(&dict);

            if (secret == NULL) {
                snprintf(notice, sizeof notice,
                         "В словаре нет слов подходящей длины.");
                continue;
            }

            int used = 0;
            int result = play_round(&dict, secret, &used, interactive);

            if (result == ROUND_QUIT) {
                snprintf(notice, sizeof notice, "Игра прервана.");
                continue;
            }

            int gained = 0;

            score.games++;

            if (result == ROUND_WIN) {
                gained = WIN_POINTS +
                         BONUS_PER_LEFT * (MAX_ATTEMPTS - used);

                score.streak++;
                score.score += gained;
                score.wins++;

                if (score.streak > score.best_streak) {
                    score.best_streak = score.streak;
                }
                if (gained > score.best_round) {
                    score.best_round = gained;
                }

                printf("\n  %sПОБЕДА!%s Слово «%s» угадано с %d-й попытки. +%d очков.\n",
                       "\033[92m", "\033[0m", secret, used, gained);
            } else {
                score.streak = 0;

                printf("\n  %sПоражение.%s Было загадано слово: %s%s%s\n",
                       "\033[91m", "\033[0m",
                       "\033[1m", secret, "\033[0m");
            }

            write_scores(score, SCORES_FILE);
            wait_enter(interactive);

        } else if (strcmp(input, "2") == 0) {
            if (interactive) {
                draw_clear();
            }
            draw_stats(&score);
            wait_enter(interactive);

        } else if (strcmp(input, "3") == 0) {
            if (interactive) {
                draw_clear();
            }
            draw_rules();
            wait_enter(interactive);

        } else if (strcmp(input, "4") == 0) {
            printf("\n  Сбросить весь прогресс? (y/N): ");
            fflush(stdout);

            if (!read_line(input, sizeof input)) {
                break;
            }

            if (strcmp(input, "y") == 0 || strcmp(input, "Y") == 0 ||
                strcmp(input, "д") == 0 || strcmp(input, "Д") == 0) {
                score = (Score){0, 0, 0, 0, 0, 0};
                write_scores(score, SCORES_FILE);
                snprintf(notice, sizeof notice, "Прогресс сброшен.");
            } else {
                snprintf(notice, sizeof notice, "Сброс отменён.");
            }

        } else if (strcmp(input, "0") == 0 ||
                   strcmp(input, "q") == 0 ||
                   strcmp(input, "Q") == 0 ||
                   strcmp(input, "exit") == 0) {
            running = 0;

        } else {
            snprintf(notice, sizeof notice,
                     "Нет такого пункта меню. Введите 1, 2, 3, 4 или 0.");
        }
    }

    free_otbor_t(&dict);
    printf("\n  До встречи!\n");
    return 0;
}
