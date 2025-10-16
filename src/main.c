#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "runc_start.h"

typedef struct {
    const char *subcmd;
    const char *rootfs;
    const char *cmd;
    const char *container_name;
    int cmd_argc;
} config_t;

static void print_usage(FILE *out, const char *prog) {
    fprintf(out,
            "Usage: \n"
            "   %s run --rootfs PATH --cmd /bin/sh [--name demo]\n"
            "   %s -h|--help\n"
            "\n"
            "Options (for 'run'):\n"
            "   --rootfs PATH    Root filesystem directory (required)\n"
            "   --cmd PATH       Absoluete path in new root (e.g. /bin/sh) (required)\n"
            "   --name NAME      Container name (default: modest-container)\n",
            prog, prog);
}

int main(int argc, char *argv[]) {
    const char *prog = argv[0];

    if (argc < 2) {
        print_usage(stderr, prog);
        return EXIT_FAILURE;
    }

    if (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0) {
        print_usage(stdout, prog);
        return EXIT_SUCCESS;
    }

    config_t cfg = {0};
    cfg.container_name = "modest-container";

    // Subcommand handling
    if (strcmp(argv[1], "run") != 0) {
        fprintf(stderr, "Unknown subcommand: %s\n\n", argv[1]);
        print_usage(stderr, prog);
        return EXIT_FAILURE;
    }
    cfg.subcmd = argv[1];

    static struct option long_opts[] = {{"rootfs", required_argument, 0, 'r'},
                                        {"cmd", required_argument, 0, 'c'},
                                        {"name", required_argument, 0, 'n'},
                                        {"help", no_argument, 0, 'h'},
                                        {0, 0, 0, 0}};

    int opt;
    int long_index = 0;
    optind = 2; // start parsing after the subcommand

    while ((opt = getopt_long(argc, argv, "hr:c:n:", long_opts, &long_index)) != -1) {
        switch (opt) {
        case 'h':
            print_usage(stdout, prog);
            return EXIT_SUCCESS;
        case 'r':
            cfg.rootfs = optarg;
            break;
        case 'c':
            cfg.cmd = optarg;
            break;
        case 'n':
            cfg.container_name = optarg;
            break;
        case '?': // getopt_long already printed an error message
        default:
            print_usage(stderr, prog);
            return EXIT_FAILURE;
        }
    }

    // Remaining args after options could be command arguments; record count
    cfg.cmd_argc = argc - optind;

    // Validate required options for 'run'
    if (cfg.rootfs == NULL || cfg.cmd == NULL) {
        fprintf(stderr, "Missing required options for 'run'.\n\n");
        print_usage(stderr, prog);
        return EXIT_FAILURE;
    }

#ifdef DEBUG
    fprintf(stderr, "[DEBUG] subcmd=%s\n", cfg.subcmd ? cfg.subcmd : "(null)");
    fprintf(stderr, "[DEBUG] rootfs=%s\n", cfg.rootfs ? cfg.rootfs : "(null)");
    fprintf(stderr, "[DEBUG] cmd=%s\n", cfg.cmd ? cfg.cmd : "(null)");
    fprintf(stderr, "[DEBUG] name=%s\n", cfg.container_name ? cfg.container_name : "(null)");
    fprintf(stderr, "[DEBUG] cmd_argc=%d\n", cfg.cmd_argc);
#endif

    container_config_t container_cfg = {
        .rootfs = cfg.rootfs,
        .cmd = cfg.cmd,
        .name = cfg.container_name,
    };

    return run_container(&container_cfg);
}
