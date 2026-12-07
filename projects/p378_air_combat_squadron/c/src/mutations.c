#include "app.h"

#define ADD_COST_LIMIT 100000
#define UPGRADE_UNIT_COST 12
#define MISSION_ROUND_LIMIT 24

static void resolve_dogfight(const Plane *plane, int enemy_hp, int enemy_atk, int enemy_def, int *win, int *rounds, int *damage) {
    int plane_hp = 100 + plane->defense;
    int hp_left = enemy_hp;
    int used = 0;
    while (used < MISSION_ROUND_LIMIT && hp_left > 0 && plane_hp > 0) {
        used += 1;
        int strike = plane->atk * 2 - enemy_def;
        if (strike < 1) {
            strike = 1;
        }
        hp_left -= strike;
        if (hp_left <= 0) {
            break;
        }
        int reply = enemy_atk - plane->defense / 2;
        if (reply < 1) {
            reply = 1;
        }
        plane_hp -= reply;
    }
    int dealt = 100 + plane->defense - plane_hp;
    if (dealt < 0) {
        dealt = 0;
    }
    *win = hp_left <= 0;
    *rounds = used;
    *damage = dealt;
}

int cmd_add(Squadron *sq, History *hist, char tokens[MAX_TOKENS][TOKEN_LEN], int n) {
    if (!sq->active) {
        printf("ERR NO_INIT\n");
        return 0;
    }
    if (n != 7) {
        printf("ERR ARG\n");
        return 0;
    }
    int atk = 0;
    int dfn = 0;
    int spd = 0;
    int cost = 0;
    if (!parse_word(tokens[1], 16) || !valid_class(tokens[2])) {
        printf("ERR ARG\n");
        return 0;
    }
    if (!parse_int(tokens[3], 0, MAX_STAT, &atk) || !parse_int(tokens[4], 0, MAX_STAT, &dfn)) {
        printf("ERR ARG\n");
        return 0;
    }
    if (!parse_int(tokens[5], 0, MAX_STAT, &spd) || !parse_int(tokens[6], 1, ADD_COST_LIMIT, &cost)) {
        printf("ERR ARG\n");
        return 0;
    }
    if (squadron_find(sq, tokens[1]) != NULL) {
        printf("ERR DUP_ID\n");
        return 0;
    }
    if (cost > sq->credits) {
        printf("ERR CREDITS\n");
        return 0;
    }
    history_push(hist, sq);
    sq->credits -= cost;
    sq->turn += 1;
    Plane plane;
    plane_init(&plane, tokens[1], tokens[2], atk, dfn, spd, cost);
    squadron_insert(sq, &plane);
    printf("OK ADD %s %d\n", tokens[1], sq->credits);
    return 0;
}

int cmd_upgrade(Squadron *sq, History *hist, char tokens[MAX_TOKENS][TOKEN_LEN], int n) {
    if (!sq->active) {
        printf("ERR NO_INIT\n");
        return 0;
    }
    if (n != 4) {
        printf("ERR ARG\n");
        return 0;
    }
    int amount = 0;
    if (!parse_word(tokens[1], 16) || !valid_stat_field(tokens[2])) {
        printf("ERR ARG\n");
        return 0;
    }
    if (!parse_int(tokens[3], 1, 20, &amount)) {
        printf("ERR ARG\n");
        return 0;
    }
    Plane *plane = squadron_find(sq, tokens[1]);
    if (plane == NULL) {
        printf("ERR NO_ID\n");
        return 0;
    }
    int current = plane_field(plane, tokens[2]);
    if (current + amount > MAX_STAT) {
        printf("ERR LIMIT\n");
        return 0;
    }
    int price = amount * UPGRADE_UNIT_COST;
    if (price > sq->credits) {
        printf("ERR CREDITS\n");
        return 0;
    }
    history_push(hist, sq);
    plane_set(plane, tokens[2], current + amount);
    sq->credits -= price;
    sq->turn += 1;
    printf("OK UPGRADE %s %s %d %d\n", tokens[1], tokens[2], current + amount, sq->credits);
    return 0;
}

int cmd_mission(Squadron *sq, History *hist, char tokens[MAX_TOKENS][TOKEN_LEN], int n) {
    if (!sq->active) {
        printf("ERR NO_INIT\n");
        return 0;
    }
    if (n != 5) {
        printf("ERR ARG\n");
        return 0;
    }
    int enemy_hp = 0;
    int enemy_atk = 0;
    int enemy_def = 0;
    if (!parse_word(tokens[1], 16)) {
        printf("ERR ARG\n");
        return 0;
    }
    if (!parse_int(tokens[2], 1, 1000, &enemy_hp) || !parse_int(tokens[3], 0, 100, &enemy_atk)) {
        printf("ERR ARG\n");
        return 0;
    }
    if (!parse_int(tokens[4], 0, 100, &enemy_def)) {
        printf("ERR ARG\n");
        return 0;
    }
    Plane *plane = squadron_find(sq, tokens[1]);
    if (plane == NULL) {
        printf("ERR NO_ID\n");
        return 0;
    }
    int fuel_cost = 12 + enemy_hp / 10;
    if (sq->fuel < fuel_cost) {
        printf("ERR FUEL\n");
        return 0;
    }
    history_push(hist, sq);
    sq->fuel -= fuel_cost;
    sq->turn += 1;
    plane->missions += 1;
    int win = 0;
    int rounds = 0;
    int damage = 0;
    resolve_dogfight(plane, enemy_hp, enemy_atk, enemy_def, &win, &rounds, &damage);
    int reward = 0;
    if (win) {
        plane->kills += 1;
        reward = 50 + enemy_hp / 2;
        sq->credits += reward;
    }
    plane->damage += damage;
    printf("OK MISSION %s %s %d %d %d\n", tokens[1], win ? "WIN" : "LOSE", rounds, damage, reward);
    return 0;
}
