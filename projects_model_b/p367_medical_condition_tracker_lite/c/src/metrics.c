#include "common.h"

static void sort_rollups(SymptomRollup *rows, int count) {
    for (int index = 1; index < count; ++index) {
        SymptomRollup key = rows[index];
        int position = index - 1;
        while (position >= 0) {
            const SymptomRollup *left = &rows[position];
            bool after = left->count < key.count ||
                         (left->count == key.count && left->severity_sum < key.severity_sum) ||
                         (left->count == key.count && left->severity_sum == key.severity_sum &&
                          strcmp(left->name, key.name) > 0);
            if (!after) {
                break;
            }
            rows[position + 1] = rows[position];
            position -= 1;
        }
        rows[position + 1] = key;
    }
}

static int build_rollups(const Condition *condition, SymptomRollup *rows) {
    int count = 0;
    for (int index = 0; index < condition->symptom_count; ++index) {
        const Symptom *item = &condition->symptoms[index];
        int found = -1;
        for (int scan = 0; scan < count; ++scan) {
            if (strcmp(rows[scan].name, item->name) == 0) {
                found = scan;
                break;
            }
        }
        if (found < 0) {
            found = count;
            memset(&rows[found], 0, sizeof(SymptomRollup));
            snprintf(rows[found].name, sizeof(rows[found].name), "%s", item->name);
            count += 1;
        }
        rows[found].count += 1;
        rows[found].severity_sum += item->severity;
        rows[found].minutes += item->minutes;
    }
    sort_rollups(rows, count);
    return count;
}

void met_print_report_all(const Registry *registry) {
    Totals totals = reg_totals(registry);
    int64_t average = totals.count == 0 ? 0 : totals.severity_sum * 100 / totals.count;
    printf("OK REPORT scope=ALL count=%" PRId64 " logs=%" PRId64 " minutes=%" PRId64
           " avg_severity_x100=%" PRId64 " high=%" PRId64 " moderate=%" PRId64
           " low=%" PRId64 "\n",
           totals.count, totals.logs, totals.minutes, average, totals.high, totals.moderate,
           totals.low);
    Condition *records[MAX_CONDITIONS];
    Condition *leaders[3];
    int count = reg_all_sorted(registry, records);
    int leader_count = srch_rank_burden(records, count, 3, leaders);
    for (int index = 0; index < leader_count; ++index) {
        const Condition *record = leaders[index];
        printf("TOP rank=%d id=%s burden=%" PRId64 " severity=%" PRId64 "\n", index + 1,
               record->id, dom_burden(record), record->severity);
    }
}

void met_print_report(const Condition *condition) {
    printf("OK REPORT id=%s condition=%s severity=%" PRId64 " duration=%" PRId64
           " updates=%" PRId64 " logs=%d avg_symptom_x100=%" PRId64
           " minutes=%" PRId64 " burden=%" PRId64 " band=%s\n",
           condition->id, condition->name, condition->severity, condition->duration,
           condition->updates, condition->symptom_count, dom_avg_symptom_x100(condition),
           dom_symptom_minutes_sum(condition), dom_burden(condition),
           dom_band(condition->severity));
    SymptomRollup rows[MAX_SYMPTOMS];
    int count = build_rollups(condition, rows);
    int limit = count < 3 ? count : 3;
    for (int index = 0; index < limit; ++index) {
        printf("SYMPTOM rank=%d name=%s count=%" PRId64 " severity_sum=%" PRId64
               " minutes=%" PRId64 "\n",
               index + 1, rows[index].name, rows[index].count, rows[index].severity_sum,
               rows[index].minutes);
    }
}
