#include "app.h"

int rate_quest(const Roster *roster, const char *qid, char out[OUT_LEN]) {
    int index = roster_find(roster, qid);
    if (index < 0) {
        return 0;
    }
    const Quest *quest = &roster->items[index];
    int score = quest_score(quest);
    char grade = quest_grade(score);
    snprintf(out, OUT_LEN, "RATE %s %d %c %d %d %d",
             quest->qid, score, grade, quest->enemy, quest->skill, quest->time);
    return 1;
}

int grade_matches(const Quest *quest, const char *grade) {
    if (strcmp(grade, "ALL") == 0) {
        return 1;
    }
    char actual[2] = {quest_grade(quest_score(quest)), '\0'};
    return strcmp(grade, actual) == 0;
}

int filtered_quests(const Roster *roster, const char *grade,
                    Quest out[MAX_QUESTS]) {
    int count = 0;
    int index = 0;
    while (index < roster->count && count < MAX_QUESTS) {
        if (grade_matches(&roster->items[index], grade)) {
            out[count] = roster->items[index];
            count += 1;
        }
        ++index;
    }
    return count;
}
