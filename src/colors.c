#include "colors.h"

#include <string.h>
#include <ncurses.h>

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

// initialize ncruses colors
void init_colors(int color) {
    if (has_colors()) {
        start_color();
        use_default_colors();

        init_pair(1, color, -1);

        
        init_pair(30, COLOR_WHITE, -1);
        init_pair(31, COLOR_BLACK, -1);
        init_pair(32, COLOR_YELLOW, -1);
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


void print_color_blocks(int y, int x) {
    int colors[] = {
        COLOR_BLACK,
        COLOR_RED,
        COLOR_GREEN,
        COLOR_YELLOW,
        COLOR_BLUE,
        COLOR_MAGENTA,
        COLOR_CYAN,
        COLOR_WHITE
    };

    for (int i = 0; i < 8; i++) {
        init_pair(10 + i, COLOR_BLACK, colors[i]);

        attron(COLOR_PAIR(10 + i));
        mvaddstr(y, x + i * 3, "   ");
        attroff(COLOR_PAIR(10 + i));
    }

    if (COLORS >= 16) {
        for (int i = 0; i < 8; i++) {
            init_pair(18 + i, COLOR_BLACK, i + 8);

            attron(COLOR_PAIR(18 + i));
            mvaddstr(y + 1, x + i * 3, "   ");
            attroff(COLOR_PAIR(18 + i));
        }
    }
}