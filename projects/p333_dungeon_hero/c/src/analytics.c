#include "app.h"

int lower_median(int *values, int count) {
    int i;
    int j;
    int temp;
    if (count == 0) {
        return 0;
    }
    for (i = 1; i < count; i++) {
        temp = values[i];
        j = i - 1;
        while (j >= 0 && values[j] > temp) {
            values[j + 1] = values[j];
            j--;
        }
        values[j + 1] = temp;
    }
    return values[(count - 1) / 2];
}

void stats_line(State *state, char *out, size_t cap) {
    char ids[MAX_ROOMS][MAX_ID_LEN + 1];
    int count = 0;
    int total_gold = 0;
    int total_ehp = 0;
    int total_score = 0;
    int cleared = 0;
    int hidden = 0;
    int keys_left = 0;
    int max_depth = 0;
    int best_score = 0;
    int first = 1;
    int depths[MAX_ROOMS];
    int avg_ehp;
    int med_depth;
    int i;
    char best_id[MAX_ID_LEN + 1];
    strcpy(best_id, "-");
    sorted_ids(state, ids, &count);
    for (i = 0; i < count; i++) {
        Room *room = find_room(state, ids[i]);
        int value;
        if (room == NULL) {
            continue;
        }
        value = score_room(room);
        total_gold += room->gold;
        total_ehp += room->ehp;
        total_score += value;
        keys_left += room->key;
        depths[i] = room->depth;
        if (room->cleared != 0) {
            cleared++;
        }
        if (room->hidden != 0) {
            hidden++;
        }
        if (room->depth > max_depth) {
            max_depth = room->depth;
        }
        if (first || value > best_score || (value == best_score && strcmp(room->id, best_id) < 0)) {
            strcpy(best_id, room->id);
            best_score = value;
            first = 0;
        }
    }
    avg_ehp = count > 0 ? total_ehp / count : 0;
    med_depth = lower_median(depths, count);
    snprintf(out, cap,
             "STATS rooms=%d cleared=%d hidden=%d keysleft=%d goldleft=%d ehpsum=%d "
             "avgehp=%d maxdepth=%d meddepth=%d best=%s:%d total=%d herogold=%d",
             count, cleared, hidden, keys_left, total_gold, total_ehp,
             avg_ehp, max_depth, med_depth, best_id, best_score, total_score,
             state->hero.gold);
}
