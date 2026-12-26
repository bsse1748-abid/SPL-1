#ifndef TERMINAL_H
#define TERMINAL_H

/* Call once at program start. Returns 1 if the terminal supports ANSI
 * cursor control (needed for the in-place diagram animation). */
int  term_init(void);

/* 1 if term_init() found ANSI support, otherwise 0. */
int  term_ansi(void);

/* Portable millisecond sleep (Windows Sleep / POSIX nanosleep). */
void term_sleep_ms(int ms);

/* Print a prompt and wait for Enter. In ANSI mode the prompt line is
 * erased afterwards so the animation frame is not disturbed. */
void term_wait_enter(const char *prompt);

#endif
