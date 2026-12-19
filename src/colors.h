#pragma once

#include <ncurses.h>

int define_color(const char* str);
void init_colors(int color);
void print_colored(int y, int x, const char* text);