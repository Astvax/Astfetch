#include "system_info.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

const char* get_username(void) {
    const char* username = getenv("USER");
    if (!username) {
        return "Unknown";
    }
    return username;
}

// get distro from /etc/os-release
const char* get_distro_name(void) {
    static char distro[256];

    FILE* distrofile = fopen("/etc/os-release", "r");

    if (distrofile == NULL) {
        perror("Error opening /etc/os-release");
        return NULL;
    }

    char buffer[512];

    while (fgets(buffer, sizeof(buffer), distrofile) != NULL) {
        if (strncmp(buffer, "PRETTY_NAME=", 12) == 0) {
            char* value = strchr(buffer, '=');

            if (value != NULL) {
                value++;
                value[strcspn(value, "\r\n")] = '\0';

                if (*value == '"') {
                    value++;
                    char* end = strchr(value, '"');

                    if (end != NULL) {
                        *end = '\0';
                    }
                }

                snprintf(distro, sizeof(distro), "%s", value);

                fclose(distrofile);
                return distro;
            }
        }
    }

    fclose(distrofile);
    return NULL;
}

//get hostname by unistd
const char* get_hostname(void) {
    static char hostname[256];
    
    if (gethostname(hostname, sizeof(hostname)) != 0) {
        return "Unknown";
    }

    hostname[sizeof(hostname)-1] = '\0';

    return hostname;
}

// get kernel from /proc/sys/kernel/osrelease
const char* get_kernel(void) {
    static char kernel[256];
    FILE* kernelfile = fopen("/proc/sys/kernel/osrelease", "r");

    if (kernelfile == NULL) {
        perror("Error opening /proc/sys/kernel/osrelease");
        return "Unknown";
    }

    if (fgets(kernel, sizeof(kernel), kernelfile) == NULL) {
        fclose(kernelfile);
        return "Unknown";
    }

    kernel[strcspn(kernel, "\r\n")] = '\0';

    fclose(kernelfile);

    return kernel;
}

// get uptime from /proc/uptime
double get_uptime(void) {
    double uptime = 0;

    FILE* uptimeFile = fopen("/proc/uptime", "r");

    if (uptimeFile == NULL) {
        perror("Error opening /proc/uptime");
        return 0;
    }

    if (fscanf(uptimeFile, "%lf", &uptime) != 1) {
        fclose(uptimeFile);
        return 0;
    }

    fclose(uptimeFile);

    return uptime;
}

// get shell from $SHELL and shell version by --version
const char* get_shell(void) {
    static char version[256];

    const char* shell = getenv("SHELL");

    if (shell == NULL) {
        return "Unknown";
    }
    
    char command[512];
    snprintf(command, sizeof(command), "\"%s\" --version", shell);
    FILE * pipe = popen(command, "r");

    if (pipe == NULL) {
        return "Unknown";
    }

    if (fgets(version, sizeof(version), pipe) == NULL) {
        pclose(pipe);
        return "Unknown";
    }

    pclose(pipe);

    version[strcspn(version, "\r\n")] = '\0';

    return version;
}

// get desktop environment from XDG_SESSION_DESKTOP
const char* get_desktop_environment(void) {
    const char* DE = getenv("XDG_CURRENT_DESKTOP");

    if (DE == NULL || DE[0] == '\0') {
        return "Unknown";
    }

    return DE;
}

// get window manager from XDG_CURRENT_DESKTOP
const char* get_window_manager(void) {
    const char* WM = getenv("XDG_CURRENT_DESKTOP");

    if (WM == NULL || WM[0] == '\0') {
        return "Unknown";
    }

    return WM;
}

