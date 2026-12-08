#include "common.h"

static void err(const char *code) { printf("ERR %s\n", code); }
static void ok(const char *text) { printf("OK %s\n", text); }

static int decode(char **tokens, int count, const char *const *allowed, int na,
                  const char *const *required, int nr, LexArgs *args) {
    const char *error = NULL;
    if (!lex_decode(tokens, count, allowed, na, required, nr, args, &error)) {
        err(error);
        return 0;
    }
    return 1;
}

static void apply_init(Engine *engine, char **tokens, int count) {
    const char *allowed[] = {"size"}, *required[] = {"size"};
    LexArgs args;
    int64_t size;
    if (!decode(tokens, count, allowed, 1, required, 1, &args)) return;
    if (!lex_parse_int(lex_arg(&args, "size"), 2, 200, &size)) return err("BAD_ARG");
    reg_reset(&engine->arena, size);
    jrn_clear(&engine->journal);
    char line[128];
    snprintf(line, sizeof(line), "INIT size=%" PRId64, size);
    ok(line);
}

static void apply_register(Engine *engine, char **tokens, int count) {
    const char *allowed[] = {"id", "kind", "x", "y"};
    const char *required[] = {"id", "kind", "x", "y"};
    LexArgs args;
    char id[33], kind[8];
    int64_t x, y;
    Tank tank;
    if (!decode(tokens, count, allowed, 4, required, 4, &args)) return;
    if (!engine->arena.ready) return err("NO_ARENA");
    if (!lex_parse_ident(lex_arg(&args, "id"), id, sizeof(id)) ||
        !lex_parse_kind(lex_arg(&args, "kind"), kind, sizeof(kind)) ||
        !lex_parse_int(lex_arg(&args, "x"), 0, engine->arena.size - 1, &x) ||
        !lex_parse_int(lex_arg(&args, "y"), 0, engine->arena.size - 1, &y)) {
        return err("BAD_ARG");
    }
    if (reg_get(&engine->arena, id) != NULL) return err("DUPLICATE");
    if (!dom_build(id, kind, x, y, &tank)) return err("BAD_ARG");
    ArenaState frame = engine->arena;
    reg_add(&engine->arena, &tank);
    jrn_record(&engine->journal, &frame);
    char line[160];
    snprintf(line, sizeof(line), "REGISTER id=%s kind=%s hp=%" PRId64, id, kind, tank.hp);
    ok(line);
}

static void apply_move(Engine *engine, char **tokens, int count) {
    const char *allowed[] = {"id", "dx", "dy"};
    const char *required[] = {"id", "dx", "dy"};
    LexArgs args;
    char id[33];
    int64_t dx, dy;
    if (!decode(tokens, count, allowed, 3, required, 3, &args)) return;
    if (!engine->arena.ready) return err("NO_ARENA");
    if (!lex_parse_ident(lex_arg(&args, "id"), id, sizeof(id)) ||
        !lex_parse_int(lex_arg(&args, "dx"), -10, 10, &dx) ||
        !lex_parse_int(lex_arg(&args, "dy"), -10, 10, &dy)) return err("BAD_ARG");
    Tank *tank = reg_get(&engine->arena, id);
    if (tank == NULL) return err("NOT_FOUND");
    if (!tank->alive) return err("DEAD");
    int64_t steps = llabs(dx) + llabs(dy);
    if (steps == 0 || steps > tank->speed) return err("BAD_MOVE");
    ArenaState frame = engine->arena;
    tank->x += dx;
    tank->y += dy;
    if (tank->x < 0) tank->x = 0;
    if (tank->x >= engine->arena.size) tank->x = engine->arena.size - 1;
    if (tank->y < 0) tank->y = 0;
    if (tank->y >= engine->arena.size) tank->y = engine->arena.size - 1;
    ++engine->arena.turn;
    jrn_record(&engine->journal, &frame);
    char line[160];
    snprintf(line, sizeof(line), "MOVE id=%s x=%" PRId64 " y=%" PRId64 " turn=%" PRId64,
             id, tank->x, tank->y, engine->arena.turn);
    ok(line);
}

static void apply_fire(Engine *engine, char **tokens, int count) {
    const char *allowed[] = {"id", "target"};
    const char *required[] = {"id", "target"};
    LexArgs args;
    char id[33], target_id[33];
    if (!decode(tokens, count, allowed, 2, required, 2, &args)) return;
    if (!engine->arena.ready) return err("NO_ARENA");
    if (!lex_parse_ident(lex_arg(&args, "id"), id, sizeof(id)) ||
        !lex_parse_ident(lex_arg(&args, "target"), target_id, sizeof(target_id))) {
        return err("BAD_ARG");
    }
    Tank *attacker = reg_get(&engine->arena, id);
    Tank *target = reg_get(&engine->arena, target_id);
    if (attacker == NULL || target == NULL) return err("NOT_FOUND");
    if (strcmp(id, target_id) == 0) return err("SELF");
    if (!attacker->alive || !target->alive) return err("DEAD");
    int64_t distance = srch_range(attacker, target);
    if (distance > 6) return err("RANGE");
    ArenaState frame = engine->arena;
    int64_t damage = attacker->power + 2 * (6 - distance);
    target->hp -= damage;
    if (target->hp < 0) target->hp = 0;
    target->alive = target->hp > 0;
    ++attacker->shots;
    if (target->alive) {
        attacker->score += damage;
    } else {
        ++attacker->kills;
        attacker->score += 100 + target->max_hp;
    }
    ++engine->arena.turn;
    jrn_record(&engine->journal, &frame);
    char line[256];
    snprintf(line, sizeof(line),
             "FIRE attacker=%s target=%s damage=%" PRId64 " target_hp=%" PRId64
             " destroyed=%s turn=%" PRId64, id, target_id, damage, target->hp,
             target->alive ? "false" : "true", engine->arena.turn);
    ok(line);
}

static void apply_filter(Engine *engine, char **tokens, int count) {
    const char *allowed[] = {"kind", "alive"};
    LexArgs args;
    char kind[8];
    bool has_kind, has_alive, alive_only = true;
    if (!decode(tokens, count, allowed, 2, NULL, 0, &args)) return;
    if (!engine->arena.ready) return err("NO_ARENA");
    has_kind = lex_arg(&args, "kind") != NULL;
    has_alive = lex_arg(&args, "alive") != NULL;
    if (has_kind && !lex_parse_kind(lex_arg(&args, "kind"), kind, sizeof(kind))) return err("BAD_ARG");
    if (has_alive && !lex_parse_bool(lex_arg(&args, "alive"), &alive_only)) return err("BAD_ARG");
    if (!has_kind && !has_alive) return err("BAD_ARG");
    const Tank *rows[MAX_TANKS];
    int row_count = 0;
    srch_filter(&engine->arena, kind, has_kind, alive_only, rows, &row_count);
    char line[160];
    for (int index = 0; index < row_count; ++index) {
        dom_render(rows[index], line, sizeof(line));
        printf("%s\n", line);
    }
    printf("OK FILTER count=%d\n", row_count);
}

static void apply_undo(Engine *engine, char **tokens, int count) {
    const char *allowed[] = {"steps"}, *required[] = {"steps"};
    LexArgs args;
    int64_t steps;
    ArenaState state;
    if (!decode(tokens, count, allowed, 1, required, 1, &args)) return;
    if (!engine->arena.ready) return err("NO_ARENA");
    if (!lex_parse_int(lex_arg(&args, "steps"), 1, 4096, &steps)) return err("BAD_ARG");
    if (!jrn_rewind(&engine->journal, steps, &state)) return err("NO_HISTORY");
    reg_restore(&engine->arena, &state);
    char line[128];
    snprintf(line, sizeof(line), "UNDO steps=%" PRId64 " turn=%" PRId64 " tanks=%d",
             steps, engine->arena.turn, engine->arena.count);
    ok(line);
}

static void apply_report(Engine *engine, char **tokens, int count) {
    const char *allowed[] = {"mode", "top"}, *required[] = {"mode"};
    LexArgs args;
    const char *mode;
    int64_t top = 3;
    if (!decode(tokens, count, allowed, 2, required, 1, &args)) return;
    if (!engine->arena.ready) return err("NO_ARENA");
    mode = lex_arg(&args, "mode");
    if (strcmp(mode, "summary") == 0) {
        if (lex_arg(&args, "top") != NULL) return err("BAD_ARG");
        met_summary(&engine->arena);
        ok("REPORT mode=summary");
    } else if (strcmp(mode, "ranking") == 0) {
        if (lex_arg(&args, "top") != NULL &&
            !lex_parse_int(lex_arg(&args, "top"), 1, 10, &top)) return err("BAD_ARG");
        const Tank *rows[MAX_TANKS];
        int row_count = 0;
        srch_rank(&engine->arena, top, rows, &row_count);
        met_ranking(rows, row_count);
        printf("OK REPORT mode=ranking count=%d\n", row_count);
    } else {
        err("BAD_ARG");
    }
}

void ops_init(Engine *engine) {
    memset(engine, 0, sizeof(*engine));
    jrn_init(&engine->journal);
}

void ops_execute(Engine *engine, const char *command, char **tokens, int count) {
    if (strcmp(command, "INIT") == 0) apply_init(engine, tokens, count);
    else if (strcmp(command, "REGISTER") == 0) apply_register(engine, tokens, count);
    else if (strcmp(command, "MOVE") == 0) apply_move(engine, tokens, count);
    else if (strcmp(command, "FIRE") == 0) apply_fire(engine, tokens, count);
    else if (strcmp(command, "FILTER") == 0) apply_filter(engine, tokens, count);
    else if (strcmp(command, "UNDO") == 0) apply_undo(engine, tokens, count);
    else if (strcmp(command, "REPORT") == 0) apply_report(engine, tokens, count);
    else err("UNKNOWN_CMD");
}
