#define _GNU_SOURCE
#include <stdio.h>
#include <string.h>
#include <sys/reboot.h>
#include <sys/utsname.h>
#include <unistd.h>

static void print_help(void) {
    puts("\nKIX Terminal commands:");
    puts("  help       Show available commands");
    puts("  about      Show KIX Linux information");
    puts("  version    Show kernel version");
    puts("  uname      Show system architecture");
    puts("  echo TEXT Print text");
    puts("  clear      Clear the terminal");
    puts("  reboot     Restart KIX Linux");
    puts("  poweroff   Shut down KIX Linux");
    puts("");
}

static void run_command(char *line) {
    while (*line == ' ' || *line == '\t')
        ++line;

    if (*line == '\0')
        return;

    if (strcmp(line, "help") == 0) {
        print_help();
    } else if (strcmp(line, "about") == 0) {
        puts("\nKIX Linux");
        puts("Linux kernel-based operating system");
        puts("Architecture: x86_64");
        puts("Terminal: KIX Terminal");
        puts("");
    } else if (strcmp(line, "version") == 0) {
        struct utsname info;
        if (uname(&info) == 0)
            printf("Linux kernel: %s\n", info.release);
        else
            perror("uname");
    } else if (strcmp(line, "uname") == 0) {
        struct utsname info;
        if (uname(&info) == 0)
            printf("%s %s %s %s %s\n", info.sysname, info.nodename,
                   info.release, info.version, info.machine);
        else
            perror("uname");
    } else if (strncmp(line, "echo ", 5) == 0) {
        puts(line + 5);
    } else if (strcmp(line, "clear") == 0) {
        fputs("\033[2J\033[H", stdout);
    } else if (strcmp(line, "reboot") == 0) {
        puts("Restarting KIX Linux...");
        fflush(stdout);
        reboot(RB_AUTOBOOT);
        perror("reboot");
    } else if (strcmp(line, "poweroff") == 0) {
        puts("Shutting down KIX Linux...");
        fflush(stdout);
        reboot(RB_POWER_OFF);
        perror("poweroff");
    } else {
        printf("Unknown command: %s\nType 'help' for commands.\n", line);
    }
}

int main(void) {
    char line[256];

    puts("\n========================================");
    puts("           KIX TERMINAL");
    puts("========================================");
    puts("Keyboard and terminal input are ready.");
    puts("Type 'help' to see available commands.\n");

    for (;;) {
        fputs("KIX> ", stdout);
        fflush(stdout);

        if (fgets(line, sizeof(line), stdin) == NULL) {
            clearerr(stdin);
            sleep(1);
            continue;
        }

        line[strcspn(line, "\r\n")] = '\0';
        run_command(line);
    }
}
