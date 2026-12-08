#include "common.h"

static bool decode_number(const char *text, bool (*validator)(int64_t),
                          int64_t *value, const char **error) {
    if (!lex_parse_i64(text, value)) {
        *error = "ERR ARG";
        return false;
    }
    if (!validator(*value)) {
        *error = "ERR RANGE";
        return false;
    }
    return true;
}

static void put_line(char *out, size_t out_size, const char *text) {
    snprintf(out, out_size, "%s", text);
}

void ops_register(const TokenList *tokens, Registry *registry, Journal *journal,
                  char *out, size_t out_size) {
    if (tokens->count != 6) {
        put_line(out, out_size, "ERR SYNTAX");
        return;
    }
    int64_t id = 0, start = 0, duration = 0, priority = 0;
    const char *error = NULL;
    if (!decode_number(tokens->text[1], lex_id_ok, &id, &error)) {
        put_line(out, out_size, error);
        return;
    }
    if (!lex_name_ok(tokens->text[2])) {
        put_line(out, out_size, "ERR ARG");
        return;
    }
    if (!decode_number(tokens->text[3], lex_start_ok, &start, &error) ||
        !decode_number(tokens->text[4], lex_duration_ok, &duration, &error) ||
        !decode_number(tokens->text[5], lex_priority_ok, &priority, &error)) {
        put_line(out, out_size, error);
        return;
    }
    if (reg_contains(registry, id)) {
        put_line(out, out_size, "ERR DUP");
        return;
    }
    Task task;
    dom_make_task(&task, id, tokens->text[2], start, duration, priority);
    if (jrn_record(journal, registry) != ST_OK ||
        reg_add(registry, &task) != ST_OK) {
        put_line(out, out_size, "ERR ARG");
        return;
    }
    snprintf(out, out_size, "OK REGISTER %" PRId64 " %" PRId64 " %" PRId64
             " %" PRId64, id, start, duration, priority);
}

void ops_update(const TokenList *tokens, Registry *registry, Journal *journal,
                char *out, size_t out_size) {
    if (tokens->count != 5) {
        put_line(out, out_size, "ERR SYNTAX");
        return;
    }
    int64_t id = 0, start = 0, duration = 0, priority = 0;
    const char *error = NULL;
    if (!decode_number(tokens->text[1], lex_id_ok, &id, &error) ||
        !decode_number(tokens->text[2], lex_start_ok, &start, &error) ||
        !decode_number(tokens->text[3], lex_duration_ok, &duration, &error) ||
        !decode_number(tokens->text[4], lex_priority_ok, &priority, &error)) {
        put_line(out, out_size, error);
        return;
    }
    const Task *previous = reg_get(registry, id);
    if (previous == NULL) {
        put_line(out, out_size, "ERR NOTFOUND");
        return;
    }
    Task task;
    dom_build_update(&task, previous, start, duration, priority);
    if (jrn_record(journal, registry) != ST_OK ||
        !reg_replace(registry, &task)) {
        put_line(out, out_size, "ERR ARG");
        return;
    }
    snprintf(out, out_size, "OK UPDATE %" PRId64 " %" PRId64 " %" PRId64
             " %" PRId64, id, start, duration, priority);
}

void ops_remove(const TokenList *tokens, Registry *registry, Journal *journal,
                char *out, size_t out_size) {
    if (tokens->count != 2) {
        put_line(out, out_size, "ERR SYNTAX");
        return;
    }
    int64_t id = 0;
    const char *error = NULL;
    if (!decode_number(tokens->text[1], lex_id_ok, &id, &error)) {
        put_line(out, out_size, error);
        return;
    }
    if (!reg_contains(registry, id)) {
        put_line(out, out_size, "ERR NOTFOUND");
        return;
    }
    if (jrn_record(journal, registry) != ST_OK || !reg_remove(registry, id)) {
        put_line(out, out_size, "ERR ARG");
        return;
    }
    snprintf(out, out_size, "OK REMOVE %" PRId64 " %zu", id, reg_count(registry));
}

void ops_rollback(const TokenList *tokens, Registry *registry, Journal *journal,
                  char *out, size_t out_size) {
    if (tokens->count != 2) {
        put_line(out, out_size, "ERR SYNTAX");
        return;
    }
    int64_t steps = 0;
    const char *error = NULL;
    if (!decode_number(tokens->text[1], lex_steps_ok, &steps, &error)) {
        put_line(out, out_size, error);
        return;
    }
    int64_t applied = jrn_rollback(journal, registry, steps);
    snprintf(out, out_size, "OK ROLLBACK %" PRId64 " %zu", applied,
             reg_count(registry));
}
