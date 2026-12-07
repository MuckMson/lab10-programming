#ifndef SCORES_H
#define SCORES_H

typedef struct Score {
    int streak;
    int score;
} Score;

void write_scores(Score score, char savefile[]);
Score load_scores(char savefile[]);

#endif