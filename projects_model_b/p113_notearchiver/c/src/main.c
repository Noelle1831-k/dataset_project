#include "common.h"

static void emit(const char *line) {
    printf("%s\n", line);
}

static void emit_status(StatusCode status) {
    emit(lex_status_text(status));
}

static void lowered(const char *text, char *out, size_t cap) {
    size_t i = 0;
    for (; text[i] != '\0' && i + 1 < cap; ++i) {
        out[i] = (char)tolower((unsigned char)text[i]);
    }
    out[i] = '\0';
}

static StatusCode check_named(const Request *request, const char *const keys[], int count) {
    for (int i = 0; i < request->count; ++i) {
        bool allowed = false;
        for (int j = 0; j < count; ++j) {
            if (strcmp(request->keys[i], keys[j]) == 0) {
                allowed = true;
                break;
            }
        }
        if (!allowed) {
            return ST_BAD_KEY;
        }
    }
    return ST_OK;
}

static StatusCode parse_filter(const Request *request, Query *query,
                               char *sort, size_t sort_cap, char *order, size_t order_cap) {
    static const char *const allowed[] = {"book", "status", "tag", "min",
                                          "max", "sort", "order", "limit"};
    StatusCode status = check_named(request, allowed, 8);
    if (status != ST_OK) {
        return status;
    }
    srch_query_default(query);
    if (lex_has(request, "book")) {
        const char *value = lex_find(request, "book");
        if (!lex_valid_ident(value)) {
            return ST_BAD_ARG;
        }
        snprintf(query->book, sizeof(query->book), "%s", value);
        query->has_book = true;
    }
    if (lex_has(request, "status")) {
        if (!dom_status_of(lex_find(request, "status"), query->status)) {
            return ST_BAD_ARG;
        }
        query->has_status = true;
    }
    if (lex_has(request, "tag")
        && !lex_decode_tags(lex_find(request, "tag"), query->tags, &query->tag_count)) {
        return ST_BAD_ARG;
    }
    if (lex_has(request, "min")
        && !lex_decode_int(lex_find(request, "min"), 0, NA_MAX_WORDS, &query->min_words)) {
        return ST_BAD_ARG;
    }
    if (lex_has(request, "max")
        && !lex_decode_int(lex_find(request, "max"), 0, NA_MAX_WORDS, &query->max_words)) {
        return ST_BAD_ARG;
    }
    snprintf(sort, sort_cap, "id");
    snprintf(order, order_cap, "asc");
    if (lex_has(request, "sort")) {
        lowered(lex_find(request, "sort"), sort, sort_cap);
        if (strcmp(sort, "id") != 0 && strcmp(sort, "words") != 0
            && strcmp(sort, "title") != 0 && strcmp(sort, "rev") != 0) {
            return ST_BAD_ARG;
        }
    }
    if (lex_has(request, "order")) {
        lowered(lex_find(request, "order"), order, order_cap);
        if (strcmp(order, "asc") != 0 && strcmp(order, "desc") != 0) {
            return ST_BAD_ARG;
        }
    }
    if (lex_has(request, "limit")) {
        int64_t limit = 0;
        if (!lex_decode_int(lex_find(request, "limit"), 1, NA_MAX_LIMIT, &limit)) {
            return ST_BAD_ARG;
        }
        query->limit = (int)limit;
    }
    return ST_OK;
}

static StatusCode run_filter(Registry *reg, const Request *request) {
    Query query;
    char sort[16];
    char order[16];
    StatusCode status = parse_filter(request, &query, sort, sizeof(sort), order, sizeof(order));
    if (status != ST_OK) {
        return status;
    }
    Note *matched = (Note *)malloc(sizeof(Note) * (size_t)NA_MAX_NOTES);
    Note *ordered = (Note *)malloc(sizeof(Note) * (size_t)NA_MAX_NOTES);
    if (matched == NULL || ordered == NULL) {
        free(matched);
        free(ordered);
        return ST_BAD_ARG;
    }
    const int count = srch_scan(reg, &query, matched, NA_MAX_NOTES);
    for (int i = 0; i < count; ++i) {
        ordered[i] = matched[i];
    }
    srch_order(ordered, count, sort, strcmp(order, "desc") == 0);
    const int shown = count < query.limit ? count : query.limit;
    int64_t mean = 0;
    int64_t median = 0;
    int64_t p90 = 0;
    met_summarize(matched, count, &mean, &median, &p90);
    const char *keys[] = {"count", "shown", "mean", "median", "p90"};
    const int64_t values[] = {(int64_t)count, (int64_t)shown, mean, median, p90};
    char line[NA_MAX_VALUE];
    met_header(line, sizeof(line), "FILTER", keys, values, 5);
    emit(line);
    for (int i = 0; i < shown; ++i) {
        char text[NA_MAX_VALUE];
        dom_note_line(&ordered[i], text, sizeof(text));
        emit(text);
    }
    free(matched);
    free(ordered);
    return ST_OK;
}

static StatusCode run_leaderboard(Registry *reg, const Request *request) {
    static const char *const allowed[] = {"k", "book", "status"};
    StatusCode status = check_named(request, allowed, 3);
    if (status != ST_OK) {
        return status;
    }
    if (!lex_has(request, "k")) {
        return ST_BAD_ARG;
    }
    int64_t wanted = 0;
    if (!lex_decode_int(lex_find(request, "k"), 1, NA_MAX_LIMIT, &wanted)) {
        return ST_BAD_ARG;
    }
    Query query;
    srch_query_default(&query);
    if (lex_has(request, "book")) {
        const char *value = lex_find(request, "book");
        if (!lex_valid_ident(value)) {
            return ST_BAD_ARG;
        }
        snprintf(query.book, sizeof(query.book), "%s", value);
        query.has_book = true;
    }
    if (lex_has(request, "status")) {
        if (!dom_status_of(lex_find(request, "status"), query.status)) {
            return ST_BAD_ARG;
        }
        query.has_status = true;
    }
    Note *matched = (Note *)malloc(sizeof(Note) * (size_t)NA_MAX_NOTES);
    Note *picks = (Note *)malloc(sizeof(Note) * (size_t)NA_MAX_NOTES);
    if (matched == NULL || picks == NULL) {
        free(matched);
        free(picks);
        return ST_BAD_ARG;
    }
    const int count = srch_scan(reg, &query, matched, NA_MAX_NOTES);
    int64_t mean = 0;
    int64_t median = 0;
    int64_t p90 = 0;
    met_summarize(matched, count, &mean, &median, &p90);
    const int taken = srch_rank(matched, count, (int)wanted, picks);
    const char *keys[] = {"count", "scanned", "mean", "median", "p90"};
    const int64_t values[] = {(int64_t)taken, (int64_t)count, mean, median, p90};
    char line[NA_MAX_VALUE];
    met_header(line, sizeof(line), "LEADERBOARD", keys, values, 5);
    emit(line);
    for (int i = 0; i < taken; ++i) {
        char tags[NA_MAX_VALUE];
        dom_tag_text(&picks[i], tags, sizeof(tags));
        snprintf(line, sizeof(line), "RANK %d id=%s words=%" PRId64 " tags=%s",
                 i + 1, picks[i].nid, picks[i].words, tags);
        emit(line);
    }
    free(matched);
    free(picks);
    return ST_OK;
}

static void dispatch(Registry *reg, Journal *journal, const Request *request) {
    char out[2 * NA_MAX_VALUE];
    StatusCode status;
    if (strcmp(request->verb, "REGISTER") == 0) {
        status = ops_register(reg, journal, request, out, sizeof(out));
    } else if (strcmp(request->verb, "UPDATE") == 0) {
        status = ops_update(reg, journal, request, out, sizeof(out));
    } else if (strcmp(request->verb, "ARCHIVE") == 0) {
        status = ops_archive(reg, journal, request, out, sizeof(out));
    } else if (strcmp(request->verb, "RESTORE") == 0) {
        status = ops_restore(reg, journal, request, out, sizeof(out));
    } else if (strcmp(request->verb, "ROLLBACK") == 0) {
        status = ops_rollback(reg, journal, request, out, sizeof(out));
    } else if (strcmp(request->verb, "FILTER") == 0) {
        status = run_filter(reg, request);
        if (status != ST_OK) {
            emit_status(status);
        }
        return;
    } else if (strcmp(request->verb, "LEADERBOARD") == 0) {
        status = run_leaderboard(reg, request);
        if (status != ST_OK) {
            emit_status(status);
        }
        return;
    } else {
        emit("ERR CMD");
        return;
    }
    if (status == ST_OK) {
        emit(out);
    } else {
        emit_status(status);
    }
}

static bool blank_line(const char *line) {
    for (const char *cursor = line; *cursor != '\0'; ++cursor) {
        if (!isspace((unsigned char)*cursor)) {
            return false;
        }
    }
    return true;
}

int run_cli(FILE *in) {
    Registry *reg = reg_create();
    Journal *journal = jrn_create();
    char line[NA_LINE_MAX];
    while (fgets(line, sizeof(line), in) != NULL) {
        if (blank_line(line)) {
            continue;
        }
        Request request;
        const StatusCode status = lex_parse_line(line, &request);
        if (status != ST_OK) {
            emit_status(status);
            continue;
        }
        if (strcmp(request.verb, "EXIT") == 0 || strcmp(request.verb, "QUIT") == 0) {
            break;
        }
        dispatch(reg, journal, &request);
    }
    reg_destroy(reg);
    jrn_destroy(journal);
    return 0;
}

int main(void) {
    return run_cli(stdin);
}
