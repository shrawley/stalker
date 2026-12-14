/* Note: This is a direct conversion from Pascal to C syntax for MS-DOS */
/* All variable and function names preserved from original Pascal code */
/* Comments preserved as-is */

#include "stalk.h"

#define CENTER_ROW 12
#define CENTER_COL 25

Languages curLanguage = LANG_ENG;

int DUNGEON = 0;        /* Номер подземелья */
int VAR2 = 0;
int VAR4 = 0;           /* Номер этажа */
int VAR6 = 0;           /* новый X игрока */
int VAR10 = 0;          /* новый Y игрока */
int VAR12 = 0;          /* Позиция Y игрока (строка) */
int VAR14 = 0;          /* Позиция X игрока (столбец) */
int VAR16 = 0;          /* переменная цикла */
int i = 0;              /* переменная цикла */
int VAR20 = 0;          /* переменная цикла */
int VAR22 = 0;
int VAR24 = 0;
int VAR26 = 0;          /* Усталость */
int VAR30 = 0;          /* Вредность */
int VAR32 = 0;          /* Заряд батарей фонаря */
int VAR34 = 0;          /* Y */
int VAR36 = 0;          /* X */
int VAR40 = 0;
int VAR42 = 0;          /* Число для генератора случайных чисел */
int VAR46 = 0;
int VAR47 = 0;          /* Фонарь горит или нет */
int VAR50 = 0;          /* Приготовился к сражению */
int VAR51 = 0;
char VAR52 = 0;
char VAR53 = 0;
char VAR54 = 0;         /* Символ в клетке на которой стоит игрок */
char VAR55 = 0;

/* Indicators array: IND[1..5] -> IND[5] in C (0-based index) */
int IND[6] = {0};         /* Индикаторы справа: 1 - Рейтинг, 2 - Энергия, 3 - Оружие, 4 - Защита, 5 - В банке денег */

/* Field arrays */
char F[9][18][34] = {0};  /* array[0..8,1..16,1..32] of char */
char *V11070 = 0;       /* Указатель на клетку в F */
char *V11072 = 0;       /* Указатель на клетку в F */
int F2[9][18][34] = {0};  /* array[0..8,1..16,1..32] of integer */
int *V33074 = 0;        /* Указатель на клетку в F2 */
int *V33076 = 0;        /* Указатель на клетку в F2 */

/* Backpack and related arrays */
char RUKSAK[7] = {0};     /* array[1..6] of char (0..6 in C for 1-based indexing) */
int V33106[17] = {0};     /* array[1..6] of integer (0..16 in C for 1-based indexing) */
char V33122[5] = {0};     /* array[1..4] of char (0..4 in C for 1-based indexing) */
int V33126[5] = {0};      /* array[1..4] of integer (0..4 in C for 1-based indexing) */
int V33136[5] = {0};      /* array[1..4] of integer (0..4 in C for 1-based indexing) */
int V33146[5] = {0};      /* array[1..4] of integer (0..4 in C for 1-based indexing) */
char V33156 = 0;        /* character variable */

const char* languages[] = {
    "Russian",
    "English"
};

/* L01046 - как в оригинале: RANDOM := ROUND(A + (B-A)*RANDU(VAR42,VAR44)).
 * Results lie in [A, B]; A and B come up half as often as the values between. */
int RANDOM(int A, int B) {
    double u = rand() / ((double)RAND_MAX + 1.0);  /* RANDU: [0, 1) */
    double x = A + (B - A) * u;
    /* Pascal ROUND: round half away from zero */
    return (x >= 0) ? (int)(x + 0.5) : -(int)(-x + 0.5);
}

/* L01166 */
void READCHAR(char *CH) {
label_1:
    *CH = (char)getch();
    #ifdef _POSIX_C_SOURCE
    if (*CH == 27) {
        *CH = (char)getch();
        if (*CH == '[') {
            *CH = 0;
        }
    }
    #endif
    if (*CH == 0) {
        /* функциональная клавиша */
        *CH = (char)getch();
        #ifdef _POSIX_C_SOURCE
        if (*CH == '5' || *CH == '6') {
            int ch = *CH;
            *CH = (char)getch();
            if (*CH == '~') {
                *CH = ch;
            }
        }
        #endif
        switch (*CH) {
        case 'H':
        case 'A':
            *CH = '8'; /* стрелка вверх */
            break;
        case 'P':
        case 'B':
            *CH = '2'; /* стрелка вниз */
            break;
        case 'K':
        case 'D':
            *CH = '4'; /* стрелка влево */
            break;
        case 'M':
        case 'C':
            *CH = '6'; /* стрелка вправо */
            break;
        case 'I':
        case '5':
            *CH = '.'; /* page up */
            break;
        case 'Q':
        case '6':
            *CH = '5'; /* page down */
            break;
        default: goto label_1; /* неизвестная клавиша - игнорируем */
        }
    }

    if ((int)(*CH) >= (int)('a') && (int)(*CH) <= (int)('z')) {
        *CH = (char)((int)(*CH) + (int)('A') - (int)('a')); /* преобразуем в заглавные буквы */
    }
}

/* Поставить курсор на позицию (X*2,Y) */
void CURSORTO(int Y, int X) {  /*L01216*/
    gotoxy(1+X+X, 1+Y);
    /*printf("\033[%d;%dH", 1+Y, 1+X+X);*/
}

/* L01320 - Очистка блока сообщений внизу экрана */
void CLEARMSG(void) {  /*L01320*/
    CURSORTO(16,0);
    for (VAR16 = 1; VAR16 <= 7; VAR16++) {
        clreol(); /* стираем до конца строки */
        printf("\n"); /* next line */
    }
    CURSORTO(17,0);
}

/* L01460 */
void L01460(int A, int B, int C) {  /*L01460*/
    int I, J;
    for (I = -1; I <= 1; I++) {
        for (J = -1; J <= 1; J++) {
            VAR22 = B + I;
            VAR24 = C + J;
            if (F[A][VAR22][VAR24] == '^' && (F2[A][VAR22][VAR24] & 6) != 4) {
                CURSORTO(VAR22, VAR24);
                printf(".");
            } else {
                F2[A][VAR22][VAR24] = F2[A][VAR22][VAR24] | 0x40;
                CURSORTO(VAR22, VAR24);
                printf("%c", F[A][VAR22][VAR24]);
            }
        }
    }
}

/* L02332 - Поиск предметов в рюкзаке, возвращает индекс 1..6, или 7 если не найдены */
int RUKSEEK(char A, char B) {
    int K;
    K = 1; /* L02340 */
    while ((K < 7) && (RUKSAK[K] != A) && (RUKSAK[K] != B)) {
        K = K + 1;
    }
    V33156 = '\001';
    return K;
}

void NELZYA(void) {  /*L02450*/
    printf("%s", getStrByID(162));
}

/* L02574 */
void ZVERX(int V, int Y, int X) {  /*Zверь*/  /*L02574*/
    char FV;
    int FV2;
    FV = F[V][Y][X];
    FV2 = F2[V][Y][X];
    printf("%s", getStrByID(163));
    if ((FV2 & 4) != 0) {
        if (FV != V33122[1] && FV != V33122[2] && FV != V33122[3]) {
            VAR16 = 0;
            for (VAR20 = 1; VAR20 <= 3; VAR20++) {
                VAR16 = VAR16 + 1;
                if (V33122[VAR16] == ' ')
                    break;  /* store in the first free slot (Pascal reconstruction had exit) */
            }
            V33122[VAR16] = FV;
            V33126[VAR16] = FV2;
            V33136[VAR16] = Y;
            V33146[VAR16] = X;
        }
    }
}

void ZAKLYATIE(void) {  /*L02490*/
    printf("%s", getStrByID(164));
}

/* L03362 - Параметр: 'J' - обновить экран; '.' - вверх; '5' - вниз */
void L03362(char A) {  /*L03362*/
    V33156 = '\001';
    if (A != 'J') {  /* L03370 */
        if (*V11070 == '%') {  /* Мы стоим на лестнице? */
            for (VAR16 = 1; VAR16 <= 4; VAR16++) {
                V33122[VAR16] = ' ';
            }
            /* '.' на этаже 0 и '5' на этаже 8 ничего не делают (проверено на эмуляторе) */
            if (A == '.') {
                if (VAR4 != 0) {  /* L03510 */
                    VAR4 = VAR4 - 1;  /* Этаж вверх */  /* L03560 */
                    IND[2] = IND[2] - 2;  /* Энергия минус 2 */
                    IND[1] = IND[1] + 1;
                    goto label_1;
                }
            } else if (VAR4 != 8) {  /* L03610 */
                VAR4 = VAR4 + 1;  /* Этаж вниз */
                IND[1] = IND[1] + 3;
                goto label_1;
            }
            {
                V11070 = &F[VAR4][VAR12][VAR14];  /* L03644 */
                V33074 = &F2[VAR4][VAR12][VAR14];  /* L03716 */
                V11072 = &F[VAR4][VAR6][VAR10];  /* L04000 */
                V33076 = &F2[VAR4][VAR6][VAR10];  /* L04052 */
            }
        } else { /* не на лестнице */
            printf(" %s ", getStrByID(165));  /* L04140 */
        }
        return; /* Выход из процедуры */
    }
label_1:
    clrscr();
    printf("    %s %d\n", getStrByID(166), DUNGEON); /* Номер подземелья */
    printf("                                                                  %s\n", getStrByID(167));
    printf("                                                                  %s\n", getStrByID(168));
    printf("                                                                  %s\n", getStrByID(169));
    printf("                                                                  %s\n", getStrByID(170));
    printf("                                                                  %s\n\n", getStrByID(171));
    printf("                                                                 %s\n\n", getStrByID(172));
    printf("                                                                   %s", getStrByID(173));
    for (VAR16 = 1; VAR16 <= 5; VAR16++) { /* выводим значения индикаторов */
        CURSORTO(VAR16, 37);
        printf("%3d ", IND[VAR16]);
    }
    CURSORTO(7, 37);
    printf("%3d", VAR30); /* Вредность */
    CURSORTO(10, 33);
    for (VAR16 = 1; VAR16 <= 6; VAR16++) { /* выводим содержимое рюкзака */
        printf("%2c", RUKSAK[VAR16]);
    }
    CURSORTO(0, 0);
    for (VAR16 = 1; VAR16 <= 16; VAR16++) { /* выводим текущее поле */
        for (VAR20 = 1; VAR20 <= 32; VAR20++) {
            if ((F2[VAR4][VAR16][VAR20] & 0x40) != 0) {
                CURSORTO(VAR16, VAR20);
                printf("%c", F[VAR4][VAR16][VAR20]);
            }
        }
    }
    CLEARMSG();
    return; /* выход из процедуры */
}

/* L05370 */
void L05370(int DY, int DX) {  /*L05370*/
    if (!(F[VAR4][VAR12+DY][VAR14+DX] == '!' || F[VAR4][VAR12+DY][VAR14+DX] == '-')) {  /* Если не стенка */
        VAR12 = VAR12 + DY;  /* L05500 */
        VAR14 = VAR14 + DX;
        V11070 = &F[VAR4][VAR12][VAR14];
        V33074 = &F2[VAR4][VAR12][VAR14];
    } else
        NELZYA();
}

/* L05702 */
void L05702(char A) {  /*L05702*/
    VAR12 = RANDOM(2, 15);
    VAR14 = RANDOM(2, 31);
    F[VAR4][VAR12][VAR14] = A;  /*L05712*/
    F2[VAR4][VAR12][VAR14] = RANDOM(0, 32767) & 0xFFBF;  /*L05714*/
}

/* Get string by ID */
const char* getStrByID(int id) {
    int numLanguages = sizeof(languages) / sizeof(languages[0]);
    int idx = id * numLanguages + (int)curLanguage;
    if (id < 0 || (int)curLanguage < 0 || (int)curLanguage >= numLanguages ||
        idx >= langStringsCount) {
        return "ERROR: Invalid string ID";
    }
    return langStrings[idx];
}

Languages langSelect() {
    int num_options, i, selection;
    clrscr();
    
    num_options = sizeof(languages) / sizeof(languages[0]);
    
    for (i = 0; i < num_options; i++) {
        CURSORTO(CENTER_ROW + i, CENTER_COL);
        printf("%d - %s", i, languages[i]);
    }
    
    CURSORTO(CENTER_ROW + num_options + 1, CENTER_COL);
    printf("Select language: ");
    fflush(stdout);
    
    selection = -1;
    while (scanf("%d", &selection) != 1 || selection < 0 || selection >= num_options) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
            ;  /* discard the rest of the bad line */
        if (c == EOF) {
            selection = (int)LANG_ENG;
            break;
        }
        printf("Select language: ");
        fflush(stdout);
    }
    
    clrscr();
    
    return (Languages)selection;
}
