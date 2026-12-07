#include "app.h"

static int compare_rank_rows(const void *left, const void *right) {
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    if (a->score != b->score) {
        return b->score - a->score;
    }
    return strcmp(a->file_id, b->file_id);
}

int app_ranking_rows(Store *store, const char *lang_filter, int min_score, RankRow *rows, int max_rows) {
    CodeFile *records[APP_MAX_RECORDS];
    int selected = app_query_select(store, lang_filter, records, APP_MAX_RECORDS);
    int count = 0;
    for (int index = 0; index < selected; index += 1) {
        if (count >= max_rows) {
            break;
        }
        Evaluation evaluation = app_evaluate(records[index]);
        if (evaluation.score < min_score) {
            continue;
        }
        snprintf(rows[count].file_id, sizeof(rows[count].file_id), "%s", records[index]->file_id);
        rows[count].score = evaluation.score;
        rows[count].grade = evaluation.grade;
        rows[count].issues = evaluation.issues;
        count += 1;
    }
    qsort(rows, (size_t)count, sizeof(RankRow), compare_rank_rows);
    return count;
}

int app_ranking_lines(Store *store, const char *lang_filter, int limit, int min_score,
                      char lines[][APP_LINE_MAX], int max_lines) {
    RankRow rows[APP_MAX_RECORDS];
    int count = app_ranking_rows(store, lang_filter, min_score, rows, APP_MAX_RECORDS);
    int returned = limit;
    if (returned > count) {
        returned = count;
    }
    if (returned + 1 > max_lines) {
        returned = max_lines - 1;
    }
    snprintf(lines[0], APP_LINE_MAX, "RANK %d", returned);
    for (int index = 0; index < returned; index += 1) {
        snprintf(lines[index + 1], APP_LINE_MAX, "ITEM %s %d %c",
                 rows[index].file_id, rows[index].score, rows[index].grade);
    }
    return returned + 1;
}
