#ifndef PLATFORM_H
#define PLATFORM_H

#ifdef __TURBOC__
    /* MS-DOS / Borland Turbo C++ 3.01 */
    #include <dos.h>
    #include <conio.h>
#else
    /* Linux / POSIX */
    #ifndef _POSIX_C_SOURCE
        #define _POSIX_C_SOURCE 199309L
    #endif
    #include <time.h>
    #include <unistd.h>
    #include <termios.h>
    #include <stdio.h>

    static inline void delay(unsigned int ms) {
        struct timespec ts;
        ts.tv_sec = ms / 1000;
        ts.tv_nsec = (ms % 1000) * 1000000L;
        nanosleep(&ts, NULL);
    }
    static inline int getch(void) {
        struct termios oldt, newt;
        int ch;
        /* Save current terminal settings */
        tcgetattr(STDIN_FILENO, &oldt);
        newt = oldt;
        /* Disable line buffering (ICANON) and character echo (ECHO) */
        newt.c_lflag &= ~(ICANON | ECHO);
        tcsetattr(STDIN_FILENO, TCSANOW, &newt);
        
        ch = getchar();
        
        /* Restore original terminal settings immediately */
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        return ch;
    }
    static inline void clrscr(void) {
        /* \033[2J clears the entire screen; \033[H moves cursor to (1,1) */
        printf("\033[2J\033[H");
        fflush(stdout);
    }

    static inline void gotoxy(int x, int y) {
        /* ANSI cursor positioning uses 1-based row;column (y;x) */
        printf("\033[%d;%dH", y, x);
        fflush(stdout);
    }

    static inline void clreol(void) {
        /* \033[K erases from cursor to the end of the current line */
        printf("\033[K");
        fflush(stdout);
    }
#endif

#endif /* PLATFORM_H */
