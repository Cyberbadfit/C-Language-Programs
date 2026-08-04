#include "ui.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
#else
#include <termios.h>
#include <unistd.h>
#endif

#define RESET "\033[0m"
#define CYAN "\033[96m"
#define BLUE "\033[94m"
#define GREEN "\033[92m"
#define RED "\033[91m"
#define YELLOW "\033[93m"
#define WHITE "\033[97m"
#define BOLD "\033[1m"
#define DIM "\033[2m"

static void trim(char *text) {
    size_t n = strlen(text);
    while (n > 0U && (text[n - 1U] == '\n' || text[n - 1U] == '\r')) text[--n] = '\0';
}

static void ui_wait(double seconds) {
    clock_t start = clock();
    while ((double)(clock() - start) / (double)CLOCKS_PER_SEC < seconds) { }
}

void ui_init(void) {
#ifdef _WIN32
    HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (output != INVALID_HANDLE_VALUE && GetConsoleMode(output, &mode)) {
        (void)SetConsoleMode(output, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }
#endif
}

void ui_clear(void) { (void)printf("\033[2J\033[H"); }

void ui_footer(void) {
    (void)printf("\n" DIM CYAN "  +----------------------------------------------------------------------+\n" RESET);
    (void)printf(DIM CYAN "  | " RESET "Developed by " BOLD WHITE "CYBERBADFIT" RESET DIM CYAN " | Secure local banking console" RESET "                 " DIM CYAN "|\n" RESET);
    (void)printf(DIM CYAN "  +----------------------------------------------------------------------+\n" RESET);
}

void ui_header(const char *title) {
    ui_clear();
    (void)printf("\n" CYAN "  +----------------------------------------------------------------------+\n" RESET);
    (void)printf(CYAN "  | " RESET BOLD WHITE "CYBERBADFIT BANK" RESET "  " DIM "|" RESET "  " BLUE BOLD "%-42s" RESET CYAN " |\n" RESET, title);
    (void)printf(CYAN "  +----------------------------------------------------------------------+\n" RESET);
}

void ui_loading(const char *label) {
    unsigned int step;
    (void)printf("  " DIM "[%s]" RESET "\n", label);
    for (step = 0U; step <= 20U; ++step) {
        unsigned int filled = step;
        (void)printf("  " CYAN "[" RESET);
        while (filled-- > 0U) (void)printf(GREEN "#" RESET);
        for (filled = step; filled < 20U; ++filled) (void)printf(DIM "." RESET);
        (void)printf(CYAN "]" RESET " %3u%%\r", step * 5U);
        fflush(stdout);
        ui_wait(0.025);
    }
    (void)printf("  " GREEN "[READY]" RESET " %-52s\n", label);
}

void ui_splash(void) {
    ui_clear();
    (void)printf("\n" CYAN BOLD);
    (void)printf("  +----------------------------------------------------------------------+\n");
    (void)printf("  |   ____ _   _ ____  _____ ____  ____    _    ____  _____ _____       |\n");
    (void)printf("  |  / ___| | | | __ )| ____|  _ \\| __ )  / \\  |  _ \\|  ___|_   _|      |\n");
    (void)printf("  | | |   | |_| |  _ \\|  _| | |_) |  _ \\ / _ \\ | | | | |_    | |        |\n");
    (void)printf("  | | |___|  _  | |_) | |___|  _ <| |_) / ___ \\| |_| |  _|   | |        |\n");
    (void)printf("  |  \\____|_| |_|____/|_____|_| \\_\\____/_/   \\_\\____/|_|     |_|        |\n");
    (void)printf("  +----------------------------------------------------------------------+\n" RESET);
    (void)printf(YELLOW BOLD "                 BANK MANAGEMENT SYSTEM" RESET DIM "  |  version %s\n\n" RESET, BMS_VERSION);
    ui_loading("Starting secure services");
    ui_loading("Loading encrypted local records");
    ui_footer();
}

void ui_read_line(const char *prompt, char *out, size_t size) {
    if (size == 0U) return;
    for (;;) {
        (void)printf("  " CYAN ">" RESET " %s", prompt);
        fflush(stdout);
        if (fgets(out, (int)size, stdin) != NULL) {
            trim(out);
            if (out[0] != '\0') return;
        }
        (void)printf(RED "  [!] A value is required.\n" RESET);
    }
}

void ui_read_password(const char *prompt, char *out, size_t size) {
    size_t length = 0U;
    int ch;
    (void)printf("  " CYAN ">" RESET " %s", prompt);
    fflush(stdout);
#ifdef _WIN32
    while ((ch = _getch()) != '\r' && ch != '\n') {
        if ((ch == '\b' || ch == 127) && length > 0U) {
            --length;
            (void)printf("\b \b");
        } else if (isprint((unsigned char)ch) && length + 1U < size) {
            out[length++] = (char)ch;
            (void)printf("*");
        }
    }
#else
    {
        struct termios oldt, newt;
        (void)tcgetattr(STDIN_FILENO, &oldt);
        newt = oldt;
        newt.c_lflag &= (tcflag_t)~ECHO;
        (void)tcsetattr(STDIN_FILENO, TCSANOW, &newt);
        if (fgets(out, (int)size, stdin) != NULL) { trim(out); length = strlen(out); }
        (void)tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    }
#endif
    out[length] = '\0';
    (void)printf("\n");
}

int ui_read_int(const char *prompt, int min, int max) {
    char line[64], *end;
    long value;
    for (;;) {
        ui_read_line(prompt, line, sizeof line);
        value = strtol(line, &end, 10);
        if (*end == '\0' && value >= min && value <= max) return (int)value;
        (void)printf(RED "  [!] Enter a number from %d to %d.\n" RESET, min, max);
    }
}

double ui_read_amount(const char *prompt, double min) {
    char line[64], *end;
    double value;
    for (;;) {
        ui_read_line(prompt, line, sizeof line);
        value = strtod(line, &end);
        if (*end == '\0' && value >= min) return value;
        (void)printf(RED "  [!] Enter an amount of at least %.2f.\n" RESET, min);
    }
}

void ui_success(const char *message) { (void)printf(GREEN "  [+] %s\n" RESET, message); }
void ui_error(const char *message) { (void)printf(RED "  [!] %s\n" RESET, message); }
bool ui_confirm(const char *prompt) { char answer[8]; ui_read_line(prompt, answer, sizeof answer); return answer[0] == 'y' || answer[0] == 'Y'; }
void ui_pause(void) { char line[4]; (void)printf(YELLOW "\n  Press Enter to continue..." RESET); (void)fgets(line, (int)sizeof line, stdin); }
