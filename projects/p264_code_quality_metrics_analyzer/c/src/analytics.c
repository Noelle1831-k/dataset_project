#include "app.h"

static int clamp_value(int value, int ceiling) {
    return value < ceiling ? value : ceiling;
}

int complexity_points(int cx) {
    return 10000 - clamp_value(cx * 100, SCORE_SPAN);
}

int duplication_points(int dup) {
    return 10000 - clamp_value(dup, SCORE_SPAN);
}

int coverage_points(int cov) {
    return clamp_value(cov, SCORE_SPAN);
}

int style_points(int style) {
    return 10000 - clamp_value(style * 250, SCORE_SPAN);
}

int calc_score(const Item *item) {
    int total = complexity_points(item->cx) + duplication_points(item->dup);
    total += coverage_points(item->cov) + style_points(item->style);
    return total / 4;
}

const char *grade_of(int score) {
    if (score >= 8500) {
        return "A";
    }
    if (score >= 7000) {
        return "B";
    }
    if (score >= 5500) {
        return "C";
    }
    if (score >= 4000) {
        return "D";
    }
    return "F";
}

void flags_text(const Item *item, char *out, size_t cap) {
    const char *flags[4];
    int used = 0;
    if (item->cx > 20) {
        flags[used] = "COMPLEXITY_HIGH";
        used += 1;
    }
    if (item->dup > 3000) {
        flags[used] = "DUP_HIGH";
        used += 1;
    }
    if (item->cov < 6000) {
        flags[used] = "COVERAGE_LOW";
        used += 1;
    }
    if (item->style > 12) {
        flags[used] = "STYLE_DEBT";
        used += 1;
    }
    if (used == 0) {
        snprintf(out, cap, "NONE");
        return;
    }
    int first = 0;
    int second = 1;
    while (first < used) {
        second = first + 1;
        while (second < used) {
            if (strcmp(flags[second], flags[first]) < 0) {
                const char *swap = flags[first];
                flags[first] = flags[second];
                flags[second] = swap;
            }
            second += 1;
        }
        first += 1;
    }
    size_t length = 0;
    int index = 0;
    while (index < used && length < cap) {
        if (index > 0) {
            out[length] = ',';
            length += 1;
        }
        size_t piece = strlen(flags[index]);
        size_t cursor = 0;
        while (cursor < piece && length + 1 < cap) {
            out[length] = flags[index][cursor];
            length += 1;
            cursor += 1;
        }
        index += 1;
    }
    out[length] = '\0';
}

int metric_value(const Item *item, const char *field) {
    if (strcmp(field, "score") == 0) {
        return calc_score(item);
    }
    if (strcmp(field, "loc") == 0) {
        return item->loc;
    }
    if (strcmp(field, "cx") == 0) {
        return item->cx;
    }
    if (strcmp(field, "dup") == 0) {
        return item->dup;
    }
    if (strcmp(field, "cov") == 0) {
        return item->cov;
    }
    return item->style;
}

static int compare_ints(const void *left_ptr, const void *right_ptr) {
    int left = *(const int *)left_ptr;
    int right = *(const int *)right_ptr;
    return left - right;
}

Summary summarize(const Item *items[], int count, const char *field) {
    Summary summary;
    summary.count = count;
    summary.total = 0;
    summary.mean = 0;
    summary.median = 0;
    summary.low = 0;
    summary.high = 0;
    if (count <= 0) {
        return summary;
    }
    int values[MAX_MODULES];
    int index = 0;
    while (index < count) {
        values[index] = metric_value(items[index], field);
        index += 1;
    }
    qsort(values, (size_t)count, sizeof(int), compare_ints);
    index = 0;
    while (index < count) {
        summary.total += values[index];
        index += 1;
    }
    summary.mean = summary.total / count;
    int middle = count / 2;
    if (count % 2 == 0) {
        summary.median = (values[middle - 1] + values[middle]) / 2;
    } else {
        summary.median = values[middle];
    }
    summary.low = values[0];
    summary.high = values[count - 1];
    return summary;
}

void format_stats(const char *field, const Item *items[], int count, char *out, size_t cap) {
    Summary summary = summarize(items, count, field);
    snprintf(out, cap, "STATS %s count=%d sum=%d mean=%d median=%d min=%d max=%d",
             field, summary.count, summary.total, summary.mean,
             summary.median, summary.low, summary.high);
}

void format_report(const Item *items[], int count, char *out, size_t cap) {
    if (count <= 0) {
        snprintf(out, cap, "REPORT count=0 mean_score=0 gradeA=0 gradeB=0 gradeC=0 gradeD=0 gradeF=0 worst=NONE best=NONE");
        return;
    }
    int tally[5] = {0, 0, 0, 0, 0};
    long long total = 0;
    int index = 0;
    while (index < count) {
        int score = calc_score(items[index]);
        total += score;
        const char *grade = grade_of(score);
        if (strcmp(grade, "A") == 0) {
            tally[0] += 1;
        } else if (strcmp(grade, "B") == 0) {
            tally[1] += 1;
        } else if (strcmp(grade, "C") == 0) {
            tally[2] += 1;
        } else if (strcmp(grade, "D") == 0) {
            tally[3] += 1;
        } else {
            tally[4] += 1;
        }
        index += 1;
    }
    const Item *ordered[MAX_MODULES];
    index = 0;
    while (index < count && index < MAX_MODULES) {
        ordered[index] = items[index];
        index += 1;
    }
    int shown = rank_items(ordered, count, MAX_MODULES);
    snprintf(out, cap,
             "REPORT count=%d mean_score=%d gradeA=%d gradeB=%d gradeC=%d gradeD=%d gradeF=%d worst=%s best=%s",
             count, (int)(total / count), tally[0], tally[1], tally[2], tally[3], tally[4],
             ordered[shown - 1]->ident, ordered[0]->ident);
}

void print_stats(const Store *store, const Tokens *args) {
    if (args->count != 1) {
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
    const Item *all[MAX_MODULES];
    int count = store_all(store, all, MAX_MODULES);
    char line[256];
    format_stats(field, all, count, line, sizeof(line));
    printf("%s\n", line);
}

void print_report(const Store *store, const Tokens *args) {
    if (args->count != 0) {
        printf("ERR SYNTAX\n");
        return;
    }
    const Item *all[MAX_MODULES];
    int count = store_all(store, all, MAX_MODULES);
    char line[512];
    format_report(all, count, line, sizeof(line));
    printf("%s\n", line);
}
