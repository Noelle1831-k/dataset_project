#include "app.h"

static int compare_scores(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    return a > b ? 1 : 0;
}

Evaluation app_evaluate(const CodeFile *record) {
    Evaluation result;
    result.score = 100;
    result.grade = 'A';
    result.issues = 0;
    if (record->indent != 2 && record->indent != 4) {
        result.score -= 12;
        result.issues += 1;
    }
    if (record->docs < 10) {
        result.score -= 18;
        result.issues += 1;
    }
    if (record->depth > 4) {
        int penalty = (record->depth - 4) * 6;
        if (penalty > 24) {
            penalty = 24;
        }
        result.score -= penalty;
        result.issues += 1;
    }
    if (record->unused > 0) {
        int penalty = record->unused * 4;
        if (penalty > 24) {
            penalty = 24;
        }
        result.score -= penalty;
        result.issues += 1;
    }
    if (result.score < 0) {
        result.score = 0;
    }
    if (result.score >= 90) {
        result.grade = 'A';
    } else if (result.score >= 75) {
        result.grade = 'B';
    } else if (result.score >= 60) {
        result.grade = 'C';
    } else {
        result.grade = 'D';
    }
    return result;
}

void app_statistics(Store *store, const char *lang_filter, char *result) {
    CodeFile *rows[APP_MAX_RECORDS];
    int scores[APP_MAX_RECORDS];
    int count = app_query_select(store, lang_filter, rows, APP_MAX_RECORDS);
    if (count == 0) {
        snprintf(result, APP_LINE_MAX, "STATS 0 0 0 0 0 0");
        return;
    }
    int total = 0;
    int flagged = 0;
    for (int index = 0; index < count; index += 1) {
        Evaluation evaluation = app_evaluate(rows[index]);
        scores[index] = evaluation.score;
        total += evaluation.score;
        if (evaluation.issues > 0) {
            flagged += 1;
        }
    }
    qsort(scores, (size_t)count, sizeof(int), compare_scores);
    int average = total / count;
    int median = scores[(count - 1) / 2];
    int minimum = scores[0];
    int maximum = scores[count - 1];
    snprintf(result, APP_LINE_MAX, "STATS %d %d %d %d %d %d",
             count, average, median, minimum, maximum, flagged);
}
