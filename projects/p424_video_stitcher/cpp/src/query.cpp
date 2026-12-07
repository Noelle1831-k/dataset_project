#include "app.hpp"

bool matchClip(const Clip &clip, const std::string &kind, int arg, const std::string &src) {
    if (kind == "tier") {
        return clip.tier == arg;
    }
    if (kind == "mindur") {
        return clip.dur >= arg;
    }
    if (kind == "maxdur") {
        return clip.dur <= arg;
    }
    if (kind == "trans") {
        return clip.trans == arg;
    }
    if (kind == "src") {
        return clip.src == src;
    }
    return false;
}

static bool filterKeyValid(const std::string &kind) {
    if (kind == "tier" || kind == "trans" || kind == "mindur" || kind == "maxdur" || kind == "src") {
        return true;
    }
    return false;
}

std::string cmdQuery(const Store *st, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return err("ARGS");
    }
    std::string kind = args[0];
    if (!filterKeyValid(kind)) {
        return err("DOMAIN");
    }
    int arg = 0;
    std::string src = "";
    bool ok = true;
    if (kind == "tier") {
        ok = parseTier(args[1], &arg);
    } else if (kind == "trans") {
        ok = parseTrans(args[1], &arg);
    } else if (kind == "mindur" || kind == "maxdur") {
        ok = parseUint(args[1], 0, 600000, &arg);
    } else if (kind == "src") {
        if (isIdent(args[1])) {
            src = args[1];
        } else {
            ok = false;
        }
    }
    if (!ok) {
        return err("NUM");
    }
    int count = 0;
    long long total = 0;
    std::string first = "-";
    for (int i = 0; i < (int)st->clips.size(); i += 1) {
        const Clip &clip = st->clips[i];
        if (!matchClip(clip, kind, arg, src)) {
            continue;
        }
        if (count == 0) {
            first = clip.id;
        }
        count += 1;
        total += clip.dur;
    }
    char buf[128];
    std::snprintf(buf, sizeof(buf), "OK %d %lld %s", count, total, first.c_str());
    return std::string(buf);
}

std::string cmdList(const Store *st, int start, int count) {
    int size = (int)st->clips.size();
    if (start < 0 || start > size) {
        return err("DOMAIN");
    }
    int end = size;
    if (count >= 0) {
        long long want = (long long)start + (long long)count;
        if (want < (long long)size) {
            end = (int)want;
        }
    }
    int picked = end - start;
    if (picked <= 0) {
        return "OK 0 -";
    }
    std::string out = "OK " + std::to_string(picked);
    for (int i = start; i < end; i += 1) {
        out += " " + st->clips[i].id + ":" + std::to_string(st->clips[i].dur);
    }
    return out;
}
