#include "common.h"

StatusCode ops_register(Registry *registry, Journal *journal,
                        const LexRequest *request) {
    static const char *allowed[] = {
        "title", "lang", "topic", "score", "status", "tag"};
    char title[NOTE_TEXT];
    char lang[NOTE_TEXT];
    char topic[NOTE_TEXT];
    char status[NOTE_TEXT];
    char tag[NOTE_TEXT];
    int64_t score = 0;
    int64_t id;
    RegistrySnapshot snapshot;
    Note note;
    StatusCode code;
    if (!lex_check_keys(request, allowed, 6)) {
        return ST_BAD_ARG;
    }
    code = lex_text_field(request, "title", true, "", title);
    if (code != ST_OK) return code;
    code = lex_text_field(request, "topic", true, "", topic);
    if (code != ST_OK) return code;
    code = lex_text_field(request, "lang", true, "", lang);
    if (code != ST_OK) return code;
    code = lex_text_field(request, "tag", false, "general", tag);
    if (code != ST_OK) return code;
    code = lex_text_field(request, "status", false, "draft", status);
    if (code != ST_OK) return code;
    code = lex_int_field(request, "score", 0, 100, true, 0, &score);
    if (code != ST_OK) return code;
    if (!dom_is_lang(lang) || !dom_is_status(status)) {
        return ST_BAD_ARG;
    }
    if (!reg_snapshot(registry, &snapshot)) {
        return ST_BAD_ARG;
    }
    jrn_record(journal, &snapshot);
    id = reg_allocate_id(registry);
    dom_fill_note(&note, id, title, lang, topic, (int)score, status, tag);
    if (!reg_add(registry, &note)) {
        return ST_BAD_ARG;
    }
    printf("OK id=%" PRId64 "\n", id);
    return ST_OK;
}

StatusCode ops_update(Registry *registry, Journal *journal,
                      const LexRequest *request) {
    static const char *allowed[] = {
        "id", "title", "lang", "topic", "score", "status", "tag"};
    static const char *mutable_keys[] = {
        "title", "lang", "topic", "score", "status", "tag"};
    const Note *live;
    Note candidate;
    RegistrySnapshot snapshot;
    int64_t id = 0;
    int64_t score = 0;
    char title[NOTE_TEXT];
    char lang[NOTE_TEXT];
    char topic[NOTE_TEXT];
    char status[NOTE_TEXT];
    char tag[NOTE_TEXT];
    int index;
    bool changed = false;
    StatusCode code;
    if (!lex_check_keys(request, allowed, 7)) {
        return ST_BAD_ARG;
    }
    code = lex_int_field(request, "id", 1, NOTE_SAFE_MAX, true, 0, &id);
    if (code != ST_OK) return code;
    live = reg_get(registry, id);
    if (live == NULL) return ST_NOT_FOUND;
    for (index = 0; index < 6; index++) {
        if (lex_find(request, mutable_keys[index]) != NULL) {
            changed = true;
        }
    }
    if (!changed) return ST_BAD_ARG;
    code = lex_text_field(request, "title", false, live->title, title);
    if (code != ST_OK) return code;
    code = lex_text_field(request, "topic", false, live->topic, topic);
    if (code != ST_OK) return code;
    code = lex_text_field(request, "lang", false, live->lang, lang);
    if (code != ST_OK) return code;
    code = lex_text_field(request, "tag", false, live->tag, tag);
    if (code != ST_OK) return code;
    code = lex_text_field(request, "status", false, live->status, status);
    if (code != ST_OK) return code;
    code = lex_int_field(request, "score", 0, 100, false, live->score, &score);
    if (code != ST_OK) return code;
    if (!dom_is_lang(lang) || !dom_is_status(status)) {
        return ST_BAD_ARG;
    }
    if (!dom_can_transition(live->status, status)) {
        return ST_STATE;
    }
    if (!reg_snapshot(registry, &snapshot)) {
        return ST_BAD_ARG;
    }
    jrn_record(journal, &snapshot);
    candidate = *live;
    snprintf(candidate.title, NOTE_TEXT, "%s", title);
    snprintf(candidate.topic, NOTE_TEXT, "%s", topic);
    snprintf(candidate.lang, NOTE_TEXT, "%s", lang);
    snprintf(candidate.tag, NOTE_TEXT, "%s", tag);
    snprintf(candidate.status, NOTE_TEXT, "%s", status);
    candidate.score = (int)score;
    candidate.rev++;
    reg_replace(registry, &candidate);
    printf("OK id=%" PRId64 " rev=%d\n", candidate.id, candidate.rev);
    return ST_OK;
}

StatusCode ops_remove(Registry *registry, Journal *journal,
                      const LexRequest *request) {
    static const char *allowed[] = {"id"};
    const Note *live;
    RegistrySnapshot snapshot;
    int64_t id = 0;
    int64_t removed_id;
    StatusCode code;
    if (!lex_check_keys(request, allowed, 1)) {
        return ST_BAD_ARG;
    }
    code = lex_int_field(request, "id", 1, NOTE_SAFE_MAX, true, 0, &id);
    if (code != ST_OK) return code;
    live = reg_get(registry, id);
    if (live == NULL) return ST_NOT_FOUND;
    removed_id = live->id;
    if (!reg_snapshot(registry, &snapshot)) {
        return ST_BAD_ARG;
    }
    jrn_record(journal, &snapshot);
    reg_remove(registry, removed_id);
    printf("OK removed=%" PRId64 "\n", removed_id);
    return ST_OK;
}

StatusCode ops_rollback(Registry *registry, Journal *journal,
                        const LexRequest *request) {
    static const char *allowed[] = {"steps"};
    int64_t steps = 1;
    int history = 0;
    StatusCode code;
    if (!lex_check_keys(request, allowed, 1)) {
        return ST_BAD_ARG;
    }
    code = lex_int_field(request, "steps", 1, 64, false, 1, &steps);
    if (code != ST_OK) return code;
    code = jrn_rollback(journal, (int)steps, registry, &history);
    if (code != ST_OK) return code;
    printf("OK rolled=%" PRId64 " history=%d\n", steps, history);
    return ST_OK;
}
