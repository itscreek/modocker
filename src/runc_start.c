#define _GNU_SOURCE
#include <sched.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mount.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <sys/wait.h>
#include <unistd.h>

#include "runc_start.h"

struct clone_t {
    /*
     * Reserve some space for clone() to locate arguments
     */
    char stack[4096] __attribute__((aligned(16)));
    char stack_ptr[0];

    container_config_t cfg;
};

static void setup_rootfs(const char *rootfs) {
    mount(NULL, "/", NULL, MS_PRIVATE | MS_REC, NULL);

    if (mount(rootfs, rootfs, NULL, MS_BIND | MS_REC, NULL) == -1) {
        perror("bind mount");
        exit(1);
    }

    char oldroot[256];
    snprintf(oldroot, sizeof(oldroot), "%s/.old_root", rootfs);
    mkdir(oldroot, 0700);

    if (syscall(SYS_pivot_root, rootfs, oldroot) == -1) {
        perror("pivot root");
        exit(1);
    }

    if (chdir("/") == -1) {
        perror("chdir");
        exit(1);
    }

    umount2("/.old_root", MNT_DETACH);

    mount("proc", "/proc", "proc", 0, "");
}

static int child_main(void *arg) {
    struct clone_t *ca = (struct clone_t *)arg;
    container_config_t cfg = ca->cfg;

    sethostname(cfg.name, strlen(cfg.name));

    setup_rootfs(cfg.rootfs);

    char *environ[] = { NULL };
    char *prog = strdup(cfg.cmd);
    char *argv_exec[] = { prog, NULL };
    execve(prog, argv_exec, environ);

    perror("container process failed");
    return 1;
}

int run_container(const container_config_t *cfg) {
    struct clone_t ca;
    ca.cfg = *cfg;

    int clone_flags = CLONE_NEWUTS | CLONE_NEWPID | CLONE_NEWIPC | CLONE_NEWNS | SIGCHLD;
    pid_t child_pid = clone(child_main, ca.stack_ptr, clone_flags, &ca);

    int status;
    pid_t w = waitpid(child_pid, &status, 0);

    if (WIFEXITED(status))
        return WEXITSTATUS(status);

    if (WIFSIGNALED(status)) {
        fprintf(stderr, "Container has terminated with : signal=%d\n", WTERMSIG(status));
        return -1;
    }

    return -1;
}
