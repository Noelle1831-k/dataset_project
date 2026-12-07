#include "app.h"

int score_room(const Room *room) {
    return room->gold * 3 + room->depth * 2 + room->key * 5 - room->ehp;
}

void ranked_rows(State *state, char ids[][MAX_ID_LEN + 1], int *scores, int *count) {
    int i;
    int j;
    int total = state->nrooms;
    char temp_id[MAX_ID_LEN + 1];
    int temp_score;
    for (i = 0; i < total; i++) {
        strcpy(ids[i], state->rooms[i].id);
        scores[i] = score_room(&state->rooms[i]);
    }
    for (i = 1; i < total; i++) {
        strcpy(temp_id, ids[i]);
        temp_score = scores[i];
        j = i - 1;
        while (j >= 0) {
            int swap = 0;
            if (scores[j] < temp_score) {
                swap = 1;
            } else if (scores[j] == temp_score && strcmp(ids[j], temp_id) > 0) {
                swap = 1;
            }
            if (!swap) {
                break;
            }
            strcpy(ids[j + 1], ids[j]);
            scores[j + 1] = scores[j];
            j--;
        }
        strcpy(ids[j + 1], temp_id);
        scores[j + 1] = temp_score;
    }
    *count = total;
}

void top_line(State *state, int limit, char *out, size_t cap) {
    char ids[MAX_ROOMS][MAX_ID_LEN + 1];
    int scores[MAX_ROOMS];
    int count = 0;
    int shown;
    int i;
    size_t used = 0;
    ranked_rows(state, ids, scores, &count);
    shown = count;
    if (limit < shown) {
        shown = limit;
    }
    if (shown == 0) {
        snprintf(out, cap, "TOP n=0 -");
        return;
    }
    used += (size_t)snprintf(out + used, cap - used, "TOP n=%d", shown);
    for (i = 0; i < shown; i++) {
        used += (size_t)snprintf(out + used, cap - used, " %s:%d", ids[i], scores[i]);
    }
}
