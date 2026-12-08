#include "common.h"

typedef struct {
    int64_t hp, power, speed;
} Profile;

int dom_build(const char *id, const char *kind, int64_t x, int64_t y, Tank *out) {
    Profile profile;
    if (strcmp(kind, "light") == 0) profile = (Profile){60, 12, 3};
    else if (strcmp(kind, "medium") == 0) profile = (Profile){90, 18, 2};
    else if (strcmp(kind, "heavy") == 0) profile = (Profile){140, 26, 1};
    else return 0;
    memset(out, 0, sizeof(*out));
    memcpy(out->id, id, strlen(id) + 1);
    memcpy(out->kind, kind, strlen(kind) + 1);
    out->x = x;
    out->y = y;
    out->hp = profile.hp;
    out->max_hp = profile.hp;
    out->power = profile.power;
    out->speed = profile.speed;
    out->alive = true;
    return 1;
}

void dom_render(const Tank *tank, char *line, size_t capacity) {
    snprintf(line, capacity,
             "TANK id=%s kind=%s x=%" PRId64 " y=%" PRId64 " hp=%" PRId64
             " kills=%" PRId64 " shots=%" PRId64 " score=%" PRId64,
             tank->id, tank->kind, tank->x, tank->y, tank->hp, tank->kills,
             tank->shots, tank->score);
}

int dom_invariant(const Tank *tank, int64_t size) {
    return tank->hp >= 0 && tank->hp <= tank->max_hp && tank->speed > 0 &&
           tank->x >= 0 && tank->x < size && tank->y >= 0 && tank->y < size &&
           tank->alive == (tank->hp > 0);
}
