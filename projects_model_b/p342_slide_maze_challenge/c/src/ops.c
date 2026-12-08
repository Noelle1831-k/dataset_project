#include "common.h"

static const char *const INIT_REQ[] = {"id", "w", "h", "start", "exit"};
static const char *const INIT_ALLOWED[] = {"id", "w", "h", "start", "exit",
                                           "walls", "traps", "stars"};
static const char *const MOVE_REQ[] = {"dir"};
static const char *const MOVE_ALLOWED[] = {"dir"};
static const char *const UNDO_ALLOWED[] = {"steps"};
static const char *const BOARD_ALLOWED[] = {"top", "min", "max"};
static const char *const NONE[] = {""};

static int count_collected(const RunState *run)
{
    int stars = 0;
    for (int i = 0; i < DOM_MAX_CELLS; i += 1) {
        if (run->collected[i] != 0) {
            stars += 1;
        }
    }
    return stars;
}

static StatusCode require_none(const Option *options, int count)
{
    static const char *const EMPTY_LIST[1] = {""};
    return lex_require_keys(options, count, NONE, 0, EMPTY_LIST, 0);
}

static StatusCode ops_init(Engine *engine, const Option *options, int count)
{
    int64_t width = 0;
    int64_t height = 0;
    Coord start;
    Coord exit;
    Coord walls[DOM_MAX_FEATURES];
    Coord traps[DOM_MAX_FEATURES];
    Coord stars[DOM_MAX_FEATURES];
    int nwalls = 0;
    int ntraps = 0;
    int nstars = 0;
    Level level;
    StatusCode rc = lex_require_keys(options, count, INIT_REQ, 5, INIT_ALLOWED, 8);
    if (rc != ST_OK) {
        return rc;
    }
    rc = lex_parse_uint(lex_get(options, count, "w"), 2, 12, &width);
    if (rc != ST_OK) return rc;
    rc = lex_parse_uint(lex_get(options, count, "h"), 2, 12, &height);
    if (rc != ST_OK) return rc;
    rc = lex_parse_coord(lex_get(options, count, "start"), &start);
    if (rc != ST_OK) return rc;
    rc = lex_parse_coord(lex_get(options, count, "exit"), &exit);
    if (rc != ST_OK) return rc;
    const char *wall_text = lex_get(options, count, "walls");
    const char *trap_text = lex_get(options, count, "traps");
    const char *star_text = lex_get(options, count, "stars");
    rc = lex_parse_coord_list(wall_text == NULL ? "" : wall_text, walls,
                              DOM_MAX_FEATURES, &nwalls);
    if (rc != ST_OK) return rc;
    rc = lex_parse_coord_list(trap_text == NULL ? "" : trap_text, traps,
                              DOM_MAX_FEATURES, &ntraps);
    if (rc != ST_OK) return rc;
    rc = lex_parse_coord_list(star_text == NULL ? "" : star_text, stars,
                              DOM_MAX_FEATURES, &nstars);
    if (rc != ST_OK) return rc;
    rc = dom_build_level(lex_get(options, count, "id"), (int)width, (int)height,
                         start, exit, walls, nwalls, traps, ntraps, stars, nstars, &level);
    if (rc != ST_OK) return rc;
    reg_start(&engine->registry, &level);
    jrn_reset(&engine->journal);
    lines_add(&engine->out,
              "INIT id=%s w=%d h=%d start=%d:%d exit=%d:%d stars=%d status=ACTIVE",
              level.id, level.w, level.h, level.start.x, level.start.y,
              level.exit.x, level.exit.y, dom_star_count(&level));
    return ST_OK;
}

static StatusCode ops_move(Engine *engine, const Option *options, int count)
{
    char direction[16];
    StatusCode rc = lex_require_keys(options, count, MOVE_REQ, 1, MOVE_ALLOWED, 1);
    if (rc != ST_OK) {
        return rc;
    }
    strncpy(direction, lex_get(options, count, "dir"), sizeof(direction) - 1);
    direction[sizeof(direction) - 1] = '\0';
    for (size_t i = 0; direction[i] != '\0'; i += 1) {
        direction[i] = (char)toupper((unsigned char)direction[i]);
    }
    int dx = 0;
    int dy = 0;
    if (strcmp(direction, "U") == 0) {
        dy = -1;
    } else if (strcmp(direction, "D") == 0) {
        dy = 1;
    } else if (strcmp(direction, "L") == 0) {
        dx = -1;
    } else if (strcmp(direction, "R") == 0) {
        dx = 1;
    } else {
        return ST_BAD_ARG;
    }
    RunState *run = reg_current(&engine->registry);
    if (run == NULL) {
        return ST_EMPTY;
    }
    if (run->status != DOM_ACTIVE) {
        return ST_STATE;
    }
    const Level *level = &run->level;
    int x = run->pos.x;
    int y = run->pos.y;
    Coord trail[DOM_MAX_CELLS];
    int steps = 0;
    DomStatus terminal = DOM_ACTIVE;
    while (true) {
        Coord next;
        next.x = x + dx;
        next.y = y + dy;
        if (!dom_inside(level, next) || dom_has_cell(level->walls, level->nwalls, next)) {
            break;
        }
        x = next.x;
        y = next.y;
        trail[steps] = next;
        steps += 1;
        if (dom_has_cell(level->traps, level->ntraps, next)) {
            terminal = DOM_TRAPPED;
            break;
        }
        if (next.x == level->exit.x && next.y == level->exit.y) {
            terminal = DOM_CLEARED;
            break;
        }
    }
    if (steps == 0) {
        return ST_BLOCKED;
    }
    jrn_record(&engine->journal, run);
    for (int i = 0; i < steps; i += 1) {
        run->ticks += 1;
        if (dom_has_cell(level->stars, level->nstars, trail[i])) {
            run->collected[dom_cell_index(level, trail[i])] = 1;
        }
    }
    run->pos = trail[steps - 1];
    run->moves += 1;
    if (terminal != DOM_ACTIVE) {
        ScoreParts parts;
        run->status = terminal;
        parts = met_score_parts(run);
        reg_finalize(&engine->registry, run, parts.score);
    }
    lines_add(&engine->out,
              "MOVE dir=%s steps=%d ticks=%lld pos=%d:%d stars=%d/%d status=%s",
              direction, steps, (long long)run->ticks, run->pos.x, run->pos.y,
              count_collected(run), dom_star_count(level), dom_status_text(run->status));
    return ST_OK;
}

static StatusCode ops_undo(Engine *engine, const Option *options, int count)
{
    int64_t requested = 0;
    StatusCode rc = lex_require_keys(options, count, NONE, 0, UNDO_ALLOWED, 1);
    if (rc != ST_OK) {
        return rc;
    }
    const char *steps_text = lex_get(options, count, "steps");
    rc = lex_parse_uint(steps_text == NULL ? "1" : steps_text, 1, 50, &requested);
    if (rc != ST_OK) {
        return rc;
    }
    RunState *run = reg_current(&engine->registry);
    if (run == NULL || jrn_size(&engine->journal) == 0) {
        return ST_EMPTY;
    }
    if (run->finalized) {
        reg_revoke(&engine->registry, run->run_id);
    }
    int actual = jrn_undo(&engine->journal, run, (int)requested);
    lines_add(&engine->out, "UNDO requested=%d restored=%d ticks=%lld status=%s",
              (int)requested, actual, (long long)run->ticks, dom_status_text(run->status));
    return ST_OK;
}

static StatusCode ops_status(Engine *engine, const Option *options, int count)
{
    StatusCode rc = require_none(options, count);
    if (rc != ST_OK) {
        return rc;
    }
    RunState *run = reg_current(&engine->registry);
    if (run == NULL) {
        return ST_EMPTY;
    }
    ScoreParts parts = met_score_parts(run);
    const Level *level = &run->level;
    lines_add(&engine->out,
              "STATE id=%s status=%s pos=%d:%d exit=%d:%d ticks=%lld moves=%lld "
              "stars=%d/%d undo=%d score=%lld",
              level->id, dom_status_text(run->status), run->pos.x, run->pos.y,
              level->exit.x, level->exit.y, (long long)run->ticks, (long long)run->moves,
              count_collected(run), dom_star_count(level), jrn_size(&engine->journal),
              (long long)parts.score);
    return ST_OK;
}

static StatusCode ops_score(Engine *engine, const Option *options, int count)
{
    StatusCode rc = require_none(options, count);
    if (rc != ST_OK) {
        return rc;
    }
    RunState *run = reg_current(&engine->registry);
    if (run == NULL) {
        return ST_EMPTY;
    }
    ScoreParts parts = met_score_parts(run);
    lines_add(&engine->out,
              "SCORE id=%s status=%s score=%lld base=%lld efficiency=%lld "
              "completion=%lld penalty=%lld",
              run->level.id, dom_status_text(run->status), (long long)parts.score,
              (long long)parts.base, (long long)parts.efficiency,
              (long long)parts.completion, (long long)parts.penalty);
    return ST_OK;
}

static StatusCode ops_leaderboard(Engine *engine, const Option *options, int count)
{
    int64_t top_value = 0;
    int64_t minimum = 0;
    int64_t maximum = 0;
    StatusCode rc = lex_require_keys(options, count, NONE, 0, BOARD_ALLOWED, 3);
    if (rc != ST_OK) {
        return rc;
    }
    const char *top_text = lex_get(options, count, "top");
    const char *min_text = lex_get(options, count, "min");
    const char *max_text = lex_get(options, count, "max");
    rc = lex_parse_uint(top_text == NULL ? "5" : top_text, 1, 20, &top_value);
    if (rc != ST_OK) return rc;
    rc = lex_parse_uint(min_text == NULL ? "0" : min_text, 0, 1000000, &minimum);
    if (rc != ST_OK) return rc;
    rc = lex_parse_uint(max_text == NULL ? "1000000" : max_text, 0, 1000000, &maximum);
    if (rc != ST_OK) return rc;
    if (minimum > maximum) {
        return ST_BAD_ARG;
    }
    Record rows[REG_MAX_RECORDS];
    int visible = srch_filter_rank(engine->registry.records, engine->registry.nrecords,
                                   (int)top_value, minimum, maximum, rows);
    lines_add(&engine->out, "LEADERBOARD results=%d", visible);
    for (int i = 0; i < visible; i += 1) {
        char row_text[OUT_LINE_CAP];
        met_format_row(i + 1, &rows[i], row_text, sizeof(row_text));
        lines_add(&engine->out, "%s", row_text);
    }
    return ST_OK;
}

static StatusCode ops_exit(Engine *engine, const Option *options, int count)
{
    StatusCode rc = require_none(options, count);
    if (rc != ST_OK) {
        return rc;
    }
    lines_add(&engine->out, "BYE");
    engine->stop = true;
    return ST_OK;
}

StatusCode ops_execute(Engine *engine, const char *command,
                       const Option *options, int count)
{
    lines_clear(&engine->out);
    engine->stop = false;
    if (strcmp(command, "INIT") == 0) {
        return ops_init(engine, options, count);
    }
    if (strcmp(command, "MOVE") == 0) {
        return ops_move(engine, options, count);
    }
    if (strcmp(command, "UNDO") == 0) {
        return ops_undo(engine, options, count);
    }
    if (strcmp(command, "STATUS") == 0) {
        return ops_status(engine, options, count);
    }
    if (strcmp(command, "SCORE") == 0) {
        return ops_score(engine, options, count);
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        return ops_leaderboard(engine, options, count);
    }
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        return ops_exit(engine, options, count);
    }
    lines_add(&engine->out, "ERR COMMAND");
    return ST_OK;
}
