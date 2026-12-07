#include "app.h"

static int compare_order(const void *left, const void *right) {
    Race *a = *(Race *const *)left;
    Race *b = *(Race *const *)right;
    if (a->time != b->time) {
        if (a->time < b->time) {
            return -1;
        }
        return 1;
    }
    if (a->seq != b->seq) {
        if (a->seq < b->seq) {
            return -1;
        }
        return 1;
    }
    return 0;
}

int cmd_list(Engine *engine, char **tokens, int count, Output *out, char *err) {
    if (count < 3) {
        strcpy(err, "BAD_ARG");
        return CMD_ERR;
    }
    if (count > 4) {
        strcpy(err, "EXTRA_ARGS");
        return CMD_ERR;
    }
    if (!cli_valid_id(tokens[1])) {
        strcpy(err, "BAD_ID");
        return CMD_ERR;
    }
    if (store_find_track(engine, tokens[1]) < 0) {
        strcpy(err, "NO_TRACK");
        return CMD_ERR;
    }
    long long min_score = 0;
    if (count == 4) {
        if (!cli_parse_int(tokens[3], 0, 1000000, &min_score)) {
            strcpy(err, "BAD_ARG");
            return CMD_ERR;
        }
    }
    Race *rows[MAX_RACES];
    int row_count = 0;
    for (int i = 0; i < engine->race_count; i += 1) {
        Race *race = &engine->races[i];
        if (strcmp(race->track, tokens[1]) != 0) {
            continue;
        }
        if (race->score < min_score) {
            continue;
        }
        rows[row_count] = race;
        row_count += 1;
    }
    qsort(rows, (size_t)row_count, sizeof(Race *), compare_order);
    out_reset(out);
    char buffer[MAX_LINE_LEN];
    snprintf(buffer, sizeof(buffer), "LIST %d", row_count);
    out_add(out, buffer);
    for (int i = 0; i < row_count; i += 1) {
        snprintf(buffer, sizeof(buffer), "%s %s %s %lld %lld %d",
                 rows[i]->id, rows[i]->car, rows[i]->track, rows[i]->time,
                 rows[i]->score, rows[i]->gear_count);
        out_add(out, buffer);
    }
    return CMD_OK;
}
