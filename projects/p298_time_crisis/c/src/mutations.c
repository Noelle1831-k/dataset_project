#include "app.h"

static int int_arg(const char *tok, int low, int high, int *value) {
    long long parsed = 0;
    if (!parse_int(tok, &parsed)) {
        return 1;
    }
    if (parsed < low || parsed > high) {
        return 2;
    }
    *value = (int)parsed;
    return 0;
}

static void set_arg_error(char *out, int code) {
    if (code == 1) {
        strcpy(out, "ERR ARG_TYPE");
    } else {
        strcpy(out, "ERR ARG_RANGE");
    }
}

void cmd_init(App *app, Tokens *args, char *out) {
    if (args->count != 4) {
        strcpy(out, "ERR ARG_COUNT");
        return;
    }
    int hp = 0;
    int ammo = 0;
    int armor = 0;
    int code = int_arg(args->tokens[0], 1, MAX_HP, &hp);
    if (code != 0) {
        set_arg_error(out, code);
        return;
    }
    code = int_arg(args->tokens[1], 1, MAX_AMMO, &ammo);
    if (code != 0) {
        set_arg_error(out, code);
        return;
    }
    code = int_arg(args->tokens[2], 0, MAX_ARMOR, &armor);
    if (code != 0) {
        set_arg_error(out, code);
        return;
    }
    char weapon[MAX_NAME];
    token_upper(args->tokens[3], weapon, MAX_NAME);
    if (find_weapon(weapon) == NULL) {
        strcpy(out, "ERR ARG_TYPE");
        return;
    }
    app->init = 1;
    app->hp = hp;
    app->max_hp = hp;
    app->ammo = ammo;
    app->ammo_cap = ammo;
    app->armor = armor;
    strcpy(app->weapon, weapon);
    app->cover = 0;
    app->tick = 0;
    app->score = 0;
    app->kills = 0;
    app->shots = 0;
    strcpy(app->status, "ACTIVE");
    app->enemy_count = 0;
    app->history_count = 0;
    snprintf(out, OUT_MAX, "OK INIT hp=%d ammo=%d armor=%d weapon=%s",
             hp, ammo, armor, weapon);
}

void cmd_spawn(App *app, Tokens *args, char *out) {
    if (args->count != 4) {
        strcpy(out, "ERR ARG_COUNT");
        return;
    }
    if (!valid_id(args->tokens[0])) {
        strcpy(out, "ERR BAD_ID");
        return;
    }
    char etype[MAX_NAME];
    token_upper(args->tokens[1], etype, MAX_NAME);
    if (find_type(etype) == NULL) {
        strcpy(out, "ERR ARG_TYPE");
        return;
    }
    int hp = 0;
    int threat = 0;
    int code = int_arg(args->tokens[2], 1, MAX_ENEMY_HP, &hp);
    if (code != 0) {
        set_arg_error(out, code);
        return;
    }
    code = int_arg(args->tokens[3], 0, MAX_THREAT, &threat);
    if (code != 0) {
        set_arg_error(out, code);
        return;
    }
    if (find_enemy(app, args->tokens[0]) != NULL) {
        strcpy(out, "ERR DUP_ID");
        return;
    }
    if (!can_spawn(app)) {
        strcpy(out, "ERR CAPACITY");
        return;
    }
    push_history(app, "SPAWN");
    Enemy *enemy = &app->enemies[app->enemy_count];
    strcpy(enemy->id, args->tokens[0]);
    strcpy(enemy->etype, etype);
    enemy->hp = hp;
    enemy->max_hp = hp;
    enemy->threat = threat;
    enemy->alive = 1;
    enemy->spawned = app->tick;
    enemy->order = app->enemy_count;
    app->enemy_count += 1;
    snprintf(out, OUT_MAX, "OK SPAWN id=%s type=%s hp=%d threat=%d active=%d",
             enemy->id, etype, hp, threat, alive_count(app));
}

void cmd_engage(App *app, Tokens *args, char *out) {
    if (args->count != 1) {
        strcpy(out, "ERR ARG_COUNT");
        return;
    }
    if (!valid_id(args->tokens[0])) {
        strcpy(out, "ERR BAD_ID");
        return;
    }
    if (strcmp(app->status, "ACTIVE") != 0) {
        strcpy(out, "ERR AGENT_DOWN");
        return;
    }
    int index = find_index(app, args->tokens[0]);
    if (index < 0) {
        strcpy(out, "ERR NO_TARGET");
        return;
    }
    if (!app->enemies[index].alive) {
        strcpy(out, "ERR DEAD_TARGET");
        return;
    }
    const WeaponInfo *weapon = find_weapon(app->weapon);
    if (weapon == NULL) {
        strcpy(out, "ERR ARG_TYPE");
        return;
    }
    if (app->ammo < weapon->cost) {
        strcpy(out, "ERR NO_AMMO");
        return;
    }
    push_history(app, "ENGAGE");
    const TypeInfo *info = find_type(app->enemies[index].etype);
    int damage = weapon->power + info->weak;
    app->ammo -= weapon->cost;
    app->shots += 1;
    app->score += damage / 5;
    app->enemies[index].hp -= damage;
    int killed = 0;
    if (app->enemies[index].hp <= 0) {
        app->enemies[index].hp = 0;
        app->enemies[index].alive = 0;
        killed = 1;
        app->kills += 1;
        app->score += info->reward;
    }
    snprintf(out, OUT_MAX, "OK ENGAGE id=%s dmg=%d hp=%d killed=%d score=%d ammo=%d",
             app->enemies[index].id, damage, app->enemies[index].hp, killed,
             app->score, app->ammo);
}

void cmd_cover(App *app, Tokens *args, char *out) {
    if (args->count != 1) {
        strcpy(out, "ERR ARG_COUNT");
        return;
    }
    if (strcmp(app->status, "ACTIVE") != 0) {
        strcpy(out, "ERR AGENT_DOWN");
        return;
    }
    char stance[MAX_NAME];
    token_upper(args->tokens[0], stance, MAX_NAME);
    int value = 0;
    if (strcmp(stance, "ON") == 0) {
        value = 1;
    } else if (strcmp(stance, "OFF") == 0) {
        value = 0;
    } else if (strcmp(stance, "TOGGLE") == 0) {
        value = 1 - app->cover;
    } else {
        strcpy(out, "ERR BAD_STANCE");
        return;
    }
    push_history(app, "COVER");
    app->cover = value;
    snprintf(out, OUT_MAX, "OK COVER cover=%d", value);
}

void cmd_step(App *app, Tokens *args, char *out) {
    if (args->count != 1) {
        strcpy(out, "ERR ARG_COUNT");
        return;
    }
    int ticks = 0;
    int code = int_arg(args->tokens[0], 1, MAX_TICKS, &ticks);
    if (code != 0) {
        set_arg_error(out, code);
        return;
    }
    if (strcmp(app->status, "ACTIVE") != 0) {
        strcpy(out, "ERR AGENT_DOWN");
        return;
    }
    push_history(app, "STEP");
    int done = 0;
    while (done < ticks) {
        app->tick += 1;
        done += 1;
        if (app->cover == 1 && app->ammo < app->ammo_cap) {
            app->ammo += 1;
        }
        int raw = total_threat(app);
        if (app->cover == 1) {
            raw = (raw * 6) / 10;
        }
        int absorbed = app->armor;
        if (absorbed > raw) {
            absorbed = raw;
        }
        app->armor -= absorbed;
        app->hp -= raw - absorbed;
        if (app->hp <= 0) {
            app->hp = 0;
            strcpy(app->status, "DOWN");
            break;
        }
    }
    snprintf(out, OUT_MAX,
             "OK STEP ticks=%d hp=%d armor=%d ammo=%d tick=%d status=%s",
             done, app->hp, app->armor, app->ammo, app->tick, app->status);
}

void cmd_despawn(App *app, Tokens *args, char *out) {
    if (args->count != 1) {
        strcpy(out, "ERR ARG_COUNT");
        return;
    }
    if (!valid_id(args->tokens[0])) {
        strcpy(out, "ERR BAD_ID");
        return;
    }
    int index = find_index(app, args->tokens[0]);
    if (index < 0) {
        strcpy(out, "ERR NO_TARGET");
        return;
    }
    push_history(app, "DESPAWN");
    int pos = index;
    while (pos + 1 < app->enemy_count) {
        app->enemies[pos] = app->enemies[pos + 1];
        pos += 1;
    }
    app->enemy_count -= 1;
    snprintf(out, OUT_MAX, "OK DESPAWN id=%s active=%d",
             args->tokens[0], alive_count(app));
}
