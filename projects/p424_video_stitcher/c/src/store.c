#include "app.h"

void store_init(Store *st) {
    st->count = 0;
    st->version = 0;
}

int store_index(const Store *st, const char *cid) {
    for (int i = 0; i < st->count; i += 1) {
        if (strcmp(st->clips[i].id, cid) == 0) {
            return i;
        }
    }
    return -1;
}

int store_add(Store *st, const Clip *clip) {
    if (st->count >= MAX_CLIPS) {
        return -1;
    }
    if (store_index(st, clip->id) >= 0) {
        return -1;
    }
    st->clips[st->count] = *clip;
    st->count += 1;
    st->version += 1;
    return st->count - 1;
}

int store_remove(Store *st, const char *cid) {
    int pos = store_index(st, cid);
    if (pos < 0) {
        return -1;
    }
    for (int i = pos; i + 1 < st->count; i += 1) {
        st->clips[i] = st->clips[i + 1];
    }
    st->count -= 1;
    st->version += 1;
    return pos;
}

int store_move(Store *st, const char *cid, int pos) {
    int cur = store_index(st, cid);
    if (cur < 0 || pos < 0 || pos >= st->count) {
        return -1;
    }
    if (cur != pos) {
        Clip token = st->clips[cur];
        if (cur < pos) {
            for (int i = cur; i < pos; i += 1) {
                st->clips[i] = st->clips[i + 1];
            }
        } else {
            for (int i = cur; i > pos; i -= 1) {
                st->clips[i] = st->clips[i - 1];
            }
        }
        st->clips[pos] = token;
        st->version += 1;
    }
    return pos;
}

int clip_base(const Clip *clip) {
    int scale = clip->tier + 1;
    if (scale <= 0) {
        return clip->dur;
    }
    return clip->dur / scale;
}

int overlap_of(const Clip *left, const Clip *right) {
    int a = clip_base(left);
    int b = clip_base(right);
    int small = a < b ? a : b;
    long long prod = (long long)small * (long long)(1 + right->trans);
    return (int)(prod / 4LL);
}

int cost_at(const Store *st, int pos) {
    int base = 0;
    if (pos < 0 || pos >= st->count) {
        return 0;
    }
    base = clip_base(&st->clips[pos]);
    if (pos + 1 < st->count) {
        return base + overlap_of(&st->clips[pos], &st->clips[pos + 1]);
    }
    return base;
}

int total_overlap(const Store *st) {
    int total = 0;
    for (int i = 0; i + 1 < st->count; i += 1) {
        total += overlap_of(&st->clips[i], &st->clips[i + 1]);
    }
    return total;
}
