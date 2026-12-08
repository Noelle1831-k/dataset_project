#include "common.h"

StatusCode ops_init(OperationEngine *engine) {
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
    if (jrn_reset(&engine->journal, &engine->registry) != ST_OK) {
        return ST_BAD_ARG;
    }
    return ST_OK;
}

StatusCode ops_define(OperationEngine *engine, const char *id, char root, QualityCode quality,
                      int beats, Output *out, const char **error) {
    if (reg_find(&engine->registry, id) >= 0) {
        *error = "ERR DUP_ID";
        return ST_BAD_ARG;
    }
    if (reg_add(&engine->registry, id, root, quality, beats) != ST_OK ||
        jrn_commit(&engine->journal, &engine->registry) != ST_OK) {
        *error = "ERR BAD_VALUE";
        return ST_BAD_ARG;
    }
    char line[MAX_LINE];
    snprintf(line, sizeof(line), "OK DEFINE %s %" PRId64, id,
             dom_score(root, quality, beats, '\0'));
    out_add(out, line);
    return ST_OK;
}

StatusCode ops_update(OperationEngine *engine, const char *id, const char *field,
                      const char *raw_value, Output *out, const char **error) {
    int index = reg_find(&engine->registry, id);
    if (index < 0) {
        *error = "ERR NOT_FOUND";
        return ST_NOT_FOUND;
    }
    if (strcmp(field, "root") != 0 && strcmp(field, "quality") != 0 && strcmp(field, "beats") != 0) {
        *error = "ERR BAD_FIELD";
        return ST_BAD_ARG;
    }
    Chord old = engine->registry.items[index];
    char root = old.root;
    QualityCode quality = old.quality;
    int beats = old.beats;
    if (strcmp(field, "root") == 0) {
        if (!lex_root(raw_value, &root, error)) return ST_BAD_ARG;
    } else if (strcmp(field, "quality") == 0) {
        if (!lex_quality(raw_value, &quality, error)) return ST_BAD_ARG;
    } else if (!lex_beats(raw_value, &beats, error)) {
        return ST_BAD_ARG;
    }
    if (reg_update(&engine->registry, index, root, quality, beats) != ST_OK ||
        jrn_commit(&engine->journal, &engine->registry) != ST_OK) {
        *error = "ERR BAD_VALUE";
        return ST_BAD_ARG;
    }
    char line[MAX_LINE];
    char previous = reg_prev_root(&engine->registry, index);
    snprintf(line, sizeof(line), "OK UPDATE %s %" PRId64, id, dom_score(root, quality, beats, previous));
    out_add(out, line);
    return ST_OK;
}

StatusCode ops_remove(OperationEngine *engine, const char *id, Output *out, const char **error) {
    int index = reg_find(&engine->registry, id);
    if (index < 0) {
        *error = "ERR NOT_FOUND";
        return ST_NOT_FOUND;
    }
    if (reg_remove(&engine->registry, index) != ST_OK ||
        jrn_commit(&engine->journal, &engine->registry) != ST_OK) {
        *error = "ERR BAD_VALUE";
        return ST_BAD_ARG;
    }
    char line[MAX_LINE];
    snprintf(line, sizeof(line), "OK REMOVE %s %d", id, reg_count(&engine->registry));
    out_add(out, line);
    return ST_OK;
}

StatusCode ops_rollback(OperationEngine *engine, int steps, Output *out, const char **error) {
    int count_after = 0;
    if (jrn_rollback(&engine->journal, &engine->registry, steps, &count_after) != ST_OK) {
        *error = "ERR ROLLBACK_RANGE";
        return ST_NOT_FOUND;
    }
    char line[MAX_LINE];
    snprintf(line, sizeof(line), "OK ROLLBACK %d %d", steps, count_after);
    out_add(out, line);
    return ST_OK;
}

StatusCode ops_suggest(OperationEngine *engine, const char *id, Output *out, const char **error) {
    int index = reg_find(&engine->registry, id);
    if (index < 0) {
        *error = "ERR NOT_FOUND";
        return ST_NOT_FOUND;
    }
    Chord chord = engine->registry.items[index];
    QualityCode extension = QUAL_DOM7;
    switch (chord.quality) {
        case QUAL_MAJ: extension = QUAL_DOM7; break;
        case QUAL_MIN: extension = QUAL_MIN7; break;
        case QUAL_SUS4: extension = QUAL_MAJ; break;
        case QUAL_MIN7: extension = QUAL_DIM7; break;
        case QUAL_DOM7: extension = QUAL_SUS4; break;
        case QUAL_DIM7: extension = QUAL_MIN7; break;
    }
    int64_t ext_score = dom_tension(extension) + (int64_t)chord.beats * 5 + 25;
    int next_index = (dom_root_index(chord.root) + 4) % 7;
    char next_root = "CDEFGAB"[next_index];
    QualityCode sub_quality = chord.quality == QUAL_MAJ ? QUAL_MIN :
                              chord.quality == QUAL_MIN ? QUAL_MAJ : QUAL_SUS4;
    int64_t sub_score = dom_tension(sub_quality) + (int64_t)chord.beats * 5 + 40;
    int inversion = (dom_root_index(chord.root) + chord.beats) % 3;
    int64_t inv_score = 60 + (int64_t)inversion * 15 + dom_tension(chord.quality) / 2;
    char line[MAX_LINE];
    snprintf(line, sizeof(line), "SUGGEST %s EXT %s %" PRId64, id,
             dom_quality_name(extension), ext_score);
    out_add(out, line);
    snprintf(line, sizeof(line), "SUGGEST %s SUB %c %s %" PRId64, id, next_root,
             dom_quality_name(sub_quality), sub_score);
    out_add(out, line);
    snprintf(line, sizeof(line), "SUGGEST %s INV %d %" PRId64, id, inversion, inv_score);
    out_add(out, line);
    return ST_OK;
}
