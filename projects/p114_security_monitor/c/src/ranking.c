#include "app.h"

static int find_source_row(RankRow *rows, int count, const char *source) {
    int index = 0;
    for (index = 0; index < count; index += 1) {
        if (strcmp(rows[index].src, source) == 0) {
            return index;
        }
    }
    return -1;
}

static void copy_source(char *destination, const char *source) {
    size_t length = strlen(source);
    if (length >= ID_LEN) {
        length = ID_LEN - 1;
    }
    memcpy(destination, source, length);
    destination[length] = '\0';
}

int aggregate_sources(const Engine *engine, RankRow *rows) {
    int row_count = 0;
    int index = 0;
    int found = 0;
    for (index = 0; index < engine->event_count; index += 1) {
        const Event *event = &engine->events[index];
        found = find_source_row(rows, row_count, event->src);
        if (found < 0) {
            memset(&rows[row_count], 0, sizeof(RankRow));
            copy_source(rows[row_count].src, event->src);
            found = row_count;
            row_count += 1;
        }
        rows[found].bytes += event->bytes;
        if (event->deny) {
            rows[found].denied += 1;
        }
    }
    for (index = 0; index < engine->alert_count; index += 1) {
        int event_index = find_event(engine, engine->alerts[index].event_id);
        const char *source = NULL;
        if (event_index < 0) {
            continue;
        }
        source = engine->events[event_index].src;
        found = find_source_row(rows, row_count, source);
        if (found < 0) {
            continue;
        }
        rows[found].alerts += 1;
        rows[found].severity += engine->alerts[index].severity;
        if (!engine->alerts[index].acked) {
            rows[found].pending += 1;
        }
    }
    for (index = 0; index < row_count; index += 1) {
        rows[index].score = rows[index].bytes / 1000;
        rows[index].score += rows[index].denied * 20;
        rows[index].score += rows[index].pending * 10;
        rows[index].score += rows[index].severity * 25;
    }
    return row_count;
}

static int compare_rank_rows(const void *left_pointer,
                             const void *right_pointer) {
    const RankRow *left = (const RankRow *)left_pointer;
    const RankRow *right = (const RankRow *)right_pointer;
    if (left->score != right->score) {
        return left->score > right->score ? -1 : 1;
    }
    if (left->pending != right->pending) {
        return left->pending > right->pending ? -1 : 1;
    }
    return strcmp(left->src, right->src);
}

void rank_rows(RankRow *rows, int count) {
    qsort(rows, (size_t)count, sizeof(RankRow), compare_rank_rows);
}

void cmd_rank(Engine *engine, const Tokens *tokens) {
    RankRow rows[MAX_EVENTS];
    long long limit = 0;
    int count = 0;
    int index = 0;
    if (tokens->count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!parse_long_long(tokens->text[1], 1, 1000000, &limit)) {
        printf("ERR ARG\n");
        return;
    }
    count = aggregate_sources(engine, rows);
    rank_rows(rows, count);
    if (limit < (long long)count) {
        count = (int)limit;
    }
    printf("OK RANK %d\n", count);
    for (index = 0; index < count; index += 1) {
        printf("R %d %s %lld %lld %lld %lld\n", index + 1, rows[index].src,
               rows[index].score, rows[index].alerts, rows[index].pending,
               rows[index].bytes);
    }
}
