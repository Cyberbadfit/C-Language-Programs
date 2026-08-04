#ifndef BMS_UI_H
#define BMS_UI_H

#include "common.h"

void ui_init(void);
void ui_splash(void);
void ui_header(const char *title);
void ui_footer(void);
void ui_loading(const char *label);
void ui_pause(void);
void ui_clear(void);
void ui_read_line(const char *prompt, char *out, size_t size);
void ui_read_password(const char *prompt, char *out, size_t size);
int ui_read_int(const char *prompt, int min, int max);
double ui_read_amount(const char *prompt, double min);
void ui_success(const char *message);
void ui_error(const char *message);
bool ui_confirm(const char *prompt);

#endif
