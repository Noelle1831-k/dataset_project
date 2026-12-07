#include "app.h"

static int compare_rank(const void *left, const void *right) {
    Race *a = *(Race *const *)left;
    Race *b = *(Race *const *)right;
    if (a->score != b->score) {
        if (a->score > b->score) {
            return -1;
        }
        return 1;
    }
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

int cmd_top(Engine *engine, char **tokens, int count, Output *out, char *err) {
    if (count < 2) {
        strcpy(err, "NO_ARGS");
        return CMD_ERR;
    }
    if (count > 2) {
        strcpy(err, "EXTRA_ARGS");
        return CMD_ERR;
    }
    long long k = 0;
    if (!cli_parse_int(tokens[1], 1, 50, &k)) {
        strcpy(err, "BAD_ARG");
        return CMD_ERR;
    }
    Race *rows[MAX_RACES];
    for (int i = 0; i < engine->race_count; i += 1) {
        rows[i] = &engine->races[i];
    }
    qsort(rows, (size_t)engine->race_count, sizeof(Race *), compare_rank);
    long long limit = k;
    if (limit > (long long)engine->race_count) {
        limit = (long long)engine->race_count;
    }
    out_reset(out);
    char buffer[MAX_LINE_LEN];
    snprintf(buffer, sizeof(buffer), "TOP %lld", limit);
    out_add(out, buffer);
    for (long long i = 0; i < limit; i += 1) {
        Race *race = rows[i];
        snprintf(buffer, sizeof(buffer), "%lld %s %s %s %lld %lld",
                 i + 1, race->id, race->car, race->track, race->time, race->score);
        out_add(out, buffer);
    }
    return CMD_OK;
}
