#include "scores.h"

#include <stdio.h>

void write_scores(Score score, const char *savefile) {
    FILE *f = fopen(savefile, "w");
    if (f == NULL) {
        perror("write_scores");
        return;
    }

    fprintf(f, "%d %d %d %d %d %d\n",
            score.streak, score.score, score.best_streak,
            score.wins, score.games, score.best_round);
    fclose(f);
}

Score load_scores(const char *savefile) {
    Score s = {0, 0, 0, 0, 0, 0};
    FILE *f = fopen(savefile, "r");
    if (f == NULL) {
        return s;
    }

    if (fscanf(f, "%d %d", &s.streak, &s.score) != 2) {
        fclose(f);
        return s;
    }

    int extra = fscanf(f, "%d %d %d %d",
                       &s.best_streak, &s.wins, &s.games, &s.best_round);

    /* Совместимость со старым файлом из двух чисел: 1 220 */
    if (extra < 4) {
        if (s.best_streak < s.streak) s.best_streak = s.streak;
        if (s.wins < s.streak)        s.wins = s.streak;
        if (s.games < s.wins)         s.games = s.wins;
    }

    fclose(f);

    /* Защита от испорченного файла с отрицательными числами. */
    if (s.streak      < 0) s.streak = 0;
    if (s.score       < 0) s.score = 0;
    if (s.wins        < 0) s.wins = 0;
    if (s.games       < 0) s.games = 0;
    if (s.best_streak < 0) s.best_streak = 0;
    if (s.best_round  < 0) s.best_round = 0;

    if (s.best_streak < s.streak) s.best_streak = s.streak;
    if (s.games < s.wins)         s.games = s.wins;

    return s;
}
