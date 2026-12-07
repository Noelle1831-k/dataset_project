#include "common.h"

void rpl_init(Reply *reply)
{
    reply->rows = NULL;
    reply->count = 0;
    reply->capacity = 0;
}

bool rpl_add(Reply *reply, const char *text)
{
    if (reply->count == reply->capacity) {
        size_t next = reply->capacity == 0 ? 8 : reply->capacity * 2;
        char **grown = realloc(reply->rows, next * sizeof(char *));
        if (grown == NULL) {
            return false;
        }
        reply->rows = grown;
        reply->capacity = next;
    }
    size_t length = strlen(text);
    char *copy = malloc(length + 1);
    if (copy == NULL) {
        return false;
    }
    memcpy(copy, text, length + 1);
    reply->rows[reply->count++] = copy;
    return true;
}

void rpl_free(Reply *reply)
{
    for (size_t i = 0; i < reply->count; i++) {
        free(reply->rows[i]);
    }
    free(reply->rows);
    reply->rows = NULL;
    reply->count = 0;
    reply->capacity = 0;
}

int64_t met_mean_floor(int64_t total, int64_t count)
{
    return count > 0 ? total / count : 0;
}

void met_sort_ints(int64_t *values, size_t count)
{
    for (size_t i = 1; i < count; i++) {
        int64_t key = values[i];
        size_t j = i;
        while (j > 0 && values[j - 1] > key) {
            values[j] = values[j - 1];
            j--;
        }
        values[j] = key;
    }
}

int64_t met_median(int64_t *values, size_t count)
{
    int64_t low;
    int64_t high;
    if (count == 0) {
        return 0;
    }
    met_sort_ints(values, count);
    low = values[(count - 1) / 2];
    high = values[count / 2];
    return (low + high) / 2;
}

int64_t met_percentile(int64_t *values, size_t count, int percent)
{
    if (count == 0) {
        return 0;
    }
    met_sort_ints(values, count);
    return values[(count - 1) * (size_t)percent / 100];
}

StatusCode met_render_stats(const DomRoll *records, size_t count, int players, Reply *reply)
{
    int64_t *values;
    int64_t total = 0;
    int64_t player_total[8] = {0};
    int64_t player_rolls[8] = {0};
    int64_t rank_scores[8];
    int rank_ids[8];
    char text[REPLY_LINE_CAP];

    if (players < 1 || players > 8) {
        return ST_BAD_ARG;
    }
    values = malloc(count * sizeof(int64_t));
    if (values == NULL) {
        return ST_STATE;
    }
    for (size_t i = 0; i < count; i++) {
        values[i] = records[i].total;
        total += records[i].total;
        player_total[records[i].player - 1] += records[i].total;
        player_rolls[records[i].player - 1]++;
    }
    int64_t median = met_median(values, count);
    snprintf(text, sizeof(text), "OK STATS rolls=%zu total=%" PRId64 " mean=%" PRId64
             " median=%" PRId64 " high=%" PRId64 " low=%" PRId64,
             count, total, met_mean_floor(total, (int64_t)count), median,
             values[count - 1], values[0]);
    rpl_add(reply, text);
    for (int id = 1; id <= players; id++) {
        snprintf(text, sizeof(text), "PLAYER id=%d rolls=%" PRId64 " total=%" PRId64
                 " mean=%" PRId64, id, player_rolls[id - 1], player_total[id - 1],
                 met_mean_floor(player_total[id - 1], player_rolls[id - 1]));
        rpl_add(reply, text);
    }
    for (int i = 0; i < players; i++) {
        rank_scores[i] = player_total[i];
        rank_ids[i] = i + 1;
    }
    for (int i = 1; i < players; i++) {
        int64_t key_score = rank_scores[i];
        int key_id = rank_ids[i];
        int j = i;
        while (j > 0 && (rank_scores[j - 1] < key_score ||
                         (rank_scores[j - 1] == key_score && rank_ids[j - 1] > key_id))) {
            rank_scores[j] = rank_scores[j - 1];
            rank_ids[j] = rank_ids[j - 1];
            j--;
        }
        rank_scores[j] = key_score;
        rank_ids[j] = key_id;
    }
    for (int i = 0; i < players; i++) {
        snprintf(text, sizeof(text), "RANK id=%d score=%" PRId64 " rank=%d",
                 rank_ids[i], rank_scores[i], i + 1);
        rpl_add(reply, text);
    }
    free(values);
    return ST_OK;
}
