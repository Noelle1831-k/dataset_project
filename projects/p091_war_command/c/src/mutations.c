#include "app.h"

void cmd_init(Game *game, long long gold, long long cap, OutBuf *out)
{
    state_init_new(&game->cur, gold, cap);
    history_clear(game);
    out_format(out, "OK INIT %lld %lld", gold, cap);
}

void cmd_recruit(Game *game, const char *id, const char *type,
                 const char *count_token, OutBuf *out)
{
    if (!game->cur.inited) {
        out_emit(out, err_line("NOT_INIT"));
        return;
    }
    if (!valid_id(id)) {
        out_emit(out, err_line("BAD_ID"));
        return;
    }
    const char *code = canonical_type(type);
    if (code == NULL) {
        out_emit(out, err_line("BAD_TYPE"));
        return;
    }
    long long count = 0;
    if (!parse_non_negative(count_token, &count)) {
        out_emit(out, err_line("BAD_INT"));
        return;
    }
    if (count <= 0 || count > 1000) {
        out_emit(out, err_line("BAD_COUNT"));
        return;
    }
    if (find_unit(&game->cur, id) >= 0) {
        out_emit(out, err_line("DUP_ID"));
        return;
    }
    if (game->cur.unit_count >= MAX_UNITS) {
        out_emit(out, err_line("LIMIT"));
        return;
    }
    long long cost = count * unit_cost(code);
    if (cost > game->cur.gold) {
        out_emit(out, err_line("NO_GOLD"));
        return;
    }
    long long need = count * unit_supply(code);
    if (supply_used(&game->cur) + need > game->cur.cap) {
        out_emit(out, err_line("NO_SUPPLY"));
        return;
    }
    history_push(game);
    game->cur.gold -= cost;
    Unit *unit = &game->cur.units[game->cur.unit_count];
    strcpy(unit->id, id);
    strcpy(unit->type, code);
    unit->count = count;
    strcpy(unit->terr, "HOME");
    game->cur.unit_count += 1;
    out_format(out, "OK RECRUIT %s %s %lld %lld", id, code, count, game->cur.gold);
}

void cmd_deploy(Game *game, const char *id, const char *terr_name, OutBuf *out)
{
    if (!game->cur.inited) {
        out_emit(out, err_line("NOT_INIT"));
        return;
    }
    if (!valid_id(id)) {
        out_emit(out, err_line("BAD_ID"));
        return;
    }
    int index = find_unit(&game->cur, id);
    if (index < 0) {
        out_emit(out, err_line("NO_UNIT"));
        return;
    }
    Terr *terr = find_terr(&game->cur, terr_name);
    if (terr == NULL) {
        out_emit(out, err_line("NO_TERR"));
        return;
    }
    if (!terr->owned) {
        out_emit(out, err_line("NO_OWN"));
        return;
    }
    Unit *unit = &game->cur.units[index];
    if (strcmp(unit->terr, terr_name) != 0) {
        history_push(game);
        strcpy(unit->terr, terr_name);
    }
    out_format(out, "OK DEPLOY %s %s %lld", id, terr_name, supply_used(&game->cur));
}

void cmd_attack(Game *game, const char *id, const char *terr_name, OutBuf *out)
{
    if (!game->cur.inited) {
        out_emit(out, err_line("NOT_INIT"));
        return;
    }
    if (!valid_id(id)) {
        out_emit(out, err_line("BAD_ID"));
        return;
    }
    int index = find_unit(&game->cur, id);
    if (index < 0) {
        out_emit(out, err_line("NO_UNIT"));
        return;
    }
    Terr *terr = find_terr(&game->cur, terr_name);
    if (terr == NULL) {
        out_emit(out, err_line("NO_TERR"));
        return;
    }
    if (terr->owned) {
        out_emit(out, err_line("OWN_TERR"));
        return;
    }
    Unit *unit = &game->cur.units[index];
    long long atk = unit_attack(unit->type);
    long long power = unit->count * atk;
    long long defense = terr->defense;
    int win = power > defense;
    long long losses = 0;
    long long remaining = 0;
    const char *verdict = "LOSE";
    history_push(game);
    if (win) {
        losses = (defense + atk - 1) / atk;
        if (losses > unit->count) {
            losses = unit->count;
        }
        remaining = unit->count - losses;
        long long gain = defense / 2;
        terr->owned = 1;
        terr->defense = 0;
        game->cur.gold += gain;
        verdict = "WIN";
    } else {
        losses = (defense - power) / atk + 1;
        if (losses > unit->count) {
            losses = unit->count;
        }
        remaining = unit->count - losses;
        terr->defense = defense - power / 2;
    }
    if (remaining > 0) {
        unit->count = remaining;
    } else {
        remove_unit(&game->cur, index);
    }
    out_format(out, "OK ATTACK %s %s %s %lld %lld %lld",
               id, terr_name, verdict, losses, remaining, game->cur.gold);
}

void cmd_disband(Game *game, const char *id, OutBuf *out)
{
    if (!game->cur.inited) {
        out_emit(out, err_line("NOT_INIT"));
        return;
    }
    if (!valid_id(id)) {
        out_emit(out, err_line("BAD_ID"));
        return;
    }
    int index = find_unit(&game->cur, id);
    if (index < 0) {
        out_emit(out, err_line("NO_UNIT"));
        return;
    }
    Unit *unit = &game->cur.units[index];
    long long refund = unit->count * unit_cost(unit->type) / 4;
    char kept[MAX_ID];
    strcpy(kept, unit->id);
    history_push(game);
    game->cur.gold += refund;
    remove_unit(&game->cur, index);
    out_format(out, "OK DISBAND %s %lld %lld", kept, refund, game->cur.gold);
}
