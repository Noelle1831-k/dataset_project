#include "common.h"

typedef struct {
    char name[24];
    int64_t value;
} Row;

static int compare_rows(const void *left, const void *right) {
    const Row *a = (const Row *)left;
    const Row *b = (const Row *)right;
    if (a->value != b->value) {
        return a->value > b->value ? -1 : 1;
    }
    return strcmp(a->name, b->name);
}

static bool key_allowed(const char *key, const char *const allowed[], int count) {
    for (int index = 0; index < count; ++index) {
        if (strcmp(key, allowed[index]) == 0) {
            return true;
        }
    }
    return false;
}

static void copy_detail(char *detail, size_t cap, const char *text) {
    snprintf(detail, cap, "%s", text);
}

StatusCode srch_filter(const Registry *registry, const Command *command,
                       LineList *list, char *detail, size_t cap) {
    const char *required[] = {"metric", "min"};
    for (int index = 0; index < 2; ++index) {
        if (lex_arg(command, required[index]) == NULL) {
            copy_detail(detail, cap, required[index]);
            return ST_BAD_ARG;
        }
    }
    const char *allowed[] = {"metric", "min", "max", "league"};
    for (int index = 0; index < command->argc; ++index) {
        if (!key_allowed(command->args[index].key, allowed, 4)) {
            copy_detail(detail, cap, command->args[index].key);
            return ST_BAD_ARG;
        }
    }
    const char *metric = lex_arg(command, "metric");
    if (!dom_valid_metric(metric)) {
        copy_detail(detail, cap, "metric");
        return ST_BAD_ARG;
    }
    int64_t low = 0;
    if (lex_decode_int(lex_arg(command, "min"), &low) != ST_OK) {
        copy_detail(detail, cap, "min");
        return ST_BAD_ARG;
    }
    bool has_high = lex_arg(command, "max") != NULL;
    int64_t high = 0;
    if (has_high && lex_decode_int(lex_arg(command, "max"), &high) != ST_OK) {
        copy_detail(detail, cap, "max");
        return ST_BAD_ARG;
    }
    if (low < 0 || (has_high && high < 0)) {
        copy_detail(detail, cap, "bounds");
        return ST_RANGE;
    }
    bool has_league = lex_arg(command, "league") != NULL;
    const char *league = has_league ? lex_arg(command, "league") : NULL;
    if (has_league && lex_validate_league(league) != ST_OK) {
        copy_detail(detail, cap, "league");
        return ST_BAD_ARG;
    }
    const Team *teams[MAX_TEAMS];
    int team_count = reg_collect(registry, teams, MAX_TEAMS);
    Row rows[MAX_TEAMS];
    int row_count = 0;
    for (int index = 0; index < team_count; ++index) {
        if (has_league && strcmp(teams[index]->league, league) != 0) {
            continue;
        }
        int64_t value = 0;
        if (!dom_metric_value(teams[index], metric, &value)) {
            continue;
        }
        if (value >= low && (!has_high || value <= high)) {
            snprintf(rows[row_count].name, sizeof(rows[0].name), "%s", teams[index]->name);
            rows[row_count].value = value;
            row_count += 1;
        }
    }
    qsort(rows, (size_t)row_count, sizeof(rows[0]), compare_rows);
    out_init(list);
    char header[80];
    snprintf(header, sizeof(header), "FILTER metric=%s count=%d", metric, row_count);
    out_push(list, header);
    for (int index = 0; index < row_count; ++index) {
        char line[96];
        snprintf(line, sizeof(line), "FILTERED team=%s value=%" PRId64,
                 rows[index].name, rows[index].value);
        out_push(list, line);
    }
    return ST_OK;
}

StatusCode srch_leaderboard(const Registry *registry, const Command *command,
                            LineList *list, char *detail, size_t cap) {
    if (lex_arg(command, "metric") == NULL) {
        copy_detail(detail, cap, "metric");
        return ST_BAD_ARG;
    }
    if (lex_arg(command, "top") == NULL) {
        copy_detail(detail, cap, "top");
        return ST_BAD_ARG;
    }
    const char *allowed[] = {"metric", "top"};
    for (int index = 0; index < command->argc; ++index) {
        if (!key_allowed(command->args[index].key, allowed, 2)) {
            copy_detail(detail, cap, command->args[index].key);
            return ST_BAD_ARG;
        }
    }
    const char *metric = lex_arg(command, "metric");
    if (!dom_valid_metric(metric)) {
        copy_detail(detail, cap, "metric");
        return ST_BAD_ARG;
    }
    int64_t top = 0;
    if (lex_decode_int(lex_arg(command, "top"), &top) != ST_OK) {
        copy_detail(detail, cap, "top");
        return ST_BAD_ARG;
    }
    if (top < 1 || top > 20) {
        copy_detail(detail, cap, "top");
        return ST_RANGE;
    }
    const Team *teams[MAX_TEAMS];
    int team_count = reg_collect(registry, teams, MAX_TEAMS);
    Row rows[MAX_TEAMS];
    int row_count = 0;
    for (int index = 0; index < team_count; ++index) {
        int64_t value = 0;
        if (dom_metric_value(teams[index], metric, &value)) {
            snprintf(rows[row_count].name, sizeof(rows[0].name), "%s", teams[index]->name);
            rows[row_count].value = value;
            row_count += 1;
        }
    }
    qsort(rows, (size_t)row_count, sizeof(rows[0]), compare_rows);
    if ((int64_t)row_count > top) {
        row_count = (int)top;
    }
    out_init(list);
    char header[80];
    snprintf(header, sizeof(header), "LEADERBOARD metric=%s count=%d", metric, row_count);
    out_push(list, header);
    for (int index = 0; index < row_count; ++index) {
        char line[96];
        snprintf(line, sizeof(line), "RANK pos=%d team=%s value=%" PRId64,
                 index + 1, rows[index].name, rows[index].value);
        out_push(list, line);
    }
    return ST_OK;
}
