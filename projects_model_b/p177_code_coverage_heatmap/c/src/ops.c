#include "common.h"

static void print_success(FILE *out, const char *command, const FileRecord *record) {
    fprintf(out, "OK %s %s %" PRId64 " %s\n", command, record->file_id,
            record->bps, record->heat);
    if (record->bps < 5000) {
        fprintf(out, "ALERT %s\n", record->file_id);
    }
}

StatusCode ops_register(OpsContext *context, const TokenList *tokens, FILE *out) {
    if (tokens->count != 5) {
        return ST_SYNTAX;
    }
    if (!lex_valid_identifier(tokens->items[1]) || !lex_valid_path(tokens->items[2])) {
        return ST_BAD_ARG;
    }
    int64_t total = 0;
    int64_t covered = 0;
    if (!lex_parse_uint(tokens->items[3], 1, MAX_TOTAL, &total) ||
        !lex_parse_uint(tokens->items[4], 0, MAX_TOTAL, &covered)) {
        return ST_RANGE;
    }
    if (covered > total) {
        return ST_RANGE;
    }
    if (reg_get(context->registry, tokens->items[1]) != NULL) {
        return ST_EXISTS;
    }
    FileRecord record;
    if (!dom_build_record(tokens->items[1], tokens->items[2], total, covered, &record)) {
        return ST_RANGE;
    }
    reg_add(context->registry, &record);
    jrn_record(context->journal, OP_REGISTER, record.file_id, NULL, false);
    print_success(out, "REGISTER", &record);
    return ST_OK;
}

StatusCode ops_update(OpsContext *context, const TokenList *tokens, FILE *out) {
    if (tokens->count != 4) {
        return ST_SYNTAX;
    }
    if (!lex_valid_identifier(tokens->items[1])) {
        return ST_BAD_ARG;
    }
    const FileRecord *found = reg_get(context->registry, tokens->items[1]);
    if (found == NULL) {
        return ST_NOT_FOUND;
    }
    int64_t total = 0;
    int64_t covered = 0;
    if (!lex_parse_uint(tokens->items[2], 1, MAX_TOTAL, &total) ||
        !lex_parse_uint(tokens->items[3], 0, MAX_TOTAL, &covered)) {
        return ST_RANGE;
    }
    if (covered > total) {
        return ST_RANGE;
    }
    FileRecord before = *found;
    FileRecord after;
    if (!dom_replace_measurements(&before, total, covered, &after)) {
        return ST_RANGE;
    }
    reg_update(context->registry, &after);
    jrn_record(context->journal, OP_UPDATE, after.file_id, &before, true);
    print_success(out, "UPDATE", &after);
    return ST_OK;
}

StatusCode ops_remove(OpsContext *context, const TokenList *tokens, FILE *out) {
    if (tokens->count != 2) {
        return ST_SYNTAX;
    }
    if (!lex_valid_identifier(tokens->items[1])) {
        return ST_BAD_ARG;
    }
    const FileRecord *found = reg_get(context->registry, tokens->items[1]);
    if (found == NULL) {
        return ST_NOT_FOUND;
    }
    FileRecord before = *found;
    reg_remove(context->registry, before.file_id);
    jrn_record(context->journal, OP_REMOVE, before.file_id, &before, true);
    fprintf(out, "OK REMOVE %s\n", before.file_id);
    return ST_OK;
}

StatusCode ops_rollback(OpsContext *context, const TokenList *tokens, FILE *out) {
    if (tokens->count > 2) {
        return ST_SYNTAX;
    }
    int64_t count = 1;
    if (tokens->count == 2 && !lex_parse_uint(tokens->items[1], 1, 1000, &count)) {
        return ST_RANGE;
    }
    if (jrn_depth(context->journal) < count) {
        return ST_EMPTY;
    }
    int reverted = jrn_undo(context->journal, context->registry, (int)count);
    fprintf(out, "OK ROLLBACK %d %d\n", reverted, context->registry->count);
    return ST_OK;
}
