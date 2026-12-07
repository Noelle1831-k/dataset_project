#include "common.h"

static int compare_score_id(const void *left, const void *right) {
    const DomItem *a = (const DomItem *)left;
    const DomItem *b = (const DomItem *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

static int compare_rank(const void *left, const void *right) {
    const DomItem *a = (const DomItem *)left;
    const DomItem *b = (const DomItem *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    if (a->year != b->year) {
        return a->year < b->year ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

void srch_filter(Registry *registry, char **args, int count) {
    int64_t threshold = 0;
    if (count != 3 || !lex_parse_i64(args[2], 0, 100, &threshold) ||
        (strcmp(args[0], "*") != 0 && !dom_medium_ok(args[0]))) {
        printf("ERR BAD_ARG\n");
        return;
    }
    DomItem *items = NULL;
    int total = reg_collect(registry, &items);
    int kept = 0;
    for (int index = 0; index < total; index += 1) {
        if (strcmp(args[0], "*") != 0 && strcmp(items[index].medium, args[0]) != 0) {
            continue;
        }
        if (strcmp(args[1], "*") != 0 && strcmp(items[index].culture, args[1]) != 0) {
            continue;
        }
        if (items[index].score < threshold) {
            continue;
        }
        items[kept] = items[index];
        kept += 1;
    }
    if (kept == 0) {
        printf("EMPTY\n");
        free(items);
        return;
    }
    qsort(items, (size_t)kept, sizeof(DomItem), compare_score_id);
    char line[512];
    for (int index = 0; index < kept; index += 1) {
        dom_format_item(&items[index], line, sizeof(line));
        printf("%s\n", line);
    }
    free(items);
}

void srch_leaderboard(Registry *registry, char **args, int count) {
    int64_t limit = 0;
    if (count != 1 || !lex_parse_i64(args[0], 1, 100, &limit)) {
        printf("ERR BAD_ARG\n");
        return;
    }
    DomItem *items = NULL;
    int total = reg_collect(registry, &items);
    if (total == 0) {
        printf("EMPTY\n");
        free(items);
        return;
    }
    qsort(items, (size_t)total, sizeof(DomItem), compare_rank);
    int take = (int)(limit < total ? limit : total);
    for (int index = 0; index < take; index += 1) {
        printf("RANK %d|%s|%" PRId64 "\n", index + 1, items[index].id, items[index].score);
    }
    free(items);
}
