#define _GNU_SOURCE

#include <fcntl.h>
#include <grp.h>
#include <stdio.h>
#include <unistd.h>

static const uid_t shell_uid = 2000;
static const gid_t shell_gid = 2000;

int main(int argc, char **argv) {
    if (argc < 2 || argv[1][0] != '/') {
        fputs("Usage: run-as-shell /absolute/program [args...]\n", stderr);
        return 2;
    }

    // Open the executable while root can still traverse /data/adb.
    int fd = open(argv[1], O_PATH | O_CLOEXEC);
    if (fd < 0) {
        perror(argv[1]);
        return 1;
    }

    if (setgroups(0, NULL) < 0 || setgid(shell_gid) < 0 || setuid(shell_uid) < 0) {
        perror("Cannot switch to Android shell credentials");
        return 1;
    }
    if (getuid() != shell_uid || geteuid() != shell_uid ||
        getgid() != shell_gid || getegid() != shell_gid || getgroups(0, NULL) != 0) {
        fputs("Expected UID/GID 2000 with no supplementary groups\n", stderr);
        return 1;
    }

    char path[64];
    snprintf(path, sizeof(path), "/proc/self/fd/%d", fd);
    execv(path, argv + 1);
    perror(argv[1]);
    return 1;
}
