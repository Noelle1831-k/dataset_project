#include "common.h"

void dom_kind_name(AlienKind kind, char *out, size_t cap) {
    if (kind == KIND_SCOUT) {
        snprintf(out, cap, "SCOUT");
    } else if (kind == KIND_DRONE) {
        snprintf(out, cap, "DRONE");
    } else {
        snprintf(out, cap, "TANK");
    }
}

int dom_kind_speed(AlienKind kind) {
    if (kind == KIND_SCOUT) return 1;
    if (kind == KIND_DRONE) return 2;
    return 3;
}

int dom_kind_points(AlienKind kind) {
    if (kind == KIND_SCOUT) return 10;
    if (kind == KIND_DRONE) return 20;
    return 30;
}

bool dom_kind_parse(const char *text, AlienKind *kind) {
    if (strcmp(text, "SCOUT") == 0) {
        *kind = KIND_SCOUT;
        return true;
    }
    if (strcmp(text, "DRONE") == 0) {
        *kind = KIND_DRONE;
        return true;
    }
    if (strcmp(text, "TANK") == 0) {
        *kind = KIND_TANK;
        return true;
    }
    return false;
}

Alien dom_build_alien(int aid, AlienKind kind, int x, int hp) {
    Alien alien;
    alien.aid = aid;
    alien.kind = kind;
    alien.x = x;
    alien.hp = hp;
    alien.max_hp = hp;
    alien.points = dom_kind_points(kind) * hp;
    alien.alive = true;
    return alien;
}

bool dom_damage(Alien *alien, int amount) {
    if (amount <= 0) return false;
    alien->hp -= amount;
    if (alien->hp < 0) alien->hp = 0;
    if (alien->hp == 0) {
        alien->alive = false;
        return true;
    }
    return false;
}

void dom_state_header(const GameState *state, int alive, int total,
                      char *out, size_t cap) {
    snprintf(out, cap,
             "STATE width=%d wave=%d tick=%d score=%d ship=%d shields=%d "
             "alive=%d total=%d game=%s",
             state->width, state->wave, state->tick, state->score,
             state->ship_x, state->shields, alive, total,
             state->game_over ? "OVER" : "ACTIVE");
}

void dom_alien_line(const Alien *alien, char *out, size_t cap) {
    char kind[16];
    dom_kind_name(alien->kind, kind, sizeof(kind));
    snprintf(out, cap,
             "ALIEN id=%d kind=%s x=%d hp=%d/%d status=%s points=%d",
             alien->aid, kind, alien->x, alien->hp, alien->max_hp,
             alien->alive ? "ALIVE" : "DEAD", alien->points);
}
