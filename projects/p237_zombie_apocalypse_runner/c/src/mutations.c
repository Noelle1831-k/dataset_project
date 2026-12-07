#include "app.h"

static void add_prefix(Buffer *out, const char *word) {
    buffer_add(out, word);
    buffer_add(out, " ");
}

static int resolve_attack(World *w, Survivor *s) {
    int threat = w->threat[s->zone];
    int power = s->atk + s->supply / 10 + (w->tick % 3);
    if (power >= threat) {
        s->score += threat * 8 + 20;
        s->supply += 4;
        w->threat[s->zone] = threat / 2;
    } else {
        survivor_take_damage(s, threat - power);
        s->score += 4;
        w->threat[s->zone] = threat + 2;
    }
    return w->threat[s->zone];
}

int cmd_init(World *w, char **tok, int n, Buffer *out, const char **err) {
    char sid[MAX_ID_LEN + 1];
    char kind[32];
    int zone = 0;
    int stats[4] = {0, 0, 0, 0};
    Survivor *s = NULL;
    if (!require_tokens(n, 4, err)) {
        return 0;
    }
    if (!parse_id(tok[1], sid, err)) {
        return 0;
    }
    to_upper(tok[2], kind);
    if (!lookup_char(kind, stats)) {
        *err = "CHAR";
        return 0;
    }
    if (!parse_zone(tok[3], &zone, err)) {
        return 0;
    }
    s = world_create(w, sid, kind, zone, err);
    if (s == NULL) {
        return 0;
    }
    add_prefix(out, "OK");
    buffer_add(out, s->sid);
    buffer_add(out, " ");
    buffer_add_int(out, s->zone);
    buffer_add(out, " ");
    buffer_add_int(out, s->hp);
    buffer_add(out, " ");
    buffer_add_int(out, s->stam);
    return 1;
}

int cmd_move(World *w, char **tok, int n, Buffer *out, const char **err) {
    char sid[MAX_ID_LEN + 1];
    int zone = 0;
    int dz = 0;
    int cost = 0;
    int found = 0;
    int threat = 0;
    Survivor *s = NULL;
    if (!require_tokens(n, 3, err)) {
        return 0;
    }
    if (!parse_id(tok[1], sid, err)) {
        return 0;
    }
    if (!parse_zone(tok[2], &zone, err)) {
        return 0;
    }
    s = world_find(w, sid, err);
    if (s == NULL) {
        return 0;
    }
    if (s->alive == 0) {
        *err = "DEAD";
        return 0;
    }
    dz = zone > s->zone ? zone - s->zone : s->zone - zone;
    if (dz > 3) {
        *err = "RANGE";
        return 0;
    }
    if (dz == 0) {
        cost = 2;
    } else if (strcmp(s->char_name, "RUNNER") == 0) {
        cost = dz * 3 + 5;
    } else {
        cost = dz * 4 + 8;
    }
    if (!survivor_spend(s, cost, err)) {
        return 0;
    }
    s->zone = zone;
    found = (zone * 7 + w->tick * 3) % 9 + 1;
    s->supply += found;
    threat = w->threat[zone];
    if (threat > s->deff + 3) {
        survivor_take_damage(s, (threat - s->deff) / 3);
    }
    add_prefix(out, "MOVE");
    buffer_add(out, s->sid);
    buffer_add(out, " ");
    buffer_add_int(out, s->zone);
    buffer_add(out, " ");
    buffer_add_int(out, s->stam);
    buffer_add(out, " ");
    buffer_add_int(out, s->hp);
    buffer_add(out, " ");
    buffer_add_int(out, s->supply);
    return 1;
}

int cmd_act(World *w, char **tok, int n, Buffer *out, const char **err) {
    char sid[MAX_ID_LEN + 1];
    char action[32];
    int gain = 0;
    Survivor *s = NULL;
    if (!require_tokens(n, 3, err)) {
        return 0;
    }
    if (!parse_id(tok[1], sid, err)) {
        return 0;
    }
    if (!parse_action(tok[2], action, err)) {
        return 0;
    }
    s = world_find(w, sid, err);
    if (s == NULL) {
        return 0;
    }
    if (s->alive == 0) {
        *err = "DEAD";
        return 0;
    }
    if (strcmp(action, "ATTACK") == 0) {
        if (!survivor_spend(s, 10, err)) {
            return 0;
        }
        resolve_attack(w, s);
    } else if (strcmp(action, "EVADE") == 0) {
        if (!survivor_spend(s, 12, err)) {
            return 0;
        }
        w->threat[s->zone] = w->threat[s->zone] / 2;
        s->score += 3;
        if (strcmp(s->char_name, "RUNNER") == 0) {
            s->score += 2;
        }
    } else if (strcmp(action, "SCAVENGE") == 0) {
        if (!survivor_spend(s, 6, err)) {
            return 0;
        }
        gain = (s->zone * 11 + w->tick * 7) % 13 + 2;
        if (strcmp(s->char_name, "SCOUT") == 0) {
            gain = gain * 2;
        }
        s->supply += gain;
        s->score += 1;
    } else if (strcmp(action, "REST") == 0) {
        survivor_regen(s, 15);
        if (s->supply > 0) {
            s->supply -= 1;
            survivor_heal(s, 2);
        }
    }
    add_prefix(out, "ACT");
    buffer_add(out, s->sid);
    buffer_add(out, " ");
    buffer_add(out, action);
    buffer_add(out, " ");
    buffer_add_int(out, s->score);
    buffer_add(out, " ");
    buffer_add_int(out, s->hp);
    buffer_add(out, " ");
    buffer_add_int(out, s->supply);
    buffer_add(out, " ");
    buffer_add_int(out, w->threat[s->zone]);
    return 1;
}

int cmd_step(World *w, char **tok, int n, Buffer *out, const char **err) {
    int i = 0;
    (void)tok;
    if (!require_tokens(n, 1, err)) {
        return 0;
    }
    w->tick += 1;
    while (i < w->count) {
        Survivor *s = &w->survivors[i];
        int *slot = NULL;
        if (s->alive == 0) {
            i += 1;
            continue;
        }
        survivor_regen(s, 6);
        slot = &w->threat[s->zone];
        *slot += (w->tick % 4) + 1;
        if (*slot > s->deff) {
            survivor_take_damage(s, (*slot - s->deff) / 4);
        }
        if (s->supply > 0) {
            s->supply -= s->supply / 20;
        }
        i += 1;
    }
    add_prefix(out, "TICK");
    buffer_add_int(out, w->tick);
    buffer_add(out, " ");
    buffer_add_int(out, world_alive_count(w));
    buffer_add(out, " ");
    buffer_add_int(out, world_total_score(w));
    return 1;
}

int cmd_extract(World *w, char **tok, int n, Buffer *out, const char **err) {
    char sid[MAX_ID_LEN + 1];
    int banked = 0;
    Survivor *s = NULL;
    if (!require_tokens(n, 2, err)) {
        return 0;
    }
    if (!parse_id(tok[1], sid, err)) {
        return 0;
    }
    s = world_find(w, sid, err);
    if (s == NULL) {
        return 0;
    }
    if (s->alive == 0) {
        *err = "DEAD";
        return 0;
    }
    banked = s->score;
    if (!world_remove(w, sid, NULL, err)) {
        return 0;
    }
    w->escaped += banked;
    add_prefix(out, "EXTRACT");
    buffer_add(out, sid);
    buffer_add(out, " ");
    buffer_add_int(out, banked);
    buffer_add(out, " ");
    buffer_add_int(out, w->escaped);
    return 1;
}
