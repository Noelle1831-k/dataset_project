#include "common.h"

static const char *pair_get(const Pair *pairs, int count, const char *key) {
    for (int index = 0; index < count; index += 1) {
        if (strcmp(pairs[index].key, key) == 0) {
            return pairs[index].value;
        }
    }
    return NULL;
}

static bool pair_has(const Pair *pairs, int count, const char *key) {
    return pair_get(pairs, count, key) != NULL;
}

static const char *unknown_key(const Pair *pairs, int count,
                               const char *const *allowed, int allowed_count) {
    for (int index = 0; index < count; index += 1) {
        bool found = false;
        for (int option = 0; option < allowed_count; option += 1) {
            if (strcmp(pairs[index].key, allowed[option]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return "UNKNOWN_KEY";
        }
    }
    return NULL;
}

static Result register_track(OpsEngine *engine, const Pair *pairs, int count, FILE *out) {
    static const char *allowed[] = {"id", "lang", "cues", "offset", "confidence"};
    const char *bad = unknown_key(pairs, count, allowed, 5);
    if (bad != NULL) {
        return res_error(ST_BAD_ARG, bad);
    }
    if (count < 5) {
        return res_error(ST_BAD_ARG, "MISSING_ARG");
    }
    if (count > 5) {
        return res_error(ST_BAD_ARG, "EXTRA_ARG");
    }
    TextResult id = lex_id(pair_get(pairs, count, "id"));
    if (!id.ok) {
        return res_error(ST_BAD_ARG, id.error);
    }
    TextResult lang = lex_lang(pair_get(pairs, count, "lang"));
    if (!lang.ok) {
        return res_error(ST_BAD_ARG, lang.error);
    }
    IntResult cues = lex_int(pair_get(pairs, count, "cues"), MIN_CUES, MAX_CUES);
    if (!cues.ok) {
        return res_error(ST_BAD_ARG, cues.error);
    }
    IntResult offset = lex_int(pair_get(pairs, count, "offset"), MIN_OFFSET, MAX_OFFSET);
    if (!offset.ok) {
        return res_error(ST_BAD_ARG, offset.error);
    }
    IntResult confidence = lex_int(pair_get(pairs, count, "confidence"),
                                   MIN_CONFIDENCE, MAX_CONFIDENCE);
    if (!confidence.ok) {
        return res_error(ST_BAD_ARG, confidence.error);
    }
    if (reg_exists(engine->registry, id.value)) {
        return res_error(ST_BAD_ARG, "EXISTS");
    }
    Track track;
    dom_fill(&track, id.value, lang.value, cues.value, offset.value, confidence.value);
    if (!dom_invariant(&track)) {
        return res_error(ST_BAD_ARG, "RANGE");
    }
    if (!jrn_record(engine->journal, engine->registry)) {
        return res_error(ST_BAD_ARG, "INTERNAL");
    }
    if (!reg_add(engine->registry, &track)) {
        return res_error(ST_BAD_ARG, "INTERNAL");
    }
    fprintf(out, "OK REGISTER id=%s score=%" PRId64 " status=%s\n",
            track.id, dom_score(&track), dom_status(&track));
    return res_ok();
}

static Result update_track(OpsEngine *engine, const Pair *pairs, int count, FILE *out) {
    static const char *allowed[] = {"id", "lang", "cues", "offset", "confidence"};
    const char *bad = unknown_key(pairs, count, allowed, 5);
    if (bad != NULL) {
        return res_error(ST_BAD_ARG, bad);
    }
    if (!pair_has(pairs, count, "id") || count == 1) {
        return res_error(ST_BAD_ARG, "MISSING_ARG");
    }
    TextResult id = lex_id(pair_get(pairs, count, "id"));
    if (!id.ok) {
        return res_error(ST_BAD_ARG, id.error);
    }
    const Track *current = reg_get(engine->registry, id.value);
    if (current == NULL) {
        return res_error(ST_NOT_FOUND, "NOT_FOUND");
    }
    Track updated = *current;
    static const char *fields[] = {"lang", "cues", "offset", "confidence"};
    for (int index = 0; index < 4; index += 1) {
        const char *raw = pair_get(pairs, count, fields[index]);
        if (raw == NULL) {
            continue;
        }
        if (strcmp(fields[index], "lang") == 0) {
            TextResult lang = lex_lang(raw);
            if (!lang.ok) {
                return res_error(ST_BAD_ARG, lang.error);
            }
            memcpy(updated.lang, lang.value, strlen(lang.value) + 1);
        } else {
            int64_t low = strcmp(fields[index], "cues") == 0 ? MIN_CUES : MIN_CONFIDENCE;
            int64_t high = strcmp(fields[index], "confidence") == 0 ? MAX_CONFIDENCE : MAX_CONFIDENCE;
            if (strcmp(fields[index], "cues") == 0) {
                high = MAX_CUES;
            } else if (strcmp(fields[index], "offset") == 0) {
                low = MIN_OFFSET;
                high = MAX_OFFSET;
            }
            IntResult value = lex_int(raw, low, high);
            if (!value.ok) {
                return res_error(ST_BAD_ARG, value.error);
            }
            if (strcmp(fields[index], "cues") == 0) {
                updated.cues = value.value;
            } else if (strcmp(fields[index], "offset") == 0) {
                updated.offset = value.value;
            } else {
                updated.confidence = value.value;
            }
        }
    }
    if (!jrn_record(engine->journal, engine->registry)) {
        return res_error(ST_BAD_ARG, "INTERNAL");
    }
    reg_put(engine->registry, &updated);
    fprintf(out, "OK UPDATE id=%s score=%" PRId64 " status=%s\n",
            updated.id, dom_score(&updated), dom_status(&updated));
    return res_ok();
}

static Result remove_track(OpsEngine *engine, const Pair *pairs, int count, FILE *out) {
    static const char *allowed[] = {"id"};
    const char *bad = unknown_key(pairs, count, allowed, 1);
    if (bad != NULL) {
        return res_error(ST_BAD_ARG, bad);
    }
    if (count < 1) {
        return res_error(ST_BAD_ARG, "MISSING_ARG");
    }
    if (count > 1) {
        return res_error(ST_BAD_ARG, "EXTRA_ARG");
    }
    TextResult id = lex_id(pairs[0].value);
    if (!id.ok) {
        return res_error(ST_BAD_ARG, id.error);
    }
    if (!reg_exists(engine->registry, id.value)) {
        return res_error(ST_NOT_FOUND, "NOT_FOUND");
    }
    if (!jrn_record(engine->journal, engine->registry)) {
        return res_error(ST_BAD_ARG, "INTERNAL");
    }
    reg_remove(engine->registry, id.value);
    fprintf(out, "OK REMOVE id=%s remaining=%d\n", id.value, reg_count(engine->registry));
    return res_ok();
}

static Result rollback_state(OpsEngine *engine, const Pair *pairs, int count, FILE *out) {
    static const char *allowed[] = {"steps"};
    const char *bad = unknown_key(pairs, count, allowed, 1);
    if (bad != NULL) {
        return res_error(ST_BAD_ARG, bad);
    }
    if (count < 1) {
        return res_error(ST_BAD_ARG, "MISSING_ARG");
    }
    if (count > 1) {
        return res_error(ST_BAD_ARG, "EXTRA_ARG");
    }
    IntResult steps = lex_int(pairs[0].value, 1, 50);
    if (!steps.ok) {
        return res_error(ST_BAD_ARG, steps.error);
    }
    if (!jrn_can_rollback(engine->journal, steps.value)) {
        return res_error(ST_BAD_ARG, "ROLLBACK_DEPTH");
    }
    int remaining = jrn_rollback(engine->journal, engine->registry, steps.value);
    fprintf(out, "OK ROLLBACK steps=%" PRId64 " tracks=%d\n", steps.value, remaining);
    return res_ok();
}

void ops_init(OpsEngine *engine, Registry *registry, Journal *journal) {
    engine->registry = registry;
    engine->journal = journal;
}

Result ops_execute(OpsEngine *engine, const char *command,
                   const Pair *pairs, int pair_count, FILE *out) {
    if (strcmp(command, "REGISTER") == 0) {
        return register_track(engine, pairs, pair_count, out);
    }
    if (strcmp(command, "UPDATE") == 0) {
        return update_track(engine, pairs, pair_count, out);
    }
    if (strcmp(command, "REMOVE") == 0) {
        return remove_track(engine, pairs, pair_count, out);
    }
    return rollback_state(engine, pairs, pair_count, out);
}
