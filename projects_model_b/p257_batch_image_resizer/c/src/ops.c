#include "common.h"

static const char *const FORMAT_CHOICES[] = {"JPEG", "PNG", "GIF"};
static const char *const FILTER_CHOICES[] = {"JPEG", "PNG", "GIF", "ANY"};
static const char *const MODE_CHOICES[] = {"FIT", "CROP", "STRETCH"};
static const char *const ERR_SYNTAX = "ERR BAD_SYNTAX";
static const char *const ERR_ARG = "ERR BAD_ARG";
static const char *const ERR_DUP = "ERR DUP_ID";
static const char *const ERR_MISSING = "ERR NOT_FOUND";
static const char *const ERR_RANGE = "ERR RANGE";

static int ops_fail(char *out, size_t out_size, const char *code) {
    snprintf(out, out_size, "%s", code);
    return 0;
}

static void ops_append(char *out, size_t out_size, const char *text) {
    size_t used = strlen(out);
    if (used >= out_size - 1) {
        return;
    }
    snprintf(out + used, out_size - used, "%s", text);
}

static int ops_register(Registry *registry, Journal *journal,
                        char tokens[][MAX_TOKEN], int count, char *out, size_t out_size) {
    if (count != 6 || !lex_valid_id(tokens[1])) {
        return ops_fail(out, out_size, ERR_ARG);
    }
    int64_t width = 0;
    int64_t height = 0;
    char fmt[8];
    char mode[12];
    if (!lex_decode_int(tokens[2], 1, 20000, &width) ||
        !lex_decode_int(tokens[3], 1, 20000, &height) ||
        !lex_enum(tokens[4], FORMAT_CHOICES, 3, fmt, sizeof(fmt)) ||
        !lex_enum(tokens[5], MODE_CHOICES, 3, mode, sizeof(mode))) {
        return ops_fail(out, out_size, ERR_ARG);
    }
    if (reg_find(registry, tokens[1]) != NULL) {
        return ops_fail(out, out_size, ERR_DUP);
    }
    ImageRecord record;
    if (!dom_build(tokens[1], width, height, fmt, mode, &record)) {
        return ops_fail(out, out_size, ERR_ARG);
    }
    jrn_record(journal, registry, "REGISTER");
    reg_add(registry, &record);
    snprintf(out, out_size, "OK REGISTER %s", record.id);
    return 1;
}

static int ops_resize(Registry *registry, Journal *journal,
                      char tokens[][MAX_TOKEN], int count, char *out, size_t out_size) {
    if (count != 4) {
        return ops_fail(out, out_size, ERR_SYNTAX);
    }
    ImageRecord *record = reg_find(registry, tokens[1]);
    if (record == NULL) {
        return ops_fail(out, out_size, ERR_MISSING);
    }
    int64_t target_w = 0;
    int64_t target_h = 0;
    if (!lex_decode_int(tokens[2], 1, 20000, &target_w) ||
        !lex_decode_int(tokens[3], 1, 20000, &target_h)) {
        return ops_fail(out, out_size, ERR_ARG);
    }
    int64_t out_w = 0;
    int64_t out_h = 0;
    dom_resize(record, target_w, target_h, &out_w, &out_h);
    jrn_record(journal, registry, "RESIZE");
    record->out_w = out_w;
    record->out_h = out_h;
    record->resized = true;
    snprintf(out, out_size, "OK RESIZE %s %" PRId64 " %" PRId64,
             record->id, out_w, out_h);
    return 1;
}

static int ops_remove(Registry *registry, Journal *journal,
                      char tokens[][MAX_TOKEN], int count, char *out, size_t out_size) {
    if (count != 2) {
        return ops_fail(out, out_size, ERR_SYNTAX);
    }
    if (reg_find(registry, tokens[1]) == NULL) {
        return ops_fail(out, out_size, ERR_MISSING);
    }
    jrn_record(journal, registry, "REMOVE");
    reg_remove(registry, tokens[1]);
    snprintf(out, out_size, "OK REMOVE %s", tokens[1]);
    return 1;
}

static int ops_rollback(Registry *registry, Journal *journal,
                        char tokens[][MAX_TOKEN], int count, char *out, size_t out_size) {
    if (count != 2) {
        return ops_fail(out, out_size, ERR_SYNTAX);
    }
    int64_t steps = 0;
    if (!lex_decode_int(tokens[1], 0, 512, &steps)) {
        return ops_fail(out, out_size, ERR_ARG);
    }
    if (!jrn_rewind(journal, registry, (size_t)steps)) {
        return ops_fail(out, out_size, ERR_RANGE);
    }
    snprintf(out, out_size, "OK ROLLBACK %" PRId64, steps);
    return 1;
}

static int ops_filter(Registry *registry, Journal *journal,
                      char tokens[][MAX_TOKEN], int count, char *out, size_t out_size) {
    (void)journal;
    if (count != 4) {
        return ops_fail(out, out_size, ERR_SYNTAX);
    }
    char fmt[8];
    int64_t min_w = 0;
    int64_t min_h = 0;
    if (!lex_enum(tokens[1], FILTER_CHOICES, 4, fmt, sizeof(fmt)) ||
        !lex_decode_int(tokens[2], 0, 20000, &min_w) ||
        !lex_decode_int(tokens[3], 0, 20000, &min_h)) {
        return ops_fail(out, out_size, ERR_ARG);
    }
    ImageRecord *rows = NULL;
    size_t row_count = 0;
    if (!srch_filter(registry->items, registry->count, fmt, min_w, min_h,
                     &rows, &row_count)) {
        return ops_fail(out, out_size, ERR_ARG);
    }
    snprintf(out, out_size, "OK FILTER %zu", row_count);
    for (size_t i = 0; i < row_count; i++) {
        ops_append(out, out_size, " ");
        ops_append(out, out_size, rows[i].id);
    }
    free(rows);
    return 1;
}

static int ops_leaderboard(Registry *registry, Journal *journal,
                           char tokens[][MAX_TOKEN], int count, char *out, size_t out_size) {
    (void)journal;
    if (count != 2) {
        return ops_fail(out, out_size, ERR_SYNTAX);
    }
    int64_t limit = 0;
    if (!lex_decode_int(tokens[1], 1, 100, &limit)) {
        return ops_fail(out, out_size, ERR_ARG);
    }
    ImageRecord *rows = NULL;
    size_t row_count = 0;
    if (!srch_leaderboard(registry->items, registry->count, limit, &rows, &row_count)) {
        return ops_fail(out, out_size, ERR_ARG);
    }
    snprintf(out, out_size, "OK LEADERBOARD %zu", row_count);
    for (size_t i = 0; i < row_count; i++) {
        char part[64];
        snprintf(part, sizeof(part), " %s:%" PRId64, rows[i].id, dom_area(&rows[i]));
        ops_append(out, out_size, part);
    }
    free(rows);
    return 1;
}

static int ops_report(Registry *registry, Journal *journal,
                      char tokens[][MAX_TOKEN], int count, char *out, size_t out_size) {
    (void)journal;
    (void)tokens;
    if (count != 1) {
        return ops_fail(out, out_size, ERR_SYNTAX);
    }
    return met_render(registry->items, registry->count,
                      reg_resized_count(registry), out, out_size);
}

int ops_execute(Registry *registry, Journal *journal,
                char tokens[][MAX_TOKEN], int token_count,
                char *out, size_t out_size) {
    if (token_count == 0) {
        out[0] = '\0';
        return 1;
    }
    const char *command = tokens[0];
    if (strcmp(command, "REGISTER") == 0) {
        return ops_register(registry, journal, tokens, token_count, out, out_size);
    }
    if (strcmp(command, "RESIZE") == 0) {
        return ops_resize(registry, journal, tokens, token_count, out, out_size);
    }
    if (strcmp(command, "REMOVE") == 0) {
        return ops_remove(registry, journal, tokens, token_count, out, out_size);
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        return ops_rollback(registry, journal, tokens, token_count, out, out_size);
    }
    if (strcmp(command, "FILTER") == 0) {
        return ops_filter(registry, journal, tokens, token_count, out, out_size);
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        return ops_leaderboard(registry, journal, tokens, token_count, out, out_size);
    }
    if (strcmp(command, "REPORT") == 0) {
        return ops_report(registry, journal, tokens, token_count, out, out_size);
    }
    return ops_fail(out, out_size, "ERR UNKNOWN_CMD");
}
