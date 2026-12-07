#include "common.h"

void dom_make_racer(Racer *racer, const char *id, const char *crew,
                    const char *klass, int speed, int handling, int nitro) {
    memset(racer, 0, sizeof(*racer));
    snprintf(racer->id, sizeof(racer->id), "%s", id);
    snprintf(racer->crew, sizeof(racer->crew), "%s", crew);
    snprintf(racer->klass, sizeof(racer->klass), "%s", klass);
    racer->speed = speed;
    racer->handling = handling;
    racer->nitro = nitro;
}

int dom_clamp(int value) {
    if (value < 0) {
        return 0;
    }
    if (value > 100) {
        return 100;
    }
    return value;
}

int dom_stat_value(const Racer *racer, const char *stat) {
    if (strcmp(stat, "speed") == 0) {
        return racer->speed;
    }
    if (strcmp(stat, "handling") == 0) {
        return racer->handling;
    }
    return racer->nitro;
}

void dom_set_stat(Racer *racer, const char *stat, int value) {
    if (strcmp(stat, "speed") == 0) {
        racer->speed = value;
    } else if (strcmp(stat, "handling") == 0) {
        racer->handling = value;
    } else {
        racer->nitro = value;
    }
    racer->version += 1;
}

bool dom_invariants(const Racer *racer) {
    if (strcmp(racer->klass, "stock") != 0 && strcmp(racer->klass, "muscle") != 0
        && strcmp(racer->klass, "tuner") != 0) {
        return false;
    }
    if (racer->runs < 0 || racer->total < 0 || racer->busts < 0) {
        return false;
    }
    return racer->speed >= 0 && racer->speed <= 100
        && racer->handling >= 0 && racer->handling <= 100
        && racer->nitro >= 0 && racer->nitro <= 100;
}
