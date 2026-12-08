#ifndef SCORES_H
#define SCORES_H

typedef struct Score {
    int streak;       /* текущая серия побед */
    int score;        /* общий счёт */
    int wins;         /* всего побед */
    int games;        /* всего сыграно партий */
    int best_streak;  /* лучшая серия побед */
    int best_round;   /* лучший результат за один раунд */
} Score;

void write_scores(Score score, const char *savefile);
Score load_scores(const char *savefile);

#endif
