#include "colors.h"
#include "system_info.h"
#include "logo.h"

#include <stdio.h>
#include <ncurses.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#include <ifaddrs.h>
#include <arpa/inet.h>
#include <net/if.h>

// main func
int main(int argc, char* argv[]) {

    srand((unsigned int)time(NULL)); // for random logo

    initscr();
    
    int STANDARD_COLOR = COLOR_RED;

    char* color;

    if (argc >= 3 && (strcmp(argv[1], "--color") == 0 ||  strcmp(argv[1], "--c") == 0)) {
        color = argv[2];
        // uppercase string from argv
        for (int i = 0; color[i] != '\0'; i++) {
            color[i] = toupper((unsigned char)color[i]); 
        }

        STANDARD_COLOR = define_color(color);
    }


    init_colors(STANDARD_COLOR);

    keypad(stdscr, TRUE);
    noecho();
    curs_set(0);

    int ch;
    int logo_mode = rand() % 2 + 1;

    const char* logo_path = "assets/distros/lfs.txt";

    const int LOGO_X = 3;
    const int LOGO_GAP = 2;

    const int logo_width = get_logo_width(logo_path);
    const int X_POS = LOGO_X + logo_width + LOGO_GAP;

    while (true) {
        clear();
        box(stdscr, 0, 0);

        // Print AstFetch logo
        print_astfetch(stdscr, logo_mode);

        int y, x;
        getyx(stdscr, y, x);

        (void)x;

        // print DISTRO LOGO
        print_distro_logo(stdscr, logo_path, y, LOGO_X);

        if (has_colors()) {
            wattron(stdscr, COLOR_PAIR(1));
        }

        mvprintw(y, X_POS, "%s@%s",get_username(), get_hostname());
        y++;
        size_t len = strlen(get_username()) + strlen(get_hostname()) + 1;

        char* underlines = malloc(len + 1);

        if (underlines != NULL) {
            for (size_t i = 0; i < len; i++) {
                underlines[i] = '-';
            }

            underlines[len] = '\0';

            mvprintw(y, X_POS, "%s", underlines);

            free(underlines);
        }

        y++;

        if (has_colors()) {
            wattroff(stdscr, COLOR_PAIR(1));
        }

        // print OS:
        print_colored(y, X_POS, "OS: ");
        mvprintw(y, X_POS + 4, "%s", get_distro_name() ? get_distro_name() : "Unknown");
        y++;

        // print HOST:
        print_colored(y, X_POS, "Host: ");
        mvprintw(y, X_POS + 6, "%s", get_hostname());
        y++;

        // print KERNEL:
        print_colored(y, X_POS, "Kernel: ");
        mvprintw(y, X_POS + 8, "%s", get_kernel());
        y++;

        // print UPTIME:
        int seconds = get_uptime();
        int hours = seconds / 3600;
        int minutes = (seconds % 3600) / 60;

        char* hour = (hours == 1) ? "hour" : "hours";
        char* min = (minutes == 1) ? "minute" : "minutes";

        print_colored(y, X_POS, "Uptime: ");
        mvprintw(y, X_POS + 8, "%d %s, %d %s", hours, hour, minutes, min);
        y++;

        // print SHELL:
        print_colored(y, X_POS, "Shell: ");
        mvprintw(y, X_POS + 7, "%s", get_shell());
        y++;

        // print DE:
        print_colored(y, X_POS, "DE: ");
        mvprintw(y, X_POS + 4, "%s", get_desktop_environment());
        y++;

        // pirnt ST:
        print_colored(y, X_POS, "ST: ");
        mvprintw(y, X_POS + 4, "%s", get_session_type());
        y++;
        
        // print TERMINAL:
        print_colored(y, X_POS, "Terminal: ");
        mvprintw(y, X_POS + 10, "%s", get_terminal());
        y++;

        // print CPU:
        print_colored(y, X_POS, "CPU: ");
        mvprintw(y, X_POS + 5, "%s", get_cpu());
        y++;

        // print MEMORY:
        print_colored(y, X_POS, "Memory: ");
        mvprintw(y, X_POS + 8, "%s", get_memory());
        y++;

        // print SWAP:
        print_colored(y, X_POS, "Swap: ");
        mvprintw(y, X_POS + 6, "%s", get_swap());
        y++;

        // print DISK:
        print_colored(y, X_POS, "Disk (/): ");
        mvprintw(y, X_POS + 10, "%s", get_disk());
        y++;

        // pirnt LOCAL IP:
        print_colored(y, X_POS, "Local IP: ");
        mvprintw(y, X_POS + 10, "%s", get_local_ip());
        y++;

        // print LOCALE:
        print_colored(y, X_POS, "Locale: ");
        mvprintw(y, X_POS + 8, "%s", get_locale());
        y++;

        print_color_blocks(y+1, X_POS);

        refresh();

        ch = getch();

        if (ch == 'q' || ch == 'Q') {
            break;
        }
    }

    endwin();
    return 0;
}
