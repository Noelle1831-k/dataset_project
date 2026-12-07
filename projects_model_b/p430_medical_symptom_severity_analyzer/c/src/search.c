#include "common.h"
typedef struct { char symptom[FIELD_MAX + 1]; int64_t total; int64_t count; int64_t mean_bp; } LeaderRow;
static int compare_records(const void *left, const void *right) {
    const Record *a = *(const Record *const *)left;
    const Record *b = *(const Record *const *)right;
    if (a->severity != b->severity) return a->severity > b->severity ? -1 : 1;
    if (a->day != b->day) return a->day < b->day ? -1 : 1;
    return strcmp(a->rid, b->rid);
}
void srch_filter(Registry *reg, const char *symptom, int64_t low, int64_t high) {
    const Record **matches = (const Record **)malloc(sizeof(Record *) * (size_t)(reg->count > 0 ? reg->count : 1));
    if (matches == NULL) { printf("ERR STATE\n"); return; }
    int count = 0;
    for (int i = 0; i < reg->count; ++i) {
        Record *record = &reg->items[i];
        if (strcmp(record->symptom, symptom) == 0 && record->severity >= low && record->severity <= high)
            matches[count++] = record;
    }
    qsort(matches, (size_t)count, sizeof(Record *), compare_records);
    printf("OK FILTER count=%d\n", count);
    for (int i = 0; i < count; ++i) {
        printf("ITEM id=%s symptom=%s severity=%" PRId64 " day=%" PRId64 "\n",
               matches[i]->rid, matches[i]->symptom, matches[i]->severity, matches[i]->day);
    }
    free(matches);
}
static int compare_leaders(const void *left, const void *right) {
    const LeaderRow *a = (const LeaderRow *)left;
    const LeaderRow *b = (const LeaderRow *)right;
    if (a->mean_bp != b->mean_bp) return a->mean_bp > b->mean_bp ? -1 : 1;
    if (a->count != b->count) return a->count > b->count ? -1 : 1;
    return strcmp(a->symptom, b->symptom);
}
void srch_leaderboard(Registry *reg, int64_t top_k) {
    LeaderRow rows[TOKEN_MAX];
    int row_count = 0;
    for (int i = 0; i < reg->count; ++i) {
        Record *record = &reg->items[i];
        int slot = -1;
        for (int j = 0; j < row_count; ++j) if (strcmp(rows[j].symptom, record->symptom) == 0) slot = j;
        if (slot < 0) {
            slot = row_count++;
            memcpy(rows[slot].symptom, record->symptom, strlen(record->symptom) + 1);
            rows[slot].total = 0; rows[slot].count = 0;
        }
        rows[slot].total += record->severity;
        rows[slot].count += 1;
    }
    for (int i = 0; i < row_count; ++i) rows[i].mean_bp = rows[i].total * 10000 / rows[i].count;
    qsort(rows, (size_t)row_count, sizeof(LeaderRow), compare_leaders);
    int chosen = row_count < (int)top_k ? row_count : (int)top_k;
    printf("OK LEADERBOARD count=%d\n", chosen);
    for (int i = 0; i < chosen; ++i) {
        printf("RANK rank=%d symptom=%s mean_bp=%" PRId64 " count=%" PRId64 "\n",
               i + 1, rows[i].symptom, rows[i].mean_bp, rows[i].count);
    }
}
