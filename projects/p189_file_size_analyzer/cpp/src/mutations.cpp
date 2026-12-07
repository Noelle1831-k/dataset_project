#include "app.hpp"

Lines cmdAdd(Store &store, History &hist, const Lines &args) {
    Lines out;
    if (args.size() < 3) {
        out.push_back("ERR MISSING_ARG");
        return out;
    }
    if (args.size() > 3) {
        out.push_back("ERR BAD_ARG");
        return out;
    }
    const std::string &fid = args[0];
    long long size = 0;
    bool okSize = parseSize(args[1], size);
    const std::string &path = args[2];
    if (!validId(fid) || !okSize || !validPath(path)) {
        out.push_back("ERR BAD_ARG");
        return out;
    }
    if (storeHas(store, fid)) {
        out.push_back("ERR DUP_ID");
        return out;
    }
    if (storeIsFull(store)) {
        out.push_back("ERR FULL");
        return out;
    }
    if (!storeInsert(store, fid, size, path)) {
        out.push_back("ERR FULL");
        return out;
    }
    historyRecord(hist, "ADD", fid, size, path);
    out.push_back("OK ADD " + fid + " " + std::to_string(size));
    return out;
}

Lines cmdUpdate(Store &store, History &hist, const Lines &args) {
    Lines out;
    if (args.size() < 2) {
        out.push_back("ERR MISSING_ARG");
        return out;
    }
    if (args.size() > 2) {
        out.push_back("ERR BAD_ARG");
        return out;
    }
    const std::string &fid = args[0];
    long long size = 0;
    if (!validId(fid) || !parseSize(args[1], size)) {
        out.push_back("ERR BAD_ARG");
        return out;
    }
    long long previous = 0;
    if (!storeUpdateSize(store, fid, size, previous)) {
        out.push_back("ERR NO_ID");
        return out;
    }
    Record *rec = storeGet(store, fid);
    historyRecord(hist, "UPDATE", fid, previous, rec == NULL ? "" : rec->path);
    out.push_back("OK UPDATE " + fid + " " + std::to_string(size));
    return out;
}

Lines cmdDel(Store &store, History &hist, const Lines &args) {
    Lines out;
    if (args.size() < 1) {
        out.push_back("ERR MISSING_ARG");
        return out;
    }
    if (args.size() > 1) {
        out.push_back("ERR BAD_ARG");
        return out;
    }
    const std::string &fid = args[0];
    if (!validId(fid)) {
        out.push_back("ERR BAD_ARG");
        return out;
    }
    Record removed;
    if (!storeRemove(store, fid, removed)) {
        out.push_back("ERR NO_ID");
        return out;
    }
    historyRecord(hist, "DEL", fid, removed.size, removed.path);
    out.push_back("OK DEL " + fid + " " + std::to_string(removed.size));
    return out;
}

Lines cmdCap(Store &store, History &hist, const Lines &args) {
    Lines out;
    (void)hist;
    if (args.size() < 1) {
        out.push_back("ERR MISSING_ARG");
        return out;
    }
    if (args.size() > 1) {
        out.push_back("ERR BAD_ARG");
        return out;
    }
    long long capacity = 0;
    if (!parseCount(args[0], capacity)) {
        out.push_back("ERR BAD_ARG");
        return out;
    }
    storeSetCapacity(store, capacity);
    out.push_back("OK CAP " + std::to_string(capacity));
    return out;
}

Lines cmdUndo(Store &store, History &hist, const Lines &args) {
    Lines out;
    long long steps = 1;
    if (args.size() > 1) {
        out.push_back("ERR BAD_ARG");
        return out;
    }
    if (args.size() == 1) {
        long long value = 0;
        if (!parseInteger(args[0], value) || value < 1) {
            out.push_back("ERR BAD_ARG");
            return out;
        }
        steps = value;
    }
    if (!historyCanUndo(hist, steps) || steps == 0) {
        out.push_back("ERR EMPTY_HISTORY");
        return out;
    }
    Lines replayed = historyUndo(hist, store, steps);
    out.push_back("OK UNDO " + std::to_string(steps));
    for (int i = 0; i < (int)replayed.size(); i += 1) {
        out.push_back(replayed[i]);
    }
    return out;
}
