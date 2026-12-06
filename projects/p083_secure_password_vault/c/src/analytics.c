#include "app.h"

int score_password(const char *password) {
    size_t size = strlen(password);
    int flags[4] = {0, 0, 0, 0};
    int seen[128];
    int classes = 0;
    int repeats = 0;
    int unique = 0;
    size_t index;
    char previous = 0;
    int score;
    if (size == 0) {
        return 0;
    }
    memset(seen, 0, sizeof(seen));
    for (index = 0; index < size; index += 1) {
        char ch = password[index];
        int cid = char_class(ch);
        unsigned char code = (unsigned char)ch;
        if (!flags[cid]) {
            flags[cid] = 1;
            classes += 1;
        }
        if (code < 128 && !seen[code]) {
            seen[code] = 1;
            unique += 1;
        }
        if (index > 0 && ch == previous) {
            repeats += 1;
        }
        previous = ch;
    }
    score = (int)(size < 20 ? size : 20) * 3 + classes * 6;
    score += unique < 8 ? unique : 8;
    score -= repeats < 8 ? repeats : 8;
    if (score < 0) {
        return 0;
    }
    if (score > 100) {
        return 100;
    }
    return score;
}

char grade_of(int score) {
    if (score >= 85) {
        return 'A';
    }
    if (score >= 70) {
        return 'B';
    }
    if (score >= 50) {
        return 'C';
    }
    if (score >= 30) {
        return 'D';
    }
    return 'F';
}

static int compare_scores(const void *left_ptr, const void *right_ptr) {
    int left = *(const int *)left_ptr;
    int right = *(const int *)right_ptr;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

static int grade_slot(char grade) {
    if (grade == 'A') {
        return 0;
    }
    if (grade == 'B') {
        return 1;
    }
    if (grade == 'C') {
        return 2;
    }
    if (grade == 'D') {
        return 3;
    }
    return 4;
}

void cmd_stats(Store *store, History *history, char **tokens, int count) {
    Vault *vault;
    Entry *items[MAX_ENTRIES];
    int scores[MAX_ENTRIES];
    int grades[5] = {0, 0, 0, 0, 0};
    int total;
    int index;
    int sum = 0;
    int avg = 0;
    int median = 0;
    int minimum = 0;
    int maximum = 0;
    int weak = 0;
    (void)history;
    if (count != 2) {
        printf("ERR ARG\n");
        return;
    }
    if (!valid_vault_name(tokens[1])) {
        printf("ERR NAME\n");
        return;
    }
    vault = store_find_vault(store, tokens[1]);
    if (vault == NULL) {
        printf("ERR NOVAULT\n");
        return;
    }
    total = store_vault_entries(store, tokens[1], items, MAX_ENTRIES);
    for (index = 0; index < total; index += 1) {
        scores[index] = items[index]->score;
        grades[grade_slot(items[index]->grade)] += 1;
    }
    qsort(scores, (size_t)total, sizeof(int), compare_scores);
    if (total > 0) {
        for (index = 0; index < total; index += 1) {
            sum += scores[index];
            if (scores[index] < 50) {
                weak += 1;
            }
        }
        avg = sum / total;
        median = scores[(total - 1) / 2];
        minimum = scores[0];
        maximum = scores[total - 1];
    }
    printf("STATS %s %d %d %d %d %d %d %d %d %d %d %d\n", tokens[1], total, avg, median,
           minimum, maximum, weak, grades[0], grades[1], grades[2], grades[3], grades[4]);
}
