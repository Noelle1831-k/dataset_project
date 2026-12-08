#include "common.h"

void dom_init_state(RaceState *state, int64_t track, int64_t laps, int64_t surface) {
    memset(state, 0, sizeof(*state));
    state->config.track = track;
    state->config.laps = laps;
    state->config.surface = surface;
}

int64_t dom_total_distance(const RaceConfig *config) {
    return config->track * config->laps;
}

const char *dom_mode_name(int mode) {
    if (mode == MODE_ATTACK) {
        return "ATTACK";
    }
    if (mode == MODE_CONSERVE) {
        return "CONSERVE";
    }
    return "PACE";
}

int64_t dom_mode_cost(int mode) {
    if (mode == MODE_ATTACK) {
        return 9;
    }
    if (mode == MODE_CONSERVE) {
        return 3;
    }
    return 6;
}

int64_t dom_mode_multiplier(int mode) {
    if (mode == MODE_ATTACK) {
        return 112;
    }
    if (mode == MODE_CONSERVE) {
        return 86;
    }
    return 100;
}

int dom_mode_from_text(const char *text) {
    if (strcmp(text, "ATTACK") == 0) {
        return MODE_ATTACK;
    }
    if (strcmp(text, "CONSERVE") == 0) {
        return MODE_CONSERVE;
    }
    return MODE_PACE;
}

bool dom_valid_fields(int64_t speed, int64_t grip, int64_t boost, int64_t aggression) {
    return speed >= 1 && speed <= 100 && grip >= 1 && grip <= 100 &&
           boost >= 1 && boost <= 100 && aggression >= 0 && aggression <= 100;
}

void dom_make_car(Car *car, const char *cid, const char *team, int64_t speed, int64_t grip,
                  int64_t boost, int mode, int64_t aggression) {
    memset(car, 0, sizeof(*car));
    strcpy(car->cid, cid);
    strcpy(car->team, team);
    car->speed = speed;
    car->grip = grip;
    car->boost = boost;
    car->mode = mode;
    car->aggression = aggression;
    car->energy = 100;
    car->status = CAR_ACTIVE;
}

int64_t dom_tick_delta(const Car *car, const RaceConfig *config) {
    int64_t base = car->speed + (car->grip * 2) / 5 + car->boost / 5;
    int64_t surface_mod = 100 + config->surface / 4;
    int64_t aggression_mod = 100 + car->aggression / 20;
    return base * surface_mod * aggression_mod * dom_mode_multiplier(car->mode) / 1000000;
}

int64_t dom_obstacle_loss(const Car *car) {
    return 8 + (100 - car->grip) / 10;
}

int64_t dom_finish_bonus(int64_t position) {
    int64_t bonus = 400 - (position - 1) * 60;
    return bonus > 0 ? bonus : 0;
}
