#include "app.h"

static int compare_unit_ptr(const void *left, const void *right) {
    Unit *a = *(Unit **)left;
    Unit *b = *(Unit **)right;
    return strcmp(a->id, b->id);
}

static long long distribute_losses(GameState *state, int sector, long long loss_total) {
    Unit *chosen[MAX_UNITS];
    int count = 0;
    for (int i = 0; i < state->unit_count; ++i) {
        Unit *unit = &state->units[i];
        if (unit_is_active(unit) && unit->sector == sector) {
            chosen[count] = unit;
            count += 1;
        }
    }
    qsort(chosen, (size_t)count, sizeof(Unit *), compare_unit_ptr);
    long long total_troops = 0;
    for (int i = 0; i < count; ++i) {
        total_troops += chosen[i]->troops;
    }
    long long losses[MAX_UNITS];
    long long allocated = 0;
    for (int i = 0; i < count; ++i) {
        losses[i] = loss_total * chosen[i]->troops / total_troops;
        allocated += losses[i];
    }
    long long remainder = loss_total - allocated;
    int index = 0;
    while (remainder > 0) {
        int pos = index % count;
        if (losses[pos] < chosen[pos]->troops) {
            losses[pos] += 1;
            remainder -= 1;
        }
        index += 1;
    }
    long long actual = 0;
    for (int i = 0; i < count; ++i) {
        chosen[i]->troops -= (int)losses[i];
        actual += losses[i];
        if (chosen[i]->troops <= 0) {
            chosen[i]->troops = 0;
            chosen[i]->active = false;
        }
    }
    return actual;
}

void init_game(GameState *state, int argc, char *args[], char *out, size_t cap) {
    long long gold = 0;
    long long supply = 0;
    long long morale = 0;
    if (argc != 3 ||
        !parse_integer(args[0], 0, 1000000, &gold) ||
        !parse_integer(args[1], 0, 1000000, &supply) ||
        !parse_integer(args[2], 0, 100, &morale)) {
        app_fail(out, "E_ARGS");
        return;
    }
    new_state(state);
    state->initialized = true;
    state->gold = gold;
    state->supply = supply;
    state->morale = (int)morale;
    size_t used = 0;
    out[0] = '\0';
    append_str(out, cap, &used, "OK INIT ");
    append_int(out, cap, &used, gold);
    append_str(out, cap, &used, " ");
    append_int(out, cap, &used, supply);
    append_str(out, cap, &used, " ");
    append_int(out, cap, &used, morale);
}

void recruit(GameState *state, int argc, char *args[], char *out, size_t cap) {
    if (!state->initialized) {
        app_fail(out, "E_STATE");
        return;
    }
    if (argc != 6) {
        app_fail(out, "E_ARGS");
        return;
    }
    long long attack = 0;
    long long defense = 0;
    long long troops = 0;
    int sector = 0;
    if (!parse_id(args[0]) || !parse_kind(args[1]) ||
        !parse_integer(args[2], 1, 100, &attack) ||
        !parse_integer(args[3], 1, 100, &defense) ||
        !parse_integer(args[4], 1, 10000, &troops) ||
        !parse_sector(args[5], &sector)) {
        app_fail(out, "E_ARGS");
        return;
    }
    if (find_unit(state, args[0]) != NULL || state->unit_count >= MAX_UNITS) {
        app_fail(out, "E_DUP");
        return;
    }
    long long gold_cost = 50 + attack * 4 + defense * 3 + troops / 10;
    long long supply_cost = 20 + troops / 20;
    if (state->gold < gold_cost) {
        app_fail(out, "E_GOLD");
        return;
    }
    if (state->supply < supply_cost) {
        app_fail(out, "E_SUPPLY");
        return;
    }
    push_snapshot(state);
    state->gold -= gold_cost;
    state->supply -= supply_cost;
    state->turn += 1;
    Unit *unit = &state->units[state->unit_count];
    memset(unit, 0, sizeof(Unit));
    strncpy(unit->id, args[0], ID_CAP - 1);
    unit->id[ID_CAP - 1] = '\0';
    strncpy(unit->kind, args[1], 3);
    unit->kind[3] = '\0';
    unit->attack = (int)attack;
    unit->defense = (int)defense;
    unit->troops = (int)troops;
    unit->sector = sector;
    unit->active = true;
    state->unit_count += 1;
    size_t used = 0;
    out[0] = '\0';
    append_str(out, cap, &used, "OK RECRUIT ");
    append_str(out, cap, &used, unit->id);
    append_str(out, cap, &used, " ");
    append_int(out, cap, &used, gold_cost);
    append_str(out, cap, &used, " ");
    append_int(out, cap, &used, supply_cost);
    append_str(out, cap, &used, " ");
    append_int(out, cap, &used, state->gold);
    append_str(out, cap, &used, " ");
    append_int(out, cap, &used, state->supply);
}

void move_unit(GameState *state, int argc, char *args[], char *out, size_t cap) {
    if (!state->initialized) {
        app_fail(out, "E_STATE");
        return;
    }
    int sector = 0;
    if (argc != 2 || !parse_id(args[0]) || !parse_sector(args[1], &sector)) {
        app_fail(out, "E_ARGS");
        return;
    }
    Unit *unit = find_unit(state, args[0]);
    if (unit == NULL) {
        app_fail(out, "E_NOID");
        return;
    }
    if (!unit_is_active(unit)) {
        app_fail(out, "E_INACTIVE");
        return;
    }
    int distance = sector > unit->sector ? sector - unit->sector : unit->sector - sector;
    if (distance == 0) {
        size_t used = 0;
        out[0] = '\0';
        append_str(out, cap, &used, "OK MOVE ");
        append_str(out, cap, &used, args[0]);
        append_str(out, cap, &used, " ");
        append_int(out, cap, &used, sector);
        append_str(out, cap, &used, " 0");
        return;
    }
    long long cost = distance * (1 + unit->troops / 500);
    if (state->supply < cost) {
        app_fail(out, "E_SUPPLY");
        return;
    }
    push_snapshot(state);
    state->supply -= cost;
    state->turn += 1;
    unit->sector = sector;
    size_t used = 0;
    out[0] = '\0';
    append_str(out, cap, &used, "OK MOVE ");
    append_str(out, cap, &used, args[0]);
    append_str(out, cap, &used, " ");
    append_int(out, cap, &used, sector);
    append_str(out, cap, &used, " ");
    append_int(out, cap, &used, cost);
    append_str(out, cap, &used, " ");
    append_int(out, cap, &used, state->supply);
}

void engage(GameState *state, int argc, char *args[], char *out, size_t cap) {
    if (!state->initialized) {
        app_fail(out, "E_STATE");
        return;
    }
    int sector = 0;
    long long enemy = 0;
    if (argc != 2 || !parse_sector(args[0], &sector) ||
        !parse_integer(args[1], 1, 1000000000, &enemy)) {
        app_fail(out, "E_ARGS");
        return;
    }
    long long sector_troops = 0;
    bool has_army = false;
    for (int i = 0; i < state->unit_count; ++i) {
        Unit *unit = &state->units[i];
        if (unit_is_active(unit) && unit->sector == sector) {
            sector_troops += unit->troops;
            has_army = true;
        }
    }
    if (!has_army) {
        app_fail(out, "E_NOARMY");
        return;
    }
    long long power = army_power(state, sector);
    push_snapshot(state);
    state->battles += 1;
    long long actual = 0;
    bool victory = power >= enemy;
    if (victory) {
        long long loss_total = enemy * 100 / (power + 100);
        if (loss_total > sector_troops) {
            loss_total = sector_troops;
        }
        actual = distribute_losses(state, sector, loss_total);
        state->gold += enemy / 3 + 10;
        state->supply += enemy / 5 + 5;
        state->morale += 6;
        if (state->morale > 100) {
            state->morale = 100;
        }
        state->wins += 1;
    } else {
        long long gap = enemy - power;
        long long loss_total = sector_troops * (gap + enemy) / (enemy * 4 + 1);
        if (loss_total > sector_troops) {
            loss_total = sector_troops;
        }
        actual = distribute_losses(state, sector, loss_total);
        state->morale -= 8;
        if (state->morale < 0) {
            state->morale = 0;
        }
        state->losses += 1;
    }
    state->turn += 1;
    size_t used = 0;
    out[0] = '\0';
    append_str(out, cap, &used, victory ? "RESULT VICTORY " : "RESULT DEFEAT ");
    append_int(out, cap, &used, sector);
    append_str(out, cap, &used, " ");
    append_int(out, cap, &used, power);
    append_str(out, cap, &used, " ");
    append_int(out, cap, &used, enemy);
    append_str(out, cap, &used, " ");
    append_int(out, cap, &used, actual);
    append_str(out, cap, &used, " ");
    append_int(out, cap, &used, state->gold);
    append_str(out, cap, &used, " ");
    append_int(out, cap, &used, state->supply);
    append_str(out, cap, &used, " ");
    append_int(out, cap, &used, state->morale);
}
