#include "app.h"

static void event_init(Event *ev, const char *eid, const char *src, int sev, int conf) {
    memset(ev, 0, sizeof(Event));
    snprintf(ev->eid, MAX_ID, "%s", eid);
    snprintf(ev->src, MAX_ID, "%s", src);
    ev->sev = sev;
    ev->conf = conf;
    ev->count = 1;
    ev->tag_n = 0;
}

void do_add(Store *store, char **tokens, int nt, char *out, int cap) {
    Event ev;
    if (nt != 5) {
        snprintf(out, (size_t)cap, "ERR SYNTAX");
        return;
    }
    if (!valid_id(tokens[1]) || !valid_id(tokens[2])) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    int sev = 0;
    int conf = 0;
    if (!parse_sev_conf(tokens[3], tokens[4], &sev, &conf)) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    if (store_get(store, tokens[1]) != NULL) {
        snprintf(out, (size_t)cap, "ERR EXISTS");
        return;
    }
    if (store_total(store) >= store->limit) {
        snprintf(out, (size_t)cap, "ERR LIMIT");
        return;
    }
    event_init(&ev, tokens[1], tokens[2], sev, conf);
    store_add(store, &ev);
    snprintf(out, (size_t)cap, "OK %s", tokens[1]);
}

void do_del(Store *store, History *history, char **tokens, int nt, char *out, int cap) {
    if (nt != 2) {
        snprintf(out, (size_t)cap, "ERR SYNTAX");
        return;
    }
    if (store_get(store, tokens[1]) == NULL) {
        snprintf(out, (size_t)cap, "ERR NOENT");
        return;
    }
    history_push(history, store);
    store_remove(store, tokens[1]);
    snprintf(out, (size_t)cap, "OK %s", tokens[1]);
}

void do_update(Store *store, History *history, char **tokens, int nt, char *out, int cap) {
    Event *ev = NULL;
    int sev = 0;
    int conf = 0;
    if (nt != 4) {
        snprintf(out, (size_t)cap, "ERR SYNTAX");
        return;
    }
    ev = store_get(store, tokens[1]);
    if (ev == NULL) {
        snprintf(out, (size_t)cap, "ERR NOENT");
        return;
    }
    if (!parse_sev_conf(tokens[2], tokens[3], &sev, &conf)) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    history_push(history, store);
    ev->sev = sev;
    ev->conf = conf;
    if (ev->count < 9) {
        ev->count += 1;
    }
    snprintf(out, (size_t)cap, "OK %s", ev->eid);
}

void do_tag(Store *store, char **tokens, int nt, char *out, int cap) {
    Event *ev = NULL;
    int i = 0;
    bool found = false;
    if (nt != 3) {
        snprintf(out, (size_t)cap, "ERR SYNTAX");
        return;
    }
    ev = store_get(store, tokens[1]);
    if (ev == NULL) {
        snprintf(out, (size_t)cap, "ERR NOENT");
        return;
    }
    if (!valid_tag(tokens[2])) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    for (i = 0; i < ev->tag_n; i += 1) {
        if (strcmp(ev->tags[i], tokens[2]) == 0) {
            found = true;
            break;
        }
    }
    if (!found && ev->tag_n < MAX_TAGS) {
        snprintf(ev->tags[ev->tag_n], MAX_TAG, "%s", tokens[2]);
        ev->tag_n += 1;
    }
    snprintf(out, (size_t)cap, "OK tags=%d", ev->tag_n);
}

void do_batch(Store *store, History *history, char **tokens, int nt, char *out, int cap) {
    Event *matched[MAX_EVENTS];
    int k = 0;
    int changed = 0;
    int i = 0;
    bool rise = false;
    if (nt != 4) {
        snprintf(out, (size_t)cap, "ERR SYNTAX");
        return;
    }
    if (strcmp(tokens[1], "rise") == 0) {
        rise = true;
    } else if (strcmp(tokens[1], "fall") != 0) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    if (!parse_int(tokens[3], &k) || k <= 0) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    if (!valid_id(tokens[2])) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    history_push(history, store);
    int count = query_by_source(store, matched, MAX_EVENTS, tokens[2]);
    for (i = 0; i < count; i += 1) {
        Event *ev = matched[i];
        int conf = rise ? ev->conf + k : ev->conf - k;
        if (conf < 0) {
            conf = 0;
        }
        if (conf > 100) {
            conf = 100;
        }
        if (conf != ev->conf) {
            ev->conf = conf;
        }
        if (ev->count < 9) {
            ev->count += 1;
        }
        changed += 1;
    }
    snprintf(out, (size_t)cap, "OK %d", changed);
}
