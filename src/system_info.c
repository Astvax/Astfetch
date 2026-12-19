#include "system_info.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/statvfs.h>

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

    FILE* distroFile = fopen("/etc/os-release", "r");

    if (distroFile == NULL) {
        perror("Error opening /etc/os-release");
        return "Unknown";
    }

    char buffer[512];

    while (fgets(buffer, sizeof(buffer), distroFile) != NULL) {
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

                fclose(distroFile);
                return distro;
            }
        }
    }

    fclose(distroFile);
    return NULL;
}

//get hostname by unistd.h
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
    FILE* kernelFile = fopen("/proc/sys/kernel/osrelease", "r");

    if (kernelFile == NULL) {
        perror("Error opening /proc/sys/kernel/osrelease");
        return "Unknown";
    }

    if (fgets(kernel, sizeof(kernel), kernelFile) == NULL) {
        fclose(kernelFile);
        return "Unknown";
    }

    kernel[strcspn(kernel, "\r\n")] = '\0';

    fclose(kernelFile);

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

// get desktop environment from $XDG_SESSION_DESKTOP
const char* get_desktop_environment(void) {
    const char* DE = getenv("XDG_SESSION_DESKTOP");

    if (DE == NULL || DE[0] == '\0') {
        return "Unknown";
    }

    return DE;
}

// get window manager from $XDG_CURRENT_DESKTOP
const char* get_window_manager(void) {
    const char* WM = getenv("XDG_SESSION_TYPE");

    if (WM == NULL || WM[0] == '\0') {
        return "Unknown";
    }

    return WM;
}

// get terminal from $TERM
const char* get_terminal(void) {
    const char* TERM = getenv("TERM");

    if (TERM == NULL || TERM[0] == '\0') {
        return "Unknown";
    } 

    return TERM;
}

// get memory info from /proc/meminfo 
const char* get_memory(void) {
    FILE* memoryFile = fopen("/proc/meminfo", "r");
    
    if (memoryFile == NULL) {
        perror("Error opening /proc/meminfo");
        return "Unknown";
    }

    char buffer[512];
    
    unsigned long long total = 0;
    unsigned long long available = 0;


    while (fgets(buffer, sizeof(buffer), memoryFile) != NULL) {
        if (strncmp(buffer, "MemTotal:", 9) == 0) {
            sscanf(buffer, "MemTotal: %llu kB", &total);
        }

        if (strncmp(buffer, "MemAvailable:",13) == 0) {
            sscanf(buffer, "MemAvailable: %llu kB", &available);
        }
    }


    fclose(memoryFile);
    if (total == 0 || available == 0) {
        return "Unknown";
    }

    unsigned long long used = (total - available);
    double percentage = (double)used/total * 100;

    double totalGB = (double)total / (1024 * 1024);
    double usedGB = (double)used / (1024 * 1024);
    
    static char result[128];

    snprintf(result, sizeof(result), "%.2f GiB / %.2f GiB (%.0f%%)", usedGB, totalGB, percentage);

    return result;
}

// get disk from sys/statvfs.h
const char* get_disk(void) {
    struct statvfs disk;

    if (statvfs("/", &disk) != 0) {
        perror("statvfs");
        return "Unknown";
    }

    unsigned long long total = disk.f_blocks * disk.f_frsize;
    unsigned long long available = disk.f_bavail * disk.f_frsize;
    unsigned long long used = total - available;

    double totalGB = (double)total / (1024 * 1024 * 1024);
    double usedGB = (double)used / (1024 * 1024 * 1024);
    double percentage = (double)used / total * 100;

    static char result[128];

    snprintf(result, sizeof(result), "%.2f GiB / %.2f GiB (%.0f%%)", usedGB, totalGB, percentage);

    return result;
}
