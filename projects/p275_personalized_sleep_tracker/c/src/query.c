#include "app.h"

int compare_logs(const User *user, const Log *left, const Log *right, int key) {
    int left_value = 0;
    int right_value = 0;
    if (key == SORT_DATE) {
        return strcmp(left->date, right->date);
    }
    if (key == SORT_DUR) {
        left_value = norm_duration(left->bed, left->wake);
        right_value = norm_duration(right->bed, right->wake);
    } else if (key == SORT_QUALITY) {
        left_value = left->quality;
        right_value = right->quality;
    } else {
        left_value = log_score(user, left);
        right_value = log_score(user, right);
    }
    if (left_value < right_value) {
        return -1;
    }
    if (left_value > right_value) {
        return 1;
    }
    return 0;
}

int ordered_logs(const User *user, int key, int descending, Log **rows, int max_rows) {
    int count = 0;
    int index = 0;
    int slot = 0;
    Log *held = NULL;
    int order = 0;
    while (index < user->nlogs && count < max_rows) {
        rows[count] = (Log *)&user->logs[index];
        count += 1;
        index += 1;
    }
    index = 1;
    while (index < count) {
        held = rows[index];
        slot = index - 1;
        order = 1;
        while (slot >= 0) {
            order = compare_logs(user, rows[slot], held, key);
            if (order != 0) {
                order = descending ? -order : order;
            } else {
                order = rows[slot]->lid < held->lid ? -1 : 1;
            }
            if (order <= 0) {
                break;
            }
            rows[slot + 1] = rows[slot];
            slot -= 1;
        }
        rows[slot + 1] = held;
        index += 1;
    }
    return count;
}

void handle_list(World *world, char **toks, int ntok) {
    User *user = NULL;
    Log *rows[MAX_LOGS];
    int key = 0;
    int order = 0;
    int limit = 0;
    int count = 0;
    int shown = 0;
    if (ntok != 5) {
        printf("ERR SYNTAX\n");
        return;
    }
    user = find_user(world, toks[1]);
    if (user == NULL) {
        printf("ERR NOENT\n");
        return;
    }
    if (!parse_sort(toks[2], &key) || !parse_order(toks[3], &order)) {
        printf("ERR ARGS\n");
        return;
    }
    if (!parse_int(toks[4], &limit)) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (limit < 1 || limit > 1000) {
        printf("ERR DOMAIN\n");
        return;
    }
    count = ordered_logs(user, key, order == 1, rows, MAX_LOGS);
    while (shown < count && shown < limit) {
        printf("ROW %d %s %d %d %d\n", rows[shown]->lid, rows[shown]->date,
               norm_duration(rows[shown]->bed, rows[shown]->wake),
               rows[shown]->quality, log_score(user, rows[shown]));
        shown += 1;
    }
    printf("END %d\n", shown);
}
