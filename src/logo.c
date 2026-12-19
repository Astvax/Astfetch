#include "logo.h"
#include <stdio.h>


// print astfetch logo from astfetch.txt
void print_astfetch(WINDOW* win) {
    FILE* astfetch = fopen("assets/astfetch.txt", "r");

    if (astfetch == NULL) {
        perror("Error opening astfetch.txt");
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
    wrefresh(win);
}