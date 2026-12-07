#include "scores.h"
#define SAVEFILE "scores.txt"
#include <stdio.h>

void write_scores(Score score, char savefile[]){
    FILE *f = fopen(savefile, "w");
    if (f == NULL){
        perror("write_scores");
        return;
    }
    fprintf(f, "%d %d\n", score.streak, score.score);
    fclose(f);
}

Score load_scores(char savefile[]){
    Score s = {0, 0};

    FILE *f = fopen(savefile, "r");
    if (f == NULL){
        return s; 
    }
    if (fscanf(f, "%d %d", &s.streak, &s.score) != 2){
        s.streak = 0;
        s.score = 0;
    }
    fclose(f);
    return s;
}

static void print_score(const char *label, Score s){
    printf("%s streak=%d score=%d\n", label, s.streak, s.score);
}
int main(){
    Score s = load_scores(SAVEFILE);
    print_score("loaded:", s);

    s.streak += 1;
    s.score  += 100;
    print_score("modified:", s);

    write_scores(s, SAVEFILE);

    Score check = load_scores(SAVEFILE);
    print_score("reloaded:", check);

    if (check.streak == s.streak && check.score == s.score){
        printf("OK: данные сохранились\n");
        return 0;
    }
    printf("FAIL: данные не совпадают\n");
    return 1;
}