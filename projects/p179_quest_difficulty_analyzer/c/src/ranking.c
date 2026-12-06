#include "app.h"

int rank_compare(const void *left, const void *right) {
    const Quest *first = (const Quest *)left;
    const Quest *second = (const Quest *)right;
    int first_score = quest_score(first);
    int second_score = quest_score(second);
    if (first_score != second_score) {
        return first_score > second_score ? -1 : 1;
    }
    return strcmp(first->qid, second->qid);
}

int ranked_quests(const Roster *roster, int width, const char *grade,
                  Quest out[MAX_QUESTS]) {
    int count = filtered_quests(roster, grade, out);
    qsort(out, (size_t)count, sizeof(Quest), rank_compare);
    if (count > width) {
        count = width;
    }
    return count;
}

int top_report(const Roster *roster, int width, const char *grade,
               char lines[][REPORT_LEN], int max_lines) {
    if (max_lines < 1) {
        return 0;
    }
    Quest selected[MAX_QUESTS];
    int count = ranked_quests(roster, width, grade, selected);
    snprintf(lines[0], REPORT_LEN, "TOP %d", count);
    int produced = 1;
    int rank = 1;
    while (rank <= count && produced < max_lines) {
        int score = quest_score(&selected[rank - 1]);
        char grade_char = quest_grade(score);
        snprintf(lines[produced], REPORT_LEN, "%d %s %d %c",
                 rank, selected[rank - 1].qid, score, grade_char);
        produced += 1;
        rank += 1;
    }
    return produced;
}
