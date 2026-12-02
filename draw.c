#include "draw.h"
#include <stdio.h>

Style Classic;
char TITLE[] = "Wordle!";

void DefineStyleClassic(){
    Classic.WRONG_GUESS = "\033[41m";
    Classic.ALMOST_GUESS = "\033[43m";
    Classic.GREAT_GUESS = "\033[42m";

    Classic.BORDERS = '#';
}

#define RESET "\033[0m"

// сколько байт занимает UTF-8 символ, по его первому байту
static int utf8_len(unsigned char c){
    if (c < 0x80)         return 1;  // ASCII
    if ((c >> 5) == 0x6)  return 2;  // кириллица
    if ((c >> 4) == 0xE)  return 3;
    return 4;
}
// wordLen — количество БУКВ, а не байт
void render(char word[], int wordLen, int check[], Style style){
    printf("%s\n", TITLE);
    for (int i = 0; i < 5; i++){
        char *p = word;   // указатель на текущую букву, для каждой строки заново
        for (int j = 0; j < wordLen + 3; j++){
            if (i == 0 || i == 4 || j == 0){
                printf("%c", style.BORDERS);
            }
            else if (i == 2 && j >= 2 && j < wordLen + 2){
                const char *st;
                switch (check[j-2]){
                    case 1:  st = style.WRONG_GUESS;  break;
                    case 2:  st = style.ALMOST_GUESS; break;
                    case 3:  st = style.GREAT_GUESS;  break;
                    default: st = "";
                }
                int n = utf8_len((unsigned char)*p);
                printf("%s%.*s%s", st, n, p, RESET);  // печатаем ровно n байт
                p += n;                               // переходим к следующей букве
            }
            else {
                printf(" ");
            }
        }
        printf("%c\n", style.BORDERS);
    }
}