#include "app.h"

char *soldier_report(World *w, int sid) {
    Soldier *soldier = find_soldier(w, sid);
    if (soldier == NULL) {
        return err_msg("NOT_FOUND");
    }
    return make_msg("SOLDIER id=%d hp=%d ammo=%d tier=%d score=%d shots=%d kills=%d",
                    soldier->id, soldier->hp, soldier->ammo, soldier->tier,
                    soldier->score, soldier->shots, soldier->kills);
}

char *enemy_report(World *w, int eid) {
    Enemy *enemy = find_enemy(w, eid);
    if (enemy == NULL) {
        return err_msg("NOT_FOUND");
    }
    const char *status = enemy->alive ? "ALIVE" : "DEAD";
    return make_msg("ENEMY id=%d hp=%d max=%d threat=%d armor=%d status=%s",
                    enemy->id, enemy->hp, enemy->maxhp, enemy->threat, enemy->armor, status);
}

char *list_report(World *w) {
    Enemy living[MAX_ENEMIES];
    int n = 0;
    int i;
    for (i = 0; i < w->enemy_count; i += 1) {
        if (w->enemies[i].alive) {
            living[n] = w->enemies[i];
            n += 1;
        }
    }
    n = sort_contacts(living, n);
    char *out = make_msg("LIST count=%d", n);
    for (i = 0; i < n; i += 1) {
        char *line = make_msg("\nCONTACT id=%d hp=%d threat=%d armor=%d",
                              living[i].id, living[i].hp, living[i].threat, living[i].armor);
        out = str_append(out, line);
        free(line);
    }
    return out;
}

char *state_report(World *w) {
    return make_msg("STATE soldiers=%d alive_enemies=%d total_enemies=%d funds=%d kills=%d score=%d",
                    w->soldier_count, living_count(w), w->enemy_count,
                    w->funds, squad_kills(w), squad_score(w));
}

char *query_dispatch(World *w, const Tokens *tokens) {
    if (tokens->count < 2) {
        return err_msg("ARGS");
    }
    char sub[MAX_TOKEN_LEN];
    int i = 0;
    const char *raw = tokens->items[1];
    while (raw[i] != '\0' && i < MAX_TOKEN_LEN - 1) {
        char ch = raw[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 32);
        }
        sub[i] = ch;
        i += 1;
    }
    sub[i] = '\0';
    if (strcmp(sub, "SOLDIER") == 0) {
        int sid = 0;
        if (tokens->count != 3) {
            return err_msg("ARGS");
        }
        if (!arg_int(tokens, 2, &sid)) {
            return err_msg("ARGS");
        }
        return soldier_report(w, sid);
    }
    if (strcmp(sub, "ENEMY") == 0) {
        int eid = 0;
        if (tokens->count != 3) {
            return err_msg("ARGS");
        }
        if (!arg_int(tokens, 2, &eid)) {
            return err_msg("ARGS");
        }
        return enemy_report(w, eid);
    }
    if (strcmp(sub, "LIST") == 0) {
        if (tokens->count != 2) {
            return err_msg("ARGS");
        }
        return list_report(w);
    }
    if (strcmp(sub, "RANK") == 0) {
        int k = 0;
        if (tokens->count != 3) {
            return err_msg("ARGS");
        }
        if (!arg_int(tokens, 2, &k)) {
            return err_msg("ARGS");
        }
        if (!in_range(k, 1, 20)) {
            return err_msg("RANGE");
        }
        return rank_report(w, k);
    }
    if (strcmp(sub, "STATE") == 0) {
        if (tokens->count != 2) {
            return err_msg("ARGS");
        }
        return state_report(w);
    }
    return err_msg("ARGS");
}
