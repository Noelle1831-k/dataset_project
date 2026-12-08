#include "common.h"

void ops_init(Engine *engine, Registry *registry, Journal *journal) {
    engine->registry = registry;
    engine->journal = journal;
}

static bool ops_valid_coordinates(const Engine *engine, int64_t x1, int64_t y1,
                                  int64_t x2, int64_t y2) {
    const Board *board = &engine->registry->board;
    if (x1 < 0 || y1 < 0 || x2 < 0 || y2 < 0) {
        return false;
    }
    if (x1 >= board->width || x2 >= board->width) {
        return false;
    }
    return y1 < board->height && y2 < board->height;
}

StartResult ops_start(Engine *engine, const int64_t *args, size_t nargs) {
    StartResult result;
    int64_t width;
    int64_t height;
    int64_t moves;
    int64_t target;
    int64_t expected;
    BoardBuild built;
    result.ok = false;
    result.status = ST_OK;
    result.width = 0;
    result.height = 0;
    result.moves = 0;
    result.target = 0;
    if (nargs < 4U) {
        result.status = ST_SYNTAX;
        return result;
    }
    width = args[0];
    height = args[1];
    moves = args[2];
    target = args[3];
    if (width < MIN_SIZE || width > MAX_SIZE || height < MIN_SIZE || height > MAX_SIZE) {
        result.status = ST_BAD_ARG;
        return result;
    }
    if (moves < 1 || moves > 500 || target < 3 || target > 1000) {
        result.status = ST_BAD_ARG;
        return result;
    }
    expected = width * height;
    if ((int64_t)nargs != expected + 4) {
        result.status = ST_SYNTAX;
        return result;
    }
    built = dom_build((int)width, (int)height, args + 4, (int)expected);
    if (!built.ok) {
        result.status = built.status;
        return result;
    }
    reg_start(engine->registry, &built.board, moves, target);
    jrn_clear(engine->journal);
    result.ok = true;
    result.width = width;
    result.height = height;
    result.moves = moves;
    result.target = target;
    return result;
}

SwapResult ops_swap(Engine *engine, int64_t x1, int64_t y1, int64_t x2, int64_t y2) {
    SwapResult result;
    Registry *registry = engine->registry;
    int64_t distance;
    Snapshot saved;
    int64_t chain = 0;
    int64_t total = 0;
    result.ok = false;
    result.status = ST_OK;
    result.chain = 0;
    result.cleared = 0;
    result.score = 0;
    result.moves = 0;
    if (!reg_has_game(registry)) {
        result.status = ST_NO_GAME;
        return result;
    }
    if (!registry->active) {
        result.status = ST_GAME_OVER;
        return result;
    }
    ++registry->attempts;
    if (!ops_valid_coordinates(engine, x1, y1, x2, y2)) {
        ++registry->invalid;
        result.status = ST_BAD_ARG;
        return result;
    }
    distance = (x1 > x2 ? x1 - x2 : x2 - x1) + (y1 > y2 ? y1 - y2 : y2 - y1);
    if (distance != 1) {
        ++registry->invalid;
        result.status = ST_NOT_ADJACENT;
        return result;
    }
    if (dom_get(&registry->board, (int)x1, (int)y1) ==
        dom_get(&registry->board, (int)x2, (int)y2)) {
        ++registry->invalid;
        result.status = ST_SAME_COLOR;
        return result;
    }
    saved = reg_snapshot(registry);
    dom_swap(&registry->board, (int)x1, (int)y1, (int)x2, (int)y2);
    if (!dom_has_match(&registry->board)) {
        dom_swap(&registry->board, (int)x1, (int)y1, (int)x2, (int)y2);
        ++registry->invalid;
        result.status = ST_NO_MATCH;
        return result;
    }
    jrn_record(engine->journal, &saved);
    ++registry->valid;
    while (true) {
        int removed = dom_clear_matches(&registry->board);
        if (removed == 0) {
            break;
        }
        ++chain;
        total += removed;
        registry->score += (int64_t)removed * 100 * chain;
        dom_apply_gravity(&registry->board);
    }
    registry->cleared += total;
    if (chain > registry->max_chain) {
        registry->max_chain = chain;
    }
    reg_complete_swap(registry, 1);
    result.ok = true;
    result.chain = chain;
    result.cleared = total;
    result.score = registry->score;
    result.moves = registry->moves_left;
    return result;
}

UndoResult ops_undo(Engine *engine) {
    UndoResult result;
    Registry *registry = engine->registry;
    result.ok = false;
    result.status = ST_OK;
    result.moves = 0;
    result.score = 0;
    result.cleared = 0;
    if (!reg_has_game(registry)) {
        result.status = ST_NO_GAME;
        return result;
    }
    if (!jrn_restore(engine->journal, registry)) {
        result.status = ST_EMPTY;
        return result;
    }
    ++registry->undos;
    result.ok = true;
    result.moves = registry->moves_left;
    result.score = registry->score;
    result.cleared = registry->cleared;
    return result;
}

bool ops_filter_color(Engine *engine, int64_t color, int *out_color, StatusCode *status) {
    if (!reg_has_game(engine->registry)) {
        *status = ST_NO_GAME;
        return false;
    }
    if (color < 1 || color > COLOR_COUNT) {
        *status = ST_BAD_ARG;
        return false;
    }
    *out_color = (int)color;
    *status = ST_OK;
    return true;
}
