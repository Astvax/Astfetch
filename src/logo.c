#include "logo.h"

#include <stdlib.h>
#include <stdio.h>

void print_astfetch(WINDOW* win, int mode) {
    const char* filename = (mode == 1)
        ? "assets/astfetch1.txt"
        : "assets/astfetch2.txt";

    FILE* astfetch = fopen(filename, "r");

    if (astfetch == NULL) {
        perror("Error opening astfetch file");
        return;
    }

    char buffer[512];
    int y = 1;

    if (has_colors()) {
        wattron(win, COLOR_PAIR(1));
    }

    while (fgets(buffer, sizeof(buffer), astfetch) != NULL) {
        mvwprintw(win, y, 2, "%s", buffer);
        y++;
    }

    if (has_colors()) {
        wattroff(win, COLOR_PAIR(1));
    }

    fclose(astfetch);
}