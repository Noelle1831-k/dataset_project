#include "core.h"

#include <stdio.h>
#include <string.h>

#include "algo.h"
#include "util.h"

static int is_id(const char *tok) {
    if (tok == NULL || strlen(tok) > MAX_ID_LEN) {
        return 0;
    }
    for (int i = 0; tok[i] != '\0'; i++) {
        char c = tok[i];
        int ok = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_' ||
                 c == '.' || c == '-';
        if (!ok) {
            return 0;
        }
    }
    return tok[0] != '\0';
}

static int is_tag(const char *tok) {
    if (tok == NULL || strlen(tok) > MAX_TAG_LEN) {
        return 0;
    }
    if (tok[0] < 'a' || tok[0] > 'z') {
        return 0;
    }
    for (int i = 1; tok[i] != '\0'; i++) {
        char c = tok[i];
        if (!((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_')) {
            return 0;
        }
    }
    return 1;
}

void store_init(Store *store) {
    store->count = 0;
    store->hist_count = 0;
}

Event *store_get(Store *store, const char *eid) {
    for (int i = 0; i < store->count; i++) {
        if (strcmp(store->events[i].eid, eid) == 0) {
            return &store->events[i];
        }
    }
    return NULL;
}

int store_add(Store *store, const char *eid, const char *src, int sev, int conf) {
    if (store->count >= MAX_EVENTS) {
        return 0;
    }
    Event *ev = &store->events[store->count];
    snprintf(ev->eid, sizeof(ev->eid), "%s", eid);
    snprintf(ev->src, sizeof(ev->src), "%s", src);
    ev->sev = sev;
    ev->conf = conf;
    ev->count = 1;
    ev->ntags = 0;
    store->count += 1;
    return 1;
}

int store_remove(Store *store, const char *eid) {
    for (int i = 0; i < store->count; i++) {
        if (strcmp(store->events[i].eid, eid) != 0) {
            continue;
        }
        for (int j = i; j + 1 < store->count; j++) {
            store->events[j] = store->events[j + 1];
        }
        store->count -= 1;
        return 1;
    }
    return 0;
}

int store_snapshot(Store *store) {
    if (store->hist_count >= HISTORY_CAP) {
        for (int i = 0; i + 1 < store->hist_count; i++) {
            store->history[i] = store->history[i + 1];
        }
        store->hist_count -= 1;
    }
    Snapshot *snap = &store->history[store->hist_count];
    snap->total = store->count;
    for (int i = 0; i < store->count; i++) {
        snap->items[i] = store->events[i];
    }
    store->hist_count += 1;
    return store->hist_count;
}

int store_restore(Store *store, int *restored) {
    if (store->hist_count <= 0) {
        *restored = 0;
        return 0;
    }
    store->hist_count -= 1;
    Snapshot *snap = &store->history[store->hist_count];
    store->count = snap->total;
    for (int i = 0; i < snap->total; i++) {
        store->events[i] = snap->items[i];
    }
    *restored = store->count;
    return 1;
}

int run_tag(Store *store, const char *eid, const char *tag, size_t cap, char *out) {
    Event *ev = store_get(store, eid);
    if (ev == NULL) {
        snprintf(out, cap, "ERR NOENT");
        return 1;
    }
    if (!is_tag(tag)) {
        snprintf(out, cap, "ERR ARG");
        return 1;
    }
    int dup = 0;
    for (int i = 0; i < ev->ntags && !dup; i++) {
        dup = strcmp(ev->tags[i], tag) == 0;
    }
    if (!dup) {
        if (ev->ntags >= MAX_TAGS) {
            snprintf(out, cap, "ERR FULL");
            return 1;
        }
        snprintf(ev->tags[ev->ntags], sizeof(ev->tags[0]), "%s", tag);
        ev->ntags += 1;
    }
    snprintf(out, cap, "OK tags=%d", ev->ntags);
    return 1;
}

int run_rank(Store *store, const char *arg, size_t cap, char *out) {
    int ok = 0;
    int ms = parse_int(arg, &ok);
    if (!ok || ms < 1 || ms > 5) {
        snprintf(out, cap, "ERR ARG");
        return 1;
    }
    static RankRow rows[MAX_EVENTS];
    int nrows = ranked(store->events, store->count, ms, rows, MAX_EVENTS);
    char buf[64];
    int used = snprintf(out, cap, "RANK %d %d", ms, nrows);
    for (int i = 0; i < nrows; i++) {
        if (used < 0 || (size_t)used >= cap) {
            break;
        }
        fmt_double(rows[i].score, buf, (int)sizeof(buf));
        used += snprintf(out + used, cap - (size_t)used, "\n%s:%s", store->events[rows[i].idx].eid, buf);
    }
    return 1;
}

int run_stats(Store *store, size_t cap, char *out) {
    Stats st = aggregate(store->events, store->count);
    char a[64];
    char b[64];
    char c[64];
    fmt_double(st.avg, a, (int)sizeof(a));
    fmt_double(st.max_score, b, (int)sizeof(b));
    fmt_double(st.min_score, c, (int)sizeof(c));
    snprintf(out, cap, "STATS n=%d avg=%s max=%s min=%s src=%d", st.n, a, b, c, st.srcs);
    return 1;
}

static int valid_rating(const char *sv, const char *cf) {
    int oks = 0;
    int okc = 0;
    int sev = parse_int(sv, &oks);
    int conf = parse_int(cf, &okc);
    return oks && okc && sev >= 1 && sev <= 5 && conf >= 0 && conf <= 100;
}

int run_line(Store *store, const char *line, char *out, int cap) {
    char parts[8][MAX_ID_LEN + 8];
    int np = split_line(line, parts, 8);
    if (np <= 0) {
        return 0;
    }
    const char *cmd = parts[0];
    size_t sz = (size_t)cap;
    if (strcmp(cmd, "ADD") == 0) {
        if (np != 5) {
            snprintf(out, sz, "ERR SYNTAX");
            return 1;
        }
        if (!is_id(parts[1]) || !is_id(parts[2]) || !valid_rating(parts[3], parts[4])) {
            snprintf(out, sz, "ERR ARG");
            return 1;
        }
        if (store_get(store, parts[1]) != NULL) {
            snprintf(out, sz, "ERR EXISTS");
        } else if (store->count >= EVENT_LIMIT) {
            snprintf(out, sz, "ERR LIMIT");
        } else {
            int oks = 0;
            store_add(store, parts[1], parts[2], parse_int(parts[3], &oks), parse_int(parts[4], &oks));
            snprintf(out, sz, "OK %s", parts[1]);
        }
        return 1;
    }
    if (strcmp(cmd, "DEL") == 0 || strcmp(cmd, "UNDO") == 0) {
        int is_undo = cmd[0] == 'U';
        int restored = 0;
        if (np != (is_undo ? 1 : 2)) {
            snprintf(out, sz, "ERR SYNTAX");
        } else if (!is_undo && store_get(store, parts[1]) == NULL) {
            snprintf(out, sz, "ERR NOENT");
        } else if (is_undo && !store_restore(store, &restored)) {
            snprintf(out, sz, "ERR EMPTY");
        } else if (!is_undo) {
            store_snapshot(store);
            store_remove(store, parts[1]);
            snprintf(out, sz, "OK %s", parts[1]);
        } else {
            snprintf(out, sz, "OK %d", restored);
        }
        return 1;
    }
    if (strcmp(cmd, "UPDATE") == 0) {
        Event *ev = np == 4 ? store_get(store, parts[1]) : NULL;
        if (np != 4) {
            snprintf(out, sz, "ERR SYNTAX");
        } else if (ev == NULL) {
            snprintf(out, sz, "ERR NOENT");
        } else if (!valid_rating(parts[2], parts[3])) {
            snprintf(out, sz, "ERR ARG");
        } else {
            int ok = 0;
            store_snapshot(store);
            ev->sev = parse_int(parts[2], &ok);
            ev->conf = parse_int(parts[3], &ok);
            bump_count(ev);
            snprintf(out, sz, "OK %s", ev->eid);
        }
        return 1;
    }
    if (strcmp(cmd, "TAG") == 0) {
        return np == 3 ? run_tag(store, parts[1], parts[2], sz, out) : snprintf(out, sz, "ERR SYNTAX");
    }
    if (strcmp(cmd, "RANK") == 0) {
        return np == 2 ? run_rank(store, parts[1], sz, out) : snprintf(out, sz, "ERR SYNTAX");
    }
    if (strcmp(cmd, "STATS") == 0) {
        return np == 1 ? run_stats(store, sz, out) : snprintf(out, sz, "ERR SYNTAX");
    }
    if (strcmp(cmd, "SCORE") == 0 || strcmp(cmd, "BATCH") == 0) {
        int is_score = cmd[0] == 'S';
        int ok = 0;
        Event *ev = is_score && np == 2 ? store_get(store, parts[1]) : NULL;
        int k = is_score ? 0 : parse_int(np == 4 ? parts[3] : "", &ok);
        int mode = is_score || np != 4 ? 1 : (strcmp(parts[1], "rise") == 0 ? 1 : (strcmp(parts[1], "fall") == 0 ? -1 : 0));
        if (np != (is_score ? 2 : 4)) {
            snprintf(out, sz, "ERR SYNTAX");
        } else if (!is_score && (mode == 0 || !ok || k <= 0 || !is_id(parts[2]))) {
            snprintf(out, sz, "ERR ARG");
        } else if (is_score && ev == NULL) {
            snprintf(out, sz, "ERR NOENT");
        } else if (is_score) {
            int counts[MAX_EVENTS];
            double scores[MAX_EVENTS];
            static char keys[MAX_EVENTS][MAX_ID_LEN + 1];
            char buf[64];
            score_table(store->events, store->count, scores, counts, keys);
            snprintf(out, sz, "SCORE %s %s %s", ev->eid, fmt_double(scores[ev - store->events], buf, 64),
                     level_of(scores[ev - store->events]));
        } else {
            store_snapshot(store);
            snprintf(out, sz, "OK %d", apply_batch(store->events, store->count, parts[1], parts[2], k));
        }
        return 1;
    }
    if (strcmp(cmd, "BATCH") == 0) {
        int ok = 0;
        int k = parse_int(np == 4 ? parts[3] : "", &ok);
        int mode = np == 4 ? (strcmp(parts[1], "rise") == 0 ? 1 : (strcmp(parts[1], "fall") == 0 ? -1 : 0)) : 0;
        if (np != 4) {
            snprintf(out, sz, "ERR SYNTAX");
        } else if (mode == 0 || !ok || k <= 0 || !is_id(parts[2])) {
            snprintf(out, sz, "ERR ARG");
        } else {
            store_snapshot(store);
            int n = apply_batch(store->events, store->count, parts[1], parts[2], k);
            snprintf(out, sz, "OK %d", n);
        }
        return 1;
    }
    snprintf(out, sz, "ERR SYNTAX");
    return 1;
}

int read_line(char *buf, int cap, int *eof_flag) {
    int ch = 0;
    int len = 0;
    *eof_flag = 0;
    while ((ch = fgetc(stdin)) != EOF && ch != '\n') {
        if (len < cap - 1) {
            buf[len] = (char)ch;
            len += 1;
        }
    }
    if (ch == EOF) {
        *eof_flag = 1;
    }
    while (len > 0 && (buf[len - 1] == '\r' || buf[len - 1] == '\n')) {
        len -= 1;
    }
    buf[len] = '\0';
    return len;
}
