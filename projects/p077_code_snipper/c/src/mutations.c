#include "app.h"

static int field_known(const char *field) {
    return strcmp(field, "lang") == 0 || strcmp(field, "tags") == 0 ||
           strcmp(field, "title") == 0 || strcmp(field, "body") == 0;
}

const char *mut_add(Store *store, History *history, const char *sid, const char *lang,
                    const char *tags_text, const char *title, const char *body_text,
                    int *lines_out) {
    if (store_has(store, sid)) {
        return "DUP_ID";
    }
    if (store_is_full(store)) {
        return "FULL";
    }
    Snippet fresh;
    memset(&fresh, 0, sizeof(fresh));
    char parsed_tags[MAX_TAGS][MAX_TAG_LEN + 1];
    int tag_count = 0;
    if (!parse_tags(tags_text, parsed_tags, &tag_count)) {
        return "TAGS";
    }
    if (!valid_title(title)) {
        return "TITLE";
    }
    if (!decode_body(body_text, fresh.body, &fresh.body_count)) {
        return "BODY";
    }
    strcpy(fresh.id, sid);
    strcpy(fresh.lang, lang);
    for (int i = 0; i < tag_count; i++) {
        strcpy(fresh.tags[i], parsed_tags[i]);
    }
    fresh.tag_count = tag_count;
    strcpy(fresh.title, title);
    fresh.revs = 1;
    store_put(store, &fresh);
    history_record_add(history, sid);
    *lines_out = fresh.body_count;
    return NULL;
}

const char *mut_update(Store *store, History *history, const char *sid, const char *field,
                       const char *value, char *field_out) {
    Snippet *snippet = store_get(store, sid);
    if (snippet == NULL) {
        return "NO_ID";
    }
    if (!field_known(field)) {
        return "FIELD";
    }
    Snippet before;
    snippet_copy(&before, snippet);
    strcpy(field_out, field);
    if (strcmp(field, "lang") == 0) {
        if (!valid_lang(value)) {
            return "LANG";
        }
        strcpy(snippet->lang, value);
    } else if (strcmp(field, "tags") == 0) {
        char parsed[MAX_TAGS][MAX_TAG_LEN + 1];
        int tag_count = 0;
        if (!parse_tags(value, parsed, &tag_count)) {
            return "TAGS";
        }
        for (int i = 0; i < tag_count; i++) {
            strcpy(snippet->tags[i], parsed[i]);
        }
        snippet->tag_count = tag_count;
    } else if (strcmp(field, "title") == 0) {
        if (!valid_title(value)) {
            return "TITLE";
        }
        strcpy(snippet->title, value);
    } else {
        char body[MAX_BODY_LINES][MAX_BODY_LINE_LEN + 1];
        int body_count = 0;
        if (!decode_body(value, body, &body_count)) {
            return "BODY";
        }
        for (int i = 0; i < body_count; i++) {
            strcpy(snippet->body[i], body[i]);
        }
        snippet->body_count = body_count;
    }
    snippet->revs = before.revs + 1;
    history_record_update(history, sid, &before);
    return NULL;
}

const char *mut_delete(Store *store, History *history, const char *sid) {
    Snippet *snippet = store_get(store, sid);
    if (snippet == NULL) {
        return "NO_ID";
    }
    Snippet before;
    snippet_copy(&before, snippet);
    store_remove(store, sid, NULL);
    history_record_delete(history, sid, &before);
    return NULL;
}
