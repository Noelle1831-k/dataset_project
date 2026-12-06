#include "app.h"

static void fail_msg(const char *code, char *out) {
    snprintf(out, MSG_MAX, "ERR %s", code);
}

void add_article(Store *st, History *h, const char *aid, const char *topic,
                 const char *source, int score, int words, int marked, char *out) {
    Article art;
    Record rec;
    if (store_has(st, aid)) {
        fail_msg("DUP", out);
        return;
    }
    memset(&art, 0, sizeof(art));
    copy_str(art.aid, aid, FIELD_MAX);
    copy_str(art.topic, topic, FIELD_MAX);
    copy_str(art.source, source, FIELD_MAX);
    art.score = score;
    art.words = words;
    art.bookmarked = marked;
    if (!store_insert(st, &art)) {
        fail_msg("RANGE", out);
        return;
    }
    memset(&rec, 0, sizeof(rec));
    copy_str(rec.kind, "ADD", 8);
    copy_str(rec.aid, aid, FIELD_MAX);
    history_push(h, &rec);
    snprintf(out, MSG_MAX, "OK ADDED %s", aid);
}

void update_article(Store *st, History *h, const char *aid, int score, int words, char *out) {
    Article *art = store_get(st, aid);
    Record rec;
    if (art == NULL) {
        fail_msg("NOENT", out);
        return;
    }
    memset(&rec, 0, sizeof(rec));
    copy_str(rec.kind, "UPDATE", 8);
    copy_str(rec.aid, aid, FIELD_MAX);
    rec.num1 = art->score;
    rec.num2 = art->words;
    history_push(h, &rec);
    art->score = score;
    art->words = words;
    snprintf(out, MSG_MAX, "OK UPDATE %s %d", aid, relevance(st, art));
}

void delete_article(Store *st, History *h, const char *aid, char *out) {
    Article removed;
    Record rec;
    memset(&removed, 0, sizeof(removed));
    if (!store_remove(st, aid, &removed)) {
        fail_msg("NOENT", out);
        return;
    }
    memset(&rec, 0, sizeof(rec));
    copy_str(rec.kind, "DEL", 8);
    copy_str(rec.aid, aid, FIELD_MAX);
    rec.has_art = 1;
    rec.art = removed;
    history_push(h, &rec);
    snprintf(out, MSG_MAX, "OK DEL %s", aid);
}

void set_bookmark(Store *st, History *h, const char *aid, int flag, char *out) {
    Article *art = store_get(st, aid);
    Record rec;
    int old = 0;
    if (art == NULL) {
        fail_msg("NOENT", out);
        return;
    }
    old = art->bookmarked;
    if (old != flag) {
        memset(&rec, 0, sizeof(rec));
        copy_str(rec.kind, "BOOK", 8);
        copy_str(rec.aid, aid, FIELD_MAX);
        rec.num1 = old;
        history_push(h, &rec);
        art->bookmarked = flag;
        if (flag) {
            st->bookmark_count += 1;
        } else {
            st->bookmark_count -= 1;
        }
    }
    snprintf(out, MSG_MAX, "OK BOOK %s %d", aid, art->bookmarked);
}

void set_preference(Store *st, History *h, const char *kind, const char *key, int weight, char *out) {
    Record rec;
    int old = 0;
    int had = 0;
    memset(&rec, 0, sizeof(rec));
    if (strcmp(kind, "T") == 0) {
        had = store_set_topic_weight(st, key, weight, &old);
        rec.num2 = 1;
    } else {
        had = store_set_source_weight(st, key, weight, &old);
        rec.num2 = 2;
    }
    copy_str(rec.kind, "PREF", 8);
    copy_str(rec.key, key, FIELD_MAX);
    rec.has_old = had;
    rec.old_val = old;
    history_push(h, &rec);
    snprintf(out, MSG_MAX, "OK PREF %s %d", key, weight);
}

void drop_preference(Store *st, History *h, const char *kind, const char *key, char *out) {
    Record rec;
    int old = 0;
    int dropped = 0;
    memset(&rec, 0, sizeof(rec));
    if (strcmp(kind, "T") == 0) {
        dropped = store_drop_topic_weight(st, key, &old);
        rec.num2 = 1;
    } else {
        dropped = store_drop_source_weight(st, key, &old);
        rec.num2 = 2;
    }
    if (!dropped) {
        fail_msg("NOENT", out);
        return;
    }
    copy_str(rec.kind, "DROP", 8);
    copy_str(rec.key, key, FIELD_MAX);
    rec.has_old = 1;
    rec.old_val = old;
    history_push(h, &rec);
    snprintf(out, MSG_MAX, "OK DROP %s", key);
}

int replay_record(Store *st, const Record *rec) {
    Article removed;
    Article *art = NULL;
    int old = 0;
    if (strcmp(rec->kind, "ADD") == 0) {
        memset(&removed, 0, sizeof(removed));
        store_remove(st, rec->aid, &removed);
        return 1;
    }
    if (strcmp(rec->kind, "DEL") == 0) {
        store_insert(st, &rec->art);
        return 1;
    }
    if (strcmp(rec->kind, "UPDATE") == 0) {
        art = store_get(st, rec->aid);
        if (art == NULL) {
            return 0;
        }
        art->score = rec->num1;
        art->words = rec->num2;
        return 1;
    }
    if (strcmp(rec->kind, "BOOK") == 0) {
        art = store_get(st, rec->aid);
        if (art == NULL) {
            return 0;
        }
        if (art->bookmarked != rec->num1) {
            art->bookmarked = rec->num1;
            if (rec->num1) {
                st->bookmark_count += 1;
            } else {
                st->bookmark_count -= 1;
            }
        }
        return 1;
    }
    if (strcmp(rec->kind, "PREF") == 0) {
        if (rec->num2 == 1) {
            if (!rec->has_old) {
                store_drop_topic_weight(st, rec->key, &old);
            } else {
                store_set_topic_weight(st, rec->key, rec->old_val, &old);
            }
        } else if (!rec->has_old) {
            store_drop_source_weight(st, rec->key, &old);
        } else {
            store_set_source_weight(st, rec->key, rec->old_val, &old);
        }
        return 1;
    }
    if (strcmp(rec->kind, "DROP") == 0) {
        if (rec->num2 == 1) {
            store_set_topic_weight(st, rec->key, rec->old_val, &old);
        } else {
            store_set_source_weight(st, rec->key, rec->old_val, &old);
        }
        return 1;
    }
    return 0;
}

void undo_steps(Store *st, History *h, int count, char *out) {
    Record taken[MAX_HISTORY];
    int got = 0;
    int applied = 0;
    int i = 0;
    if (!history_can_undo(h)) {
        fail_msg("EMPTY", out);
        return;
    }
    got = history_take(h, count, taken, MAX_HISTORY);
    for (i = 0; i < got; i += 1) {
        if (replay_record(st, &taken[i])) {
            applied += 1;
        }
    }
    snprintf(out, MSG_MAX, "OK UNDO %d", applied);
}
