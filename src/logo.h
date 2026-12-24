#pragma once

#include <ncurses.h>

void print_astfetch(WINDOW* win, int mode);
void print_distro_logo(WINDOW* win, const char* filename, int y, int x);
int get_logo_width(const char* path);