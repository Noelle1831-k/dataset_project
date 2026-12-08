#include "common.h"

static const char *FILTER_KEYS[] = {
    "status", "min_speed", "max_speed", "min_occ", "max_occ", "limit"
};
static const char *BOARD_KEYS[] = {"top"};

static int srch_compare(const void *left, const void *right) {
    const Segment *a = (const Segment *)left;
    const Segment *b = (const Segment *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

size_t srch_order(Segment *segments, size_t count) {
    qsort(segments, count, sizeof(Segment), srch_compare);
    return count;
}

static const char *srch_param(const ParsedLine *line, const char *key) {
    for (size_t index = 0; index < line->nparams; ++index) {
        if (strcmp(line->params[index].key, key) == 0) {
            return line->params[index].value;
        }
    }
    return NULL;
}

StatusCode srch_filter(const Registry *reg, const ParsedLine *line,
                       LineBuf *out) {
    char status[16];
    const char *raw_status = srch_param(line, "status");
    int64_t min_speed;
    int64_t max_speed;
    int64_t min_occ;
    int64_t max_occ;
    int64_t limit;
    StatusCode code = lex_ensure(line, FILTER_KEYS, 6);
    if (code != ST_OK) return code;
    if (raw_status != NULL) {
        lex_upper(raw_status, status, sizeof(status));
        if (!dom_status_valid(status)) return ST_BAD_ARG;
    }
    code = lex_int(line, "min_speed", -1, false, 0, 200, &min_speed);
    if (code != ST_OK) return code;
    code = lex_int(line, "max_speed", -1, false, 0, 200, &max_speed);
    if (code != ST_OK) return code;
    code = lex_int(line, "min_occ", -1, false, 0, 10000, &min_occ);
    if (code != ST_OK) return code;
    code = lex_int(line, "max_occ", -1, false, 0, 10000, &max_occ);
    if (code != ST_OK) return code;
    if (min_speed >= 0 && max_speed >= 0 && min_speed > max_speed) {
        return ST_BAD_ARG;
    }
    if (min_occ >= 0 && max_occ >= 0 && min_occ > max_occ) {
        return ST_BAD_ARG;
    }
    code = lex_int(line, "limit", 20, false, 1, 20, &limit);
    if (code != ST_OK) return code;
    Segment matches[SEG_CAP];
    size_t total = 0;
    for (size_t index = 0; index < reg->count; ++index) {
        const Segment *segment = &reg->items[index];
        if (raw_status != NULL && strcmp(segment->status, status) != 0) continue;
        if (min_speed >= 0 && segment->speed < min_speed) continue;
        if (max_speed >= 0 && segment->speed > max_speed) continue;
        if (min_occ >= 0 && segment->occ < min_occ) continue;
        if (max_occ >= 0 && segment->occ > max_occ) continue;
        matches[total++] = *segment;
    }
    srch_order(matches, total);
    met_filter_header(out, total);
    size_t emitted = total < (size_t)limit ? total : (size_t)limit;
    for (size_t index = 0; index < emitted; ++index) {
        met_filter_row(out, &matches[index]);
    }
    return ST_OK;
}

StatusCode srch_leaderboard(const Registry *reg, const ParsedLine *line,
                            LineBuf *out) {
    int64_t top;
    StatusCode code = lex_ensure(line, BOARD_KEYS, 1);
    if (code != ST_OK) return code;
    code = lex_int(line, "top", 5, false, 1, 20, &top);
    if (code != ST_OK) return code;
    Segment all[SEG_CAP];
    size_t total = reg_all(reg, all, SEG_CAP);
    srch_order(all, total);
    met_board_header(out, total);
    size_t emitted = total < (size_t)top ? total : (size_t)top;
    for (size_t index = 0; index < emitted; ++index) {
        met_rank_row(out, index + 1, &all[index]);
    }
    return ST_OK;
}
