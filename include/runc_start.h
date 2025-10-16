#pragma once

typedef struct container_config {
    const char *rootfs;
    const char *cmd;
    const char *name;
} container_config_t;

int run_container(const container_config_t *cfg);