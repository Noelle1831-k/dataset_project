#include "app.h"

int do_query(ArenaState *st, const Tokens *toks, char (*out)[LINE_LEN], int max_out) {
    char teamword[TOKEN_LEN];
    int zone = 0;
    int used = 0;
    int i;
    int first_row;
    if (toks->count != 3) {
        fmt_line(out[0], "ERR ARGS");
        return 1;
    }
    upper_word(teamword, sizeof(teamword), toks->items[1]);
    if (strcmp(teamword, "ALL") != 0 && strcmp(teamword, "RED") != 0
        && strcmp(teamword, "BLUE") != 0) {
        fmt_line(out[0], "ERR TEAM");
        return 1;
    }
    upper_word(teamword, sizeof(teamword), toks->items[2]);
    if (strcmp(teamword, "ANY") != 0) {
        ParseResult parsed = parse_int(toks->items[2], 1, 4);
        if (!parsed.ok) {
            fmt_line(out[0], "ERR RANGE");
            return 1;
        }
        zone = parsed.value;
    }
    upper_word(teamword, sizeof(teamword), toks->items[1]);
    fmt_line(out[0], "LIST 0");
    used = 1;
    first_row = used;
    for (i = 0; i < st->count; i += 1) {
        Fighter *unit = &st->fighters[i];
        if (unit->hp <= 0) {
            continue;
        }
        if (strcmp(teamword, "ALL") != 0 && strcmp(unit->team, teamword) != 0) {
            continue;
        }
        if (zone != 0 && unit->zone != zone) {
            continue;
        }
        if (used >= max_out) {
            break;
        }
        fmt_line(out[used], "F %d %s %d %d %d %d %d %d %d %d", unit->id, unit->team,
                 unit->hp, unit->maxhp, unit->atk, unit->armor, unit->speed,
                 unit->zone, unit->score, unit->elims);
        used += 1;
    }
    fmt_line(out[0], "LIST %d", used - first_row);
    return used;
}

int do_state(ArenaState *st, const Tokens *toks, char (*out)[LINE_LEN], int max_out) {
    (void)max_out;
    if (toks->count != 1) {
        fmt_line(out[0], "ERR ARGS");
        return 1;
    }
    if (st->flag > 0) {
        fmt_line(out[0], "STATE %s %d %d %d %d", st->mode, st->tick, st->budget, st->count, st->flag);
    } else {
        fmt_line(out[0], "STATE %s %d %d %d -", st->mode, st->tick, st->budget, st->count);
    }
    return 1;
}
