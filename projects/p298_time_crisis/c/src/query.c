#include "app.h"

int match_filters(const Enemy *enemy, const char *mode, const char *etype,
                  int low, int high) {
    if (strcmp(mode, "ALIVE") == 0 && !enemy->alive) {
        return 0;
    }
    if (strcmp(mode, "DEAD") == 0 && enemy->alive) {
        return 0;
    }
    if (strcmp(mode, "TYPE") == 0 && strcmp(enemy->etype, etype) != 0) {
        return 0;
    }
    if (strcmp(mode, "HP") == 0) {
        if (enemy->hp < low || enemy->hp > high) {
            return 0;
        }
    }
    return 1;
}

void cmd_list(App *app, Tokens *args, char *out) {
    char mode[MAX_NAME] = "ALL";
    char etype[MAX_NAME] = "";
    char head[MAX_NAME];
    int low = 0;
    int high = 0;
    if (args->count > 0) {
        token_upper(args->tokens[0], head, MAX_NAME);
    } else {
        strcpy(head, "");
    }
    if (args->count == 0) {
        strcpy(mode, "ALL");
    } else if (args->count == 1 &&
               (strcmp(head, "ALIVE") == 0 || strcmp(head, "DEAD") == 0)) {
        strcpy(mode, head);
    } else if (args->count == 2 && strcmp(head, "TYPE") == 0) {
        token_upper(args->tokens[1], etype, MAX_NAME);
        if (find_type(etype) == NULL) {
            strcpy(out, "ERR ARG_TYPE");
            return;
        }
        strcpy(mode, "TYPE");
    } else if (args->count == 3 && strcmp(head, "HP") == 0) {
        long long parsed = 0;
        if (!parse_int(args->tokens[1], &parsed)) {
            strcpy(out, "ERR ARG_TYPE");
            return;
        }
        low = (int)parsed;
        if (!parse_int(args->tokens[2], &parsed)) {
            strcpy(out, "ERR ARG_TYPE");
            return;
        }
        high = (int)parsed;
        if (low < 0 || high > 9999 || low > high) {
            strcpy(out, "ERR ARG_RANGE");
            return;
        }
        strcpy(mode, "HP");
    } else {
        strcpy(out, "ERR ARG_COUNT");
        return;
    }
    int count = 0;
    int pos = 0;
    while (pos < app->enemy_count) {
        if (match_filters(&app->enemies[pos], mode, etype, low, high)) {
            count += 1;
        }
        pos += 1;
    }
    snprintf(out, OUT_MAX, "OK LIST count=%d", count);
    char line[160];
    pos = 0;
    while (pos < app->enemy_count) {
        if (match_filters(&app->enemies[pos], mode, etype, low, high)) {
            const Enemy *enemy = &app->enemies[pos];
            snprintf(line, sizeof(line), "\nE %s %s %d/%d %d %s",
                     enemy->id, enemy->etype, enemy->hp, enemy->max_hp,
                     enemy->threat, enemy->alive ? "ALIVE" : "DEAD");
            strcat(out, line);
        }
        pos += 1;
    }
}

void cmd_query(App *app, Tokens *args, char *out) {
    if (args->count != 1) {
        strcpy(out, "ERR ARG_COUNT");
        return;
    }
    if (!valid_id(args->tokens[0])) {
        strcpy(out, "ERR BAD_ID");
        return;
    }
    Enemy *enemy = find_enemy(app, args->tokens[0]);
    if (enemy == NULL) {
        strcpy(out, "ERR NO_TARGET");
        return;
    }
    snprintf(out, OUT_MAX,
             "OK QUERY id=%s type=%s hp=%d max=%d threat=%d state=%s spawned=%d",
             enemy->id, enemy->etype, enemy->hp, enemy->max_hp, enemy->threat,
             enemy->alive ? "ALIVE" : "DEAD", enemy->spawned);
}
