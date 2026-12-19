#include "colors.h"

#include <string.h>

// function to compare input color with ncurses colors
int define_color(const char* str) {
    if (strcmp(str, "RED") == 0)
        return COLOR_RED;

    if (strcmp(str, "GREEN") == 0)
        return COLOR_GREEN;

    if (strcmp(str, "YELLOW") == 0)
        return COLOR_YELLOW; 

    if (strcmp(str, "BLUE") == 0)
        return COLOR_BLUE;

    if (strcmp(str, "MAGENTA") == 0)
        return COLOR_MAGENTA;

    if (strcmp(str, "CYAN") == 0)
        return COLOR_CYAN;

    if (strcmp(str, "WHITE") == 0)
        return COLOR_WHITE;

    return COLOR_RED;
}

// initialize ncurses colors
void init_colors(int color) {
    if (has_colors()) {
        start_color();
        use_default_colors();
        init_pair(1, color, -1);
    }
}

// print text with selected color
void print_colored(int y, int x, const char* text) {
    if (has_colors()) {
        attron(COLOR_PAIR(1));
    }

    mvprintw(y, x, "%s", text);

    if (has_colors()) {
        attroff(COLOR_PAIR(1));
    }
}