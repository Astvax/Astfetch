#include "logo.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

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

void print_distro_logo(WINDOW* win, const char* filename, int y, int x) {
    FILE* logo = fopen(filename, "r");

    if (logo == NULL) {
        return;
    }

    char buffer[512];
    int color = 1;

    while (fgets(buffer, sizeof(buffer), logo) != NULL) {
        wmove(win, y, x);

        for (int i = 0; buffer[i] != '\0'; i++) {
            if (buffer[i] == '$' &&
                buffer[i + 1] >= '1' &&
                buffer[i + 1] <= '3') {

                color = 30 + (buffer[i + 1] - '1');

                if (has_colors()) {
                    wattrset(win, COLOR_PAIR(color));
                }

                i++;
            }
            else if (buffer[i] != '\n' && buffer[i] != '\r') {
                waddch(win, buffer[i]);
            }
        }

        y++;
    }

    wattrset(win, A_NORMAL);
    fclose(logo);
}


int get_logo_width(const char* path) {
    FILE* file = fopen(path, "r");

    if (file == NULL) {
        return 0;
    }

    char buffer[1024];
    int max_width = 0;

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        int width = 0;

        for (int i = 0; buffer[i] != '\0'; i++) {
            // Skip color markers
            if (buffer[i] == '$' &&
                buffer[i + 1] >= '1' &&
                buffer[i + 1] <= '3') {

                i++;
            }
            else if (buffer[i] != '\n' && buffer[i] != '\r') {
                width++;
            }
        }

        if (width > max_width) {
            max_width = width;
        }
    }

    fclose(file);

    return max_width;
}