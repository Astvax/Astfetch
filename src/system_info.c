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
    const char* DE = getenv("XDG_CURRENT_DESKTOP");

    if (DE == NULL || DE[0] == '\0') {
        return "Unknown";
    }

    return DE;
}

// get window manager from $XDG_CURRENT_DESKTOP
const char* get_session_type(void) {
    const char* ST = getenv("XDG_SESSION_TYPE");

    if (ST == NULL || ST[0] == '\0') {
        return "Unknown";
    }

    return ST;
}

// get terminal from $TERM
const char* get_terminal(void) {
    const char* TERM = getenv("TERM");

    if (TERM == NULL || TERM[0] == '\0') {
        return "Unknown";
    } 

    return TERM;
}

// get CPU info from /proc/cpuinfo and sysconf()
const char* get_cpu(void) {
    static char result[256];

    FILE* cpuFile = fopen("/proc/cpuinfo", "r");

    if (cpuFile == NULL) {
        perror("Error opening /proc/cpuinfo");
        return "Unknown";
    }

    char buffer[512];
    char model[256] = "Unknown";
    double frequency = 0;

    while (fgets(buffer, sizeof(buffer), cpuFile) != NULL) {
        if (strncmp(buffer, "model name", 10) == 0 ||
            strncmp(buffer, "Hardware", 8) == 0 ||
            strncmp(buffer, "Processor", 9) == 0) {

            char* value = strchr(buffer, ':');

            if (value != NULL) {
                value++;
                while (*value == ' ' || *value == '\t') {
                    value++;
                }

                value[strcspn(value, "\r\n")] = '\0';
                snprintf(model, sizeof(model), "%s", value);
            }
        }

        if (strncmp(buffer, "cpu MHz", 7) == 0 && frequency == 0) {
            sscanf(buffer, "cpu MHz : %lf", &frequency);
        }
    }

    fclose(cpuFile);

    long threads = sysconf(_SC_NPROCESSORS_ONLN);

    if (threads < 1) {
        threads = 1;
    }

    if (frequency > 0) {
        snprintf(result, sizeof(result), "%.180s (%ld) @ %.2f GHz",
                model, threads, frequency / 1000.0);
    }
    
    else {
        snprintf(result, sizeof(result), "%.180s (%ld)", model, threads);
    }

    return result;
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
    if (total == 0) {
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

// get swap info from /proc/meminfo
const char* get_swap(void) {
    FILE* swapFile = fopen("/proc/meminfo", "r");

    if (swapFile == NULL) {
        perror("Error opening /proc/meminfo");
        return "Unknown";
    }

    char buffer[512];

    unsigned long long total = 0;
    unsigned long long free = 0;

    while (fgets(buffer, sizeof(buffer), swapFile) != NULL) {
        if (strncmp(buffer, "SwapTotal:", 10) == 0) {
            sscanf(buffer, "SwapTotal: %llu kB", &total);
        }

        if (strncmp(buffer, "SwapFree:", 9) == 0) {
            sscanf(buffer, "SwapFree: %llu kB", &free);
        }
    }

    fclose(swapFile);

    if (total == 0) {
        return "0 B / 0 B (0%)";
    }

    unsigned long long used = total - free;

    double totalGB = (double)total / (1024 * 1024);
    double usedGB = (double)used / (1024 * 1024);

    double percentage = (double)used / total * 100;

    static char result[128];

    snprintf(result, sizeof(result), "%.2f GiB / %.2f GiB (%.0f%%)",
             usedGB, totalGB, percentage);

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
    
    if (total == 0) {
        return "Unknown";
    }

    double totalGB = (double)total / (1024 * 1024 * 1024);
    double usedGB = (double)used / (1024 * 1024 * 1024);
    double percentage = (double)used / total * 100;

    static char result[128];

    snprintf(result, sizeof(result), "%.2f GiB / %.2f GiB (%.0f%%)", usedGB, totalGB, percentage);

    return result;
}

// get local ip by ip
const char* get_local_ip(void) {
    static char ip[64];

    FILE* pipe = popen("ip -o -4 addr show scope global | awk 'NR==1 {print $4}'", "r");

    if (pipe == NULL) {
        return "Unknown";
    }

    if (fgets(ip, sizeof(ip), pipe) == NULL) {
        pclose(pipe);
        return "Unknown";
    }

    pclose(pipe);
    ip[strcspn(ip, "\n")] = '\0';

    return ip;
}

// get locale from $LANG
const char * get_locale(void) {
    const char * LOCALE = getenv("LANG");

    if (LOCALE == NULL || LOCALE[0] == '\0') {
        return "Unknown";
    }
    
    return LOCALE;
}


