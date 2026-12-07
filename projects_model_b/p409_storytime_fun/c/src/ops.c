#include "common.h"

static bool key_allowed(const char *command, const char *key) {
    if (strcmp(command, "REGISTER") == 0) {
        return strcmp(key, "id") == 0 || strcmp(key, "title") == 0
            || strcmp(key, "theme") == 0 || strcmp(key, "pages") == 0
            || strcmp(key, "min_age") == 0 || strcmp(key, "max_age") == 0;
    }
    if (strcmp(command, "UPDATE") == 0) {
        return strcmp(key, "id") == 0 || strcmp(key, "field") == 0
            || strcmp(key, "value") == 0;
    }
    if (strcmp(command, "REMOVE") == 0 || strcmp(command, "INSPECT") == 0) {
        return strcmp(key, "id") == 0;
    }
    if (strcmp(command, "RATE") == 0) {
        return strcmp(key, "id") == 0 || strcmp(key, "stars") == 0;
    }
    if (strcmp(command, "ROLLBACK") == 0) return strcmp(key, "n") == 0;
    if (strcmp(command, "FILTER") == 0) {
        return strcmp(key, "theme") == 0 || strcmp(key, "min_pages") == 0
            || strcmp(key, "max_pages") == 0 || strcmp(key, "age") == 0
            || strcmp(key, "status") == 0;
    }
    if (strcmp(command, "LEADERBOARD") == 0) return strcmp(key, "limit") == 0;
    return false;
}

bool ops_accepted_keys(const char *command, const Pair *pairs, int count) {
    if (strcmp(command, "REPORT") == 0 || strcmp(command, "EXIT") == 0) {
        return count == 0;
    }
    if (strcmp(command, "REGISTER") != 0 && strcmp(command, "UPDATE") != 0
        && strcmp(command, "REMOVE") != 0 && strcmp(command, "RATE") != 0
        && strcmp(command, "ROLLBACK") != 0 && strcmp(command, "FILTER") != 0
        && strcmp(command, "LEADERBOARD") != 0 && strcmp(command, "INSPECT") != 0) {
        return false;
    }
    for (int i = 0; i < count; i++) {
        if (!key_allowed(command, pairs[i].key)) return false;
    }
    return true;
}

int ops_register(Registry *registry, Journal *journal, const Pair *pairs, int count,
                 char *out, size_t cap) {
    const char *fields[] = {"id", "title", "theme", "pages", "min_age", "max_age"};
    for (int i = 0; i < 6; i++) {
        if (lex_missing(pairs, count, fields[i])) {
            snprintf(out, cap, "ERR BAD_ARG");
            return 0;
        }
    }
    int64_t pages = 0, min_age = 0, max_age = 0;
    if (!lex_parse_i64(lex_get(pairs, count, "pages"), &pages)
        || !lex_parse_i64(lex_get(pairs, count, "min_age"), &min_age)
        || !lex_parse_i64(lex_get(pairs, count, "max_age"), &max_age)) {
        snprintf(out, cap, "ERR BAD_ARG");
        return 0;
    }
    Story story;
    if (dom_build_story(&story, lex_get(pairs, count, "id"),
                        lex_get(pairs, count, "title"),
                        lex_get(pairs, count, "theme"), pages, min_age, max_age)
        != ST_OK) {
        snprintf(out, cap, "ERR BAD_ARG");
        return 0;
    }
    if (reg_find(registry, story.story_id) != NULL) {
        snprintf(out, cap, "ERR CONFLICT");
        return 0;
    }
    reg_add(registry, &story);
    jrn_record(journal, "REGISTER", story.story_id, &story, false, &story);
    snprintf(out, cap, "OK REGISTER id=%s total=%d", story.story_id, reg_count(registry));
    return 1;
}

int ops_update(Registry *registry, Journal *journal, const Pair *pairs, int count,
               char *out, size_t cap) {
    if (lex_missing(pairs, count, "id") || lex_missing(pairs, count, "field")
        || lex_missing(pairs, count, "value")) {
        snprintf(out, cap, "ERR BAD_ARG");
        return 0;
    }
    const char *id = lex_get(pairs, count, "id");
    const char *field = lex_get(pairs, count, "field");
    const char *raw = lex_get(pairs, count, "value");
    Story *found = reg_find(registry, id);
    if (found == NULL) {
        snprintf(out, cap, "ERR NOT_FOUND");
        return 0;
    }
    Story before = *found;
    Story updated;
    if (dom_update_story(&before, field, raw, &updated) != ST_OK) {
        snprintf(out, cap, "ERR BAD_ARG");
        return 0;
    }
    jrn_record(journal, "UPDATE", id, &before, true, &updated);
    reg_add(registry, &updated);
    snprintf(out, cap, "OK UPDATE id=%s field=%s value=%s", id, field, raw);
    return 1;
}

int ops_remove(Registry *registry, Journal *journal, const Pair *pairs, int count,
               char *out, size_t cap) {
    if (lex_missing(pairs, count, "id")) {
        snprintf(out, cap, "ERR BAD_ARG");
        return 0;
    }
    const char *id = lex_get(pairs, count, "id");
    Story removed;
    if (!reg_remove(registry, id, &removed)) {
        snprintf(out, cap, "ERR NOT_FOUND");
        return 0;
    }
    jrn_record(journal, "REMOVE", id, &removed, true, &removed);
    snprintf(out, cap, "OK REMOVE id=%s total=%d", id, reg_count(registry));
    return 1;
}

int ops_rate(Registry *registry, Journal *journal, const Pair *pairs, int count,
             char *out, size_t cap) {
    if (lex_missing(pairs, count, "id") || lex_missing(pairs, count, "stars")) {
        snprintf(out, cap, "ERR BAD_ARG");
        return 0;
    }
    const char *id = lex_get(pairs, count, "id");
    Story *found = reg_find(registry, id);
    if (found == NULL) {
        snprintf(out, cap, "ERR NOT_FOUND");
        return 0;
    }
    int64_t stars = 0;
    if (!lex_parse_i64(lex_get(pairs, count, "stars"), &stars)) {
        snprintf(out, cap, "ERR BAD_ARG");
        return 0;
    }
    Story before = *found;
    Story updated;
    if (dom_add_rating(&before, stars, &updated) != ST_OK) {
        snprintf(out, cap, "ERR BAD_ARG");
        return 0;
    }
    jrn_record(journal, "RATE", id, &before, true, &updated);
    reg_add(registry, &updated);
    snprintf(out, cap, "OK RATE id=%s stars=%" PRId64 " score=%" PRId64
             " ratings=%" PRId64, id, stars, dom_score(&updated),
             updated.rating_count);
    return 1;
}

int ops_rollback(Registry *registry, Journal *journal, const Pair *pairs, int count,
                 char *out, size_t cap) {
    if (lex_missing(pairs, count, "n")) {
        snprintf(out, cap, "ERR BAD_ARG");
        return 0;
    }
    int64_t steps = 0;
    if (!lex_parse_i64(lex_get(pairs, count, "n"), &steps) || steps < 1) {
        snprintf(out, cap, "ERR BAD_ARG");
        return 0;
    }
    if (!jrn_undo(journal, registry, steps)) {
        snprintf(out, cap, "ERR EMPTY");
        return 0;
    }
    snprintf(out, cap, "OK ROLLBACK n=%" PRId64 " active=%d", steps,
             reg_count(registry));
    return 1;
}
