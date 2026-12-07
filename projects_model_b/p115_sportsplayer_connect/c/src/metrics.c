#include "common.h"

void out_init(Output *output) {
    output->count = 0;
}

void out_add(Output *output, const char *line) {
    if (output->count >= MAX_OUTPUT_LINES) {
        return;
    }
    snprintf(output->lines[output->count], LINE_CHARS, "%s", line);
    output->count += 1;
}

static int cmp_int64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return a < b ? -1 : (a > b);
}

static int cmp_sport_count(const void *left, const void *right) {
    const SportCount *a = left;
    const SportCount *b = right;
    return strcmp(a->sport, b->sport);
}

static int64_t median_value(const int64_t *values, size_t count) {
    size_t middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

static int64_t percentile(const int64_t *values, size_t count) {
    if (count == 0) return 0;
    size_t index = (count * 90) / 100;
    if (index >= count) index = count - 1;
    return values[index];
}

void met_render(const Registry *registry, Output *output) {
    size_t count = 0;
    Athlete *athletes = reg_all(registry, &count);
    char line[LINE_CHARS];
    snprintf(line, sizeof(line), "STATS athletes=%zu sports=%d matches=%" PRId64,
             count, reg_sports_count(registry), reg_total_matches(registry));
    out_add(output, line);
    if (count == 0) {
        free(athletes);
        out_add(output, "METRIC avg_skill_bp=0 median_skill=0 p90_skill=0 outliers=0");
        out_add(output, "LEADER id=0 matches=0 skill=0");
        return;
    }
    int64_t *skills = malloc(count * sizeof(int64_t));
    int64_t total = 0;
    const Athlete *leader = &athletes[0];
    SportCount sports[16];
    int sport_count = 0;
    if (skills == NULL) {
        free(athletes);
        return;
    }
    for (size_t i = 0; i < count; i += 1) {
        skills[i] = athletes[i].skill;
        total += athletes[i].skill;
        if (athletes[i].matches > leader->matches ||
            (athletes[i].matches == leader->matches && athletes[i].skill > leader->skill) ||
            (athletes[i].matches == leader->matches && athletes[i].skill == leader->skill &&
             athletes[i].id < leader->id)) {
            leader = &athletes[i];
        }
        int found = -1;
        for (int j = 0; j < sport_count; j += 1) {
            if (strcmp(sports[j].sport, athletes[i].sport) == 0) found = j;
        }
        if (found < 0) {
            found = sport_count++;
            snprintf(sports[found].sport, sizeof(sports[found].sport), "%s", athletes[i].sport);
            sports[found].count = 0;
        }
        sports[found].count += 1;
    }
    qsort(skills, count, sizeof(int64_t), cmp_int64);
    int64_t average = (total * 100) / (int64_t)count;
    int64_t median = median_value(skills, count);
    int64_t p90 = percentile(skills, count);
    int64_t outliers = 0;
    for (size_t i = 0; i < count; i += 1) {
        if (llabs(skills[i] - median) >= 3) outliers += 1;
    }
    snprintf(line, sizeof(line),
             "METRIC avg_skill_bp=%" PRId64 " median_skill=%" PRId64
             " p90_skill=%" PRId64 " outliers=%" PRId64,
             average, median, p90, outliers);
    out_add(output, line);
    snprintf(line, sizeof(line), "LEADER id=%" PRId64 " matches=%" PRId64 " skill=%" PRId64,
             leader->id, leader->matches, leader->skill);
    out_add(output, line);
    qsort(sports, (size_t)sport_count, sizeof(SportCount), cmp_sport_count);
    for (int i = 0; i < sport_count; i += 1) {
        snprintf(line, sizeof(line), "SPORT %s %d", sports[i].sport, sports[i].count);
        out_add(output, line);
    }
    free(skills);
    free(athletes);
}
