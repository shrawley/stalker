/* stalk.h - Header file for Stalker game */

#ifndef STALK_H
#define STALK_H

#include "platform.h"
#include <stdio.h>
#include <stdlib.h>

/* Type declarations from Pascal: */
/* type charptr = ^char;    -> char * */
/* type intptr = ^integer;  -> int * */

/* Pascal CHR function - convert integer to character */
#define CHR(c) ((char)(c))

/*Available languages */
typedef enum Languages{
    LANG_RU,
    LANG_ENG
} Languages;

extern const char* languages[];

extern Languages curLanguage;
extern const char *langStrings[];
extern const int langStringsCount;

/* Global variable declarations from stalk_vars.pas */

/* Integer variables */
extern int DUNGEON;        /* Номер подземелья */
extern int VAR2;
extern int VAR4;           /* Номер этажа */
extern int VAR6;           /* новый X игрока */
extern int VAR10;          /* новый Y игрока */
extern int VAR12;          /* Позиция Y игрока (строка) */
extern int VAR14;          /* Позиция X игрока (столбец) */
extern int VAR16;          /* переменная цикла */
extern int i;              /* переменная цикла */
extern int VAR20;          /* переменная цикла */
extern int VAR22;
extern int VAR24;
extern int VAR26;          /* Усталость */
extern int VAR30;          /* Вредность */
extern int VAR32;          /* Заряд батарей фонаря */
extern int VAR34;          /* Y */
extern int VAR36;          /* X */
extern int VAR40;
extern int VAR42;          /* Число для генератора случайных чисел */
extern int VAR46;
extern int VAR47;          /* Фонарь горит или нет */
extern int VAR50;          /* Приготовился к сражению */
extern int VAR51;
extern char VAR52;
extern char VAR53;
extern char VAR54;         /* Символ в клетке на которой стоит игрок */
extern char VAR55;

/* Indicators array: IND[1..5] -> IND[5] in C (0-based index) */
extern int IND[6];         /* Индикаторы справа: 1 - Рейтинг, 2 - Энергия, 3 - Оружие, 4 - Защита, 5 - В банке денег */

/* Field arrays */
extern char F[9][18][34];  /* array[0..8,1..16,1..32] of char */
extern char *V11070;       /* Указатель на клетку в F */
extern char *V11072;       /* Указатель на клетку в F */
extern int F2[9][18][34];  /* array[0..8,1..16,1..32] of integer */
extern int *V33074;        /* Указатель на клетку в F2 */
extern int *V33076;        /* Указатель на клетку в F2 */

/* Backpack and related arrays */
extern char RUKSAK[7];     /* array[1..6] of char (0..6 in C for 1-based indexing) */
extern int V33106[17];     /* array[1..6] of integer (0..16 in C for 1-based indexing) */
extern char V33122[5];     /* array[1..4] of char (0..4 in C for 1-based indexing) */
extern int V33126[5];      /* array[1..4] of integer (0..4 in C for 1-based indexing) */
extern int V33136[5];      /* array[1..4] of integer (0..4 in C for 1-based indexing) */
extern int V33146[5];      /* array[1..4] of integer (0..4 in C for 1-based indexing) */
extern char V33156;        /* character variable */

/* Title array */
extern char TITLE[30];     /* array[0..29] of char */

/* Function prototypes */
int RANDOM(int A, int B);
void READCHAR(char *CH);
void CURSORTO(int Y, int X);
void CLEARMSG(void);
void L01460(int A, int B, int C);
int RUKSEEK(char A, char B);
void NELZYA(void);
void ZVERX(int V, int Y, int X);
void ZAKLYATIE(void);
void L03362(char A);
void L05370(int DY, int DX);
void L05702(char A);
const char* getStrByID(int id);
Languages langSelect();

#endif /* STALK_H */
