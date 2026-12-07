#include "app.h"

int match_clip(const Clip *clip, const char *kind, int arg, const char *src) {
    if (strcmp(kind, "tier") == 0) {
        return clip->tier == arg;
    }
    if (strcmp(kind, "mindur") == 0) {
        return clip->dur >= arg;
    }
    if (strcmp(kind, "maxdur") == 0) {
        return clip->dur <= arg;
    }
    if (strcmp(kind, "trans") == 0) {
        return clip->trans == arg;
    }
    if (strcmp(kind, "src") == 0) {
        return strcmp(clip->src, src) == 0;
    }
    return 0;
}

static int filter_valid(const char *kind) {
    if (strcmp(kind, "tier") == 0 || strcmp(kind, "trans") == 0) {
        return 1;
    }
    if (strcmp(kind, "mindur") == 0 || strcmp(kind, "maxdur") == 0) {
        return 1;
    }
    if (strcmp(kind, "src") == 0) {
        return 1;
    }
    return 0;
}

void cmd_query(const Store *st, char **args, int argc, char *out) {
    int arg = 0;
    int ok = 1;
    int count = 0;
    long long total = 0;
    char src[MAX_ID];
    char first[MAX_ID];
    if (argc != 2) {
        set_err(out, "ARGS");
        return;
    }
    if (!filter_valid(args[0])) {
        set_err(out, "DOMAIN");
        return;
    }
    src[0] = '\0';
    snprintf(first, MAX_ID, "-");
    if (strcmp(args[0], "tier") == 0) {
        ok = parse_tier(args[1], &arg);
    } else if (strcmp(args[0], "trans") == 0) {
        ok = parse_trans(args[1], &arg);
    } else if (strcmp(args[0], "mindur") == 0 || strcmp(args[0], "maxdur") == 0) {
        ok = parse_uint(args[1], 0, 600000, &arg);
    } else {
        if (is_ident(args[1])) {
            snprintf(src, MAX_ID, "%s", args[1]);
        } else {
            ok = 0;
        }
    }
    if (!ok) {
        set_err(out, "NUM");
        return;
    }
    for (int i = 0; i < st->count; i += 1) {
        const Clip *clip = &st->clips[i];
        if (!match_clip(clip, args[0], arg, src)) {
            continue;
        }
        if (count == 0) {
            snprintf(first, MAX_ID, "%s", clip->id);
        }
        count += 1;
        total += clip->dur;
    }
    snprintf(out, OUT_SIZE, "OK %d %lld %s", count, total, first);
}

void cmd_list(const Store *st, int start, int count, char *out) {
    int end = st->count;
    int picked = 0;
    int used = 0;
    if (start < 0 || start > st->count) {
        set_err(out, "DOMAIN");
        return;
    }
    if (count >= 0) {
        long long want = (long long)start + (long long)count;
        if (want < (long long)st->count) {
            end = (int)want;
        }
    }
    picked = end - start;
    if (picked <= 0) {
        snprintf(out, OUT_SIZE, "OK 0 -");
        return;
    }
    used = snprintf(out, OUT_SIZE, "OK %d", picked);
    for (int i = start; i < end; i += 1) {
        if (used < 0 || used >= OUT_SIZE) {
            break;
        }
        used += snprintf(out + used, (size_t)(OUT_SIZE - used), " %s:%d", st->clips[i].id, st->clips[i].dur);
    }
}
