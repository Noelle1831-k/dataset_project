#include "app.hpp"

void storeInit(Store *st) {
    st->clips.clear();
    st->version = 0;
}

int storeIndexOf(const Store *st, const std::string &cid) {
    for (int i = 0; i < (int)st->clips.size(); i += 1) {
        if (st->clips[i].id == cid) {
            return i;
        }
    }
    return -1;
}

int storeAdd(Store *st, const Clip &clip) {
    if (storeIndexOf(st, clip.id) >= 0) {
        return -1;
    }
    st->clips.push_back(clip);
    st->version += 1;
    return (int)st->clips.size() - 1;
}

int storeRemove(Store *st, const std::string &cid) {
    int pos = storeIndexOf(st, cid);
    if (pos < 0) {
        return -1;
    }
    st->clips.erase(st->clips.begin() + pos);
    st->version += 1;
    return pos;
}

int storeMove(Store *st, const std::string &cid, int pos) {
    int cur = storeIndexOf(st, cid);
    if (cur < 0 || pos < 0 || pos >= (int)st->clips.size()) {
        return -1;
    }
    if (cur != pos) {
        Clip token = st->clips[cur];
        st->clips.erase(st->clips.begin() + cur);
        st->clips.insert(st->clips.begin() + pos, token);
        st->version += 1;
    }
    return pos;
}

int clipBase(const Clip &clip) {
    int scale = clip.tier + 1;
    if (scale <= 0) {
        return clip.dur;
    }
    return clip.dur / scale;
}

int overlapOf(const Clip &left, const Clip &right) {
    int a = clipBase(left);
    int b = clipBase(right);
    int small = a < b ? a : b;
    long long prod = (long long)small * (long long)(1 + right.trans);
    return (int)(prod / 4LL);
}

int costAt(const Store *st, int pos) {
    if (pos < 0 || pos >= (int)st->clips.size()) {
        return 0;
    }
    const Clip &cur = st->clips[pos];
    int base = clipBase(cur);
    if (pos + 1 < (int)st->clips.size()) {
        return base + overlapOf(cur, st->clips[pos + 1]);
    }
    return base;
}

int totalOverlap(const Store *st) {
    int total = 0;
    for (int i = 0; i + 1 < (int)st->clips.size(); i += 1) {
        total += overlapOf(st->clips[i], st->clips[i + 1]);
    }
    return total;
}
