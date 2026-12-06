#include "app.h"

static void copy_text(char *dst, size_t cap, const char *src) {
    size_t n = strlen(src);
    if (n >= cap) {
        n = cap - 1;
    }
    memcpy(dst, src, n);
    dst[n] = '\0';
}

static void fill_frame(Frame *frame, const char *op, const char *vid,
                       int had_prev, const Verb *prev) {
    memset(frame, 0, sizeof(Frame));
    copy_text(frame->op, sizeof(frame->op), op);
    copy_text(frame->id, sizeof(frame->id), vid);
    frame->had_prev = had_prev;
    if (prev != NULL) {
        frame->prev = *prev;
    }
}

const char *add_verb(Store *store, const char *vid, const char *lang,
                     const char *inf, const char *group, const char *stem,
                     Frame *frame) {
    if (store_has(store, vid)) {
        return "ERR DUP";
    }
    Verb verb;
    memset(&verb, 0, sizeof(Verb));
    copy_text(verb.vid, sizeof(verb.vid), vid);
    copy_text(verb.lang, sizeof(verb.lang), lang);
    copy_text(verb.inf, sizeof(verb.inf), inf);
    copy_text(verb.group, sizeof(verb.group), group);
    copy_text(verb.stem, sizeof(verb.stem), stem);
    store_put(store, &verb);
    fill_frame(frame, "ADD", vid, 0, NULL);
    return NULL;
}

const char *set_field(Store *store, const char *vid, const char *key,
                      const char *value, Frame *frame) {
    Verb *verb = store_find(store, vid);
    if (verb == NULL) {
        return "ERR NOTFOUND";
    }
    fill_frame(frame, "SET", vid, 1, verb);
    if (strcmp(key, "stem") == 0) {
        copy_text(verb->stem, sizeof(verb->stem), value);
    } else if (strcmp(key, "inf") == 0) {
        copy_text(verb->inf, sizeof(verb->inf), value);
    } else if (strcmp(key, "group") == 0) {
        copy_text(verb->group, sizeof(verb->group), value);
    } else {
        return "ERR KEY";
    }
    return NULL;
}

const char *set_override(Store *store, const char *vid, const char *tense,
                         const char *person, const char *form, Frame *frame) {
    Verb *verb = store_find(store, vid);
    if (verb == NULL) {
        return "ERR NOTFOUND";
    }
    int ti = find_index(tense, TENSES, TENSE_COUNT);
    int pi = find_index(person, PERSONS, PERSON_COUNT);
    if (ti < 0 || pi < 0) {
        return "ERR ARG";
    }
    int slot = ti * PERSON_COUNT + pi;
    if (slot < 0 || slot >= OVR_SLOTS) {
        return "ERR ARG";
    }
    fill_frame(frame, "OVR", vid, 1, verb);
    copy_text(verb->ovr[slot], sizeof(verb->ovr[slot]), form);
    return NULL;
}

const char *delete_verb(Store *store, const char *vid, Frame *frame) {
    Verb *verb = store_find(store, vid);
    if (verb == NULL) {
        return "ERR NOTFOUND";
    }
    fill_frame(frame, "DEL", vid, 1, verb);
    store_remove(store, vid);
    return NULL;
}
