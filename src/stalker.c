/* Note: This is a direct conversion from Pascal to C syntax for MS-DOS or Linux */
/* make - to build for Linux, build.bat to build for MS-DOS with Turbo C 3.0 */
/* All variable and function names preserved from original Pascal code */
/* Comments preserved as-is */
/*Это восстановленный из исполнимого файла код на языке Паскаль для игры,
которая называлась 'Зона' или 'Сталкер', файл игры назывался
STALK.SAV, PIKNIK.SAV или ZONA.SAV и предназначался для советских PDP11-
совместимых машин - таких как ДВК и УКНЦ.
Это игра в жанре рогалик (Rogue-like), бродилка по подземельям, по мотивам
повести Стругацких "Пикник на обочине".
Игра, по-видимому, создана в конце 1980-х, автор игры - неизвестный
программист из Ульяновска - первоначально программа писала копирайт:
*** (С)УЛЬЯНОВСК УЛПИ "ГОЛОГРАФИЯ"****/

#include "stalk.h"

/* Main program body - ported from stalk_main.pas */

int main(void) {
    char VAR52;
    char VAR53;
    char VAR54;
    char VAR55;

    curLanguage = langSelect();

    printf("*** (H) Hacked by Oleg H.         ***\n");  /* Вывод начальной строки */
    printf("%s       \n", getStrByID(0));  /* место под спецсимволы в строке */
    printf("%s ", getStrByID(1));
    if (scanf("%d", &VAR42) != 1) VAR42 = 0;  /* non-numeric input: use seed 0 */
    srand(VAR42);
    VAR34 = 1;  /* Позиция Y игрока */
    VAR36 = 1;  /* Позиция X игрока */
    VAR55 = ' ';

    #ifdef _POSIX_C_SOURCE
        READCHAR(&VAR53); /* fix for Linux to clear the kbd input for Enter */
    #endif

    DUNGEON = 1;  /* Подземелье = 1 */
label_1:
    /* Начало игры, или рестарт на следующем подземелье */
    clrscr();
    CURSORTO(10,1);
    for (VAR4 = 0; VAR4 <= 8; VAR4++) {  /* цикл по этажам */
        VAR22 = RANDOM(0, 88);
        for (VAR20 = 1; VAR20 <= 32; VAR20++) {
            F[VAR4][1][VAR20] = '-';  /* стенка вверху */
        }
        for (VAR16 = 2; VAR16 <= 15; VAR16++) {
            F[VAR4][VAR16][1] = '!';  /* стенка слева */
            for (VAR20 = 2; VAR20 <= 31; VAR20++) {
                F[VAR4][VAR16][VAR20] = '.';
                F2[VAR4][VAR16][VAR20] = VAR22;
            }
            F[VAR4][VAR16][32] = '!';  /* стенка слева */
        }
        for (VAR20 = 1; VAR20 <= 32; VAR20++) {
            F[VAR4][16][VAR20] = '-';  /* стенка снизу */
        }
    }
    printf("   %s\n", getStrByID(2));
    for (VAR4 = 1; VAR4 <= 8; VAR4++) {  /* цикл по этажам */  /*L07652*/
        VAR16 = RANDOM(2, 7);  /*L07712*/
        while (VAR16 < 16) {  /*L07736*/
            VAR22 = 2;  /*L07752*/
            VAR24 = RANDOM(1, 7);  /*L07760*/
            while (VAR24 < 32) {  /*L10004*/
                for (VAR20 = VAR22; VAR20 <= VAR24; VAR20++) {  /*L10020*/
                    F[VAR4][VAR16][VAR20] = '-';  /*L10060*/
                }
                VAR22 = RANDOM(1, 5) + VAR24;  /*L10144*/
                VAR24 = RANDOM(3, 10) + VAR24;  /*L10174*/
            }
            VAR16 = RANDOM(0, 7) + VAR16;  /*L10230*/
        }
    }
    delay(1000);
    printf("\r");
    printf("     %s", getStrByID(3));
    for (VAR4 = 1; VAR4 <= 8; VAR4++) {  /* цикл по этажам {L10326}*/
        VAR20 = RANDOM(2, 7);  /*L10366*/
        while (VAR20 < 32) {  /*L10412*/
            VAR22 = 2;  /*L10426*/
            VAR24 = RANDOM(1, 7);
            while (VAR24 < 16) {  /*L10460*/
                for (VAR16 = VAR22; VAR16 <= VAR24; VAR16++) {  /*L10474*/
                    if (F[VAR4][VAR16][VAR20] == '.') {  /*L10576*/
                        F[VAR4][VAR16][VAR20] = '!';  /*L10654*/
                    } else {
                        F[VAR4][VAR16][VAR20] = '#';  /*L10730*/
                    }
                }
                VAR22 = RANDOM(1, 5) + VAR24;  /*L10752*/
                VAR24 = RANDOM(2, 7) + VAR24;  /*L11002*/
            }
            VAR20 = RANDOM(2, 5) + VAR20;  /*L11036*/
        }
    }
    delay(1000);
    printf("\r");
    printf("     %s", getStrByID(4));
    for (VAR20 = 1; VAR20 <= DUNGEON; VAR20++) {  /*L11136*/
        for (VAR16 = 32; VAR16 <= 127; VAR16++) {  /*L11174*/
            VAR4 = RANDOM(0, 8);
            L05702(CHR(VAR16));  /*L11256*/
        }
    }
    delay(1000);
    printf("\r");
    printf(" %s", getStrByID(5));
    for (VAR4 = 0; VAR4 <= 8; VAR4++) {  /*L11350*/
        L05702('^');
        L05702('*');
        L05702('%');
    }
    VAR4 = 8;  /*L11452*/
    L05702('%');
    L05702(',');

    if (DUNGEON == 1) {
        for (VAR16 = 1; VAR16 <= 6; VAR16++) {
            RUKSAK[VAR16] = '.';
        }
        RUKSAK[1] = ']';
        RUKSAK[2] = '(';
        RUKSAK[3] = '<';
        for (VAR16 = 1; VAR16 <= 5; VAR16++) {
            IND[VAR16] = 0;  /* Очищаем индикаторы */
        }
        /* Инициализация переменных */
        IND[2] = 25;  /* Энергия */
        VAR47 = 0;  /* Фонарь не горит */
        VAR51 = 0;
        VAR50 = 0;
        VAR40 = 0;
        VAR32 = 400;  /* Заряд батарей  {L11742}*/
        VAR26 = 0;  /* Усталость = 0 */
        V33156 = '\001';
    }
    for (VAR16 = 1; VAR16 <= 6; VAR16++) {
        V33106[VAR16] = RANDOM(0, 8191) & 0x0FBFF;  /*L12022*/
    }
    VAR46 = 0;  /*L12074*/
    for (VAR16 = 1; VAR16 <= 4; VAR16++) {
        V33122[VAR16] = ' ';  /*L12140*/
    }
    VAR4 = 0;  /* Этаж = 0  {L12170}*/
    delay(1000);
    L03362('J');
    CLEARMSG();
    printf("%s", getStrByID(6));
    VAR2 = 0;  /*L12226*/
    VAR12 = 2;  /* Позиция Y игрока = 2 */
    VAR14 = 2;  /* Позиция X игрока = 2 */
    VAR30 = 1;

    while (1) {  /*L12254*/  /* начало игрового цикла */
        V11070 = &F[VAR4][VAR12][VAR14];
        V33074 = &F2[VAR4][VAR12][VAR14];
        for (VAR16 = -1; VAR16 <= 1; VAR16++) {
            for (VAR20 = -1; VAR20 <= 1; VAR20++) {
                VAR6 = VAR12 + VAR16;  /* новый Y */
                VAR10 = VAR14 + VAR20;  /* новый X */
                V11072 = &F[VAR4][VAR6][VAR10];
                V33076 = &F2[VAR4][VAR6][VAR10];
                switch (V11072[0]) {
                case '%':
                    printf("%s.", getStrByID(7));
                    break;
                case '*':
                    printf("%s.", getStrByID(8));
                    break;
                case ',':
                    if (VAR4 == 8) {
                        printf("%s!!!", getStrByID(9));
                        VAR46 = 1;
                    } else {
                        printf("%s", getStrByID(10));
                    }
                    break;
                case '$':
                case '+':
                    printf("%s\n", getStrByID(11));
                    break;
                case ' ':
                    printf("%s\n", getStrByID(12));  /*L12706*/
                    if ((VAR16 == 0) && (VAR20 == 0)) {
                        if (VAR46 != 0) {
                            if (VAR4 > 0)
                                VAR4 = VAR4 - 1;  /* Этаж вниз */
                        } else {
                            if (VAR4 < 8)
                                VAR4 = VAR4 + 1;  /* Этаж вверх */
                        }
                        IND[2] = IND[2] - 3;  /* Энергия минус 3 */
                        VAR30 = VAR30 + 7;
                        L03362('J');
                        printf("%s\n", getStrByID(13));
                    }
                    break;
                case '=':
                    printf("%s", getStrByID(14));
                    break;
                case '^':
                    if ((VAR16 == 0) && (VAR20 == 0)) {
                        printf("%s\n", getStrByID(15));
                        IND[2] = IND[2] - RANDOM(3, 15);
                        VAR30 = VAR30 + RANDOM(0, 5);
                        V33076[0] = 4;
                    }
                    break;
                case '#':
                    if ((VAR16 == 0) && (VAR20 == 0)) {
                        if (RANDOM(1, 2) == 1)
                            V11070[0] = '!';
                        else
                            V11070[0] = '-';
                    }
                    break;
                case '(':
                case ')':
                    printf("%s", getStrByID(16));
                    break;
                case '[':
                case ']':
                    printf("%s", getStrByID(17));
                    break;
                case '?':
                    printf("%s", getStrByID(18));
                    break;
                case ':':
                case ';':
                    printf("%s", getStrByID(19));
                    break;
                case '\\':
                case '/':
                    printf("%s", getStrByID(20));
                    break;
                case '<':
                case '>':
                    printf("%s", getStrByID(21));
                    break;
                case '"':
                case '\'':
                    printf("%s\n", getStrByID(22));
                    VAR12 = VAR6;
                    VAR14 = VAR10;
                    V11070 = &F[VAR4][VAR12][VAR14];
                    V33074 = &F2[VAR4][VAR12][VAR14];
                    if (VAR46 != 0)
                        V11070[0] = '.';
                    break;
                case '&':
                    printf("%s", getStrByID(23));
                    break;
                case 'C':
                case 'H':
                case 'J':
                case 'T':
                    printf("\007");
                    printf("%s\n", getStrByID(24));
                    IND[2] = IND[2] - RANDOM(2, 8);
                    V11072[0] = '.';
                    break;
                case 'D':
                case 'E':
                case 'F':
                case 'G':
                case 'I':
                case 'K':
                case 'L':
                case 'M':
                case 'N':
                case 'O':
                case 'P':
                case 'Q':
                case 'R':
                case 'S':
                case 'U':
                case 'V':
                case 'W':
                case 'X':
                case 'Y':
                case 'Z':
                    if ((VAR16 == 0) && (VAR20 == 0)) {
                        if ((V33074[0] & 6) == 0) {
                            V33076[0] = (V33076[0] | 6);
                            printf("%s\n", getStrByID(25));
                        } else if ((V33076[0] & 6) == 2) {
                            VAR22 = RANDOM(1, 3) - 2 + VAR12;
                            VAR24 = RANDOM(1, 3) - 2 + VAR14;
                            if (!(F[VAR4][VAR22][VAR24] == '!' || F[VAR4][VAR22][VAR24] == '-')) {
                                VAR53 = V11070[0];
                                V11070[0] = '.';
                                F[VAR4][VAR22][VAR24] = VAR53;
                                F2[VAR4][VAR22][VAR24] = V33074[0];
                            }
                        } else if (!VAR51) {
                            if (!VAR50) {
                                if (IND[4] > 1)
                                    IND[4] = IND[4] - RANDOM(2, 15);
                                else
                                    IND[2] = IND[2] - RANDOM(2, 15);
                                printf("\007");
                                printf("%s\n", getStrByID(26));
                            } else {
                                IND[3] = IND[3] - RANDOM(2, 11);
                                IND[4] = IND[4] - 2;
                                VAR50 = 0;
                                VAR54 = '.';
                                printf("\007");
                                printf("%s\n", getStrByID(27));
                                IND[1] = IND[1] + 10;
                                if (IND[4] < 0) {
                                    IND[2] = IND[2] + IND[4];
                                    IND[4] = 0;
                                }
                                if (IND[3] < 0) {
                                    IND[1] = IND[1] + IND[3];
                                    IND[3] = 0;
                                }
                                i = 1;
                                while ((V33122[i] != V11070[0]) && (i < 4))
                                    i = i + 1;
                                V33122[i] = ' ';
                                V11070[0] = 'm';
                            }
                        }
                    } else {
                        ZVERX(VAR4, VAR6, VAR10);
                    }
                    break;
                case '0':
                case '2':
                case '3':
                case '4':
                case '5':
                case '6':
                case '7':
                case '8':
                case '9':
                case '{':
                case '}':
                    if ((VAR16 == 0) && (VAR20 == 0)) {
                        VAR22 = RANDOM(-7, 7);
                        IND[2] = IND[2] + VAR22;
                        if (VAR22 > 0) {
                            printf("%s\n", getStrByID(28));
                            V11070[0] = 'z';
                        } else {
                            printf("%s\n", getStrByID(29));
                            V11072[0] = 'y';
                        }
                    } else {
                        printf("%s\n", getStrByID(30));
                    }
                    break;
                case '!':
                case '-':
                case '.':
                    break;  /* Стенки и пустая клетка  {L16046}*/
                case 'b':
                    printf("%s\n", getStrByID(31));
                    break;
                case 'c':
                    printf("%s", getStrByID(32));
                    break;
                case 'd':
                    printf("%s\n", getStrByID(33));
                    break;
                case 'e':
                    printf("%s", getStrByID(34));
                    break;
                case 'f':
                    printf("%s\n", getStrByID(35));
                    break;
                case 'g':
                    printf("%s\n", getStrByID(36));
                    break;
                case 'h':
                    printf("%s\n", getStrByID(37));
                    break;
                case 'i':
                    printf("%s\n", getStrByID(38));
                    break;
                case 'j':
                    printf("%s", getStrByID(39));
                    break;
                case 'k':
                    printf("%s\n", getStrByID(40));
                    break;
                case 'l':
                    printf("%s\n", getStrByID(41));
                    break;
                case 'm':
                    printf("%s", getStrByID(42));
                    break;
                case 'n':
                    printf("%s", getStrByID(43));
                    break;
                case 'o':
                    printf("%s", getStrByID(44));
                    break;
                case 'p':
                    printf("%s", getStrByID(45));
                    break;
                case 'r':
                    printf("%s\n", getStrByID(46));
                    break;
                case 's':
                    printf("%s\n", getStrByID(47));
                    break;
                case 't':
                    printf("%s\n", getStrByID(48));
                    break;
                case 'u':
                    printf("%s\n", getStrByID(49));
                    break;
                case 'v':
                    printf("%s", getStrByID(50));
                    break;
                case 'w':
                    printf("%s\n", getStrByID(51));
                    break;
                case 'x':
                    printf("%s\n", getStrByID(52));
                    break;
                case 'y':
                    printf("%s\n", getStrByID(53));
                    break;
                case 'z':
                    printf("%s", getStrByID(54));
                    break;
                case 'q':
                    printf("%s\n", getStrByID(55));  /*L17026*/
                    break;
                case '~':
                    printf("%s", getStrByID(56));
                    break;
                case '1':
                case 'A':
                case 'B':
                    printf("%s\n", getStrByID(57));
                    break;
                case '|':
                    printf("%s\n", getStrByID(58));
                    break;
                case '`':
                    printf("%s\n", getStrByID(59));
                    break;
                case '@':
                    printf("%s", getStrByID(60));
                    VAR22 = RUKSEEK('.', '.');
                    if (VAR22 < 7) {
                        VAR30 = VAR30 + 1;
                        RUKSAK[VAR22] = '@';
                    }
                    break;
                default:  /*L17302*/
                    if ((VAR16 == 0) && (VAR20 == 0)) {
                        V11070[0] = CHR(RANDOM(32, 126));
                        V33074[0] = RANDOM(1, 8191);
                    } else {
                        printf("%s\n", getStrByID(61));
                    }
                    break;
                }
            }
        }
        VAR54 = V11070[0];  /* Сохраняем символ, на который встал игрок */
        V11070[0] = '@';
        if (VAR47 != 0) {  /* Фонарь горит */
            L01460(VAR4, VAR12, VAR14);
        } else {
            CURSORTO(VAR12, VAR14);
            printf("@");  /* игрок */
            V33074[0] = V33074[0] | 0x40;
            CURSORTO(VAR34, VAR36);
            printf("%c", VAR55);
        }
        V11070[0] = VAR54;
        VAR34 = VAR12;  /* Позиция Y игрока */
        VAR36 = VAR14;  /* Позиция X игрока */
        VAR55 = VAR54;
        CURSORTO(1, 0);
        printf("%3d", VAR4);
        for (VAR16 = 1; VAR16 <= 5; VAR16++) {
            CURSORTO(VAR16, 37);
            printf("%3d ", IND[VAR16]);
        }
        CURSORTO(7, 37);
        printf("%3d", VAR30);  /* Вредность */
        CURSORTO(10, 33);  /* Рюкзак */
        if (V33156 != '\0') {
            for (VAR16 = 1; VAR16 <= 6; VAR16++) {
                printf("%2c", RUKSAK[VAR16]);
            }
        }
        V33156 = '\0';
        CURSORTO(0, 0);
        /* Ввод символа - команда игрока */
        READCHAR(&VAR53);
        CLEARMSG();
        switch (VAR53) {
        case '1':
            L05370(1, -1);  /* влево-вниз */
            break;
        case '2':
            L05370(1, 0);  /* вниз */
            break;
        case '3':
            L05370(1, 1);  /* вправо-вниз */
            break;
        case '4':
            L05370(0, -1);  /* влево */
            break;
        case '5':
            L03362('5');  /* вниз по лестнице */
            break;
        case '6':
            L05370(0, 1);  /* вправо */
            break;
        case '7':
            L05370(-1, -1);  /* влево-вверх */
            break;
        case '8':
            L05370(-1, 0);  /* вверх */
            break;
        case '9':
            L05370(-1, 1);  /* вправо-вверх */
            break;
        case '0':
            VAR26 = 0;  /* отдохнуть */
            break;
        case '.':
            L03362('.');  /* вверх по лестнице */
            break;
        case 'Q':
            VAR16 = RUKSEEK('$', '+');  /* пить */
            if (VAR16 < 7) {
                RUKSAK[VAR16] = '.';
                VAR30 = VAR30 - 1;
                if ((V33106[VAR16] & 6) == 0) {
                    for (VAR16 = 2; VAR16 <= 15; VAR16++) {
                        for (VAR20 = 2; VAR20 <= 31; VAR20++) {
                            if (F[VAR4][VAR16][VAR20] != '.') {
                                CURSORTO(VAR16, VAR20);
                                VAR53 = F[VAR4][VAR16][VAR20];
                                if (!(F[VAR4][VAR16][VAR20] == '!' || F[VAR4][VAR16][VAR20] == '#' || F[VAR4][VAR16][VAR20] == '-' || F[VAR4][VAR16][VAR20] == '.')) {
                                    VAR53 = CHR(RANDOM(33, 126));
                                }
                                printf("%c", VAR53);
                            }
                        }
                    }
                    CLEARMSG();
                } else if ((V33106[VAR16] & 6) == 2) {
                    IND[2] = IND[2] + 20;
                    VAR26 = 0;
                    printf("%s\n", getStrByID(62));
                } else if ((V33106[VAR16] & 6) == 4) {
                    for (VAR16 = 2; VAR16 <= 15; VAR16++) {
                        for (VAR20 = 2; VAR20 <= 31; VAR20++) {
                            if (F[VAR4][VAR16][VAR20] != '.') {
                                CURSORTO(VAR16, VAR20);
                                printf("%c", F[VAR4][VAR16][VAR20]);
                                F2[VAR4][VAR16][VAR20] = F2[VAR4][VAR16][VAR20] | 0x40;
                            }
                        }
                    }
                    CLEARMSG();
                } else {
                    VAR40 = 20;
                    printf("%s\n", getStrByID(63));
                }
            } else {
                printf("%s\n", getStrByID(64));
            }
            break;
        case 'D':  /* выбросить предмет */
            printf("%s", getStrByID(65));
            READCHAR(&VAR53);
            CLEARMSG();
            VAR16 = RUKSEEK(VAR53, VAR53);  /* Ищем в рюкзаке */
            if (VAR16 < 7) {
                if ((V33106[VAR16] & 0x0400) == 0) {
                    if (VAR53 != '.') {
                        VAR30 = VAR30 - 1;
                        RUKSAK[VAR16] = '.';
                        if (!(V11070[0] == '"' || V11070[0] == '\'')) {
                            V11070[0] = VAR53;
                            V33074[0] = V33106[VAR16];
                        }
                    }
                } else {
                    ZAKLYATIE();
                }
            } else {
                printf("%s\n", getStrByID(66));
            }
            break;
        case 'Z':  /* перевести деньги в банк на счёт пещеры */
            VAR16 = RUKSEEK('*', '*');  /* Ищем в рюкзаке */
            if (VAR16 < 7) {
                IND[1] = IND[1] + 1;
                VAR30 = VAR30 - 1;
                RUKSAK[VAR16] = '.';
                IND[5] = IND[5] + RANDOM(10, 70);
                printf("%s\n", getStrByID(67));
            } else {
                printf("%s\n", getStrByID(68));
            }
            break;
        case 'S':  /* свистнуть */
            VAR22 = RUKSEEK('?', '?');  /* Ищем в рюкзаке свисток */
            if (VAR22 < 7) {
                if ((V33106[VAR22] & 6) == 4) {
                    printf("\007");
                } else if ((V33106[VAR22] & 6) == 2) {
                    for (VAR16 = -2; VAR16 <= 2; VAR16++) {
                        for (VAR20 = -2; VAR20 <= 2; VAR20++) {
                            if ((VAR12 + VAR16 >= 2 && VAR12 + VAR16 <= 15) && (VAR14 + VAR20 >= 2 && VAR14 + VAR20 <= 31)) {
                                F[VAR4][VAR12 + VAR16][VAR14 + VAR20] = ' ';
                            }
                        }
                    }
                    RUKSAK[VAR22] = '.';
                } else if ((V33106[VAR22] & 6) == 0) {
                    printf("%s\n", getStrByID(69));
                    VAR12 = RANDOM(2, 15);
                    VAR14 = RANDOM(2, 31);
                    V11070 = &F[VAR4][VAR12][VAR14];
                    V33074 = &F2[VAR4][VAR12][VAR14];
                } else {
                    printf("%s\n", getStrByID(70));
                    for (VAR16 = 1; VAR16 <= 4; VAR16++)
                        V33122[VAR16] = ' ';
                    for (VAR16 = -1; VAR16 <= 1; VAR16++) {
                        for (VAR20 = -1; VAR20 <= 1; VAR20++) {
                            if (F[VAR4][VAR12 + VAR16][VAR14 + VAR20] >= 'A' && F[VAR4][VAR12 + VAR16][VAR14 + VAR20] <= 'Z') {
                                F[VAR4][VAR12 + VAR16][VAR14 + VAR20] = '*';
                            }
                        }
                    }
                }
            } else {
                printf("%s\n", getStrByID(71));
            }
            break;
        case 'E':  /* поесть */
            VAR16 = RUKSEEK(':', ';');
            if (VAR16 < 7) {
                IND[2] = IND[2] + 18;  /* Энергия */
                RUKSAK[VAR16] = '.';
                VAR30 = VAR30 - 1;
                printf("%s\n", getStrByID(72));
            } else {
                printf("%s\n", getStrByID(73));
            }
            break;
        case 'T':  /* взять предмет, на котором стоишь */
            VAR16 = RUKSEEK('.', '.');  /* Ищем место в рюкзаке */
            if (VAR16 < 7) {
                if (V11070[0] == '"' || V11070[0] == '\'') {
                    NELZYA();  /* Комариную плешь брать нельзя */
                } else {
                    printf("%s\n", getStrByID(74));
                    VAR30 = VAR30 + 1;
                    RUKSAK[VAR16] = V11070[0];
                    V33106[VAR16] = V33074[0];
                    V11070[0] = '.';
                }
            } else {
                printf("%s\n", getStrByID(75));
            }
            break;
        case 'P':  /* надеть доспехи */
            VAR16 = RUKSEEK(')', '(');
            if (VAR16 < 7) {
                if ((V33106[VAR16] & 0x0400) == 0) {
                    RUKSAK[VAR16] = '.';
                    IND[4] = IND[4] + 11;
                    printf("%s\n", getStrByID(76));
                } else {
                    ZAKLYATIE();
                }
            } else {
                printf("%s\n", getStrByID(66));
            }
            break;
        case 'L':  /* включить фонарь */
            if (VAR32 > 0) {
                VAR47 = 1;  /* Фонарь горит */
                printf("%s\n", getStrByID(77));
            } else {
                printf("%s\n", getStrByID(78));
            }
            break;
        case 'O':  /* выключить фонарь */
            VAR47 = 0;  /* Фонарь не горит */
            printf("%s\n", getStrByID(79));
            break;
        case 'W':  /* взмахнуть волшебной палочкой */
            VAR16 = RUKSEEK('/', '\\');
            if (VAR16 < 7) {
                if ((V33106[VAR16] & 3) == 3) {
                    printf("%s\n", getStrByID(80));
                } else if ((V33106[VAR16] & 3) == 2) {
                    for (VAR20 = 2; VAR20 <= 31; VAR20++) {
                        for (VAR22 = 2; VAR22 <= 15; VAR22++) {
                            CURSORTO(VAR22, VAR20);
                            printf("%c", F[VAR4][VAR22][VAR20]);
                            F2[VAR4][VAR22][VAR20] = F2[VAR4][VAR22][VAR20] | 0x40;
                        }
                    }
                    RUKSAK[VAR16] = '.';
                    CLEARMSG();
                    printf("%s\n", getStrByID(81));
                } else if ((V33106[VAR16] & 3) == 1) {
                    if (VAR46 != 0) {
                        VAR4 = VAR4 - 3;
                        if (VAR4 < 0) VAR4 = 0;
                    } else {
                        VAR4 = VAR4 + 3;
                        if (VAR4 > 8) VAR4 = 8;
                    }
                    RUKSAK[VAR16] = '.';
                    L03362('J');
                    printf("%s\n", getStrByID(82));
                    VAR30 = VAR30 - 1;
                } else {
                    printf("%s\n", getStrByID(83));
                    for (VAR22 = 1; VAR22 <= 3; VAR22++) {
                        if (V33122[VAR22] != ' ') {
                            V33122[VAR22] = ' ';
                            F[VAR4][V33136[VAR22]][V33146[VAR22]] = CHR(RANDOM(36, 63));
                        }
                    }
                }
            } else {
                printf("%s\n", getStrByID(84));
            }
            break;
        case '/':
        case '?':  /* переложить вещи в рюкзаке */
            VAR52 = RUKSAK[6];
            VAR20 = V33106[6];
            for (VAR16 = 1; VAR16 <= 6; VAR16++) {
                RUKSAK[7 - VAR16] = RUKSAK[6 - VAR16];
                V33106[7 - VAR16] = V33106[6 - VAR16];
            }
            RUKSAK[1] = VAR52;
            V33106[1] = VAR20;
            V33156 = '\001';
            printf("%s\n", getStrByID(85));
            break;
        case 'F':  /* приготовиться к сражению */
            VAR50 = 1;
            printf("%s\n", getStrByID(86));
            break;
        case 'N':  /* идёт начальник */
            /* Оригинал прятал экран управляющими кодами терминала ДВК/УКНЦ.
             * Здесь: очищаем экран, ждём "P", перерисовываем игру. */
            clrscr();
            do {
                READCHAR(&VAR53);
            } while (VAR53 != 'P');
            L03362('J');  /* Обновить экран */
            break;
        case 'X':  /* закончить */
            printf("%s", getStrByID(87));
            READCHAR(&VAR53);
            if (VAR53 == 'D' || VAR53 == 'Y') {
                printf("%s\n", getStrByID(88));
                goto label_2; /* Выход из игрового цикла */
            }
            break;
        case 'M':  /* приготовить оружие */
            VAR16 = RUKSEEK('[', ']');  /* Ищем в рюкзаке */
            if (VAR16 < 7) {
                if ((V33106[VAR16] & 0x0400) == 0) {
                    RUKSAK[VAR16] = '.';
                    IND[3] = IND[3] + 15;
                    printf("%s\n", getStrByID(89));
                } else {
                    ZAKLYATIE();
                }
            } else {
                printf("%s!\n", getStrByID(66));
            }
            break;
        case 'B':  /* заменить батареи */
            VAR16 = RUKSEEK('<', '>');
            if (VAR16 < 7) {
                if ((V33106[VAR16] & 0x0400) == 0) {
                    RUKSAK[VAR16] = '.';
                    VAR30 = VAR30 - 1;
                    VAR32 = 400;
                    printf("%s\n", getStrByID(91));
                } else {
                    ZAKLYATIE();
                }
            } else {
                printf("%s\n", getStrByID(92));
            }
            break;
        case 'J':  /* обновить экран */
            L03362('J');
            break;
        case 'R':  /* читать папирус */
            VAR16 = RUKSEEK('&','&');
            if (VAR16 < 7) {
                if ((V33106[VAR16] & 6) == 0) {
                    for (VAR20 = 1; VAR20 <= 8; VAR20++) {
                        V33106[VAR20] &= 0xFBFF;
                    }
                    printf("\"APCHXYZZYURR!!!\"... %s\n", getStrByID(93));
                } else if ((V33106[VAR16] & 6) == 2) {
                    printf("%s\n", getStrByID(94));
                } else if ((V33106[VAR16] & 6) == 4) {  /*L30656*/
                    VAR22 = 2;  /*L30710*/
                    while (VAR22 < 16) {  /*L30716*/
                        VAR24 = 2;
                        while (VAR24 < 32) {  /*L30740*/
                            if (F[VAR4][VAR22][VAR24] == '%') {
                                break;
                            } else {
                                VAR24 = VAR24 + 1;
                            }
                        }
                        if (F[VAR4][VAR22][VAR24] == '%') {
                            break;
                        } else {
                            VAR22 = VAR22 + 1;
                        }
                    }
                    printf("%s - %4d%4d\n", getStrByID(7), VAR22, VAR24);
                } else {  /*L31226*/
                    VAR22 = 1;
                    while (VAR22 < 16) {
                        VAR24 = 2;
                        while (VAR24 < 32) {
                            if (F[8][VAR22][VAR24] == ',') {
                                break;
                            } else {
                                VAR24 = VAR24 + 1;
                            }
                        }
                        if (F[8][VAR22][VAR24] == ',') {
                            break;
                        } else {
                            VAR22 = VAR22 + 1;
                        }
                    }
                    if ((VAR22 == 16) && (VAR24 == 32)) {
                        printf("%s\n", getStrByID(95));
                    } else {
                        printf("%s - 8%4d%4d\n", getStrByID(9), VAR22, VAR24);
                    }
                }
            } else {
                printf("%s\n", getStrByID(96));
            }
            break;
        case 'I':  /* надеть кольцо */
            VAR16 = RUKSEEK('=','=');
            if (VAR16 < 7) {
                if ((V33106[VAR16] & 0x0400) == 0) {
                    printf("%s\n", getStrByID(97));
                    VAR51 = 1;
                    RUKSAK[VAR16] = '.';
                } else {
                    ZAKLYATIE();
                }
            } else {
                printf("%s\n", getStrByID(66));
            }
            break;
        case 'V':  /* снять кольцо */
            if (VAR51 != 0) {
                VAR16 = RUKSEEK('.','.');
                if (VAR16 < 7) {
                    RUKSAK[VAR16] = '=';
                    V33106[VAR16] = 0x0400;
                    VAR51 = 0;
                } else {
                    printf("%s\n", getStrByID(75));
                }
            } else {
                printf("%s\n", getStrByID(98));
            }
            break;
        case 'A':  /* купить (на золото) */
            if (*V11070 == '1' || *V11070 == 'A' || *V11070 == 'B') {
                if (IND[5] > 0) {  /* В банке есть деньги? */
                    printf("%s", getStrByID(99));
                    READCHAR(&VAR53);
                    VAR16 = RUKSEEK('.','.');
                    if (VAR16 < 7) {
                        RUKSAK[VAR16] = VAR53;
                        V33106[VAR16] = RANDOM(1,8191);
                        IND[5] = IND[5] - RANDOM(10,250);
                        printf("\r");
                        printf("%s\n", getStrByID(100));
                        V11070[0] = 'k';
                    }
                } else {
                    printf("%s\n", getStrByID(101));
                }
            } else {
                printf("%s\n", getStrByID(102));
            }
            break;
        case 'K':  /* сломать стенку киркой */
            VAR16 = RUKSEEK(',',',');
            if (VAR16 < 7) {
                printf("%s", getStrByID(103));
                READCHAR(&VAR53);
                CLEARMSG();
                VAR22 = VAR12;
                VAR24 = VAR14;
                switch (VAR53) {
                case '1':VAR22 = VAR12 + 1; VAR24 = VAR14 - 1; break;
                case '2':VAR22 = VAR12 + 1; break;
                case '3':VAR22 = VAR12 + 1; VAR24 = VAR14 + 1; break;
                case '4':VAR24 = VAR14 - 1; break;
                case '5':V11070[0] = ' '; break;
                case '6':VAR24 = VAR14 + 1; break;
                case '7':VAR22 = VAR12 - 1; VAR24 = VAR14 - 1; break;
                case '8':VAR22 = VAR12 - 1; break;
                case '9':VAR22 = VAR12 - 1; VAR24 = VAR14 + 1; break;
                case '.':if (VAR4 > 0) {
                        F[VAR4-1][VAR12][VAR14] = ' ';
                        printf("%s\n", getStrByID(104));
                    }
                    else {
                        NELZYA();
                    }
                    break;
                }
                if ((VAR22 >= 2 && VAR22 <= 15) && (VAR24 >= 2 && VAR24 <= 31) && (F[VAR4][VAR22][VAR24] == '!' || F[VAR4][VAR22][VAR24] == '-')) {
                    F[VAR4][VAR22][VAR24] = 'c';
                    IND[2] = IND[2] - 1;
                } else {
                    printf("%s\n", getStrByID(105));
                }
            } else {
                printf("%s\n", getStrByID(106));
            }
            break;
        case 'Y':  /* зажарить убегающего зверя */
            if ((*V33074 & 6) == 2 && (*V11070 >= 'A' && *V11070 <= 'Z')) {
                V11070[0] = ':';  /* Зверь становится едой */
            } else {
                NELZYA();
            }
            break;
        case 'H':  /* хелп */
            clrscr();
            printf("%s\n", getStrByID(107));
            printf("%s\n", getStrByID(108));
            printf("%s\n", getStrByID(109));
            printf("%s\n", getStrByID(110));
            printf("%s\n", getStrByID(111));
            printf("%s\n", getStrByID(112));
            printf("%s\n", getStrByID(113));
            printf("%s\n", getStrByID(114));
            printf("%s\n", getStrByID(115));
            printf("%s\n", getStrByID(116));
            printf("%s\n", getStrByID(117));
            printf("%s\n", getStrByID(118));
            printf("%s\n", getStrByID(119));
            printf("%s\n", getStrByID(120));
            printf("%s\n", getStrByID(121));
            printf("%s\n", getStrByID(122));
            printf("%s\n", getStrByID(123));
            printf("%s\n", getStrByID(124));
            printf("%s\n", getStrByID(125));
            printf("%s\n", getStrByID(126));
            printf("%s\n", getStrByID(127));
            printf("%s\n", getStrByID(128));
            printf("%s\n", getStrByID(129));
            printf("%s", getStrByID(130));
            READCHAR(&VAR53);
            printf("\n%s\n", getStrByID(131));
            printf("%s\n", getStrByID(132));
            printf("%s\n", getStrByID(133));
            printf("%s\n", getStrByID(134));
            printf("%s\n", getStrByID(135));
            printf("%s\n", getStrByID(136));
            printf("   %s\n\n", getStrByID(137));
            printf("    %s\n", getStrByID(138));
            printf("    %s\n", getStrByID(139));
            printf("    %s\n", getStrByID(140));
            printf("%s\n", getStrByID(141));
            printf("%s\n", getStrByID(142));
            printf("%s\n\n", getStrByID(143));
            printf("%s\n", getStrByID(144));
            printf("%s\n", getStrByID(145));
            printf("    %s\n\n", getStrByID(146));
            printf("%s", getStrByID(147));
            READCHAR(&VAR53);
            L03362('J');  /* Обновить экран */
            IND[1] = IND[1] - 2;  /* Рейтинг */
            break;
        case 'U':  /* вызвать джинна */
            if (VAR46 == 0) {
                printf("%s\n", getStrByID(148));
                printf("%s\n", getStrByID(149));
                printf("%s", getStrByID(150));
                READCHAR(&VAR53);
                if (VAR53 != 'N') {
                    for (VAR16 = 1; VAR16 <= 5; VAR16++) {
                        IND[VAR16] = IND[VAR16] - RANDOM(0, 15);
                    }
                    for (VAR16 = 1; VAR16 <= 6; VAR16++) {
                        RUKSAK[VAR16] = '.';
                    }
                    VAR12 = RANDOM(2, 15);
                    VAR14 = RANDOM(2, 31);
                    VAR22 = RANDOM(0, 8);
                    V11070 = &F[VAR4][VAR12][VAR14];
                    V33074 = &F2[VAR4][VAR12][VAR14];
                    if (VAR22 > VAR4)
                        VAR22 = VAR4;
                    VAR4 = VAR22;
                    L03362('J');  /* Обновить экран */
                }
            } else
                printf("%s\n", getStrByID(151));
            break;
        default:
            printf("%s\n", getStrByID(152));
        }
        if (VAR40 > 0) {
            VAR22 = VAR12 + RANDOM(1, 3) - 2;
            VAR24 = VAR14 + RANDOM(1, 3) - 2;
            if ((VAR22 >= 2 && VAR22 <= 15) && (VAR24 >= 2 && VAR24 <= 31)) {
                VAR12 = VAR22;
                VAR14 = VAR24;
                VAR40 = VAR40 - 1;
            }
            V11070 = &F[VAR4][VAR12][VAR14];
            V33074 = &F2[VAR4][VAR12][VAR14];
        }
        VAR20 = 1;
        VAR26 = VAR26 + VAR30;
        if (VAR47 != 0)  /* Фонарь горит */
            VAR32 = VAR32 - 1;  /* Уменьшаем заряд батарей */
        VAR2 = VAR2 + ((IND[3] + IND[4]) / 10);
        if (VAR2 > 200) {
            VAR2 = 0;
            IND[1] = IND[1] + 1;
            IND[2] = IND[2] - 1;
        }
        if (IND[2] < 5)
            printf("%s\n", getStrByID(153));  /*L35774*/
        if (IND[2] > 50) IND[2] = 50;
        if ((VAR47 && (VAR32 < 10)) && (VAR32 > 1))
            printf("%s\n", getStrByID(154));  /*L36122*/
        if (VAR32 == 1) {
            IND[1] = IND[1] - 1;
            VAR47 = 0;  /* Фонарь не горит */
            VAR32 = 0;  /* Заряд батарей */
        }
        if (VAR26 > 200)
            printf("%s\n", getStrByID(155));
        if (VAR26 > 215) {  /* Слишком устал */
            IND[2] = IND[2] - 3;
            VAR26 = 50;
        }
        for (VAR16 = 1; VAR16 <= 4; VAR16++) {  /*L36262*/
            if (V33122[VAR16] != ' ') {  /*L36322*/
                if ((V33136[VAR16] != VAR12) || (V33146[VAR16] != VAR14)) {  /*L36344*/
                    /* На одной строке/столбце с игроком зверь идёт прямо (проверено на эмуляторе) */
                    VAR22 = V33136[VAR16];
                    VAR24 = V33146[VAR16];
                    if (VAR12 > V33136[VAR16])  /*L36434*/
                        VAR22 = V33136[VAR16] + 1;  /*L36460*/
                    else if (VAR12 < V33136[VAR16])  /*L36506*/
                        VAR22 = V33136[VAR16] - 1;  /*L36532*/
                    if (VAR14 > V33146[VAR16])  /*L36554*/
                        VAR24 = V33146[VAR16] + 1;  /*L36600*/
                    else if (VAR14 < V33146[VAR16])  /*L36626*/
                        VAR24 = V33146[VAR16] - 1;  /*L36652*/
                    if ((F[VAR4][VAR22][VAR24] == '!' || F[VAR4][VAR22][VAR24] == '-') && ((V33126[VAR16] & 6) == 4)) {  /*L36674*/
                        V33122[VAR16] = ' ';
                    }
                    else {
                        F[VAR4][V33136[VAR16]][V33146[VAR16]] = '.';
                        CURSORTO(V33136[VAR16], V33146[VAR16]);
                        printf(".");
                        F[VAR4][VAR22][VAR24] = V33122[VAR16];
                        CURSORTO(VAR22, VAR24);
                        printf("%c", V33122[VAR16]);
                        F2[VAR4][VAR22][VAR24] = V33126[VAR16];
                        V33136[VAR16] = VAR22;
                        V33146[VAR16] = VAR24;
                        CURSORTO(18, 0);
                        printf("\033[K");
                    }
                }
            }
        }
        if (IND[2] < 0) {  /* Умер от недостатка Энергии */
            VAR16 = RANDOM(10, 1000);
            printf("%s%4d%s", getStrByID(156), VAR16, getStrByID(157));
            goto label_2;  /* Выходим из игрового цикла */
        }
        /* Энергия пока есть - продолжаем */
        if (VAR4 == 0) {
            if (VAR46 != 0) {
                if ((VAR12 == 2) && (VAR14 == 2)) {
                    if (IND[5] >= 0) {  /* В банке есть деньги? */
                        printf("%s\n", getStrByID(158));
                        printf("%s", getStrByID(159));
                        READCHAR(&VAR53);
                        if (VAR53 == 'Y') {
                            DUNGEON = DUNGEON + 1;  /* следующее подземелье */
                            IND[1] = IND[1] + 50;
                            goto label_1;  /* Рестарт игры */
                        }
                        goto label_2;  /* Выходим из игрового цикла */
                    } else
                        printf("%s\n", getStrByID(160));
                }
            }
        }
    }
label_2:  /* Расчёт счёта игрока */
    VAR16 = IND[1] + ((IND[2] + IND[3] + IND[4] + IND[5] / 5) / 3);
    printf(" %s - %5d", getStrByID(161), VAR16);
    /* конец игрового цикла */
    return 0;
}
