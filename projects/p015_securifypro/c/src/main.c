#include "app.h"

#include <ctype.h>

static char *trim_line(char *line) {
    char *start = line;
    char *finish = NULL;
    while (*start != '\0' && isspace((unsigned char)*start)) {
        start += 1;
    }
    finish = start + strlen(start);
    while (finish > start && isspace((unsigned char)finish[-1])) {
        finish -= 1;
    }
    *finish = '\0';
    return start;
}

static void print_error(const char *code) {
    printf("ERR %s\n", code);
}

static void list_block(Store *store, char **args, int argc) {
    ListParse parsed = parse_list(args, argc);
    Record *records = NULL;
    Record *selected = NULL;
    SourceCounts counts;
    int total = 0;
    int count = 0;
    int index = 0;
    if (!parsed.ok) {
        print_error(parsed.error);
        return;
    }
    total = store_all(store, &records);
    source_counts_init(&counts);
    source_occurrences(records, total, &counts);
    count = query_filter(store, parsed.category, parsed.low, parsed.high, &selected);
    printf("COUNT %d\n", count);
    while (index < count) {
        int score = risk_score(&selected[index], &counts);
        printf("%d %d %s %s %d\n", selected[index].id, selected[index].severity,
               selected[index].category, selected[index].source, score);
        index += 1;
    }
    free(records);
    free(selected);
    source_counts_free(&counts);
}

static void top_block(Store *store, char **args, int argc) {
    NumberParse parsed = parse_limit(args, argc, 1000);
    Record *records = NULL;
    Ranked *ranked = NULL;
    SourceCounts counts;
    int total = 0;
    int count = 0;
    int index = 0;
    if (!parsed.ok) {
        print_error(parsed.error);
        return;
    }
    total = store_all(store, &records);
    source_counts_init(&counts);
    source_occurrences(records, total, &counts);
    count = ranked_records(records, total, &counts, parsed.value, &ranked);
    printf("COUNT %d\n", count);
    while (index < count) {
        printf("%d %d %d\n", ranked[index].record.id, ranked[index].score,
               ranked[index].record.severity);
        index += 1;
    }
    free(records);
    free(ranked);
    source_counts_free(&counts);
}

static void plan_block(Store *store, char **args, int argc) {
    NumberParse parsed = parse_capacity(args, argc);
    Record *records = NULL;
    SourceCounts counts;
    Plan plan;
    int total = 0;
    int index = 0;
    if (!parsed.ok) {
        print_error(parsed.error);
        return;
    }
    total = store_all(store, &records);
    source_counts_init(&counts);
    source_occurrences(records, total, &counts);
    plan = plan_response(records, total, &counts, parsed.value);
    printf("VALUE %d\nCOST %d\nCOUNT %d\n", plan.value, plan.cost, plan.chosen_count);
    printf("IDS");
    while (index < plan.chosen_count) {
        printf(" %d", plan.chosen[index]);
        index += 1;
    }
    printf("\n");
    free(records);
    free(plan.chosen);
    source_counts_free(&counts);
}

static void stats_block(Store *store, History *history) {
    Record *records = NULL;
    Stats stats;
    int total = store_all(store, &records);
    int index = 0;
    stats = build_stats(records, total, history_depth(history));
    printf("COUNT %d\nTOTAL %d\nMEAN %d\nMEDIAN %d\nMAX %d\nMIN %d\nUNDO %d\n",
           stats.count, stats.total, stats.mean, stats.median, stats.maximum,
           stats.minimum, stats.undo);
    while (index < CATEGORY_COUNT) {
        printf("CAT %s %d\n", CATEGORY_NAMES[index], stats.categories[index]);
        index += 1;
    }
    free(records);
}

static bool execute_line(char *line, Store *store, History *history) {
    char tokens[8][64];
    char *token_points[8];
    char command[16];
    char kind[8];
    int count = 0;
    int argc = 0;
    char **args = NULL;
    char *cursor = line;
    while (*cursor != '\0' && count < 8) {
        char *start = NULL;
        size_t length = 0;
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        length = (size_t)(cursor - start);
        if (length > 63) {
            length = 63;
        }
        memcpy(tokens[count], start, length);
        tokens[count][length] = '\0';
        token_points[count] = tokens[count];
        count += 1;
    }
    if (count == 0) {
        return true;
    }
    uppercase_copy(token_points[0], command, sizeof(command));
    argc = count - 1;
    args = &token_points[1];
    if (strcmp(command, "QUIT") == 0) {
        return false;
    }
    if (strcmp(command, "ADD") == 0 || strcmp(command, "UPDATE") == 0) {
        RecordParse parsed = parse_record(args, argc);
        const char *code = NULL;
        if (!parsed.ok) {
            print_error(parsed.error);
            return true;
        }
        if (strcmp(command, "ADD") == 0) {
            code = add_record(store, history, &parsed.record);
        } else {
            code = update_record(store, history, &parsed.record);
        }
        if (code != NULL) {
            print_error(code);
            return true;
        }
        printf("OK %s %d\n", command, parsed.record.id);
        return true;
    }
    if (strcmp(command, "DELETE") == 0) {
        IdParse parsed = parse_id(args, argc);
        const char *code = NULL;
        if (!parsed.ok) {
            print_error(parsed.error);
            return true;
        }
        code = delete_record(store, history, parsed.value);
        if (code != NULL) {
            print_error(code);
            return true;
        }
        printf("OK DELETE %d\n", parsed.value);
        return true;
    }
    if (strcmp(command, "UNDO") == 0) {
        const char *code = NULL;
        if (argc != 0) {
            print_error("ARGS");
            return true;
        }
        code = undo_last(store, history, kind, sizeof(kind));
        if (code != NULL) {
            print_error(code);
            return true;
        }
        printf("OK UNDO %s\n", kind);
        return true;
    }
    if (strcmp(command, "LIST") == 0) {
        list_block(store, args, argc);
        return true;
    }
    if (strcmp(command, "TOP") == 0) {
        top_block(store, args, argc);
        return true;
    }
    if (strcmp(command, "PLAN") == 0) {
        plan_block(store, args, argc);
        return true;
    }
    if (strcmp(command, "STATS") == 0) {
        if (argc != 0) {
            print_error("ARGS");
            return true;
        }
        stats_block(store, history);
        return true;
    }
    print_error("CMD");
    return true;
}

int main(void) {
    Store store;
    History history;
    char line[512];
    store_init(&store);
    history_init(&history);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *trimmed = trim_line(line);
        if (trimmed[0] == '\0') {
            continue;
        }
        if (!execute_line(trimmed, &store, &history)) {
            break;
        }
    }
    store_free(&store);
    history_free(&history);
    return 0;
}
