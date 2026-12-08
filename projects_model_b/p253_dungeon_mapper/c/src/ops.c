#include "common.h"

static void ops_set_error(char *error, size_t cap, const char *format, ...) {
    va_list args;
    va_start(args, format);
    vsnprintf(error, cap, format, args);
    va_end(args);
}

void ops_bind(OperationEngine *engine, Registry *registry, Journal *journal) {
    engine->registry = registry;
    engine->journal = journal;
}

static bool ops_ensure(const OperationEngine *engine, char *error, size_t cap) {
    if (!engine->registry->active) {
        ops_set_error(error, cap, "ERR STATE");
        return false;
    }
    return true;
}

static bool ops_uint(const Fields *fields, const char *key, const char *fallback,
                     int low, int high, int *out, char *error, size_t cap) {
    const char *text = lex_field(fields, key);
    LexError detail;
    if (text == NULL) {
        text = fallback;
    }
    if (!lex_decode_uint(text, key, low, high, out, &detail)) {
        ops_set_error(error, cap, "ERR ARG field=%s", detail.field);
        return false;
    }
    return true;
}

bool ops_do_init(OperationEngine *engine, const Fields *fields,
                 LineList *lines, char *error, size_t cap) {
    int width;
    int height;
    int budget;
    if (!ops_uint(fields, "width", "0", 1, 50, &width, error, cap) ||
        !ops_uint(fields, "height", "0", 1, 50, &height, error, cap) ||
        !ops_uint(fields, "budget", "0", 1, 9999, &budget, error, cap)) {
        return false;
    }
    reg_reset(engine->registry, width, height, budget);
    jrn_clear(engine->journal);
    lex_lines_add(lines, "OK INIT width=%d height=%d budget=%d",
                  width, height, budget);
    return true;
}

bool ops_place(OperationEngine *engine, const Fields *fields,
               LineList *lines, char *error, size_t cap) {
    const char *id;
    const char *kind_text;
    Kind kind;
    int x;
    int y;
    int value;
    int risk;
    Tile tile;
    int index;
    int cost;
    LexError detail;
    if (!ops_ensure(engine, error, cap)) {
        return false;
    }
    id = lex_require_id(fields, "id", &detail);
    if (id == NULL) {
        ops_set_error(error, cap, "ERR ARG field=%s", detail.field);
        return false;
    }
    kind_text = lex_field(fields, "kind");
    if (kind_text == NULL || !dom_parse_kind(kind_text, &kind)) {
        ops_set_error(error, cap, "ERR KIND K=%s",
                      kind_text == NULL ? "" : kind_text);
        return false;
    }
    if (!ops_uint(fields, "x", "0", 0, 1000000000, &x, error, cap) ||
        !ops_uint(fields, "y", "0", 0, 1000000000, &y, error, cap) ||
        !ops_uint(fields, "value", "0", 0, 1000, &value, error, cap) ||
        !ops_uint(fields, "risk", "0", 0, 100, &risk, error, cap)) {
        return false;
    }
    if (x >= engine->registry->width || y >= engine->registry->height) {
        ops_set_error(error, cap, "ERR BOUNDS id=%s", id);
        return false;
    }
    if (reg_find(engine->registry, id) >= 0) {
        ops_set_error(error, cap, "ERR DUP id=%s", id);
        return false;
    }
    for (index = 0; index < engine->registry->tile_count; ++index) {
        const Tile *other = &engine->registry->tiles[index];
        if (other->x == x && other->y == y) {
            ops_set_error(error, cap, "ERR OCCUPIED x=%d y=%d", x, y);
            return false;
        }
    }
    dom_build_tile(&tile, id, kind, x, y, value, risk);
    cost = dom_cost(&tile);
    if (cost > reg_remaining(engine->registry)) {
        ops_set_error(error, cap, "ERR BUDGET needed=%d remaining=%d",
                      cost, reg_remaining(engine->registry));
        return false;
    }
    if (!jrn_push(engine->journal, engine->registry) ||
        !reg_add(engine->registry, &tile)) {
        ops_set_error(error, cap, "ERR SYNTAX");
        return false;
    }
    lex_lines_add(lines, "OK PLACE id=%s cost=%d score=%" PRId64,
                  id, cost, dom_score(&tile, 0));
    return true;
}

bool ops_link(OperationEngine *engine, const Fields *fields,
              LineList *lines, char *error, size_t cap) {
    const char *first;
    const char *second;
    const Tile *one;
    const Tile *two;
    int distance;
    LexError detail;
    if (!ops_ensure(engine, error, cap)) {
        return false;
    }
    first = lex_require_id(fields, "from", &detail);
    if (first == NULL) {
        ops_set_error(error, cap, "ERR ARG field=%s", detail.field);
        return false;
    }
    second = lex_require_id(fields, "to", &detail);
    if (second == NULL) {
        ops_set_error(error, cap, "ERR ARG field=%s", detail.field);
        return false;
    }
    if (strcmp(first, second) == 0) {
        ops_set_error(error, cap, "ERR ARG field=to");
        return false;
    }
    if (reg_find(engine->registry, first) < 0) {
        ops_set_error(error, cap, "ERR NOT_FOUND id=%s", first);
        return false;
    }
    if (reg_find(engine->registry, second) < 0) {
        ops_set_error(error, cap, "ERR NOT_FOUND id=%s", second);
        return false;
    }
    one = &engine->registry->tiles[reg_find(engine->registry, first)];
    two = &engine->registry->tiles[reg_find(engine->registry, second)];
    distance = abs(one->x - two->x) + abs(one->y - two->y);
    if (distance > 3) {
        ops_set_error(error, cap, "ERR RANGE distance=%d", distance);
        return false;
    }
    if (reg_has_link(engine->registry, first, second)) {
        ops_set_error(error, cap, "ERR LINKED from=%s to=%s", first, second);
        return false;
    }
    if (!jrn_push(engine->journal, engine->registry) ||
        !reg_add_link(engine->registry, first, second)) {
        ops_set_error(error, cap, "ERR SYNTAX");
        return false;
    }
    lex_lines_add(lines, "OK LINK from=%s to=%s links=%d",
                  first, second, engine->registry->link_count);
    return true;
}

bool ops_remove(OperationEngine *engine, const Fields *fields,
                LineList *lines, char *error, size_t cap) {
    const char *id;
    RemoveResult result;
    LexError detail;
    if (!ops_ensure(engine, error, cap)) {
        return false;
    }
    id = lex_require_id(fields, "id", &detail);
    if (id == NULL) {
        ops_set_error(error, cap, "ERR ARG field=%s", detail.field);
        return false;
    }
    if (reg_find(engine->registry, id) < 0) {
        ops_set_error(error, cap, "ERR NOT_FOUND id=%s", id);
        return false;
    }
    if (!jrn_push(engine->journal, engine->registry)) {
        ops_set_error(error, cap, "ERR SYNTAX");
        return false;
    }
    result = reg_remove(engine->registry, id);
    lex_lines_add(lines, "OK REMOVE id=%s freed=%d links_removed=%d",
                  id, result.cost, result.removed);
    return true;
}

bool ops_rollback(OperationEngine *engine, const Fields *fields,
                  LineList *lines, char *error, size_t cap) {
    int steps;
    int actual;
    if (!ops_ensure(engine, error, cap)) {
        return false;
    }
    if (!ops_uint(fields, "steps", "1", 1, 20, &steps, error, cap)) {
        return false;
    }
    if (jrn_size(engine->journal) == 0) {
        ops_set_error(error, cap, "ERR EMPTY");
        return false;
    }
    actual = jrn_rollback(engine->journal, engine->registry, steps);
    lex_lines_add(lines, "OK ROLLBACK steps=%d cells=%d",
                  actual, engine->registry->tile_count);
    return true;
}
