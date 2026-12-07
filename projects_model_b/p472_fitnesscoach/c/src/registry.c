#include "common.h"

Exercise *reg_find_exercise(Registry *reg, const char *id) {
    for (int i = 0; i < reg->nex; ++i) {
        if (strcmp(reg->exercises[i].id, id) == 0) return &reg->exercises[i];
    }
    return NULL;
}

Client *reg_find_client(Registry *reg, const char *id) {
    for (int i = 0; i < reg->nclients; ++i) {
        if (strcmp(reg->clients[i].id, id) == 0) return &reg->clients[i];
    }
    return NULL;
}

int reg_exercise_count(const Registry *reg) {
    return reg->nex;
}

int reg_client_count(const Registry *reg) {
    return reg->nclients;
}

int64_t reg_total_volume(const Registry *reg) {
    int64_t total = 0;
    for (int i = 0; i < reg->nclients; ++i) total += reg->clients[i].total;
    return total;
}
