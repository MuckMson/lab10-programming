#ifndef RENDER_H
#define RENDER_H

typedef struct Style {
    const char *WRONG_GUESS;
    const char *ALMOST_GUESS;
    const char *GREAT_GUESS;

    char BORDERS;
} Style;

void render(char word[], int wordlen,int check[], Style style);

#endif