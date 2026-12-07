#include "app.h"

void plane_init(Plane *p, const char *pid, const char *cls, int atk, int defense, int speed, int cost) {
    snprintf(p->pid, sizeof(p->pid), "%s", pid);
    snprintf(p->cls, sizeof(p->cls), "%s", cls);
    p->atk = atk;
    p->defense = defense;
    p->speed = speed;
    p->cost = cost;
    p->missions = 0;
    p->kills = 0;
    p->damage = 0;
}

int plane_power(const Plane *p) {
    return p->atk * 3 + p->defense * 2 + p->speed;
}

int plane_field(const Plane *p, const char *field) {
    if (strcmp(field, "atk") == 0) {
        return p->atk;
    }
    if (strcmp(field, "def") == 0) {
        return p->defense;
    }
    if (strcmp(field, "speed") == 0) {
        return p->speed;
    }
    if (strcmp(field, "power") == 0) {
        return plane_power(p);
    }
    if (strcmp(field, "missions") == 0) {
        return p->missions;
    }
    if (strcmp(field, "kills") == 0) {
        return p->kills;
    }
    return p->damage;
}

void plane_set(Plane *p, const char *field, int value) {
    if (strcmp(field, "atk") == 0) {
        p->atk = value;
    } else if (strcmp(field, "def") == 0) {
        p->defense = value;
    } else {
        p->speed = value;
    }
}

void squadron_reset(Squadron *sq, const char *name, int credits, int fuel) {
    snprintf(sq->name, sizeof(sq->name), "%s", name);
    sq->credits = credits;
    sq->fuel = fuel;
    sq->turn = 0;
    sq->active = 1;
    sq->count = 0;
}

Plane *squadron_find(Squadron *sq, const char *pid) {
    for (int i = 0; i < sq->count; i++) {
        if (strcmp(sq->planes[i].pid, pid) == 0) {
            return &sq->planes[i];
        }
    }
    return NULL;
}

int squadron_insert(Squadron *sq, const Plane *plane) {
    if (sq->count >= MAX_PLANES) {
        return 0;
    }
    sq->planes[sq->count] = *plane;
    sq->count += 1;
    return 1;
}

int squadron_count(const Squadron *sq) {
    return sq->count;
}

int squadron_total_power(const Squadron *sq) {
    int total = 0;
    for (int i = 0; i < sq->count; i++) {
        total += plane_power(&sq->planes[i]);
    }
    return total;
}

int squadron_collect(const Squadron *sq, Plane **out) {
    int count = 0;
    for (int i = 0; i < sq->count; i++) {
        out[count] = (Plane *)&sq->planes[i];
        count++;
    }
    return count;
}
