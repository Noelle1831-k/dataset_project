#include "common.h"

static const char *const kLangOptions[4] = {"PY", "JS", "CPP", "C"};
static const int64_t kFieldLow[4] = {1, 0, 0, 0};
static const int64_t kFieldHigh[4] = {2000000000LL, 1000000000LL, 12, 32};

static void ops_lower(char *dst, size_t cap, const char *src)
{
    size_t len = strlen(src);
    if (len >= cap) {
        len = cap - 1;
    }
    for (size_t i = 0; i < len; i++) {
        dst[i] = (char)tolower((unsigned char)src[i]);
    }
    dst[len] = '\0';
}

const char *ops_register(Registry *reg, Journal *journal, const Fields *fields,
                         StrList *lines)
{
    static const char *const allowed[6] = {"id", "lang", "time", "space", "loops", "depth"};
    const char *err = lex_reject_extra(fields, allowed, 6);
    const char *raw = NULL;
    int64_t rid = 0;
    int64_t time = 0;
    int64_t space = 0;
    int64_t loops = 0;
    int64_t depth = 0;
    char lang[8];
    if (err != NULL) {
        return err;
    }
    if ((err = lex_require(fields, "id", &raw)) != NULL) {
        return err;
    }
    if ((err = lex_decode_int(raw, 1, 99999, &rid)) != NULL) {
        return err;
    }
    if ((err = lex_require_choice(fields, "lang", kLangOptions, 4, lang, sizeof(lang))) != NULL) {
        return err;
    }
    if ((err = lex_require(fields, "time", &raw)) != NULL) {
        return err;
    }
    if ((err = lex_decode_int(raw, kFieldLow[0], kFieldHigh[0], &time)) != NULL) {
        return err;
    }
    if ((err = lex_require(fields, "space", &raw)) != NULL) {
        return err;
    }
    if ((err = lex_decode_int(raw, kFieldLow[1], kFieldHigh[1], &space)) != NULL) {
        return err;
    }
    if ((err = lex_require(fields, "loops", &raw)) != NULL) {
        return err;
    }
    if ((err = lex_decode_int(raw, kFieldLow[2], kFieldHigh[2], &loops)) != NULL) {
        return err;
    }
    if ((err = lex_require(fields, "depth", &raw)) != NULL) {
        return err;
    }
    if ((err = lex_decode_int(raw, kFieldLow[3], kFieldHigh[3], &depth)) != NULL) {
        return err;
    }
    if (reg_contains(reg, rid)) {
        return "DUPLICATE";
    }
    Record record;
    err = dom_build_record(&record, rid, lang, time, space, loops, depth, reg_next_seq(reg));
    if (err != NULL) {
        return err;
    }
    if (!reg_add(reg, &record)) {
        return "BAD_ARG";
    }
    jrn_push_register(journal, &record);
    reg_count_mutation(reg);
    char buffer[LINE_CAP];
    snprintf(buffer, sizeof(buffer),
             "OK REGISTER %" PRId64 " eff=%" PRId64 " class=%s seq=%" PRId64,
             rid, dom_efficiency(&record), dom_classify(record.time), record.seq);
    out_push(lines, buffer);
    return NULL;
}

const char *ops_update(Registry *reg, Journal *journal, const Fields *fields,
                       StrList *lines)
{
    static const char *const allowed[3] = {"id", "field", "value"};
    const char *err = lex_reject_extra(fields, allowed, 3);
    const char *raw = NULL;
    int64_t rid = 0;
    char name[VALUE_CAP];
    if (err != NULL) {
        return err;
    }
    if ((err = lex_require(fields, "id", &raw)) != NULL) {
        return err;
    }
    if ((err = lex_decode_int(raw, 1, 99999, &rid)) != NULL) {
        return err;
    }
    if ((err = lex_require(fields, "field", &raw)) != NULL) {
        return err;
    }
    ops_lower(name, sizeof(name), raw);
    int index = dom_field_index(name);
    if (index < 0) {
        return "IMMUTABLE";
    }
    Record *record = reg_get_mut(reg, rid);
    if (record == NULL) {
        return "NOT_FOUND";
    }
    int64_t value = 0;
    if ((err = lex_require(fields, "value", &raw)) != NULL) {
        return err;
    }
    if ((err = lex_decode_int(raw, kFieldLow[index], kFieldHigh[index], &value)) != NULL) {
        return err;
    }
    Record before = *record;
    if (index == 0) {
        record->time = value;
    } else if (index == 1) {
        record->space = value;
    } else if (index == 2) {
        record->loops = value;
    } else {
        record->depth = value;
    }
    jrn_push_update(journal, &before, record);
    reg_count_mutation(reg);
    char buffer[LINE_CAP];
    snprintf(buffer, sizeof(buffer), "OK UPDATE %" PRId64 " %s=%" PRId64 " eff=%" PRId64,
             rid, name, value, dom_efficiency(record));
    out_push(lines, buffer);
    return NULL;
}

const char *ops_remove(Registry *reg, Journal *journal, const Fields *fields,
                       StrList *lines)
{
    static const char *const allowed[1] = {"id"};
    const char *err = lex_reject_extra(fields, allowed, 1);
    const char *raw = NULL;
    int64_t rid = 0;
    if (err != NULL) {
        return err;
    }
    if ((err = lex_require(fields, "id", &raw)) != NULL) {
        return err;
    }
    if ((err = lex_decode_int(raw, 1, 99999, &rid)) != NULL) {
        return err;
    }
    const Record *found = reg_get(reg, rid);
    if (found == NULL) {
        return "NOT_FOUND";
    }
    Record before = *found;
    reg_remove(reg, rid);
    jrn_push_remove(journal, &before);
    reg_count_mutation(reg);
    char buffer[LINE_CAP];
    snprintf(buffer, sizeof(buffer), "OK REMOVE %" PRId64, rid);
    out_push(lines, buffer);
    return NULL;
}

const char *ops_rollback(Registry *reg, Journal *journal, const Fields *fields,
                         StrList *lines)
{
    static const char *const allowed[1] = {"n"};
    const char *err = lex_reject_extra(fields, allowed, 1);
    const char *raw = NULL;
    int64_t limit = 0;
    if (err != NULL) {
        return err;
    }
    if ((err = lex_require(fields, "n", &raw)) != NULL) {
        return err;
    }
    if ((err = lex_decode_int(raw, 1, 1000, &limit)) != NULL) {
        return err;
    }
    if (jrn_depth(journal) == 0) {
        return "JOURNAL_EMPTY";
    }
    int undone = jrn_rollback(journal, reg, (int)limit);
    char buffer[LINE_CAP];
    snprintf(buffer, sizeof(buffer), "OK ROLLBACK undone=%d size=%zu",
             undone, jrn_depth(journal));
    out_push(lines, buffer);
    return NULL;
}
