#include "common.h"

void out_add(Output *out, const char *format, ...) {
    if (out->count >= MAX_OUT_LINES) {
        return;
    }
    va_list args;
    va_start(args, format);
    vsnprintf(out->lines[out->count], OUT_LINE_LEN, format, args);
    va_end(args);
    out->count += 1;
}

static void sort_scores(int64_t *values, int count) {
    for (int index = 1; index < count; ++index) {
        int64_t key = values[index];
        int cursor = index - 1;
        while (cursor >= 0 && values[cursor] > key) {
            values[cursor + 1] = values[cursor];
            cursor -= 1;
        }
        values[cursor + 1] = key;
    }
}

static int64_t percentile(const int64_t *values, int count, int percent) {
    if (count == 0) {
        return 0;
    }
    int64_t rank = (percent * (int64_t)count + 99) / 100;
    int index = (int)(rank - 1);
    if (index < 0) {
        index = 0;
    }
    return values[index];
}

typedef struct {
    char tag[MAX_TAG_LEN + 1];
    int count;
} TagCount;

StatusCode met_report(const Registry *registry, const ParsedLine *line, Output *out) {
    const char *optional[] = {"top"};
    StatusCode status = lex_require(line, NULL, 0, optional, 1);
    if (status != ST_OK) {
        return status;
    }
    int64_t top_n = 3;
    status = lex_parse_int(line, "top", 3, 0, 20, &top_n);
    if (status != ST_OK) {
        return status;
    }
    int64_t scores[MAX_RECORDS];
    int count = registry->count;
    int64_t chars = 0;
    int64_t total = 0;
    for (int index = 0; index < count; ++index) {
        scores[index] = registry->items[index].score;
        chars += (int64_t)strlen(registry->items[index].body);
        total += registry->items[index].score;
    }
    sort_scores(scores, count);
    int64_t mean = count > 0 ? total / count : 0;
    int64_t p25 = percentile(scores, count, 25);
    int64_t p50 = percentile(scores, count, 50);
    int64_t p75 = percentile(scores, count, 75);
    int64_t p90 = percentile(scores, count, 90);
    static TagCount tags[MAX_RECORDS * MAX_TAGS];
    int tag_count = 0;
    for (int index = 0; index < count; ++index) {
        const Snippet *item = &registry->items[index];
        for (int tag_index = 0; tag_index < item->tag_count; ++tag_index) {
            int found = -1;
            for (int cursor = 0; cursor < tag_count; ++cursor) {
                if (strcmp(tags[cursor].tag, item->tags[tag_index]) == 0) {
                    found = cursor;
                }
            }
            if (found < 0) {
                strcpy(tags[tag_count].tag, item->tags[tag_index]);
                tags[tag_count].count = 1;
                tag_count += 1;
            } else {
                tags[found].count += 1;
            }
        }
    }
    const char *winner = "-";
    int winner_count = 0;
    for (int index = 0; index < tag_count; ++index) {
        if (tags[index].count > winner_count ||
            (tags[index].count == winner_count &&
             winner[0] != '-' && strcmp(tags[index].tag, winner) < 0)) {
            winner = tags[index].tag;
            winner_count = tags[index].count;
        }
    }
    int64_t outliers = 0;
    for (int index = 0; index < count; ++index) {
        if (scores[index] > mean * 2) {
            outliers += 1;
        }
    }
    static Snippet ranked[MAX_RECORDS];
    for (int index = 0; index < count; ++index) {
        ranked[index] = registry->items[index];
    }
    for (int index = 1; index < count; ++index) {
        Snippet key = ranked[index];
        int cursor = index - 1;
        while (cursor >= 0 &&
               (ranked[cursor].score < key.score ||
                (ranked[cursor].score == key.score &&
                 strcmp(ranked[cursor].id, key.id) > 0))) {
            ranked[cursor + 1] = ranked[cursor];
            cursor -= 1;
        }
        ranked[cursor + 1] = key;
    }
    int chosen = count;
    if (top_n < chosen) {
        chosen = (int)top_n;
    }
    char leader[512];
    leader[0] = '\0';
    for (int index = 0; index < chosen; ++index) {
        if (index > 0) {
            strcat(leader, ",");
        }
        char part[64];
        snprintf(part, sizeof(part), "%s:%" PRId64, ranked[index].id,
                 ranked[index].score);
        strcat(leader, part);
    }
    if (leader[0] == '\0') {
        strcpy(leader, "-");
    }
    out_add(out, "STATS count=%d chars=%" PRId64 " mean=%" PRId64
            " median=%" PRId64, count, chars, mean, p50);
    out_add(out, "PERCENTILES p25=%" PRId64 " p50=%" PRId64 " p75=%" PRId64
            " p90=%" PRId64, p25, p50, p75, p90);
    out_add(out, "TAGSTAT unique=%d top=%s:%d", tag_count, winner, winner_count);
    out_add(out, "OUTLIERS %" PRId64, outliers);
    out_add(out, "TOP %s", leader);
    return ST_OK;
}
