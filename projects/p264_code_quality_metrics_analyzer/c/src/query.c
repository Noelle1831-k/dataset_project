#include "app.h"

void format_mod(const Item *item, char *out, size_t cap) {
    int score = calc_score(item);
    char flags[96];
    flags_text(item, flags, sizeof(flags));
    snprintf(out, cap, "MOD %s %s loc=%d cx=%d dup=%d cov=%d style=%d score=%d grade=%s flags=%s",
             item->ident, item->name, item->loc, item->cx, item->dup,
             item->cov, item->style, score, grade_of(score), flags);
}

int filter_by_score(const Item *items[], int count, int min_score, const Item *kept[], int max) {
    int used = 0;
    int index = 0;
    while (index < count && used < max) {
        if (calc_score(items[index]) >= min_score) {
            kept[used] = items[index];
            used += 1;
        }
        index += 1;
    }
    return used;
}

int scan_range(const Item *items[], int count, const char *field, int low, int high,
               const Item *selected[], int max) {
    int used = 0;
    int index = 0;
    if (!numeric_field(field)) {
        return 0;
    }
    while (index < count && used < max) {
        int value = metric_value(items[index], field);
        if (value >= low && value <= high) {
            selected[used] = items[index];
            used += 1;
        }
        index += 1;
    }
    int outer = 0;
    while (outer < used) {
        int inner = outer + 1;
        while (inner < used) {
            if (strcmp(selected[inner]->ident, selected[outer]->ident) < 0) {
                const Item *swap = selected[outer];
                selected[outer] = selected[inner];
                selected[inner] = swap;
            }
            inner += 1;
        }
        outer += 1;
    }
    return used;
}

void print_list(const Store *store, const Tokens *args) {
    if (args->count < 1 || args->count > 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    int min_score = 0;
    if (!parse_bounded(args->tok[0], 0, SCORE_SPAN, &min_score)) {
        printf("ERR BAD_ARG\n");
        return;
    }
    int limit = MAX_MODULES;
    if (args->count == 2) {
        if (!parse_bounded(args->tok[1], 1, MAX_MODULES, &limit)) {
            printf("ERR BAD_ARG\n");
            return;
        }
    }
    const Item *all[MAX_MODULES];
    const Item *kept[MAX_MODULES];
    int total = store_all(store, all, MAX_MODULES);
    int matched = filter_by_score(all, total, min_score, kept, MAX_MODULES);
    matched = rank_items(kept, matched, limit);
    printf("LIST %d\n", matched);
    int index = 0;
    while (index < matched) {
        char line[256];
        format_mod(kept[index], line, sizeof(line));
        printf("%s\n", line);
        index += 1;
    }
}

void print_scan(const Store *store, const Tokens *args) {
    if (args->count != 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *field = args->tok[0];
    if (strcmp(field, "score") != 0) {
        field = normalize_field(field);
    }
    if (field == NULL || !numeric_field(field)) {
        printf("ERR BAD_ARG\n");
        return;
    }
    int low = 0;
    int high = 0;
    if (!parse_bounded(args->tok[1], 0, SCORE_SPAN, &low)) {
        printf("ERR BAD_ARG\n");
        return;
    }
    if (!parse_bounded(args->tok[2], 0, SCORE_SPAN, &high)) {
        printf("ERR BAD_ARG\n");
        return;
    }
    if (low > high) {
        printf("ERR BAD_ARG\n");
        return;
    }
    const Item *all[MAX_MODULES];
    const Item *selected[MAX_MODULES];
    int total = store_all(store, all, MAX_MODULES);
    int hits = scan_range(all, total, field, low, high, selected, MAX_MODULES);
    printf("SCAN %d\n", hits);
    int index = 0;
    while (index < hits) {
        char line[256];
        format_mod(selected[index], line, sizeof(line));
        printf("%s\n", line);
        index += 1;
    }
}
