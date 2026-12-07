#include "app.h"

void cmd_add(Store *st, History *hist, char **args, int argc, char *out) {
    Clip clip;
    const char *code = NULL;
    int pos = 0;
    if (argc != 5) {
        set_err(out, "ARGS");
        return;
    }
    code = parse_record(args, argc, &clip);
    if (code != NULL) {
        set_err(out, code);
        return;
    }
    if (store_index(st, clip.id) >= 0) {
        set_err(out, "DUP");
        return;
    }
    hist_push(hist, st, "ADD", clip.id);
    pos = store_add(st, &clip);
    snprintf(out, OUT_SIZE, "OK %s %d", clip.id, pos);
}

void cmd_import(Store *st, History *hist, char **args, int argc, char *out) {
    int count = 0;
    long long total = 0;
    Clip pending[MAX_CLIPS];
    int pending_n = 0;
    int seen_n = 0;
    char seen[MAX_CLIPS][MAX_ID];
    if (argc < 1) {
        set_err(out, "ARGS");
        return;
    }
    if (!parse_uint(args[0], 0, 1000, &count)) {
        set_err(out, "NUM");
        return;
    }
    if (argc - 1 != count * 5) {
        set_err(out, "ARGS");
        return;
    }
    for (int i = 0; i < count; i += 1) {
        Clip clip;
        int off = 1 + i * 5;
        const char *code = parse_record(&args[off], 5, &clip);
        if (code != NULL) {
            set_err(out, code);
            return;
        }
        if (store_index(st, clip.id) >= 0) {
            set_err(out, "DUP");
            return;
        }
        for (int j = 0; j < seen_n; j += 1) {
            if (strcmp(seen[j], clip.id) == 0) {
                set_err(out, "DUP");
                return;
            }
        }
        snprintf(seen[seen_n], MAX_ID, "%s", clip.id);
        seen_n += 1;
        pending[pending_n] = clip;
        pending_n += 1;
    }
    char tagbuf[MAX_ID];
    snprintf(tagbuf, MAX_ID, "%d", count);
    hist_push(hist, st, "IMPORT", tagbuf);
    for (int i = 0; i < pending_n; i += 1) {
        store_add(st, &pending[i]);
        total += pending[i].dur;
    }
    snprintf(out, OUT_SIZE, "OK %d %lld", count, total);
}

void cmd_set(Store *st, History *hist, char **args, int argc, char *out) {
    int idx = 0;
    int value = 0;
    int ok = 0;
    if (argc != 3) {
        set_err(out, "ARGS");
        return;
    }
    if (!is_ident(args[0])) {
        set_err(out, "NUM");
        return;
    }
    idx = store_index(st, args[0]);
    if (idx < 0) {
        set_err(out, "NOTFOUND");
        return;
    }
    if (strcmp(args[1], "dur") == 0) {
        ok = parse_dur(args[2], &value);
    } else if (strcmp(args[1], "tier") == 0) {
        ok = parse_tier(args[2], &value);
    } else if (strcmp(args[1], "trans") == 0) {
        ok = parse_trans(args[2], &value);
    } else {
        set_err(out, "DOMAIN");
        return;
    }
    if (!ok) {
        set_err(out, "NUM");
        return;
    }
    hist_push(hist, st, "SET", args[0]);
    if (strcmp(args[1], "dur") == 0) {
        st->clips[idx].dur = value;
    } else if (strcmp(args[1], "tier") == 0) {
        st->clips[idx].tier = value;
    } else {
        st->clips[idx].trans = value;
    }
    st->version += 1;
    snprintf(out, OUT_SIZE, "OK %s %s %d", args[0], args[1], value);
}

void cmd_del(Store *st, History *hist, char **args, int argc, char *out) {
    if (argc != 1) {
        set_err(out, "ARGS");
        return;
    }
    if (store_index(st, args[0]) < 0) {
        set_err(out, "NOTFOUND");
        return;
    }
    hist_push(hist, st, "DEL", args[0]);
    store_remove(st, args[0]);
    snprintf(out, OUT_SIZE, "OK %s", args[0]);
}

void cmd_move(Store *st, History *hist, char **args, int argc, char *out) {
    int pos = 0;
    int result = 0;
    if (argc != 2) {
        set_err(out, "ARGS");
        return;
    }
    if (!parse_uint(args[1], 0, 100000, &pos)) {
        set_err(out, "NUM");
        return;
    }
    if (store_index(st, args[0]) < 0) {
        set_err(out, "NOTFOUND");
        return;
    }
    if (st->count == 0 || pos >= st->count) {
        set_err(out, "DOMAIN");
        return;
    }
    hist_push(hist, st, "MOVE", args[0]);
    result = store_move(st, args[0], pos);
    if (result < 0) {
        set_err(out, "DOMAIN");
        return;
    }
    snprintf(out, OUT_SIZE, "OK %s %d", args[0], pos);
}
