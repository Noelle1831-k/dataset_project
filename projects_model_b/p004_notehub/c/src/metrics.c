#include "common.h"

enum GroupMode { GROUP_LANG = 0, GROUP_TOPIC, GROUP_STATUS };

static int met_group_mode = GROUP_LANG;

static const char *met_key(const Note *note) {
    if (met_group_mode == GROUP_TOPIC) return note->topic;
    if (met_group_mode == GROUP_STATUS) return note->status;
    return note->lang;
}

static int met_compare_group(const void *left, const void *right) {
    const Note *first = (const Note *)left;
    const Note *second = (const Note *)right;
    int comparison = strcmp(met_key(first), met_key(second));
    if (comparison != 0) return comparison;
    if (first->id < second->id) return -1;
    if (first->id > second->id) return 1;
    return 0;
}

static int met_compare_score(const void *left, const void *right) {
    int first = *(const int *)left;
    int second = *(const int *)right;
    if (first < second) return -1;
    if (first > second) return 1;
    return 0;
}

static void met_stats(int *scores, int count, int *mean, int *median,
                      int *minimum, int *maximum, int *p90, int *outliers) {
    int index;
    int total = 0;
    int rank;
    qsort(scores, (size_t)count, sizeof(int), met_compare_score);
    for (index = 0; index < count; index++) total += scores[index];
    *mean = total / count;
    *median = scores[(count - 1) / 2];
    rank = (9 * count + 9) / 10;
    *p90 = scores[rank - 1];
    *minimum = scores[0];
    *maximum = scores[count - 1];
    *outliers = 0;
    for (index = 0; index < count; index++) {
        if (scores[index] < 25 || scores[index] > 75) (*outliers)++;
    }
}

StatusCode met_report(const Registry *registry, const LexRequest *request) {
    static const char *allowed[] = {"group"};
    const LexField *field;
    Note *ordered;
    int scores[NOTE_CAPACITY];
    int index = 0;
    int count = registry->count;
    int start;
    int finish;
    int active;
    int archived;
    int mean;
    int median;
    int minimum;
    int maximum;
    int p90;
    int outliers;
    if (!lex_check_keys(request, allowed, 1)) return ST_BAD_ARG;
    field = lex_find(request, "group");
    if (field == NULL) met_group_mode = GROUP_LANG;
    else if (strcmp(field->value, "lang") == 0) met_group_mode = GROUP_LANG;
    else if (strcmp(field->value, "topic") == 0) met_group_mode = GROUP_TOPIC;
    else if (strcmp(field->value, "status") == 0) met_group_mode = GROUP_STATUS;
    else return ST_BAD_ARG;
    if (count == 0) {
        printf("RESULT groups=0\n");
        return ST_OK;
    }
    ordered = (Note *)malloc((size_t)count * sizeof(Note));
    if (ordered == NULL) return ST_BAD_ARG;
    for (index = 0; index < count; index++) ordered[index] = *reg_at(registry, index);
    qsort(ordered, (size_t)count, sizeof(Note), met_compare_group);
    start = 0;
    while (start < count) {
        const char *key = met_key(&ordered[start]);
        finish = start;
        while (finish < count && strcmp(met_key(&ordered[finish]), key) == 0) {
            finish++;
        }
        active = 0;
        archived = 0;
        for (index = start; index < finish; index++) {
            scores[index - start] = ordered[index].score;
            if (strcmp(ordered[index].status, "active") == 0) active++;
            if (strcmp(ordered[index].status, "archived") == 0) archived++;
        }
        met_stats(scores, finish - start, &mean, &median, &minimum, &maximum,
                  &p90, &outliers);
        printf("GROUP key=%s count=%d mean=%d median=%d min=%d max=%d "
               "p90=%d active=%d archived=%d outliers=%d\n",
               key, finish - start, mean, median, minimum, maximum, p90,
               active, archived, outliers);
        start = finish;
    }
    free(ordered);
    return ST_OK;
}
