#include "common.h"
static int number(const Fields *fields, const char *key, int64_t *value) {
    return lex_parse_int(lex_value(fields, key), value);
}
int ops_register(OpsContext *ctx, const Fields *fields, char *out, size_t size) {
    static const char *const names[] = {"id", "name", "archetype", "games", "wins"};
    int64_t games, wins;
    char archetype[16];
    Strategy item;
    int status = lex_require(fields, names, 5);
    if (status != ST_OK) return status;
    status = number(fields, "games", &games);
    if (status != ST_OK) return status;
    status = number(fields, "wins", &wins);
    if (status != ST_OK) return status;
    status = dom_normalize(lex_value(fields, "archetype"), archetype);
    if (status != ST_OK) return status;
    status = dom_make(lex_value(fields, "id"), lex_value(fields, "name"), archetype, games, wins, &item);
    if (status != ST_OK) return status;
    if (reg_get(ctx->registry, item.id) != NULL) return ST_DOMAIN;
    status = jrn_record(ctx->journal, ctx->registry);
    if (status != ST_OK) return status;
    reg_put(ctx->registry, &item);
    snprintf(out, size, "OK REGISTERED %s", item.id);
    return ST_OK;
}
int ops_update(OpsContext *ctx, const Fields *fields, char *out, size_t size) {
    static const char *const names[] = {"id", "games", "wins"};
    const Strategy *current;
    Strategy updated;
    int64_t dg, dw, games, wins;
    int status = lex_require(fields, names, 3);
    if (status != ST_OK) return status;
    current = reg_get(ctx->registry, lex_value(fields, "id"));
    if (current == NULL) return ST_NOT_FOUND;
    status = number(fields, "games", &dg);
    if (status != ST_OK) return status;
    status = number(fields, "wins", &dw);
    if (status != ST_OK) return status;
    status = dom_delta(current->games, current->wins, dg, dw, &games, &wins);
    if (status != ST_OK) return status;
    status = dom_make(current->id, current->name, current->archetype, games, wins, &updated);
    if (status != ST_OK) return status;
    status = jrn_record(ctx->journal, ctx->registry);
    if (status != ST_OK) return status;
    reg_put(ctx->registry, &updated);
    snprintf(out, size, "OK UPDATED %s rate=%" PRId64 " games=%" PRId64 " wins=%" PRId64,
             updated.id, updated.rate, updated.games, updated.wins);
    return ST_OK;
}
int ops_remove(OpsContext *ctx, const Fields *fields, char *out, size_t size) {
    static const char *const names[] = {"id"};
    const char *id;
    int status = lex_require(fields, names, 1);
    if (status != ST_OK) return status;
    id = lex_value(fields, "id");
    if (reg_get(ctx->registry, id) == NULL) return ST_NOT_FOUND;
    status = jrn_record(ctx->journal, ctx->registry);
    if (status != ST_OK) return status;
    reg_del(ctx->registry, id);
    snprintf(out, size, "OK REMOVED %s", id);
    return ST_OK;
}
int ops_rollback(OpsContext *ctx, const Fields *fields, char *out, size_t size) {
    static const char *const names[] = {"n"};
    int64_t steps, actual;
    int status = lex_require(fields, names, 1);
    if (status != ST_OK) return status;
    status = number(fields, "n", &steps);
    if (status != ST_OK) return status;
    status = jrn_rollback(ctx->journal, ctx->registry, steps, &actual);
    if (status != ST_OK) return status;
    snprintf(out, size, "OK ROLLED_BACK n=%" PRId64 " depth=%d", actual, ctx->journal->depth);
    return ST_OK;
}
int ops_detail(OpsContext *ctx, const Fields *fields, char *out, size_t size) {
    static const char *const names[] = {"id"};
    const Strategy *item;
    char row[TEXT_MAX];
    int status = lex_require(fields, names, 1);
    if (status != ST_OK) return status;
    item = reg_get(ctx->registry, lex_value(fields, "id"));
    if (item == NULL) return ST_NOT_FOUND;
    dom_row(item, row, sizeof(row));
    snprintf(out, size, "OK STRATEGY %s", row);
    return ST_OK;
}
