#include "app.h"

static int compare_id_ptr(const void *left, const void *right) {
    Unit *a = *(Unit **)left;
    Unit *b = *(Unit **)right;
    return strcmp(a->id, b->id);
}

void query_unit_line(const Unit *unit, char *out, size_t cap, size_t *used) {
    const char *status = unit_is_active(unit) ? "ACTIVE" : "INACTIVE";
    append_str(out, cap, used, "UNIT ");
    append_str(out, cap, used, unit->id);
    append_str(out, cap, used, " ");
    append_str(out, cap, used, unit->kind);
    append_str(out, cap, used, " ");
    append_int(out, cap, used, unit->attack);
    append_str(out, cap, used, " ");
    append_int(out, cap, used, unit->defense);
    append_str(out, cap, used, " ");
    append_int(out, cap, used, unit->troops);
    append_str(out, cap, used, " ");
    append_int(out, cap, used, unit->sector);
    append_str(out, cap, used, " ");
    append_str(out, cap, used, terrain_of(unit->sector));
    append_str(out, cap, used, " ");
    append_str(out, cap, used, status);
    append_str(out, cap, used, " ");
    append_int(out, cap, used, unit_power(unit));
}

void run_query(GameState *state, int argc, char *args[], char *out, size_t cap) {
    if (!state->initialized) {
        app_fail(out, "E_STATE");
        return;
    }
    if (argc < 1) {
        app_fail(out, "E_ARGS");
        return;
    }
    size_t used = 0;
    out[0] = '\0';
    if (strcmp(args[0], "list") == 0) {
        if (argc != 1) {
            app_fail(out, "E_ARGS");
            return;
        }
        Unit *chosen[MAX_UNITS];
        int count = 0;
        for (int i = 0; i < state->unit_count; ++i) {
            if (unit_is_active(&state->units[i])) {
                chosen[count] = &state->units[i];
                count += 1;
            }
        }
        qsort(chosen, (size_t)count, sizeof(Unit *), compare_id_ptr);
        append_str(out, cap, &used, "COUNT ");
        append_int(out, cap, &used, count);
        for (int i = 0; i < count; ++i) {
            append_str(out, cap, &used, "\n");
            query_unit_line(chosen[i], out, cap, &used);
        }
        return;
    }
    if (strcmp(args[0], "unit") == 0) {
        if (argc != 2 || !parse_id(args[1])) {
            app_fail(out, "E_ARGS");
            return;
        }
        Unit *unit = find_unit(state, args[1]);
        if (unit == NULL) {
            app_fail(out, "E_NOID");
            return;
        }
        query_unit_line(unit, out, cap, &used);
        return;
    }
    if (strcmp(args[0], "sector") == 0) {
        int sector = 0;
        if (argc != 2 || !parse_sector(args[1], &sector)) {
            app_fail(out, "E_ARGS");
            return;
        }
        int count = 0;
        long long troops = 0;
        for (int i = 0; i < state->unit_count; ++i) {
            Unit *unit = &state->units[i];
            if (unit_is_active(unit) && unit->sector == sector) {
                count += 1;
                troops += unit->troops;
            }
        }
        append_str(out, cap, &used, "SECTOR ");
        append_int(out, cap, &used, sector);
        append_str(out, cap, &used, " ");
        append_str(out, cap, &used, terrain_of(sector));
        append_str(out, cap, &used, " ");
        append_int(out, cap, &used, count);
        append_str(out, cap, &used, " ");
        append_int(out, cap, &used, troops);
        append_str(out, cap, &used, " ");
        append_int(out, cap, &used, army_power(state, sector));
        return;
    }
    if (strcmp(args[0], "kind") == 0) {
        if (argc != 2 || !parse_kind(args[1])) {
            app_fail(out, "E_ARGS");
            return;
        }
        int count = 0;
        long long troops = 0;
        long long power = 0;
        for (int i = 0; i < state->unit_count; ++i) {
            Unit *unit = &state->units[i];
            if (unit_is_active(unit) && strcmp(unit->kind, args[1]) == 0) {
                count += 1;
                troops += unit->troops;
                power += unit_power(unit);
            }
        }
        append_str(out, cap, &used, "KIND ");
        append_str(out, cap, &used, args[1]);
        append_str(out, cap, &used, " ");
        append_int(out, cap, &used, count);
        append_str(out, cap, &used, " ");
        append_int(out, cap, &used, troops);
        append_str(out, cap, &used, " ");
        append_int(out, cap, &used, power);
        return;
    }
    app_fail(out, "E_ARGS");
}
