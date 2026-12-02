#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mount.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

static pid_t start_terminal(const char *device) {
    pid_t pid = fork();

    if (pid < 0) {
        dprintf(STDERR_FILENO, "[KIX] fork failed for %s: %s\n",
                device, strerror(errno));
        return -1;
    }

    if (pid == 0) {
        if (setsid() < 0)
            _exit(1);

        int tty = open(device, O_RDWR);
        if (tty < 0) {
            dprintf(STDERR_FILENO, "[KIX] cannot open %s: %s\n",
                    device, strerror(errno));
            _exit(1);
        }

        if (dup2(tty, STDIN_FILENO) < 0 ||
            dup2(tty, STDOUT_FILENO) < 0 ||
            dup2(tty, STDERR_FILENO) < 0)
            _exit(1);

        if (tty > STDERR_FILENO)
            close(tty);

        char *const args[] = { "/bin/kix-terminal", NULL };
        execv(args[0], args);

        dprintf(STDERR_FILENO, "[KIX] cannot start terminal: %s\n",
                strerror(errno));
        _exit(127);
    }

    return pid;
}

static void mount_system_filesystems(void) {
    if (mount("devtmpfs", "/dev", "devtmpfs", MS_NOSUID, "mode=0755") < 0 &&
        errno != EBUSY) {
        dprintf(STDERR_FILENO, "[KIX] devtmpfs mount failed: %s\\n",
                strerror(errno));
    }

    mount("proc", "/proc", "proc", MS_NOSUID | MS_NOEXEC | MS_NODEV, NULL);
    mount("sysfs", "/sys", "sysfs", MS_NOSUID | MS_NOEXEC | MS_NODEV, NULL);
}

int main(void) {
    pid_t tty1_pid;
    pid_t serial_pid;
    int status;

    mount_system_filesystems();

    dprintf(STDOUT_FILENO, "\nHello, Everyone.\n");
    dprintf(STDOUT_FILENO, "[KIX] Starting keyboard-enabled terminals...\n");

    tty1_pid = start_terminal("/dev/tty1");
    serial_pid = start_terminal("/dev/ttyS0");

    dprintf(STDOUT_FILENO, "[KIX] Virtual-console terminal: %s\n",
            tty1_pid > 0 ? "started" : "unavailable");
    dprintf(STDOUT_FILENO, "[KIX] Serial terminal: %s\n",
            serial_pid > 0 ? "started" : "unavailable");

    for (;;) {
        pid_t dead = waitpid(-1, &status, 0);

        if (dead < 0) {
            if (errno == EINTR)
                continue;
            sleep(1);
            continue;
        }

        sleep(1);

        if (dead == tty1_pid)
            tty1_pid = start_terminal("/dev/tty1");
        else if (dead == serial_pid)
            serial_pid = start_terminal("/dev/ttyS0");
    }
}
