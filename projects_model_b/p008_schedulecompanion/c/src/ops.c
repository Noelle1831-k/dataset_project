#include "common.h"

static void out_begin(Outcome *out) {
    out->ok = 0;
    out->code[0] = '\0';
    lb_init(&out->lines);
}

static void out_fail(Outcome *out, const char *code, const char *detail) {
    if (detail == NULL || detail[0] == '\0') {
        (void)snprintf(out->code, sizeof(out->code), "%s", code);
    } else {
        (void)snprintf(out->code, sizeof(out->code), "%s %s", code, detail);
    }
}

static int decode_int(const PairSet *args, const char *key, int64_t lo, int64_t hi,
                      int64_t *value, char *error, size_t cap) {
    const char *raw = lex_pair_find(args, key);
    Decoded decoded;
    if (!lex_parse_int(raw, lo, hi, key, &decoded)) {
        (void)snprintf(error, cap, "%s", decoded.error);
        return 0;
    }
    *value = decoded.value;
    return 1;
}

static int decode_word(const PairSet *args, const char *key, size_t limit, char *out,
                       char *error, size_t cap) {
    const char *raw = lex_pair_find(args, key);
    WordResult decoded;
    if (!lex_parse_word(raw, key, limit, &decoded)) {
        (void)snprintf(error, cap, "%s", decoded.error);
        return 0;
    }
    (void)snprintf(out, limit + 1, "%s", decoded.value);
    return 1;
}

static void mutate(OperationEngine *engine) {
    Task *snapshot = reg_snapshot(&engine->registry);
    jrn_record(&engine->journal, snapshot, reg_size(&engine->registry), engine->revision);
    free(snapshot);
    engine->revision += 1;
}

Outcome ops_add(OperationEngine *engine, const PairSet *args) {
    Outcome out;
    out_begin(&out);
    const char *required[] = {"id", "pri", "dur", "due", "tag"};
    for (int i = 0; i < 5; ++i) {
        if (lex_pair_find(args, required[i]) == NULL) {
            char detail[64];
            (void)snprintf(detail, sizeof(detail), "missing %s", required[i]);
            out_fail(&out, "BAD_ARG", detail);
            return out;
        }
    }
    Task task;
    memset(&task, 0, sizeof(task));
    char error[96];
    if (!decode_word(args, "id", 16, task.tid, error, sizeof(error)) ||
        !decode_int(args, "pri", 1, 5, &task.pri, error, sizeof(error)) ||
        !decode_int(args, "dur", 5, 480, &task.dur, error, sizeof(error)) ||
        !decode_int(args, "due", 0, 365, &task.due, error, sizeof(error)) ||
        !decode_word(args, "tag", 12, task.tag, error, sizeof(error))) {
        out_fail(&out, "BAD_ARG", error);
        return out;
    }
    if (!dom_check(&task, error, sizeof(error))) {
        out_fail(&out, "BAD_ARG", error);
        return out;
    }
    if (reg_has(&engine->registry, task.tid)) {
        out_fail(&out, "DUPLICATE", task.tid);
        return out;
    }
    mutate(engine);
    reg_insert(&engine->registry, &task);
    if (strcmp(dom_band(&task), "NOW") == 0) {
        engine->alerts += 1;
    }
    out.ok = 1;
    char line[128];
    (void)snprintf(line, sizeof(line), "OK ADD %s score=%" PRId64, task.tid,
                   dom_score(&task));
    lb_push(&out.lines, line);
    return out;
}

Outcome ops_update(OperationEngine *engine, const PairSet *args) {
    Outcome out;
    out_begin(&out);
    if (lex_pair_find(args, "id") == NULL) {
        out_fail(&out, "BAD_ARG", "missing id");
        return out;
    }
    char tid[17];
    char error[96];
    if (!decode_word(args, "id", 16, tid, error, sizeof(error))) {
        out_fail(&out, "BAD_ARG", error);
        return out;
    }
    int has_pri = lex_pair_find(args, "pri") != NULL;
    int has_dur = lex_pair_find(args, "dur") != NULL;
    int has_due = lex_pair_find(args, "due") != NULL;
    int has_tag = lex_pair_find(args, "tag") != NULL;
    int64_t pri = 0;
    int64_t dur = 0;
    int64_t due = 0;
    char tag[13] = "";
    if ((has_pri && !decode_int(args, "pri", 1, 5, &pri, error, sizeof(error))) ||
        (has_dur && !decode_int(args, "dur", 5, 480, &dur, error, sizeof(error))) ||
        (has_due && !decode_int(args, "due", 0, 365, &due, error, sizeof(error))) ||
        (has_tag && !decode_word(args, "tag", 12, tag, error, sizeof(error)))) {
        out_fail(&out, "BAD_ARG", error);
        return out;
    }
    if (!has_pri && !has_dur && !has_due && !has_tag) {
        out_fail(&out, "BAD_ARG", "empty");
        return out;
    }
    Task *previous = reg_get(&engine->registry, tid);
    if (previous == NULL) {
        out_fail(&out, "NOT_FOUND", tid);
        return out;
    }
    Task merged = *previous;
    if (has_pri) {
        merged.pri = pri;
    }
    if (has_dur) {
        merged.dur = dur;
    }
    if (has_due) {
        merged.due = due;
    }
    if (has_tag) {
        (void)snprintf(merged.tag, sizeof(merged.tag), "%s", tag);
    }
    if (!dom_check(&merged, error, sizeof(error))) {
        out_fail(&out, "BAD_ARG", error);
        return out;
    }
    mutate(engine);
    reg_replace(&engine->registry, &merged);
    out.ok = 1;
    char line[128];
    (void)snprintf(line, sizeof(line), "OK UPDATE %s score=%" PRId64, tid,
                   dom_score(&merged));
    lb_push(&out.lines, line);
    return out;
}

Outcome ops_remove(OperationEngine *engine, const PairSet *args) {
    Outcome out;
    out_begin(&out);
    if (lex_pair_find(args, "id") == NULL) {
        out_fail(&out, "BAD_ARG", "missing id");
        return out;
    }
    char tid[17];
    char error[96];
    if (!decode_word(args, "id", 16, tid, error, sizeof(error))) {
        out_fail(&out, "BAD_ARG", error);
        return out;
    }
    if (!reg_has(&engine->registry, tid)) {
        out_fail(&out, "NOT_FOUND", tid);
        return out;
    }
    mutate(engine);
    Task removed;
    reg_delete(&engine->registry, tid, &removed);
    out.ok = 1;
    char line[128];
    (void)snprintf(line, sizeof(line), "OK REMOVE %s remaining=%d", tid,
                   reg_size(&engine->registry));
    lb_push(&out.lines, line);
    return out;
}

Outcome ops_plan(OperationEngine *engine, const PairSet *args) {
    Outcome out;
    out_begin(&out);
    int64_t budget = 0;
    char error[96];
    if (!decode_int(args, "budget", 5, 2400, &budget, error, sizeof(error))) {
        out_fail(&out, "BAD_ARG", error);
        return out;
    }
    int count = reg_size(&engine->registry);
    Task *ranked = reg_all(&engine->registry);
    srch_rank(ranked, count);
    int64_t remaining = budget;
    int64_t used = 0;
    int64_t skipped = 0;
    for (int i = 0; i < count; ++i) {
        if (ranked[i].dur > remaining) {
            skipped += 1;
            continue;
        }
        remaining -= ranked[i].dur;
        used += ranked[i].dur;
    }
    int64_t util = (used * 10000) / budget;
    char line[160];
    (void)snprintf(line, sizeof(line), "PLAN budget=%" PRId64 " used=%" PRId64
                   " skipped=%" PRId64 " util=%" PRId64,
                   budget, used, skipped, util);
    lb_push(&out.lines, line);
    remaining = budget;
    int64_t start = 0;
    for (int i = 0; i < count; ++i) {
        if (ranked[i].dur > remaining) {
            continue;
        }
        (void)snprintf(line, sizeof(line),
                       "SLOT %s start=%" PRId64 " end=%" PRId64 " pri=%" PRId64,
                       ranked[i].tid, start, start + ranked[i].dur, ranked[i].pri);
        lb_push(&out.lines, line);
        start += ranked[i].dur;
        remaining -= ranked[i].dur;
    }
    free(ranked);
    (void)snprintf(line, sizeof(line), "END used=%" PRId64, used);
    lb_push(&out.lines, line);
    out.ok = 1;
    return out;
}

Outcome ops_rollback(OperationEngine *engine, const PairSet *args) {
    Outcome out;
    out_begin(&out);
    int64_t steps = 0;
    char error[96];
    if (!decode_int(args, "steps", 1, JRN_LIMIT, &steps, error, sizeof(error))) {
        out_fail(&out, "BAD_ARG", error);
        return out;
    }
    Task *restored = NULL;
    int restored_count = 0;
    int64_t revision = engine->revision;
    if (!jrn_rollback(&engine->journal, (int)steps, &restored, &restored_count,
                      &revision)) {
        char detail[96];
        (void)snprintf(detail, sizeof(detail), "ROLLBACK_RANGE steps=%" PRId64
                       " avail=%d", steps, jrn_depth(&engine->journal));
        out_fail(&out, detail, "");
        lb_free(&out.lines);
        return out;
    }
    reg_restore(&engine->registry, restored, restored_count);
    free(restored);
    engine->revision = revision;
    out.ok = 1;
    char line[128];
    (void)snprintf(line, sizeof(line), "OK ROLLBACK %" PRId64 " rev=%" PRId64,
                   steps, engine->revision);
    lb_push(&out.lines, line);
    return out;
}
