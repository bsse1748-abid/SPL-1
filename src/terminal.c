#define _POSIX_C_SOURCE 200809L      /* must come before any #include (nanosleep) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "terminal.h"

#ifdef _WIN32
  #include <windows.h>
  #ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
    #define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
  #endif
#else
  #include <unistd.h>
  #include <time.h>
#endif

static int g_ansi = 0;

int term_init(void) {
#ifdef _WIN32
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;

    /* fails when output is redirected to a file or pipe: no animation then */
    if (h == INVALID_HANDLE_VALUE || !GetConsoleMode(h, &mode)) {
        g_ansi = 0;
        return 0;
    }
    if (!(mode & ENABLE_VIRTUAL_TERMINAL_PROCESSING)) {
        if (!SetConsoleMode(h, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING)) {
            g_ansi = 0;                 /* old console: use the simple strip view */
            return 0;
        }
    }
    g_ansi = 1;
#else
    const char *term = getenv("TERM");
    g_ansi = isatty(STDOUT_FILENO) && term != NULL && strcmp(term, "dumb") != 0;
#endif
    return g_ansi;
}

int term_ansi(void) {
    return g_ansi;
}

void term_sleep_ms(int ms) {
    if (ms <= 0)
        return;
    fflush(stdout);                     /* show the frame before sleeping */
#ifdef _WIN32
    Sleep((DWORD)ms);
#else
    struct timespec ts;
    ts.tv_sec  = ms / 1000;
    ts.tv_nsec = (long)(ms % 1000) * 1000000L;
    nanosleep(&ts, NULL);
#endif
}

void term_wait_enter(const char *prompt) {
    int c;

    printf("%s", prompt);
    fflush(stdout);
    while ((c = getchar()) != '\n' && c != EOF)
        ;
    if (g_ansi)
        printf("\033[A\r\033[K");       /* up one line, erase the prompt */
    fflush(stdout);
}
