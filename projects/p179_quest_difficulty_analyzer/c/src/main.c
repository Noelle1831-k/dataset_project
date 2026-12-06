#include "app.h"

static void run_add(char tokens[][TOKEN_LEN], int count, Roster *roster, UndoStack *undo) {
    if (count != 5) {
        printf("%s\n", ERR_ARGS);
        return;
    }
    if (!valid_id(tokens[1])) {
        printf("%s\n", ERR_ID);
        return;
    }
    int enemy = 0;
    int skill = 0;
    int time = 0;
    if (!parse_params(tokens, 2, count, &enemy, &skill, &time)) {
        printf("%s\n", ERR_NUM);
        return;
    }
    if (!in_param_range(enemy, skill, time)) {
        printf("%s\n", ERR_RANGE);
        return;
    }
    Quest created;
    const char *code = add_quest(roster, undo, tokens[1], enemy, skill, time, &created);
    if (strcmp(code, STATUS_OK) != 0) {
        printf("%s\n", code);
        return;
    }
    int score = quest_score(&created);
    printf("OK ADD %s %d %c\n", created.qid, score, quest_grade(score));
}

static void run_update(char tokens[][TOKEN_LEN], int count, Roster *roster, UndoStack *undo) {
    if (count != 5) {
        printf("%s\n", ERR_ARGS);
        return;
    }
    if (!valid_id(tokens[1])) {
        printf("%s\n", ERR_ID);
        return;
    }
    int enemy = 0;
    int skill = 0;
    int time = 0;
    if (!parse_params(tokens, 2, count, &enemy, &skill, &time)) {
        printf("%s\n", ERR_NUM);
        return;
    }
    if (!in_param_range(enemy, skill, time)) {
        printf("%s\n", ERR_RANGE);
        return;
    }
    Quest changed;
    const char *code = update_quest(roster, undo, tokens[1], enemy, skill, time, &changed);
    if (strcmp(code, STATUS_OK) != 0) {
        printf("%s\n", code);
        return;
    }
    int score = quest_score(&changed);
    printf("OK UPDATE %s %d %c\n", changed.qid, score, quest_grade(score));
}

static void run_delete(char tokens[][TOKEN_LEN], int count, Roster *roster, UndoStack *undo) {
    if (count != 2) {
        printf("%s\n", ERR_ARGS);
        return;
    }
    if (!valid_id(tokens[1])) {
        printf("%s\n", ERR_ID);
        return;
    }
    const char *code = delete_quest(roster, undo, tokens[1]);
    if (strcmp(code, STATUS_OK) != 0) {
        printf("%s\n", code);
        return;
    }
    printf("OK DEL %s\n", tokens[1]);
}

static void run_undo(int count, Roster *roster, UndoStack *undo) {
    if (count != 1) {
        printf("%s\n", ERR_ARGS);
        return;
    }
    char action[16];
    char qid[32];
    if (!history_revert(undo, roster, action, qid)) {
        printf("%s\n", ERR_HISTORY);
        return;
    }
    printf("OK UNDO %s %s\n", action, qid);
}

static void run_rate(char tokens[][TOKEN_LEN], int count, const Roster *roster) {
    if (count != 2) {
        printf("%s\n", ERR_ARGS);
        return;
    }
    if (!valid_id(tokens[1])) {
        printf("%s\n", ERR_ID);
        return;
    }
    char out[OUT_LEN];
    if (!rate_quest(roster, tokens[1], out)) {
        printf("%s\n", ERR_MISS);
        return;
    }
    printf("%s\n", out);
}

static void run_top(char tokens[][TOKEN_LEN], int count, const Roster *roster) {
    if (count != 2 && count != 3) {
        printf("%s\n", ERR_ARGS);
        return;
    }
    int width = 0;
    if (!positive_k(tokens[1], &width)) {
        printf("%s\n", ERR_K);
        return;
    }
    const char *grade = "ALL";
    if (count == 3) {
        if (!valid_grade(tokens[2])) {
            printf("%s\n", ERR_GRADE);
            return;
        }
        grade = tokens[2];
    }
    char lines[MAX_QUESTS + 2][REPORT_LEN];
    int line_count = top_report(roster, width, grade, lines, MAX_QUESTS + 2);
    int index = 0;
    while (index < line_count) {
        printf("%s\n", lines[index]);
        ++index;
    }
}

int main(void) {
    Roster roster;
    roster.count = 0;
    UndoStack undo;
    undo.count = 0;
    char line[LINE_LEN];
    while (fgets(line, LINE_LEN, stdin) != NULL) {
        char tokens[TOKEN_MAX][TOKEN_LEN];
        int count = split_line(line, tokens, TOKEN_MAX);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            if (count == 1) {
                break;
            }
            printf("%s\n", ERR_ARGS);
            continue;
        }
        if (strcmp(tokens[0], "ADD") == 0) {
            run_add(tokens, count, &roster, &undo);
        } else if (strcmp(tokens[0], "UPDATE") == 0) {
            run_update(tokens, count, &roster, &undo);
        } else if (strcmp(tokens[0], "DEL") == 0) {
            run_delete(tokens, count, &roster, &undo);
        } else if (strcmp(tokens[0], "UNDO") == 0) {
            run_undo(count, &roster, &undo);
        } else if (strcmp(tokens[0], "RATE") == 0) {
            run_rate(tokens, count, &roster);
        } else if (strcmp(tokens[0], "TOP") == 0) {
            run_top(tokens, count, &roster);
        } else if (strcmp(tokens[0], "STATS") == 0) {
            if (count != 1) {
                printf("%s\n", ERR_ARGS);
            } else {
                char out[OUT_LEN];
                stats_line(&roster, out);
                printf("%s\n", out);
            }
        } else {
            printf("%s\n", ERR_UNKNOWN);
        }
    }
    return 0;
}
