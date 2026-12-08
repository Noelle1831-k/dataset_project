#include "common.h"

int dom_score(const Task *task) {
    return (6 - task->pri) * 120 + (1000 - task->start) / 10 + (500 - task->dur) / 5;
}

bool dom_overlaps(const Task *left, const Task *right) {
    return left->start < right->start + right->dur && right->start < left->start + left->dur;
}

static StatusCode pick(const Line *line, const char *key, int lo, int hi, const Task *base, int fallback, int *out, const char **err) {
    const char *value = lex_find(line, key);
    if (value != NULL) return lex_int(value, lo, hi, out, err);
    if (base == NULL) { *err = "SYNTAX"; return ST_BAD_ARG; }
    *out = fallback;
    return ST_OK;
}

StatusCode dom_build(const Line *line, const Task *base, Task *out, const char **err) {
    const char *id = lex_find(line, "id");
    memset(out, 0, sizeof(*out));
    if (id != NULL) {
        if (lex_id(id, out->id, err) != ST_OK) return ST_BAD_ARG;
    } else if (base != NULL) {
        strcpy(out->id, base->id);
    } else {
        *err = "SYNTAX";
        return ST_BAD_ARG;
    }
    if (pick(line, "pri", 1, 5, base, base ? base->pri : 0, &out->pri, err) != ST_OK) return ST_BAD_ARG;
    if (pick(line, "start", 0, 1000, base, base ? base->start : 0, &out->start, err) != ST_OK) return ST_BAD_ARG;
    if (pick(line, "dur", 1, 500, base, base ? base->dur : 0, &out->dur, err) != ST_OK) return ST_BAD_ARG;
    {
        const char *done = lex_find(line, "done");
        if (done != NULL) {
            if (lex_int(done, 0, 1, &out->done, err) != ST_OK) return ST_BAD_ARG;
        } else {
            out->done = base ? base->done : 0;
        }
    }
    *err = NULL;
    return ST_OK;
}
