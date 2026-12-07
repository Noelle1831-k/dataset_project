#include "app.hpp"

std::string cmdAdd(Store *st, History *hist, const std::vector<std::string> &args) {
    if (args.size() != 5) {
        return err("ARGS");
    }
    Clip clip;
    std::string code = parseClipRecord(args, &clip);
    if (!code.empty()) {
        return err(code);
    }
    if (storeIndexOf(st, clip.id) >= 0) {
        return err("DUP");
    }
    histPush(hist, st, "ADD", clip.id);
    int pos = storeAdd(st, clip);
    char buf[64];
    std::snprintf(buf, sizeof(buf), "OK %s %d", clip.id.c_str(), pos);
    return std::string(buf);
}

std::string cmdImport(Store *st, History *hist, const std::vector<std::string> &args) {
    if (args.size() < 1) {
        return err("ARGS");
    }
    int count = 0;
    if (!parseUint(args[0], 0, 1000, &count)) {
        return err("NUM");
    }
    std::vector<std::string> body(args.begin() + 1, args.end());
    if ((int)body.size() != count * 5) {
        return err("ARGS");
    }
    std::vector<Clip> pending;
    std::vector<std::string> seen;
    for (int i = 0; i < count; i += 1) {
        int off = i * 5;
        std::vector<std::string> fields(body.begin() + off, body.begin() + off + 5);
        Clip clip;
        std::string code = parseClipRecord(fields, &clip);
        if (!code.empty()) {
            return err(code);
        }
        if (storeIndexOf(st, clip.id) >= 0) {
            return err("DUP");
        }
        bool dup = false;
        for (int j = 0; j < (int)seen.size(); j += 1) {
            if (seen[j] == clip.id) {
                dup = true;
                break;
            }
        }
        if (dup) {
            return err("DUP");
        }
        seen.push_back(clip.id);
        pending.push_back(clip);
    }
    histPush(hist, st, "IMPORT", std::to_string(count));
    long long total = 0;
    for (int i = 0; i < (int)pending.size(); i += 1) {
        storeAdd(st, pending[i]);
        total += pending[i].dur;
    }
    char buf[80];
    std::snprintf(buf, sizeof(buf), "OK %d %lld", count, total);
    return std::string(buf);
}

std::string cmdSet(Store *st, History *hist, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return err("ARGS");
    }
    std::string cid = args[0];
    std::string field = args[1];
    if (!isIdent(cid)) {
        return err("NUM");
    }
    int idx = storeIndexOf(st, cid);
    if (idx < 0) {
        return err("NOTFOUND");
    }
    int value = 0;
    bool ok = false;
    if (field == "dur") {
        ok = parseDur(args[2], &value);
    } else if (field == "tier") {
        ok = parseTier(args[2], &value);
    } else if (field == "trans") {
        ok = parseTrans(args[2], &value);
    } else {
        return err("DOMAIN");
    }
    if (!ok) {
        return err("NUM");
    }
    histPush(hist, st, "SET", cid);
    if (field == "dur") {
        st->clips[idx].dur = value;
    } else if (field == "tier") {
        st->clips[idx].tier = value;
    } else {
        st->clips[idx].trans = value;
    }
    st->version += 1;
    char buf[96];
    std::snprintf(buf, sizeof(buf), "OK %s %s %d", cid.c_str(), field.c_str(), value);
    return std::string(buf);
}

std::string cmdDel(Store *st, History *hist, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return err("ARGS");
    }
    std::string cid = args[0];
    if (storeIndexOf(st, cid) < 0) {
        return err("NOTFOUND");
    }
    histPush(hist, st, "DEL", cid);
    storeRemove(st, cid);
    return "OK " + cid;
}

std::string cmdMove(Store *st, History *hist, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return err("ARGS");
    }
    std::string cid = args[0];
    int pos = 0;
    if (!parseUint(args[1], 0, 100000, &pos)) {
        return err("NUM");
    }
    if (storeIndexOf(st, cid) < 0) {
        return err("NOTFOUND");
    }
    if (st->clips.empty() || pos >= (int)st->clips.size()) {
        return err("DOMAIN");
    }
    histPush(hist, st, "MOVE", cid);
    int result = storeMove(st, cid, pos);
    if (result < 0) {
        return err("DOMAIN");
    }
    char buf[64];
    std::snprintf(buf, sizeof(buf), "OK %s %d", cid.c_str(), pos);
    return std::string(buf);
}
