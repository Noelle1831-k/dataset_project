#include "app.hpp"

Lines cmdGet(Store &store, const Lines &args) {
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
    Record *rec = storeGet(store, fid);
    if (rec == NULL) {
        out.push_back("ERR NO_ID");
        return out;
    }
    out.push_back("OK " + rec->id + " " + std::to_string(rec->size) + " " + rec->path);
    return out;
}

Lines cmdList(Store &store, const Lines &args) {
    Lines out;
    if (args.size() < 2) {
        out.push_back("ERR MISSING_ARG");
        return out;
    }
    if (args.size() > 2) {
        out.push_back("ERR BAD_ARG");
        return out;
    }
    long long low = 0;
    long long high = 0;
    if (!parseSize(args[0], low) || !parseSize(args[1], high)) {
        out.push_back("ERR BAD_ARG");
        return out;
    }
    if (low > high) {
        out.push_back("ERR BAD_RANGE");
        return out;
    }
    std::vector<Record> matched;
    std::vector<Record> all = storeAll(store);
    for (int i = 0; i < (int)all.size(); i += 1) {
        if (all[i].size >= low && all[i].size <= high) {
            matched.push_back(all[i]);
        }
    }
    std::vector<Record> ordered = sortRecords(matched);
    out.push_back("OK " + std::to_string((long long)ordered.size()));
    for (int i = 0; i < (int)ordered.size(); i += 1) {
        out.push_back(ordered[i].id + " " + std::to_string(ordered[i].size) + " " +
                      ordered[i].path);
    }
    return out;
}

Lines cmdTop(Store &store, const Lines &args) {
    Lines out;
    if (args.size() < 1) {
        out.push_back("ERR MISSING_ARG");
        return out;
    }
    if (args.size() > 1) {
        out.push_back("ERR BAD_ARG");
        return out;
    }
    long long limit = 0;
    if (!parseCount(args[0], limit)) {
        out.push_back("ERR BAD_ARG");
        return out;
    }
    return topLines(store, limit);
}
