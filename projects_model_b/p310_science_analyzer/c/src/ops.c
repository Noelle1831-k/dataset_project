#include "common.h"

static const char *const REGISTER_REQUIRED[] = {"id", "group", "value"};
static const char *const REGISTER_OPTIONAL[] = {"weight"};

StatusCode ops_register(Registry *registry, JournalLog *journal,
                        const ParsedLine *parsed, char *out, size_t capacity) {
    char id[ID_LIMIT + 1];
    char group[GROUP_LIMIT + 1];
    int64_t value = 0;
    int64_t weight = 1;
    Sample sample;
    StatusCode code = lex_ensure(parsed, REGISTER_REQUIRED, 3, REGISTER_OPTIONAL, 1);
    if (code != ST_OK) return code;
    code = lex_get_identifier(parsed, "id", ID_LIMIT, id, sizeof(id));
    if (code != ST_OK) return code;
    code = lex_get_identifier(parsed, "group", GROUP_LIMIT, group, sizeof(group));
    if (code != ST_OK) return code;
    code = lex_get_int(parsed, "value", -1000000, 1000000, &value);
    if (code != ST_OK) return code;
    if (lex_present(parsed, "weight")) {
        code = lex_get_int(parsed, "weight", 1, 100, &weight);
        if (code != ST_OK) return code;
    }
    if (reg_find(registry, id) != NULL) return ST_DUPLICATE;
    code = dom_make_sample(id, group, value, weight, &sample);
    if (code != ST_OK) return code;
    code = reg_add(registry, &sample);
    if (code != ST_OK) return code;
    code = jrn_record_register(journal, &sample);
    if (code != ST_OK) return code;
    snprintf(out, capacity, "OK REGISTERED id=%s score=%" PRId64, id, dom_score(&sample));
    return ST_OK;
}

StatusCode ops_update(Registry *registry, JournalLog *journal,
                      const ParsedLine *parsed, char *out, size_t capacity) {
    static const char *const REQUIRED[] = {"id"};
    static const char *const OPTIONAL[] = {"value", "weight"};
    char id[ID_LIMIT + 1];
    int64_t value = 0;
    int64_t weight = 0;
    Sample previous;
    Sample replacement;
    Sample *current = NULL;
    StatusCode code = lex_ensure(parsed, REQUIRED, 1, OPTIONAL, 2);
    if (code != ST_OK) return code;
    if (!lex_present(parsed, "value") && !lex_present(parsed, "weight")) return ST_BAD_ARG;
    code = lex_get_identifier(parsed, "id", ID_LIMIT, id, sizeof(id));
    if (code != ST_OK) return code;
    current = reg_find(registry, id);
    if (current == NULL) return ST_NOT_FOUND;
    previous = *current;
    value = previous.value;
    weight = previous.weight;
    if (lex_present(parsed, "value")) {
        code = lex_get_int(parsed, "value", -1000000, 1000000, &value);
        if (code != ST_OK) return code;
    }
    if (lex_present(parsed, "weight")) {
        code = lex_get_int(parsed, "weight", 1, 100, &weight);
        if (code != ST_OK) return code;
    }
    code = dom_changed_sample(&previous, value, weight, &replacement);
    if (code != ST_OK) return code;
    code = reg_replace(registry, &replacement);
    if (code != ST_OK) return code;
    code = jrn_record_update(journal, &previous, &replacement);
    if (code != ST_OK) return code;
    snprintf(out, capacity, "OK UPDATED id=%s value=%" PRId64 " weight=%" PRId64 " score=%" PRId64,
             id, replacement.value, replacement.weight, dom_score(&replacement));
    return ST_OK;
}

StatusCode ops_remove(Registry *registry, JournalLog *journal,
                      const ParsedLine *parsed, char *out, size_t capacity) {
    static const char *const REQUIRED[] = {"id"};
    char id[ID_LIMIT + 1];
    Sample removed;
    Sample *current = NULL;
    StatusCode code = lex_ensure(parsed, REQUIRED, 1, NULL, 0);
    if (code != ST_OK) return code;
    code = lex_get_identifier(parsed, "id", ID_LIMIT, id, sizeof(id));
    if (code != ST_OK) return code;
    current = reg_find(registry, id);
    if (current == NULL) return ST_NOT_FOUND;
    removed = *current;
    code = reg_remove(registry, id);
    if (code != ST_OK) return code;
    code = jrn_record_remove(journal, &removed);
    if (code != ST_OK) return code;
    snprintf(out, capacity, "OK REMOVED id=%s", id);
    return ST_OK;
}

StatusCode ops_rollback(Registry *registry, JournalLog *journal,
                        const ParsedLine *parsed, char *out, size_t capacity) {
    static const char *const REQUIRED[] = {"n"};
    int64_t requested = 0;
    size_t available = 0;
    size_t undone = 0;
    StatusCode code = lex_ensure(parsed, REQUIRED, 1, NULL, 0);
    if (code != ST_OK) return code;
    code = lex_get_int(parsed, "n", 1, 100000, &requested);
    if (code != ST_OK) return code;
    available = jrn_length(journal);
    if (available == 0) return ST_EMPTY;
    if ((size_t)requested > available) return ST_ROLLBACK;
    undone = jrn_undo(journal, registry, (size_t)requested);
    snprintf(out, capacity, "OK ROLLBACK undone=%zu count=%zu", undone, reg_size(registry));
    return ST_OK;
}
