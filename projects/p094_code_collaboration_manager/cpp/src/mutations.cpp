#include "app.hpp"

std::vector<Cluster> mergePatches(const std::vector<Patch> &patches) {
    std::vector<Patch> ordered = patches;
    std::sort(ordered.begin(), ordered.end(), [](const Patch &a, const Patch &b) {
        if (a.start != b.start) {
            return a.start < b.start;
        }
        if (a.end != b.end) {
            return a.end < b.end;
        }
        return a.seq < b.seq;
    });
    std::vector<Cluster> clusters;
    int curStart = 0;
    int curEnd = 0;
    int curNew = 0;
    for (std::size_t idx = 0; idx < ordered.size(); idx++) {
        const Patch &patch = ordered[idx];
        if (curStart == 0) {
            curStart = patch.start;
            curEnd = patch.end;
            curNew = patch.newlines;
        } else if (patch.start <= curEnd + 1) {
            if (patch.end > curEnd) {
                curEnd = patch.end;
            }
            curNew += patch.newlines;
        } else {
            Cluster done;
            done.start = curStart;
            done.end = curEnd;
            done.newlines = curNew;
            clusters.push_back(done);
            curStart = patch.start;
            curEnd = patch.end;
            curNew = patch.newlines;
        }
    }
    if (curStart != 0) {
        Cluster done;
        done.start = curStart;
        done.end = curEnd;
        done.newlines = curNew;
        clusters.push_back(done);
    }
    return clusters;
}

std::string handleDev(Store &store, const std::vector<std::string> &tokens) {
    if (!expectCount(tokens, 4)) {
        return "ERR SYNTAX";
    }
    const std::string did = tokens[1];
    const std::string name = tokens[2];
    if (!validId(did) || !validText(name, 16, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")) {
        return "ERR ARG";
    }
    long long skill = 0;
    if (!inRange(tokens[3], 1, 10, skill)) {
        return "ERR ARG";
    }
    if (static_cast<int>(store.devs.size()) >= MAX_DEVS) {
        return "ERR FULL";
    }
    if (store.dev(did) != NULL || store.nameTaken(name)) {
        return "ERR DUP";
    }
    Dev item;
    item.did = did;
    item.name = name;
    item.skill = static_cast<int>(skill);
    item.commits = 0;
    item.changed = 0;
    store.devs[did] = item;
    record(store, KIND_DEV, did, did, 0, 0, 0);
    return "OK DEV " + did;
}

std::string handleFile(Store &store, const std::vector<std::string> &tokens) {
    if (!expectCount(tokens, 5)) {
        return "ERR SYNTAX";
    }
    const std::string fid = tokens[1];
    const std::string path = tokens[2];
    const std::string owner = tokens[3];
    if (!validId(fid) || !validPath(path) || !validId(owner)) {
        return "ERR ARG";
    }
    long long size = 0;
    if (!inRange(tokens[4], 1, 100000, size)) {
        return "ERR ARG";
    }
    if (static_cast<int>(store.files.size()) >= MAX_FILES) {
        return "ERR FULL";
    }
    if (store.code(fid) != NULL || store.pathTaken(path)) {
        return "ERR DUP";
    }
    if (store.dev(owner) == NULL) {
        return "ERR NOTFOUND";
    }
    CodeFile item;
    item.fid = fid;
    item.path = path;
    item.owner = owner;
    item.lines = static_cast<int>(size);
    item.version = 1;
    item.locked = false;
    store.files[fid] = item;
    record(store, KIND_FILE, fid, owner, static_cast<int>(size), 1, 0);
    return "OK FILE " + fid + " " + std::to_string(size);
}

std::string handleOpen(Store &store, const std::vector<std::string> &tokens) {
    if (!expectCount(tokens, 3)) {
        return "ERR SYNTAX";
    }
    const std::string fid = tokens[1];
    const std::string did = tokens[2];
    if (!validId(fid) || !validId(did)) {
        return "ERR ARG";
    }
    CodeFile *item = store.code(fid);
    if (item == NULL || store.dev(did) == NULL) {
        return "ERR NOTFOUND";
    }
    if (item->locked) {
        if (item->lock == did) {
            return "ERR DUP";
        }
        return "ERR BUSY";
    }
    item->locked = true;
    item->lock = did;
    item->patches.clear();
    return "OK OPEN " + fid + " " + did + " v" + std::to_string(item->version);
}

std::string handleEdit(Store &store, const std::vector<std::string> &tokens) {
    if (!expectCount(tokens, 6)) {
        return "ERR SYNTAX";
    }
    const std::string fid = tokens[1];
    const std::string did = tokens[2];
    if (!validId(fid) || !validId(did)) {
        return "ERR ARG";
    }
    long long start = 0;
    long long end = 0;
    long long added = 0;
    if (!inRange(tokens[3], 1, 100000, start) || !inRange(tokens[4], 1, 100000, end) || !inRange(tokens[5], 0, 100000, added)) {
        return "ERR ARG";
    }
    CodeFile *item = store.code(fid);
    if (item == NULL || store.dev(did) == NULL) {
        return "ERR NOTFOUND";
    }
    if (!item->locked || item->lock != did) {
        return "ERR LOCK";
    }
    if (start > end || end > item->lines) {
        return "ERR RANGE";
    }
    if (static_cast<int>(item->patches.size()) >= MAX_PATCHES) {
        return "ERR FULL";
    }
    Patch patch;
    patch.start = static_cast<int>(start);
    patch.end = static_cast<int>(end);
    patch.newlines = static_cast<int>(added);
    patch.seq = static_cast<int>(item->patches.size()) + 1;
    item->patches.push_back(patch);
    return "OK EDIT " + fid + " " + std::to_string(item->patches.size());
}

std::string handleCommit(Store &store, const std::vector<std::string> &tokens) {
    if (!expectCount(tokens, 3)) {
        return "ERR SYNTAX";
    }
    const std::string fid = tokens[1];
    const std::string did = tokens[2];
    if (!validId(fid) || !validId(did)) {
        return "ERR ARG";
    }
    CodeFile *item = store.code(fid);
    Dev *dev = store.dev(did);
    if (item == NULL || dev == NULL) {
        return "ERR NOTFOUND";
    }
    if (!item->locked || item->lock != did) {
        return "ERR LOCK";
    }
    if (item->patches.empty()) {
        return "ERR EMPTY";
    }
    std::vector<Cluster> clusters = mergePatches(item->patches);
    long long removed = 0;
    long long added = 0;
    for (std::size_t idx = 0; idx < clusters.size(); idx++) {
        removed += clusters[idx].end - clusters[idx].start + 1;
        added += clusters[idx].newlines;
    }
    const long long delta = added - removed;
    const int prevLines = item->lines;
    const int prevVersion = item->version;
    if (prevLines + delta < 1) {
        return "ERR RANGE";
    }
    item->lines = static_cast<int>(prevLines + delta);
    item->version = prevVersion + 1;
    item->locked = false;
    item->lock.clear();
    item->patches.clear();
    dev->commits += 1;
    dev->changed += added;
    store.totalCommits += 1;
    record(store, KIND_COMMIT, fid, did, prevLines, prevVersion, added);
    std::string sign = delta >= 0 ? "+" : "-";
    long long magnitude = delta >= 0 ? delta : -delta;
    return "OK COMMIT " + fid + " v" + std::to_string(item->version) + " " + std::to_string(item->lines) +
        " d" + sign + std::to_string(magnitude);
}
